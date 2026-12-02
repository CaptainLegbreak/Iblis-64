#!/usr/bin/env python3
"""Compare the engine-compiled copies of every symbol the link reports defined more than once (LNK2005).

Writes OUT_JSON (every duplicated symbol: its objects and whether the copies' code is identical, different, or data)
and, with --list FILE, the symbols whose copies are all identical, for tools/comdat_any.py (cmake/comdat_any.txt).
Run it on a link without that list (an empty cmake/comdat_any.txt), after each sync, like tools/link_aliases.py.
Code is compared as llvm-objdump disassembles it, with jump and call targets and object-local labels ($SG, $LN)
taken out and relocations compared by the symbol they name.

Where copies differ, the one Iblis Codex places at the function's address is the definition: Codex's
build/units.json names the unit that verifies each function (--codex DIR). The other copies exist so their own
file compiles as 1.14d's did; the list marks them "drop", and tools/comdat_any.py turns them into references to
the definition (the copy becomes local, the file's calls bind to the definition by name).

A link reports one conflict per symbol, so a third copy shows only once the first two are settled: with --merge,
entries already in the list are kept and the new ones added; run it again on each new link until nothing is added.

usage: dup_report.py BUILD_DIR LINK_LOG OUT_JSON [--list FILE] [--codex DIR] [--merge]
"""
import re, sys, os, json, subprocess, collections
build, log, out = sys.argv[1:4]
lst = sys.argv[sys.argv.index("--list") + 1] if "--list" in sys.argv else None
codex = sys.argv[sys.argv.index("--codex") + 1] if "--codex" in sys.argv else None
placed = {}                                            # decorated name -> the Codex unit (source path) that places it
unit_at = {}                                           # address -> the Codex unit that places the function there
addrs_of = collections.defaultdict(set)                # plain name -> its addresses in names.csv
if codex:
    for u in json.load(open(os.path.join(codex, "build", "units.json")))["units"]:
        for f in u["functions"]:
            unit_at[int(f["va"], 16)] = u["file"]
            if f.get("name"):
                placed.setdefault(f["name"], u["file"])
    import csv
    for row in csv.DictReader(open(os.path.join(codex, "names.csv"))):
        addrs_of[row["name"]].add(int(row["address"], 16))
        if row.get("alias"):
            addrs_of[row["alias"]].add(int(row["address"], 16))


def plain_name(sym):
    m = re.match(r"^\?(\w+)@", sym) or re.match(r"^[_@]?(\w+?)(?:@\d+)?$", sym)
    return m.group(1) if m else sym


def home_of(sym, sources):
    """The copy Codex places: by its decorated name in units.json, else by the address names.csv gives its name,
    if exactly one of the copies' units places a function there."""
    h = placed.get(sym)
    if h in sources:
        return h
    homes = {unit_at[a] for a in addrs_of.get(plain_name(sym), ()) if a in unit_at} & set(sources)
    return homes.pop() if len(homes) == 1 else None
objs = {}
for dp, _, fs in os.walk(os.path.join(build, "CMakeFiles")):
    for f in fs:
        if f.endswith(".obj"):
            objs[f] = objs.get(f, []) + [os.path.join(dp, f)]
dups = collections.defaultdict(set)
for line in open(log, errors="replace"):
    m = re.search(r"^(?:(\w+)\.lib\()?([^()\s]+\.obj)\)? : error LNK2005: (?:.*\((\S+)\)|(\S+)) already defined in (?:(\w+)\.lib\()?([^()\s]+\.obj)", line)
    if m:
        sym = m.group(3) or m.group(4)          # a C++ name comes as "demangled" (decorated), a C name bare
        dups[sym].update([(m.group(1) or "Game") + "/" + m.group(2), (m.group(5) or "Game") + "/" + m.group(6)])
def path(o):
    lib, f = o.split("/", 1)
    p = [x for x in objs.get(f, []) if os.sep + lib + ".dir" + os.sep in x]
    return p[0] if len(p) == 1 else None
