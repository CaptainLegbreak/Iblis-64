#!/usr/bin/env python3
"""Widens the arguments x64's call check refuses (for a patch in x64/patches; edits x64/tree).

    python3 tools/x64_widen.py ALIAS_REPORT.json [--dry]

ALIAS_REPORT is tools/link_aliases.py's --report. For every refused pair whose reason is "argument N: the
definition reads 64 bits, the caller passes 32", the caller's declaration (in its unit, or a header beside it,
found by its identifier and `// 0x<address>`) gets that parameter pointer-wide: `int` -> `D2_INTPTR`, `unsigned
int` (and `unsigned long`, `DWORD`, `UINT`) -> `D2_UINTPTR`, `long` -> `D2_LONGPTR`. On 32 bits the macros are the
types they replace, so the 2005 build means the same; on x64 the caller then passes the 64 bits the definition reads.
Anything else it can't place is reported.
"""
import collections, json, os, re, subprocess, sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TREE = os.path.join(REPO, "x64", "tree")
DEFAULTS = """#ifndef D2_INTPTR
#define D2_INTPTR int
#endif
#ifndef D2_UINTPTR
#define D2_UINTPTR unsigned int
#endif
#ifndef D2_LONGPTR
#define D2_LONGPTR long
#endif
"""
WIDE = [(r"\bunsigned\s+long\b", "D2_UINTPTR"), (r"\bunsigned\s+int\b", "D2_UINTPTR"), (r"\bunsigned\b(?!\s+(?:char|short))", "D2_UINTPTR"),
        (r"\b(?:DWORD|UINT|ULONG)\b", "D2_UINTPTR"), (r"\blong\b", "D2_LONGPTR"), (r"\b(?:int|BOOL|LONG|INT)\b", "D2_INTPTR")]


def demangle(names):
    out = subprocess.run(["llvm-undname"], input="\n".join(names) + "\n", capture_output=True, text=True).stdout.split("\n")
    return {l: out[i + 1] for i, l in enumerate(out) if l in names and i + 1 < len(out)}


def ident(dem):
    """The function's own name in a demangled prototype (`Class::Name` -> Name)."""
    m = re.search(r"([\w~]+)\s*\((?!.*\))?", dem.split("(")[0] + "(")
    head = dem.split("(")[0]
    return re.split(r"::|\s|\*", head.strip())[-1]


def split_params(s):
    out, depth, cur = [], 0, ""
    for c in s:
        depth += c in "(<["
        depth -= c in ")>]"
        if c == "," and depth == 0:
            out.append(cur); cur = ""
        else:
            cur += c
    out.append(cur)
    return out


def includes(path, seen=None):
    seen = seen if seen is not None else set()
    if path in seen or not os.path.exists(path):
        return seen
    seen.add(path)
    mod = os.path.relpath(path, TREE).split(os.sep)
    moddir = os.path.join(TREE, "Source", mod[1]) if len(mod) > 2 else None
    for m in re.finditer(r'^\s*#include\s+"([^"]+)"', open(path, encoding="latin-1").read(), re.M):
        for d in (os.path.dirname(path), moddir, os.path.join(TREE, "Source", "Include")):
            if d and os.path.exists(os.path.join(d, m.group(1))):
                includes(os.path.join(d, m.group(1)), seen)
                break
    return seen


