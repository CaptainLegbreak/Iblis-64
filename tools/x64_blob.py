#!/usr/bin/env python3
"""Re-lays generated data blobs that typed declarations read through pointer-holding types (for an x64/patches patch;
edits x64/tree).

    python3 tools/x64_blob.py [--dry] VIEW[:COUNT]...

A generated data blob (`struct d2data_<ADDR>_t gData_<ADDR> = {...}`) holds 1.14d's bytes in x86 order: runs of bytes
(`unsigned char bN[n]`) and 4-byte pointers (`const void* pN`) at their 1.14d offsets. Typed declarations read it
through another name (an /alternatename to gData_<ADDR>). Where the type holds pointers, x64 moves its fields and the
blob no longer matches. For each VIEW (the typed variable's name), this reads the type's fields with their x86 sizes,
splits the blob's bytes (continuing into the next blobs of the same file where the array runs on, as 1.14d's did)
into records, and writes, beside the blob, under `#ifdef _WIN64`, a definition of gData_<ADDR> as those records of
the type; the blob and its declarations stay for 32 bits. Each value is cast to its field's own type.
"""
import glob
import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TREE = os.path.join(REPO, "x64", "tree", "Source")
SRCS = sorted(glob.glob(TREE + "/**/*.h", recursive=True) + glob.glob(TREE + "/**/*.cpp", recursive=True)
              + glob.glob(TREE + "/**/*.CPP", recursive=True))
_TEXT = {}


def text(p):
    if p not in _TEXT:
        _TEXT[p] = open(p, errors="replace").read()
    return _TEXT[p]


SCALARS = {"char": 1, "signed char": 1, "unsigned char": 1, "bool": 1, "BYTE": 1, "short": 2, "unsigned short": 2,
           "WORD": 2, "int": 4, "unsigned int": 4, "unsigned": 4, "long": 4, "unsigned long": 4, "DWORD": 4,
           "float": 4, "BOOL": 4, "__int64": 8, "unsigned __int64": 8, "double": 8}
WIDE = {"D2_INTPTR", "D2_UINTPTR", "D2_LONGPTR", "D2_ULONGPTR", "D2_SIZE_T", "size_t"}


def find_struct(name):
    """(body, packed) of `struct name { ... };`."""
    for p in SRCS:
        s = text(p)
        m = re.search(r"\bstruct\s+%s\s*\{(.*?)\n\};" % re.escape(name), s, re.S)
        if m:
            before = s[:m.start()]
            pm = list(re.finditer(r"#pragma pack\(push,\s*(\d+)\)", before))
            pop = before.rfind("#pragma pack(pop)")
            if pm and pm[-1].start() > pop:
                return m.group(1), int(pm[-1].group(1))
            return m.group(1), 0
    return None, False


def constant(name):
    for p in SRCS:
        m = re.search(r"\b%s\s*=\s*(0x[0-9A-Fa-f]+|\d+)" % re.escape(name), text(p)) or \
            re.search(r"#define\s+%s\s+(0x[0-9A-Fa-f]+|\d+)" % re.escape(name), text(p))
        if m:
            return int(m.group(1), 0)
    return None


def num(expr):
    expr = expr.strip()
    try:
        return int(eval(expr, {}, {}))
    except Exception:
        return None


def layout(name):
    """[(path, kind, size, count)] in x86 order with x86 offsets; kind p (pointer), w (pointer-wide integer),
    i (integer of size), s (nested struct handled by flattening). Returns (leaves, size, align)."""
    body, packed = find_struct(name)
    if body is None:
        raise ValueError("struct %s not found" % name)
    body = re.sub(r"//[^\n]*", "", body)
    leaves, off, align = [], 0, 1
    for decl in [d.strip() for d in body.split(";") if d.strip()]:
        if decl.startswith("#"):
            continue
        fm = re.match(r"(.+?)\(\s*(?:__\w+\s*)?\*\s*(?:const\s*)?(\w+)\s*(\[[^\]]*\])?\s*\)\s*\(.*\)$", decl, re.S)
        if fm:  # function pointer
            fields = [(fm.group(2), "p", 4, None, fm.group(3))]
        else:
            m = re.match(r"(.*?)([\w\s\*]*?)$", decl)
            parts = [x.strip() for x in decl.split(",")]
            first = parts[0]
            mm = re.match(r"(.*?)(\**)\s*(\w+)\s*((?:\[[^\]]*\])*)$", first, re.S)
            if not mm:
                raise ValueError("can't read %r in %s" % (decl, name))
            base = re.sub(r"\b(const|volatile|struct|enum)\b", "", mm.group(1)).strip()
            base = re.sub(r"\s+", " ", base)
            names = [(mm.group(2) + base_star(mm.group(1)), mm.group(3), mm.group(4))]
            for extra in parts[1:]:
                em = re.match(r"(\**)\s*(\w+)\s*((?:\[[^\]]*\])*)$", extra)
                names.append((em.group(1), em.group(2), em.group(3)))
            fields = []
            for stars, fname, dims in names:
                star = "*" in stars or base.endswith("*")
                b = base.rstrip("* ").strip()
                if star:
                    fields.append((fname, "p", 4, None, dims))
                elif b in WIDE:
                    fields.append((fname, "w", 4, None, dims))
                elif b in SCALARS:
                    fields.append((fname, "i", SCALARS[b], None, dims))
                else:
                    sub, ssize, salign = layout(b)
                    fields.append((fname, "s", ssize, (sub, salign), dims))
        for fname, kind, size, sub, dims in fields:
            count = 1
            for d in re.findall(r"\[([^\]]*)\]", dims or ""):
                n = num(d)
                if n is None:
                    raise ValueError("array size %r in %s" % (d, name))
                count *= n
            a = sub[1] if kind == "s" else size
            if packed:
                a = min(a, packed)
            off = (off + a - 1) // a * a
            align = max(align, a)
            leaves.append((fname, kind, size, sub, count, off, bool(dims)))
            off += size * count
    off = (off + align - 1) // align * align
    return leaves, off, align


