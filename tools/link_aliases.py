#!/usr/bin/env python3
"""Writes x64/link/link_aliases.cpp (Iblis-64: the x64 names; see docs/X64_LINK.md): links each reference that names its target differently from the target's
definition to that definition, the way Iblis Codex's linker binds it by address.

    python tools/link_aliases.py BUILD_DIR LINK_LOG CODEX_DIR [--report OUT.json]

Run after a sync, on the log of a link without the aliases (an empty link_aliases.cpp). A developer tool, like
tools/codex_sync.py: the build compiles its output and never runs it.

The game source is a copy of Codex, whose files often declare a function or global another way than its definition
does (another type, an older name, a placeholder name). Codex's linker binds those references by the address their
declaration names. Codex's byte-exact build shows each call site is right for the code at that address, so binding the
reference's name to the definition at that address (/ALTERNATENAME) gives the program the original's binding.
The fix for the source, one name and one declaration, belongs in Codex; when it lands, the alias goes away on its
own at the next run.

Aliased: references sorted as type_disagreement, different_identifier or placeholder by tools/link_report.py,
whose definition one object defines externally under one symbol, and only where the reference and the definition
agree on calling convention, argument bytes and return register (tools/abi.py): for __stdcall, __fastcall and
__thiscall the bytes of arguments (and for __fastcall the order of register arguments), for __cdecl the parameter
count with each parameter the same size; a return type may differ when the definition returns in eax or the
reference ignores the value. A reference that fails that check is a real disagreement of the calling interface,
listed in --report for Codex, never aliased. Not aliased (listed in the output's comments as
counts): a reference whose name is bound to different definitions in different files, a definition several
symbols share, and every other category (interior, unsourced data, no address, static definitions, duplicates).
"""
import sys, os, re, json, collections, shutil, subprocess

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import link_report as LR
import abi
import abi64
import x64names

# x86 name (Codex's map) -> the x64 build's name for it; set in main()
T = lambda n: n

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ENGINE = os.path.join(REPO, "x64", "tree")   # the source the x64 build compiles (tools/x64_apply.py)
OUT = os.path.join(REPO, "x64", "link", "link_aliases.cpp")
RETARGET = os.path.join(REPO, "x64", "link", "link_retarget.txt")     # read by tools/comdat_any.py
LAYOUT = os.path.join(REPO, "x64", "link", "link_layout.txt")         # read by tools/comdat_any.py
BSS = os.path.join(REPO, "x64", "link", "link_bss.txt")               # read by tools/comdat_any.py
ALIASED = ("type_disagreement", "different_identifier", "placeholder")


EMIT = re.compile(r"^sub_(?:[A-Z]\d+|[0-9A-F]{8})_Emit")
MAPLINE = re.compile(r"^\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f\s+)?(?:i\s+)?(\S+)\s*$")


def literal_text(sym):
    """The bytes of a string literal from its symbol (??_C@_<len><hash>@<text>), or None where the name doesn't
    hold the whole string (MSVC keeps the first 32 bytes in the name) or uses an escape not handled here."""
    m = re.match(r"^\?\?_C@_0(\d|[A-P]+@)([A-P]+)@(.*)@$", sym)       # _0: a narrow string
    if not m:
        return None
    n = m.group(1)
    length = int(n) + 1 if n.isdigit() else int("".join("%X" % (ord(c) - 65) for c in n[:-1]), 16)
    body, out, i = m.group(3), bytearray(), 0
    special = ",/\\:. \n\t'-"
    while i < len(body):
        c = body[i]
        if c != "?":
            out.append(ord(c)); i += 1
        elif body[i + 1] == "$":
            out.append((ord(body[i + 2]) - 65) * 16 + ord(body[i + 3]) - 65); i += 4
        elif body[i + 1].isdigit():
            out.append(ord(special[int(body[i + 1])])); i += 2
        else:
            return None
    return bytes(out) if len(out) == length else None