def main():
    rep = json.load(open(sys.argv[1]))
    dry = "--dry" in sys.argv
    want = collections.defaultdict(set)              # (unit, ref) -> 0-based argument indices
    meta = {}
    for r in rep["refused"]:
        m = re.match(r"^argument (\d+): the definition reads 64 bits, the caller passes 32", r["reason"])
        if m:
            want[(r["unit"], r["reference"])].add(int(m.group(1)) - 1)
            meta[(r["unit"], r["reference"])] = r
    dem = demangle(sorted({ref for _, ref in want} | {meta[k]["definition"] for k in want}))

    def dparams(d):
        i = d.find("(")
        if i < 0:
            return None
        depth, j = 0, i
        for k in range(i, len(d)):
            depth += d[k] == "("
            depth -= d[k] == ")"
            if depth == 0:
                j = k; break
        inner = d[i + 1:j].strip()
        return [] if inner in ("", "void") else [x.strip() for x in split_params(inner)]
    edits = collections.defaultdict(dict)            # file -> {line number: new line}
    left = []
    for (unit, ref), idx in sorted(want.items()):
        d = dem.get(ref, "")
        member = bool(re.match(r"^(public|private|protected): ", d)) and " static " not in " " + d.split("(")[0] + " "
        args = sorted(i - 1 for i in idx) if member else sorted(idx)
        name = ident(d)
        dd = dem.get(meta[(unit, ref)]["definition"], "")
        dmember = bool(re.match(r"^(public|private|protected): ", dd)) and " static " not in " " + dd.split("(")[0] + " "
        dps = dparams(dd)
        nref = len(dparams(d) or [])
        # only where the definition's parameter there is a pointer or a 64-bit integer: an 8-byte struct by value
        # (one register for what the caller passes as two) needs its caller changed by hand
        dargs = [a + (1 if member else 0) - (1 if dmember else 0) for a in args]
        if dps is not None and any(not (0 <= a < len(dps)) or not ("*" in dps[a] or "&" in dps[a] or "__int64" in dps[a]) for a in dargs):
            left.append("%s %s: the definition's parameter isn't a pointer or __int64 (%s)" % (unit, name, dd))
            continue
        va = (meta[(unit, ref)].get("address") or "")[2:].upper()
        hit = None
        closure = sorted(includes(os.path.join(TREE, unit)))
        for f in closure:
            lines = open(f, encoding="latin-1").read().split("\n")
            for n, line in enumerate(lines):
                code = line.split("//")[0]
                if re.search(r"\b%s\s*\(" % re.escape(name), code) and code.rstrip().endswith(";") and \
                        (not va or re.search(r"0x0*%s\b" % va.lstrip("0"), line, re.I)):
                    pp = code[code.index("(", code.index(name)) + 1:code.rindex(")")]
                    cnt = 0 if pp.strip() in ("", "void") else len(split_params(pp))
                    if cnt == nref and all(a < cnt and "*" not in split_params(pp)[a] for a in args):
                        hit = (f, n, line)
                        break
            if hit:
                break
        if not hit or any(a < 0 for a in args):
            left.append("%s %s (%s): declaration not found" % (unit, name, d))
            continue
        # every declaration of it in the unit's reach (same name, same parameter count, no other address), so the
        # unit doesn't see two overloads
        sites = []
        for f2 in closure:
            for n2, line2 in enumerate(open(f2, encoding="latin-1").read().split("\n")):
                code2 = line2.split("//")[0]
                if not (re.search(r"\b%s\s*\(" % re.escape(name), code2) and code2.rstrip().endswith(";")):
                    continue
                pre = code2[:re.search(r"\b%s\s*\(" % re.escape(name), code2).start()]
                if re.search(r"[=(\->.,]|\breturn\b", pre) or not re.search(r"\w", pre):
                    continue                     # a call, not a declaration
                mk = re.search(r"//\s*0x([0-9A-Fa-f]{8})", line2)
                if mk and va and int(mk.group(1), 16) != int(va, 16):
                    continue
                pp = code2[code2.index("(", code2.index(name)) + 1:code2.rindex(")")]
                cnt = 0 if pp.strip() in ("", "void") else len(split_params(pp))
                if cnt == nref:
                    sites.append((f2, n2, line2))
        for f, n, line in sites or [hit]:
            widen_line(f, n, line, name, args, edits, left)
    finish(edits, left, dry)


def widen_line(f, n, line, name, args, edits, left):
    if True:
        if n in edits.get(f, {}):
            line = edits[f][n]
        code, sep, comment = line.partition("//")
        p = code.index("(", code.index(name))
        depth, q = 0, p
        for i in range(p, len(code)):
            depth += code[i] == "("
            depth -= code[i] == ")"
            if depth == 0:
                q = i; break
        params = split_params(code[p + 1:q])
        ok = True
        for a in args:
            if a >= len(params):
                ok = False; break
            t = params[a]
            if "*" in t or "D2_" in t:
                continue
            for pat, rep_ in WIDE:
                t2, k = re.subn(pat, rep_, t, count=1)
                if k:
                    params[a] = t2; break
            else:
                ok = False
        if not ok:
            left.append("%s %s: parameter %s not an integer type: %s" % (os.path.relpath(f, TREE), name, args, line.strip()))
            return
        edits[f][n] = code[:p + 1] + ",".join(params) + code[q:] + sep + comment


