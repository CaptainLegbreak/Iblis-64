#!/usr/bin/env python3
"""Re-lays a generated data blob (`struct d2data_<ADDR>_t gData_<ADDR> = {...}`) as a typed x64 initializer.

    python3 tools/x64_blob.py FILE ADDR COUNT FIELDS

The blob holds 1.14d's bytes in x86 order: runs of bytes (`unsigned char bN[n]`) and pointers (`const void* pN`),
each pointer 4 bytes at its 1.14d offset. A typed declaration reads it through another name (an /alternatename to
gData_<ADDR>). On x64 that type's pointers are 8 bytes, so the blob no longer matches it. This prints the blob as
COUNT records of the type, for an `#ifdef _WIN64` branch:

FIELDS describes one record in x86 order, comma-separated: `p` a pointer (4 bytes on x86), `i` a 4-byte integer,
`s` a 2-byte integer, `bN` N bytes. A pointer field whose bytes are an integer in the blob (not a pointer item) keeps
that integer, cast to a pointer.
"""
import re
import sys


def parse_blob(text, addr):
    m = re.search(r"struct d2data_%s_t\s*\{(.*?)\};" % addr, text, re.S)
    fields = re.findall(r"(unsigned char (\w+)\[(\d+)\]|const void\* (\w+)|[^;]*\(\s*__\w+\*\s*(\w+)\)\([^)]*\))\s*;", m.group(1))
    m = re.search(r"struct d2data_%s_t gData_%s = \{(.*?)\n\}; // 0x" % (addr, addr), text, re.S)
    body = m.group(1)
    # split the initializer into its top-level items
    items, depth, cur, instr = [], 0, "", False
    for ch in body:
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
    out = []  # (offset, kind, value)
    off = 0
    for f, item in zip(fields, items):
        if f[1]:  # byte run
            n = int(f[2])
            vals = [int(v, 0) for v in re.findall(r"0x[0-9A-Fa-f]+|\d+", item)]
            vals += [0] * (n - len(vals))
            for i, v in enumerate(vals[:n]):
                out.append((off + i, "b", v))
            off += n
        else:
            out.append((off, "p", item))
            off += 4
    return out, off


def main():
    path, addr, count, spec = sys.argv[1], sys.argv[2].upper(), int(sys.argv[3]), sys.argv[4].split(",")
    text = open(path, errors="replace").read()
    blob, size = parse_blob(text, addr)
    bytes_at = {o: v for o, k, v in blob if k == "b"}
    ptr_at = {o: v for o, k, v in blob if k == "p"}
    rec_size = sum(4 if f in ("p", "i") else 2 if f == "s" else int(f[1:]) for f in spec)
    if rec_size * count > size:
        sys.exit("the blob holds %d bytes, %d records of %d need %d" % (size, count, rec_size, rec_size * count))
    records = []
    off = 0
    for _ in range(count):
        vals = []
        for f in spec:
            if f == "p":
                if off in ptr_at:
                    vals.append(ptr_at[off])
                else:
                    v = sum(bytes_at.get(off + i, 0) << (8 * i) for i in range(4))
                    vals.append("(void*)0x%X" % v if v else "0")
                off += 4
            elif f in ("i", "s"):
                n = 4 if f == "i" else 2
                if any((off + i) in ptr_at for i in range(n)):
                    sys.exit("a pointer item sits inside an integer field at 0x%X" % off)
                vals.append("0x%X" % sum(bytes_at.get(off + i, 0) << (8 * i) for i in range(n)))
                off += n
            else:
                n = int(f[1:])
                if any((off + i) in ptr_at for i in range(n)):
                    sys.exit("a pointer item sits inside a byte field at 0x%X" % off)
                vals.append("{ " + ", ".join("0x%02X" % bytes_at.get(off + i, 0) for i in range(n)) + " }")
                off += n
        records.append("    { " + ", ".join(vals) + " },")
    print("\n".join(records))
    if off < size:
        rest = [(o, k, v) for o, k, v in blob if o >= off and (k == "p" or v)]
        if rest:
            print("// after the records: %d nonzero bytes or pointers from offset 0x%X" % (len(rest), off), file=sys.stderr)


if __name__ == "__main__":
    main()