def base_star(s):
    return "*" if "*" in s else ""


def blob_cells(path):
    """{address: ('b', byte) | ('p', expr)} over every blob in the file, and {addr: (start, end)} per blob."""
    s = text(path)
    cells, spans = {}, {}
    for m in re.finditer(r"struct d2data_([0-9A-F]+)_t\s*\{(.*?)\};", s, re.S):
        addr = m.group(1)
        im = re.search(r"struct d2data_%s_t gData_%s = \{(?:[ \t]*//[^\n]*)?(.*?)\n\};" % (addr, addr), s, re.S)
        if not im:
            continue
        fields = re.findall(r"(unsigned char (\w+)\[(\d+)\]|const void\* (\w+)|[^;]*\(\s*__\w+\*\s*(\w+)\)\([^)]*\))\s*;",
                            m.group(2))
        items, depth, cur, instr = [], 0, "", False
        for ch in im.group(1):
            if ch == '"' and (not cur or cur[-1] != "\\"):
                instr = not instr
            if not instr and ch == "{":
                depth += 1
            if not instr and ch == "}":
                depth -= 1
            if ch == "," and depth == 0 and not instr:
                items.append(cur.strip())
                cur = ""
            else:
                cur += ch
        if cur.strip():
            items.append(cur.strip())
        base = int(addr, 16)
        off = 0
        for f, item in zip(fields, items):
            if f[1]:
                n = int(f[2])
                vals = [int(v, 0) for v in re.findall(r"0x[0-9A-Fa-f]+|\b\d+\b", item)]
                for i in range(n):
                    cells[base + off + i] = ("b", vals[i] if i < len(vals) else 0)
                off += n
            else:
                if f[4]:  # a function-pointer field: its type picks the overload the blob names
                    ftype = re.sub(r"\b%s\b" % f[4], "", f[0]).strip()
                    item = "((%s)%s)" % (ftype, item)
                cells[base + off] = ("p", item)
                for i in range(1, 4):
                    cells[base + off + i] = ("x", None)
                off += 4
        spans[addr] = (base, base + off)
    return cells, spans


def read_int(cells, a, n):
    v = 0
    for i in range(n):
        c = cells.get(a + i, ("b", 0))
        if c[0] != "b":
            raise ValueError("a pointer sits inside an integer at 0x%X" % a)
        v |= c[1] << (8 * i)
    return v


def value(cells, a, kind, size, ctype):
    c = cells.get(a, ("b", 0))
    if kind in ("p", "w") and c[0] == "p":
        return "(%s)%s" % (ctype, c[1])
    v = read_int(cells, a, size)
    if kind == "i" and size < 8 and v >= 1 << (8 * size - 1) and not ctype.startswith("unsigned"):
        pass
    return "(%s)0x%X" % (ctype, v) if kind in ("p", "w") else "0x%X" % v


def init(cells, a, tname, leaves, path):
    out = []
    for fname, kind, size, sub, count, off, isarr in leaves:
        p = path + "." + fname if path else fname
        ctype = "decltype(+(((%s*)0)->%s%s))" % (tname, p, "[0]" if isarr else "")  # + gives the value type
        vals = []
        for k in range(count):
            at = a + off + k * size
            if kind == "s":
                vals.append(init(cells, at, tname, sub[0], p + ("[%d]" % k if isarr else "")))
            else:
                vals.append(value(cells, at, kind, size, ctype))
        out.append("{ " + ", ".join(vals) + " }" if isarr else vals[0])
    return "{ " + ", ".join(out) + " }"


FNTYPEDEFS = set()


def find_view(name):
    for p in SRCS:
        m = re.search(r"^[^\n/]*\bextern\b([^\n;]*)\b%s\b\s*((?:\[[^\]]*\])*)\s*;" % re.escape(name), text(p), re.M)
        if m:
            return m.group(1), m.group(2), m.group(0)
    for p in SRCS:  # function-pointer arrays: extern int (__cdecl* const name[1])();
        m = re.search(r"^[^\n/]*\bextern\b[^\n;]*\(\s*__\w+\s*\*\s*(?:const\s*)?%s\s*((?:\[[^\]]*\])*)\s*\)[^\n;]*;" % re.escape(name), text(p), re.M)
        if m:
            return m.group(0).split("(")[0], m.group(1), m.group(0)
    raise ValueError("no declaration of %s" % name)


