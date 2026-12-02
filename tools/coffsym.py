#!/usr/bin/env python3
"""The size of each global an x64 object defines, for tools/link_aliases.py.

COFF symbols carry no size. With /Gw every global is a COMDAT section of its own, so a global's size is its
section's; an uninitialised C global can also be a common symbol (undefined, its value the size).
"""
import os, struct

BIGOBJ_CLASSID = bytes.fromhex("c7a1bad1eebaa94baf20faf66aa4dcb8")


def global_sizes(path):
    """{symbol: size} of the data an object defines in a section of its own (or as a common symbol)."""
    d = open(path, "rb").read()
    if d[:4] == b"\0\0\xff\xff" and d[12:28] == BIGOBJ_CLASSID:
        nsec, symptr, nsym = struct.unpack_from("<III", d, 44)
        rec, secsize, sechdr = 20, 4, 56
    else:
        nsec = struct.unpack_from("<H", d, 2)[0]
        symptr, nsym = struct.unpack_from("<II", d, 8)
        rec, secsize, sechdr = 18, 2, 20 + struct.unpack_from("<H", d, 16)[0]
    strtab = symptr + nsym * rec
    secfmt = "<i" if secsize == 4 else "<h"

    def name(off):
        raw = d[off:off + 8]
        if raw[:4] == b"\0\0\0\0":
            s = strtab + struct.unpack_from("<I", raw, 4)[0]
            return d[s:d.index(b"\0", s)].decode("latin-1")
        return raw.rstrip(b"\0").decode("latin-1")
    per_sec, out = {}, {}
    i = 0
    while i < nsym:
        off = symptr + i * rec
        value = struct.unpack_from("<I", d, off + 8)[0]
        sec = struct.unpack_from(secfmt, d, off + 12)[0]
        storage = d[off + 12 + secsize + 2]
        naux = d[off + 12 + secsize + 3]
        nm = name(off)
        if storage in (2, 3) and not naux and not nm.startswith("."):
            if sec > 0 and value == 0:
                per_sec.setdefault(sec, []).append(nm)
            elif sec == 0 and storage == 2 and value > 0:
                out[nm] = value                      # a common symbol
        i += 1 + naux
    for sec, names in per_sec.items():
        h = sechdr + (sec - 1) * 40
        flags = struct.unpack_from("<I", d, h + 36)[0]
        if flags & 0x20 or not flags & 0x1000:       # code, or not a COMDAT: not one global's own section
            continue
        size = struct.unpack_from("<I", d, h + 16)[0]
        for n in names:
            out.setdefault(n, size)
    # globals that share a section (.bss): each up to the next one, or the section's end (padding included)
    shared = {}
    i = 0
    while i < nsym:
        off = symptr + i * rec
        value = struct.unpack_from("<I", d, off + 8)[0]
        sec = struct.unpack_from(secfmt, d, off + 12)[0]
        storage = d[off + 12 + secsize + 2]
        naux = d[off + 12 + secsize + 3]
        if storage in (2, 3) and not naux and sec > 0:
            nm = name(off)
            if not nm.startswith((".", "$")):
                shared.setdefault(sec, []).append((value, nm))
        i += 1 + naux
    for sec, syms in shared.items():
        h = sechdr + (sec - 1) * 40
        flags = struct.unpack_from("<I", d, h + 36)[0]
        if flags & 0x20 or flags & 0x1000:
            continue
        end = struct.unpack_from("<I", d, h + 16)[0]
        syms.sort()
        for k, (v, n) in enumerate(syms):
            nxt = next((w for w, _ in syms[k + 1:] if w > v), end)
            out.setdefault(n, nxt - v)
    return out


def all_sizes(build):
    """{symbol: size} over every object of a CMake build folder (a symbol several objects define keeps the
    largest)."""
    out = {}
    for dp, _, fs in os.walk(os.path.join(build, "CMakeFiles")):
        for f in fs:
            if f.endswith(".obj"):
                for n, s in global_sizes(os.path.join(dp, f)).items():
                    out[n] = max(out.get(n, 0), s)
    return out