def body(objpath, sym):
    r = subprocess.run(["llvm-objdump", "-d", "-r", "--x86-asm-syntax=intel", "--no-show-raw-insn",
                        "--disassemble-symbols=" + sym, objpath], capture_output=True, text=True, errors="replace").stdout
    lines = []
    started = False
    for l in r.splitlines():
        if l.rstrip().endswith(">:"):
            started = True; continue
        if not started or not l.strip():
            continue
        m = re.match(r"\s*[0-9a-f]+:\s+(IMAGE_REL_I386_\w+)\s+(\S+)", l)
        if m:
            lines.append("R %s %s" % (m.group(1), re.sub(r"^\$(SG|LN)\d+$", r"$\1", m.group(2)))); continue
        m = re.match(r"\s*[0-9a-f]+:\s+(.*)$", l)
        if m:
            ins = re.sub(r"<[^>]*>", "", m.group(1)).strip()
            ins = re.sub(r"0x[0-9a-f]+", "N", ins) if ins.split()[0].startswith(("j", "call")) else ins
            lines.append(ins)
    return lines
def source_of(objpath):
    """CMakeFiles/<target>.dir/Source/.../X.cpp.obj -> Source/.../X.cpp"""
    rel = objpath.split(".dir" + os.sep, 1)[1] if ".dir" + os.sep in objpath else objpath
    rel = rel[len("x64" + os.sep + "tree" + os.sep):] if rel.startswith("x64" + os.sep + "tree" + os.sep) else rel
    return rel[:-4].replace(os.sep, "/")
res = {}
for sym, os_ in sorted(dups.items()):
    ps = [path(o) for o in sorted(os_)]
    if None in ps:
        res[sym] = {"objects": sorted(os_), "verdict": "object path ambiguous"}; continue
    bodies = [body(p, sym) for p in ps]
    if not any(bodies):
        res[sym] = {"objects": sorted(os_), "verdict": "data"}; continue
    if any(not b for b in bodies):
        res[sym] = {"objects": sorted(os_), "verdict": "function in some, not others"}; continue
    same = all(b == bodies[0] for b in bodies)
    res[sym] = {"objects": sorted(os_), "verdict": "identical" if same else "different", "sizes": [len(b) for b in bodies],
                "sources": [source_of(p) for p in ps]}
    if not same:
        home = home_of(sym, res[sym]["sources"])
        if home:
            res[sym]["definition"] = home
            res[sym]["drop"] = [s for s in res[sym]["sources"] if s != home]
        else:
            # no copy Codex places: copies of one 1.14d function compiled for their own file (or Codex's emit
            # helpers, which nothing calls). Each file keeps its own: every copy but one becomes local to its object
            res[sym]["local"] = sorted(res[sym]["sources"])[1:]
json.dump(res, open(out, "w"), indent=1)
print(collections.Counter(v["verdict"] for v in res.values()),
      "different with a Codex definition:", sum(1 for v in res.values() if v.get("definition")))
if lst:
    same = sorted(k for k, v in res.items() if v["verdict"] == "identical")
    old_any, old_drop, old_local, other = set(), set(), set(), []
    if "--merge" in sys.argv and os.path.exists(lst):
        for line in open(lst):
            w = line.split("#")[0].split()
            if len(w) == 1:
                old_any.add(w[0])
            elif len(w) == 3 and w[0] == "drop":
                old_drop.add((w[1], w[2]))
            elif len(w) == 3 and w[0] == "local":
                old_local.add((w[1], w[2]))
            elif w:
                other.append(line.rstrip("\n"))      # lines other tools write (static_export.py's export/drop)
    same = sorted(set(same) | old_any)
    for s, v in res.items():
        for src in v.get("drop", []):
            old_drop.add((src, s))
        for src in v.get("local", []):
            old_local.add((src, s))
    with open(lst, "w") as f:
        f.write("# Symbols whose copies compile to identical code in every object that defines them (tools/dup_report.py).\n")
        f.write("# tools/comdat_any.py marks their COMDATs select-any, so the link keeps one. Regenerated after each sync.\n")
        for s in same:
            f.write(s + "\n")
        f.write("# Copies that differ from the definition Iblis Codex places (build/units.json): dropped in these files.\n")
        for src, s in sorted(old_drop, key=lambda x: (x[1], x[0])):
            f.write("drop %s %s\n" % (src, s))
        f.write("# Copies that differ with none Codex places: each file keeps its own (local to its object).\n")
        for src, s in sorted(old_local, key=lambda x: (x[1], x[0])):
            f.write("local %s %s\n" % (src, s))
        for line in other:
            f.write(line + "\n")