def main():
    dry = "--dry" in sys.argv
    views = [v for v in sys.argv[1:] if v != "--dry"]
    aliases = {}
    for p in SRCS + [os.path.join(REPO, "x64", "link", "link_aliases.cpp")]:
        for m in re.finditer(r"/alternatename:\?(\w+)@[^=\s\"]*=gData_([0-9A-F]+)", text(p)):
            aliases.setdefault(m.group(1), m.group(2))
    for p in SRCS:
        for m in re.finditer(r"typedef[^;]*\(\s*__\w+\s*\*\s*(\w+)\s*\)", text(p)):
            FNTYPEDEFS.add(m.group(1))
    for view in views:
        forced = None
        if ":" in view:  # VIEW:COUNT, for an open array whose length only the code knows
            view, forced = view.split(":")
            forced = int(forced, 0)
        if view not in aliases:
            print("%s: no x64 alias to a gData blob" % view)
            continue
        addr = aliases[view]
        pre, dims, line = find_view(view)
        const = "const" in pre.split("*")[0]
        tname = re.sub(r'\b(extern|const|struct|"C")\b', "", pre).strip()
        elem = None  # the element type of a view whose records are pointers (data or function)
        if "*" in pre or "(" in line or tname in FNTYPEDEFS:
            elem = re.sub(r'\bextern\b|"C"', "", line.split(";")[0]).replace(view, "", 1)
            elem = re.sub(r"\[[^\]]*\]", "", elem).strip()
            leaves, rsize = None, 4
        else:
            leaves, rsize, _ = layout(tname)
        path = next((p for p in SRCS if re.search(r"struct d2data_%s_t gData_%s = \{" % (addr, addr), text(p))), None)
        if path is None:
            print("%s: gData_%s is not a generated blob (already typed); left as it is" % (view, addr))
            continue
        cells, spans = blob_cells(path)
        start, end = spans[addr]
        dm = re.findall(r"\[([^\]]*)\]", dims)
        count = num(dm[0]) if dm and dm[0].strip() else None
        if dm and dm[0].strip() and count is None:
            count = constant(dm[0].strip())
        if forced:
            count = forced
        if count is None:
            if dm and dm[0].strip():
                count = None
            if (end - start) % rsize:
                raise ValueError("%s: blob 0x%X bytes is not whole records of 0x%X" % (view, end - start, rsize))
            count = (end - start) // rsize if not dm or not dm[0].strip() or num(dm[0]) is None else num(dm[0])
        if count * rsize > end - start:
            sys.stderr.write("%s: %d records run 0x%X bytes past gData_%s into the next blobs\n"
                             % (view, count, count * rsize - (end - start), addr))
        if elem:
            recs = [value(cells, start + 4 * k, "p", 4, elem) for k in range(count)]
        else:
            recs = [init(cells, start + k * rsize, tname, leaves, "") for k in range(count)]
        arr = "[%d]" % count if dm else ""
        body = ("{\n" + ",\n".join("    " + r for r in recs) + "\n}") if dm else recs[0]
        if elem:
            decl = re.sub(r'\bextern\b|"C"', "", line.split(";")[0]).strip().replace(view, "gData_" + addr, 1)
            decl = re.sub(r"(gData_%s)\s*\[[^\]]*\]" % addr, r"\1" + arr, decl)
            typed = ("#ifdef _WIN64\n// x64: %s's records (pointers, 8 bytes), from 1.14d's bytes here (tools/x64_blob.py)\n"
                     "extern \"C\" %s = %s; // 0x%s\n#endif\n" % (view, decl, body, addr))
        else:
            typed = ("#ifdef _WIN64\n// x64: %s's records (%s), from 1.14d's bytes here (tools/x64_blob.py)\n"
                     "extern \"C\" %s%s gData_%s%s = %s; // 0x%s\n#endif\n"
                     % (view, tname, "const " if const else "", tname, addr, arr, body, addr))
        if dry:
            print(typed)
            continue
        s = text(path)
        dm2 = re.search(r"extern \"C\" (?:const )?struct d2data_%s_t gData_%s = \{.*?\n\};[^\n]*\n" % (addr, addr), s, re.S)
        s = s[:dm2.start()] + "#ifndef _WIN64\n" + dm2.group(0) + "#endif\n" + typed + s[dm2.end():]
        s = re.sub(r"(extern \"C\" (?:const )?struct d2data_%s_t gData_%s;[^\n]*)\n" % (addr, addr),
                   r"#ifndef _WIN64\n\1\n#endif\n", s)
        _TEXT[path] = s
        open(path, "w").write(s)
        print("%s: gData_%s, %d records of %s (0x%X bytes on x86) in %s" % (view, addr, count, tname, rsize,
                                                                           os.path.relpath(path, TREE)))


if __name__ == "__main__":
    main()