def map_names(path, every=False):
    """{VA: [names]} of every data symbol in Codex's link map (section 3 and 2), any object."""
    out = collections.defaultdict(list)
    if not path or not os.path.exists(path):
        return out
    for line in open(path, errors="replace"):
        m = MAPLINE.match(line)
        if m and int(m.group(2), 16) and (every or (line.lstrip().startswith(("0002:", "0003:")) and not m.group(3))):
            out[int(m.group(2), 16)].append(T(m.group(1)))
    return out


DATA_START = 0x006CC000                          # 1.14d's .rdata and the sections after it hold data

CONTRIB = re.compile(r"^\s*000[23]:[0-9a-f]{8} ([0-9a-f]{8})H \.(bss|data|rdata)\$d2([0-9A-F]{8})\s")


def contributions(path):
    """[(VA, size, kind)] of Codex's link: Codex gives each 1.14d global its own section (.bss$d2<VA>), so a
    contribution is one global as 1.14d laid it out."""
    out = []
    if not path or not os.path.exists(path):
        return out
    for line in open(path, errors="replace"):
        m = CONTRIB.match(line)
        if m:
            out.append((int(m.group(3), 16), int(m.group(1), 16), m.group(2)))
    return sorted(out)


BSS_IMAGE = "iblis_bss_image"   # x64: a C name has no leading underscore


def bss_image(path):
    """(base, size, {name: offset}) of 1.14d's zero-initialised game data, from Codex's map: every global of the
    game's objects (not the C runtime's) in a .bss part, at its offset from the page 1.14d's .bss starts on."""
    if not path or not os.path.exists(path):
        return None
    spans, names = [], {}
    for line in open(path, errors="replace"):
        m = CONTRIB.match(line)
        if m and m.group(2) == "bss":
            spans.append((int(m.group(3), 16), int(m.group(1), 16)))
    if not spans:
        return None
    spans.sort()
    lo, hi = spans[0][0], spans[-1][0] + spans[-1][1]
    import bisect
    starts = [a for a, _ in spans]
    for line in open(path, errors="replace"):
        m = MAPLINE.match(line)
        if not m or not line.lstrip().startswith("0003:") or m.group(3):
            continue
        name, va, obj = T(m.group(1)), int(m.group(2), 16), m.group(4)
        if not (lo <= va < hi) or not re.match(r"^(o\d+|data_\w+)\.obj$", obj) or name.startswith("_d2va_"):
            continue
        j = bisect.bisect_right(starts, va) - 1
        if j >= 0 and va < spans[j][0] + spans[j][1]:
            names.setdefault(name, va)
    base = lo & ~0xFFF
    end = max(names.values()) if names else lo
    j = bisect.bisect_right(starts, end) - 1
    size = spans[j][0] + spans[j][1] - base
    return base, size, {n: v - base for n, v in names.items()}


def library_names(path):
    """{VA: name} of the C runtime routines and import thunks in Codex's link map (out/link/linked.map): the name
    the library itself gives the function at that address (not one of Codex's own names for it). The names are
    Microsoft's (the 2005 C runtime, the Windows import libraries)."""
    out = {}; data = {}; funcs = {}
    if not path or not os.path.exists(path):
        return out
    for line in open(path, errors="replace"):
        m = MAPLINE.match(line)
        if not m:
            continue
        name, va, func, obj = m.group(1), int(m.group(2), 16), m.group(3), m.group(4)
        lib = obj.endswith((".dll", ".DLL")) or re.match(r"^m\d+_\w+\.obj$", obj)
        if not lib or name.startswith(("_sub_", "@sub_")) or LR.PLACEHOLDER.search(name.lstrip("_@?")):
            continue
        if func and not name.startswith("?"):
            funcs.setdefault(va, []).append(T(name))
        elif not func:
            # data: a string literal's or a vftable's own symbol (named by its content, so any object holding the
            # same literal defines it) before a library-internal name
            # (a vftable first: identical bytes are folded, and a vftable's can read as a short literal)
            rank = 0 if name.startswith("??_7") else 1 if name.startswith("??_C@") else 2
            if va not in data or rank < data[va][0]:
                data[va] = (rank, T(name))
    for va, names in funcs.items():
        out[va] = names                          # a thunk's import name next to Codex's own C name for it
    for va, (_, name) in data.items():
        out.setdefault(va, [name])
    return out