def finish(edits, left, dry):
    for f, ed in edits.items():
        lines = open(f, encoding="latin-1").read().split("\n")
        for n, new in ed.items():
            lines[n] = new
        text = "\n".join(lines)
        need = "".join(blk for blk in re.findall(r"#ifndef (\w+)\n#define \1 [^\n]*\n#endif\n", DEFAULTS) and
                       [m.group(0) for m in re.finditer(r"#ifndef (\w+)\n#define \1 [^\n]*\n#endif\n", DEFAULTS)]
                       if re.search(r"#ifndef (\w+)", blk).group(1) in text and
                       "#define " + re.search(r"#ifndef (\w+)", blk).group(1) not in text)
        if need:
            if f.endswith(".h") and "#pragma once\n" in text:
                text = text.replace("#pragma once\n", "#pragma once\n" + need, 1)
            else:
                text = need + text
        if not dry:
            open(f, "w", encoding="latin-1", newline="").write(text)
        for n, new in ed.items():
            print("%s:%d: %s" % (os.path.relpath(f, TREE), n + 1, new.strip()[:160]))
    for l in left:
        print("left: " + l)


if __name__ == "__main__" and "--data" not in sys.argv:
    main()


INT_TYPES = r"(?:unsigned\s+int|unsigned\s+long|unsigned|int|long|DWORD|UINT|BOOL|LONG|ULONG)"


def widen_data(rep, dry):
    """Every declaration and definition of a global the call check found read 32 bits wide where another file
    keeps a pointer in it: its type pointer-wide (`int` -> `D2_INTPTR`, unsigned -> `D2_UINTPTR`)."""
    import abi64
    names = set()
    for r in rep["refused"]:
        if not r["reason"].startswith("data: pointer-wide vs 32 bits"):
            continue
        m = re.search(r"\((\S+) vs (\S+)\)", r["reason"])
        if not m:
            continue
        for sym, k in ((r["reference"], m.group(1)), (r["definition"], m.group(2))):
            if k == "i":
                dm = demangle([sym]).get(sym, sym) if sym.startswith("?") else sym
                names.add(dm.split()[-1].lstrip("*&") if sym.startswith("?") else sym)
    edits = 0
    for dp, _, fs in os.walk(os.path.join(TREE, "Source")):
        for fn in fs:
            if not fn.lower().endswith((".cpp", ".c", ".h")):
                continue
            p = os.path.join(dp, fn)
            text = open(p, encoding="latin-1").read()
            if not any(n in text for n in names):
                continue
            lines = text.split("\n")
            changed = False
            for i, line in enumerate(lines):
                code, sep, comment = line.partition("//")
                for n in names:
                    m = re.match(r"^(\s*(?:extern\s+(?:\"C\"\s+)?)?(?:static\s+)?(?:volatile\s+)?)(%s)(\s+%s\s*(?:=[^;]*)?;\s*)$"
                                 % (INT_TYPES, re.escape(n)), code)
                    if m:
                        t = "D2_UINTPTR" if re.match(r"unsigned|DWORD|UINT|ULONG", m.group(2)) else "D2_INTPTR"
                        lines[i] = m.group(1) + t + m.group(3) + sep + comment
                        changed = True
                        edits += 1
                        print("%s:%d: %s" % (os.path.relpath(p, TREE), i + 1, lines[i].strip()[:150]))
            if changed and not dry:
                text = "\n".join(lines)
                need = "".join(m.group(0) for m in re.finditer(r"#ifndef (\w+)\n#define \1 [^\n]*\n#endif\n", DEFAULTS)
                               if m.group(1) in text and "#define " + m.group(1) not in text)
                if need:
                    text = text.replace("#pragma once\n", "#pragma once\n" + need, 1) \
                        if p.endswith(".h") and "#pragma once\n" in text else need + text
                open(p, "w", encoding="latin-1", newline="").write(text)
    print("%d declarations of %d globals widened: %s" % (edits, len(names), " ".join(sorted(names))))


if __name__ == "__main__" and "--data" in sys.argv:
    widen_data(json.load(open(sys.argv[1])), "--dry" in sys.argv)