def main():
    build, log, codex = sys.argv[1:4]
    report = sys.argv[sys.argv.index("--report") + 1] if "--report" in sys.argv else None
    items, defined_ids = LR.analyse(build, log, codex)
    mapfile = sys.argv[sys.argv.index("--map") + 1] if "--map" in sys.argv else \
        os.path.join(codex, "out", "link", "linked.map")
    # the x64 build's own names for Codex's x86 ones (tools/x64names.py)
    global T
    universe = set()
    for dp, _, fs in os.walk(os.path.join(build, "CMakeFiles")):
        objs = [os.path.join(dp, f) for f in fs if f.endswith(".obj")]
        if objs:
            out = subprocess.run(["llvm-nm"] + objs, capture_output=True, text=True, errors="replace").stdout
            universe.update(w.split()[-1] for w in out.splitlines() if w.strip() and not w.endswith(":"))
    T = x64names.Names(universe)
    if mapfile and os.path.exists(mapfile):
        T.prepare([m.group(1) for m in (MAPLINE.match(l) for l in open(mapfile, errors="replace")) if m])
    libnames = library_names(mapfile)
    runtime = {}                                 # reference -> the library routine at its address
    referrers = collections.defaultdict(set)     # symbol -> the functions the link says refer to it
    for line in open(log, errors="replace"):
        m = re.search(r"unresolved external symbol (?:.*\((\S+)\)|(\S+)) referenced in function (?:.*\((\S+)\)|(\S+))$",
                      line.rstrip())
        if m:
            referrers[m.group(1) or m.group(2)].add(m.group(3) or m.group(4))
    unreachable = []
    contrib = contributions(mapfile)
    # x64: no 1.14d .bss image. Its globals sit at their 1.14d offsets, and on x64 a global that holds a pointer is
    # larger than its 1.14d slot (docs/X64_LINK.md): each global keeps its own definition instead.
    image = None
    import coffsym
    sizes64 = coffsym.all_sizes(build)
    cstarts = [c[0] for c in contrib]
    names_at = map_names(mapfile)
    all_names_at = map_names(mapfile, every=True)
    map_addr = {}
    map_absent = set()
    if mapfile and os.path.exists(mapfile):
        for line in open(mapfile, errors="replace"):
            m = re.match(r"^\s*0000:00000000\s+(\S+)\s+00000000\s+<absolute>", line)
            if m:
                map_absent.add(T(m.group(1)))
    for a, ns in all_names_at.items():
        for n in ns:
            map_addr.setdefault(n, a)
    engine_defined = set().union(*defined_ids.values()) if defined_ids else set()
    import bisect
    refused = []
    storage = {}                                 # block start -> size, for the blocks a reference needs
    retarget = {}                                # reference -> (target symbol, offset)
    want = collections.defaultdict(set)          # reference symbol -> definition symbols it means
    meta = {}
    units_of = collections.defaultdict(set)
    why = collections.Counter()
    for it in items:
        va = int(it["address"], 16) if it.get("address") else None
        if va is None:
            # Codex's placeholder names carry their address (sub_<VA>_..., g..._<VA>)
            m = re.match(r"^(?:sub_([0-9A-F]{8})\b|\w*_([0-9A-F]{8})$)", LR.bare(it["identifier"]).lstrip("_"))
            if m and int(m.group(1) or m.group(2), 16) >= 0x00401000:
                va = int(m.group(1) or m.group(2), 16)
                it["address"] = "0x%08X" % va
                it["category"] = "unsourced_data" if va >= DATA_START else "placeholder"
                why["address_from_name"] += 1
        if va is None and it["symbol"] in map_addr:
            # no declaration with an address, but Codex's link placed this very name: its address from the map
            va = map_addr[it["symbol"]]
            it["address"] = "0x%08X" % va
            it["category"] = "unsourced_data" if va >= DATA_START else "placeholder"
            why["address_from_map"] += 1
        lib = [n for n in libnames.get(va, ()) if n != it["symbol"]]
        if it["category"] in ("unsourced_data", "no_address", "runtime_library") and lib:
            # a C runtime routine or an import thunk the source names by its address: bound to the library's own
            runtime[it["symbol"]] = (lib[-1], it)
            continue
        if it["category"] == "unsourced_data" and va is not None:
            # Codex's map names the global at that address; where the engine defines one of those names (another
            # file's name for the same global), the reference binds to it, as in Codex's link
            have = sorted({n for n in names_at.get(va, ()) if n in engine_defined and n != it["symbol"]})
            if len(have) == 1:
                rl = LR.SOURCE.lines.get(it["unit"], {}).get(it["identifier"]) or \
                    LR.SOURCE.lines.get(it["unit"], {}).get(LR.bare(it["identifier"]))
                bad = abi64.compatible(abi64.sig_of(it["symbol"], rl), abi64.sig_of(have[0], None))
                if bad.startswith("data:"):
                    refused.append(dict(reference=it["symbol"], definition=have[0], address=it.get("address"),
                                        unit=it["unit"], reason=bad, category=it["category"]))
                    why["abi: data"] += 1
                    continue
                retarget[it["symbol"]] = (have[0], 0)
                why["same_address_in_map"] += 1
                continue
            lit = sorted(n for n in names_at.get(va, ()) if (n.startswith("??_C@") and literal_text(n)) or
                         re.match(r"^__real@[0-9a-f]{8}$", n))
            if lit:
                # a string literal or float constant of Codex's source the global is: the engine defines it (below)
                retarget[it["symbol"]] = (lit[0], 0)
                why["source_constant"] += 1
                continue
            if image and image[0] <= va < image[0] + image[1]:
                retarget[it["symbol"]] = (BSS_IMAGE, va - image[0])   # 1.14d's zero-initialised data (below)
                why["in_bss_image"] += 1
                continue
            j = bisect.bisect_right(cstarts, va) - 1
            if j >= 0 and va < contrib[j][0] + contrib[j][1]:
                c0, size, kind = contrib[j]
                owner = sorted({n for n in names_at.get(c0, ()) if n in engine_defined})
                if va > c0 and len(owner) == 1:
                    if not (abi64.same_layout(owner[0]) and va - c0 < sizes64.get(owner[0], 0)):
                        # x64: the global's x64 layout isn't 1.14d's (a pointer in it): the offset means another field
                        why["x64: inside a global of another size"] += 1
                        continue
                    retarget[it["symbol"]] = (owner[0], va - c0)        # inside a global the engine defines
                    why["inside_a_global"] += 1
                    continue
                if kind == "bss" and not owner:
                    # a zero-initialised global no source defines: the engine defines it, its 1.14d size
                    storage[c0] = size
                    retarget[it["symbol"]] = ("iblis_bss_%08X" % c0, va - c0)
                    continue
        if it["category"] == "interior" and "+0x" in (it.get("definition") or ""):
            dname, k = it["definition"].rsplit("+", 1)
            syms = defined_ids.get(dname) or defined_ids.get(LR.bare(dname)) or set()
            if len(syms) == 1:
                owner = next(iter(syms))
                va0 = map_addr.get(owner)
                j = bisect.bisect_right(cstarts, va0) - 1 if va0 is not None else -1
                size86 = contrib[j][1] if j >= 0 and contrib[j][0] == va0 else None
                if not (abi64.same_layout(owner) and int(k, 16) < sizes64.get(owner, 0)):
                    why["x64: inside a global of another size"] += 1
                    continue
                retarget[it["symbol"]] = (owner, int(k, 16))   # a place inside a global the source defines
                continue
        if it["category"] not in ALIASED + ("import",) and va is not None:
            # the definition at the address under a name Codex's map gives it, which the engine defines (a
            # compiler-generated function such as a constructor closure, a static another file names): bound to it
            # through the usual check
            cand = sorted({n for n in all_names_at.get(va, ()) if n in engine_defined and n != it["symbol"]})
            if len(cand) == 1:
                want[it["symbol"]].add(cand[0])
                meta.setdefault(it["symbol"], it)
                units_of[it["symbol"]].add(it["unit"])
                why["by_map_name"] += 1
                continue
        if it["category"] not in ALIASED:
            why[it["category"]] += 1
            continue
        d = it.get("definition") or ""
        syms = defined_ids.get(d) or defined_ids.get(LR.bare(d)) or set()
        if len(syms) != 1 and va is not None:
            syms = {n for n in all_names_at.get(va, ()) if n in engine_defined and n != it["symbol"]}
            if not syms:
                # a compiler-generated helper (vector constructor iterator ??_H, ...): the engine compiler's own,
                # whose decoration differs only in the count's type (int vs size_t)
                kinds = {n[:5] for n in all_names_at.get(va, ()) if re.match(r"^\?\?_[HILM]@", n)}
                syms = {n for n in engine_defined if n[:5] in kinds}
            if len(syms) == 1:
                why["by_map_name"] += 1
        if len(syms) != 1:
            why["definition_not_one_symbol"] += 1
            continue
        dsym = next(iter(syms))
        want[it["symbol"]].add(dsym)
        meta.setdefault(it["symbol"], it)
        units_of[it["symbol"]].add(it["unit"])
    abi.undname(sorted({s for r, ds in want.items() for s in [r] + list(ds)}))
    objects = {}                                  # source path -> its object file
    for dp, _, fs in os.walk(os.path.join(build, "CMakeFiles")):
        for f in fs:
            if f.endswith(".obj") and ".dir" + os.sep in os.path.join(dp, f):
                rel = os.path.join(dp, f).split(".dir" + os.sep, 1)[1][:-4].replace(os.sep, "/")
                objects[rel[len("x64/tree/"):] if rel.startswith("x64/tree/") else rel] = os.path.join(dp, f)
    called = {}                                   # source path -> symbols its code refers to

    used = {}                                     # source path -> symbols its code refers to at all

    def from_code(sym):
        """Whether any file that asks for sym goes through its own declaration of it: for a function, a call or a
        jump (x64: an address taken is called through its pointer's type, tools/abi64.py); for data, any use in
        code."""
        data = sym.startswith("?") and re.match(r"^\?[A-Za-z_0-9]+(?:@[A-Za-z_0-9]+)*@@[23]", sym) or \
            (not sym.startswith("?") and abi64.sig_of(sym, LR.SOURCE.lines.get(next(iter(units_of[sym])), {}).get(
                LR.ident(sym) or sym)).kind == "data")
        for unit in units_of[sym]:
            table = used if data else called
            if unit not in table:
                table[unit] = (abi.code_references if data else abi64.called_references)(objects[unit]) \
                    if unit in objects else None
            if table[unit] is None or sym in table[unit]:
                return True
        return False
    defined_in = {}                               # symbol -> the object that defines it (filled on first use)

    def defining_object(sym):
        if not defined_in:
            nm = shutil.which("llvm-nm")
            for path in objects.values():
                out = subprocess.run([nm, "--defined-only", "--format=just-symbols", path] if nm else ["true"],
                                     capture_output=True, text=True, errors="replace").stdout
                for s in out.split():
                    defined_in.setdefault(s, path)
            defined_in.setdefault("", None)
        return defined_in.get(sym)
    aliases = {}; why_address_only = [0]
    for ref, defs in sorted(want.items()):
        if len(defs) != 1:
            why["bound_differently_by_file"] += 1
            continue
        dsym = next(iter(defs))
        it = meta[ref]
        rline = LR.SOURCE.lines.get(it["unit"], {}).get(it["identifier"]) or \
            LR.SOURCE.lines.get(it["unit"], {}).get(LR.bare(it["identifier"]))
        va = int(it["address"], 16) if it.get("address") else None
        dline = LR.DEF_HEADERS.get(va)
        if not from_code(ref):
            aliases[ref] = dsym                   # address only (a table entry): the table's type makes the call
            why_address_only[0] += 1
            continue
        # x64: one calling convention; the check is on registers, widths and the return (tools/abi64.py)
        rsig, dsig = abi64.sig_of(ref, rline), abi64.sig_of(dsym, dline)
        bad = abi64.compatible(rsig, dsig)
        if bad:
            refused.append(dict(reference=ref, definition=dsym, address=it.get("address"), unit=it["unit"],
                                reason=bad, category=it["category"]))
            why["abi: " + bad.split(":")[0].split(" (")[0]] += 1
            continue
        aliases[ref] = dsym
    for ref, (lname, it) in sorted(runtime.items()):
        rline = LR.SOURCE.lines.get(it["unit"], {}).get(it["identifier"]) or \
            LR.SOURCE.lines.get(it["unit"], {}).get(LR.bare(it["identifier"]))
        # a C runtime routine or an import, declared by the source: its own declaration is the only one there is
        rsig = abi64.sig_of(ref, rline)
        dsig = abi64.sig_of(lname, rline)
        bad = abi64.compatible(rsig, dsig)
        if bad:
            refused.append(dict(reference=ref, definition=lname, address=it.get("address"), unit=it["unit"],
                                reason=bad, category="runtime"))
            why["abi: runtime " + bad.split(" ")[0]] += 1
            continue
        aliases[ref] = lname
        why["runtime_routine"] += 1
    asked = None

    def referenced(fn):
        """Whether anything refers to fn: another object (an undefined symbol of that name), or its own file's
        text names it more than once (a call, its address in a table). A function nothing refers to is dead in
        1.14d as well (its code is equal to 1.14d's, and no relocation of 1.14d's names it)."""
        nonlocal asked
        if asked is None:
            asked = set()
            for dp, _, fs in os.walk(os.path.join(build, "CMakeFiles")):
                objs = [os.path.join(dp, f) for f in fs if f.endswith(".obj")]
                if objs:
                    out = subprocess.run(["llvm-nm", "-u"] + objs, capture_output=True, text=True, errors="replace").stdout
                    asked.update(w.split()[-1] for w in out.splitlines() if w.strip().startswith("U "))
        if fn in asked:
            return True
        idn = LR.ident(fn) or ""
        for u in {it["unit"] for it in items if it["symbol"] in referrers and fn in referrers[it["symbol"]]}:
            text = LR.SOURCE.read(u) if hasattr(LR.SOURCE, "read") else ""
            if len(re.findall(r"\b%s\b" % re.escape(LR.bare(idn)), text)) > 1:
                return True
        return False

    # what is still unbound and is referred to only by Codex's emit helpers (functions that exist so a 2005-compiled
    # file keeps a static 1.14d had) or by functions Codex's link leaves out of 1.14d's image (its map lists them
    # <absolute> at 0: no 1.14d code calls them): bound to a trap
    bound = set(aliases) | set(retarget) | {r for r, (_, _) in runtime.items() if r in aliases}
    for it in items:
        sym = it["symbol"]
        refs = referrers.get(sym)
        if sym in bound or sym.startswith("__imp_") or "@@3" in sym or sym.startswith("_g") or not refs:
            continue
        if all(EMIT.match(LR.ident(f) or "") or f in map_absent or not referenced(f) for f in refs):
            unreachable.append(sym)
    unreachable = sorted(set(unreachable))
    if image:
        # a target that is one of 1.14d's zero-initialised globals lives in the image now (comdat_any.py moves it)
        for ref, tgt in list(aliases.items()):
            if tgt in image[2]:
                retarget[ref] = (BSS_IMAGE, image[2][tgt]); del aliases[ref]
        for ref, (tgt, k) in list(retarget.items()):
            if tgt in image[2]:
                retarget[ref] = (BSS_IMAGE, image[2][tgt] + k)
    for ref, (tgt, k) in list(retarget.items()):
        if k == 0:
            aliases[ref] = tgt; del retarget[ref]
    if storage:
        why["bss_block"] = sum(1 for r in list(aliases.values()) + [t for t, _ in retarget.values()] if r.startswith("iblis_bss_"))
    why["retarget"] = len(retarget)
    if unreachable:
        why["emit_sink_trap"] = len(set(unreachable))
    lines = ["// Generated by tools/link_aliases.py; do not edit. Engine-only.",
             "//",
             "// Binds references the game source names differently from their definitions to the definition at the",
             "// address the reference's declaration names, as Iblis Codex's linker does, where the call keeps x64's",
             "// registers, widths and return right (tools/abi64.py). Names are the x64 build's (tools/x64names.py).",
             "//",
             "// %d aliases. Not aliased, by reason: %s" % (len(aliases), ", ".join("%s %d" % kv for kv in sorted(why.items()))),
             ""]
    lits = sorted({aliases[r] for r in aliases if aliases[r].startswith("??_C@") and literal_text(aliases[r])})
    if lits:
        # the runtime's copy of a literal isn't linked in (the C runtime is a DLL here, and literals are pooled per
        # object): the engine defines each one the game's data points at, and the references bind to that
        def c_str(b):
            return '"' + "".join(chr(x) if 32 <= x < 127 and chr(x) not in '"\\?' else "\\x%02x\"\"" % x
                                 for x in b[:-1]) + '"'
        lit_name = {l: "iblis_runtime_literal_%d" % k for k, l in enumerate(lits)}
        lines += ["// String literals of the C runtime that the game's data points at (named by the runtime's symbol)."]
        lines += ['extern "C" const char %s[] = %s; // %s' % (lit_name[l], c_str(literal_text(l)), l) for l in lits]
        lines.append("")
        for r in aliases:
            if aliases[r] in lit_name:
                aliases[r] = lit_name[aliases[r]]
    reals = sorted({aliases[r] for r in aliases if re.match(r"^__real@[0-9a-f]{8}$", aliases[r])})
    if reals:
        lines += ["// Float constants of the source a global is (the compiler's __real@<bits> symbols)."]
        lines += ['extern "C" const unsigned int iblis_%s = 0x%su;' % (r[2:].replace("@", "_"), r[7:]) for r in reals]
        lines.append("")
        for r in aliases:
            if aliases[r] in reals:
                aliases[r] = "iblis_" + aliases[r][2:].replace("@", "_")
    if image:
        lines += ["// 1.14d's zero-initialised game data as one block, every global at its 1.14d offset (cmake/link_bss.txt:",
                  "// tools/comdat_any.py points every object's definition and reference of each into it), so code that",
                  "// reads one global as part of another (Fog's system information) reads what it read in 1.14d.",
                  'extern "C" __declspec(align(4096)) char iblis_bss_image[0x%X] = {0}; // 1.14d 0x%08X' % (image[1], image[0]),
                  ""]
    if storage:
        lines += ["// Zero-initialised globals no source defines (Codex's linker generates them): one block per run of",
                  "// them, its size up to the next symbol of Codex's map; names inside a block are pointed at it by",
                  "// cmake/link_retarget.txt."]
        lines += ['extern "C" __declspec(align(16)) char iblis_bss_%08X[0x%X] = {0};' % (b, n) for b, n in sorted(storage.items())]
        lines.append("")
    if unreachable:
        lines += ["// Sinks only Codex's emit helpers call (never called by the game: a call is a bug, so it traps).",
                  "#include <intrin.h>",
                  'extern "C" __declspec(noreturn) void __cdecl iblis_unreachable_emit() { __fastfail(7); }']
        for ref in sorted(set(unreachable)):
            lines.append('#pragma comment(linker, "/alternatename:%s=iblis_unreachable_emit")' % ref)
        lines.append("")
    for ref in sorted(aliases):
        lines.append('#pragma comment(linker, "/alternatename:%s=%s")' % (ref, aliases[ref]))
    open(OUT, "w", newline="\n").write("\n".join(lines) + "\n")
    # globals the engine's compiler gave an initial value (in a data section: a TSList's pointer to itself is a
    # constant initialiser even though 1.14d's linker put the list in .bss): these keep their own definition
    initialised = set()
    for dp, _, fs in os.walk(os.path.join(build, "CMakeFiles")):
        objs = [os.path.join(dp, f) for f in fs if f.endswith(".obj")]
        if objs:
            out = subprocess.run(["llvm-nm", "--defined-only"] + objs, capture_output=True, text=True,
                                 errors="replace").stdout
            for line in out.splitlines():
                w = line.split()
                if len(w) == 3 and w[1] in "dDrR":
                    initialised.add(w[2])
    if image:
        for n in [n for n in image[2] if n in initialised]:
            del image[2][n]
    # the globals each file defines with an address comment (statics included, which Codex's map doesn't list):
    # "SOURCE SYMBOL VA", by the symbol the file's object defines for that name
    marked = collections.defaultdict(dict)                          # source -> {identifier: VA}
    DEFN = re.compile(r"^(?:static\s+)?(?:const\s+)?[A-Za-z_][\w:<>,\s\*&]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?:=[^;]*)?;\s*//\s*(0x[0-9A-Fa-f]{8})\b")
    for dp, _, fs in os.walk(os.path.join(ENGINE, "Source")):
        for fn in fs:
            if not fn.lower().endswith((".cpp", ".c")):
                continue
            src = os.path.relpath(os.path.join(dp, fn), ENGINE).replace(os.sep, "/")
            for line in open(os.path.join(dp, fn), encoding="latin-1"):
                st = line.lstrip()
                if st.startswith(("extern", "//", "#", "return", "typedef")) or "(" in line.split("//")[0]:
                    continue
                m = DEFN.match(st)
                if m and int(m.group(2), 16) >= DATA_START:
                    marked[src].setdefault(m.group(1), int(m.group(2), 16))
    per_object = []
    for src, ids in marked.items():
        obj = objects.get(src)
        if not obj:
            continue
        out = subprocess.run(["llvm-nm", "--defined-only", obj], capture_output=True, text=True, errors="replace").stdout
        for line in out.splitlines():
            w = line.split()
            if len(w) == 3 and w[1] in "dDrRbB":
                idn = LR.ident(w[2]) or ""
                va = ids.get(idn) or ids.get(LR.bare(idn))
                if va is not None:
                    per_object.append((src, w[2], va))
    # every global's 1.14d address by its name, for comdat_any.py to lay the program's data out in 1.14d's order
    with open(LAYOUT, "w", newline="\n") as f:
        for src, sym, va in sorted(per_object):
            f.write("%s %s %08X\n" % (src, sym, va))
        f.write("# Generated by tools/link_aliases.py; do not edit. SYMBOL VA: the 1.14d address of each global, from\n"
                "# Codex's map; tools/comdat_any.py names its section after it so the link keeps 1.14d's data order.\n")
        for va in sorted(names_at):
            for n in sorted(set(names_at[va])):
                if not n.startswith(("_d2va_", "??_C@", "__real@", "__imp_")) and va >= DATA_START:
                    f.write("%s %08X\n" % (n, va))
    with open(BSS, "w", newline="\n") as f:
        f.write("# Generated by tools/link_aliases.py; do not edit. SYMBOL OFFSET: where each of 1.14d's zero-initialised\n"
                "# globals sits in iblis_bss_image (Source/Main/link_aliases.cpp); tools/comdat_any.py moves it there.\n")
        if image:
            for n, off in sorted(image[2].items(), key=lambda kv: (kv[1], kv[0])):
                f.write("%s 0x%X\n" % (n, off))
            # a file's own zero-initialised globals by their address comments (statics Codex's map doesn't name)
            for src, sym, va in sorted(per_object):
                if image[0] <= va < image[0] + image[1] and sym not in image[2] and sym not in initialised:
                    f.write("%s %s 0x%X\n" % (src, sym, va - image[0]))
    open(RETARGET, "w", newline="\n").write(
        "# Generated by tools/link_aliases.py; do not edit. SYMBOL TARGET OFFSET: references to SYMBOL point at\n"
        "# TARGET+OFFSET (tools/comdat_any.py applies it before each library is archived).\n" +
        "".join("%s %s 0x%X\n" % (r, t, k) for r, (t, k) in sorted(retarget.items())))
    if report:
        json.dump(dict(aliases=aliases, address_only=why_address_only[0], refused=refused, not_aliased=dict(why)),
                  open(report, "w"), indent=1)
    print("%d aliases (%d of them address-only); not aliased: %s" % (len(aliases), why_address_only[0], dict(why)))


if __name__ == "__main__":
    main()
