#!/usr/bin/env python3
"""Gives each /alternatename pragma of the game source its x64 names, in x64/tree (for a patch: x64/patches).

    python3 tools/x64_pragmas.py BUILD_DIR [--dry]

Codex's source binds some names with `#pragma comment(linker, "/alternatename:FROM=TO")`, written with 32-bit
decorations: C names with a leading underscore (`_gData_006F0840`, `_SMemAlloc@16`, `@MONSTER_Get@8`) and C++ names
mangled for x86 (`?gpAct@@3PAUD2DrlgActStrc@@A`). On x64 a C name has no underscore or `@N` and a C++ name is
mangled with 64-bit pointers (`?gpAct@@3PEAUD2DrlgActStrc@@EA`), so the pragma names nothing. This rewrites each one
as

    #ifdef _WIN64
    #pragma comment(linker, "/alternatename:FROM64=TO64")
    #else
    (the original)
    #endif

A C++ name's x64 form is found among the x64 build's own symbols (BUILD_DIR's objects, llvm-nm): the one whose
demangled signature is the same once calling conventions, `__ptr64` and the patch layer's pointer-wide integer
types are set aside, the unit's own object first. A name with none, or more than one, is reported and its pragma
left alone.
"""
import collections, os, re, subprocess, sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TREE = os.path.join(REPO, "x64", "tree")
PRAGMA = re.compile(r'^(\s*)#pragma comment\(linker, "/alternatename:([^=]+)=([^"]+)"\)\s*$')


def undname(names):
    out = subprocess.run(["llvm-undname"], input="\n".join(names) + "\n", capture_output=True, text=True).stdout
    lines = [l for l in out.split("\n")]
    res, i = {}, 0
    # llvm-undname echoes each name, then its demangling, then a blank line
    while i < len(lines):
        if lines[i] in names and i + 1 < len(lines):
            res[lines[i]] = lines[i + 1]
            i += 3
        else:
            i += 1
    return res


def norm(d):
    d = re.sub(r"\b(__cdecl|__stdcall|__fastcall|__thiscall|__ptr64)\b", "", d)
    d = d.replace("unsigned __int64", "unsigned int").replace("__int64", "int")
    return re.sub(r"\s+", " ", d).replace(" ,", ",").replace("( ", "(").replace(" )", ")").strip()


def c_name(sym):
    """The x64 form of a 32-bit C name: no leading _ or @, no @N."""
    m = re.match(r"^[_@](\w+?)(?:@\d+)?$", sym)
    return m.group(1) if m else None


def main():
    build = sys.argv[1]
    dry = "--dry" in sys.argv
    objs = {}
    for dp, _, fs in os.walk(os.path.join(build, "CMakeFiles")):
        for f in fs:
            if f.endswith(".obj") and ".dir" + os.sep in os.path.join(dp, f):
                rel = os.path.join(dp, f).split(".dir" + os.sep, 1)[1][:-4].replace(os.sep, "/")
                rel = rel[len("x64/tree/"):] if rel.startswith("x64/tree/") else rel
                objs[rel] = os.path.join(dp, f)
    sites = []
    for dp, _, fs in os.walk(os.path.join(TREE, "Source")):
        for fn in fs:
            p = os.path.join(dp, fn)
            src = os.path.relpath(p, TREE).replace(os.sep, "/")
            if src == "Source/Main/link_aliases.cpp" or not fn.lower().endswith((".cpp", ".c", ".h")):
                continue
            text = open(p, encoding="latin-1").read()
            if "/alternatename:" in text:
                sites.append((src, p))
    # every symbol each object names (defined or not)
    syms = {}
    for src, o in objs.items():
        out = subprocess.run(["llvm-nm", o], capture_output=True, text=True, errors="replace").stdout
        syms[src] = {l.split()[-1] for l in out.splitlines() if l.strip()}
    every = collections.defaultdict(set)
    for src, ss in syms.items():
        for s in ss:
            if s.startswith("?"):
                every[s].add(src)
    wanted = set()
    for src, p in sites:
        for line in open(p, encoding="latin-1").read().split("\n"):
            m = PRAGMA.match(line)
            if m:
                wanted |= {x for x in m.group(2, 3) if x.startswith("?")}
    dem = undname(sorted(wanted | set(every)))
    by_norm = collections.defaultdict(set)
    for s in every:
        if s in dem and not s.startswith("?" * 2 + "_C"):
            by_norm[norm(dem[s])].add(s)

    def x64_of(sym, unit):
        if not sym.startswith("?"):
            return c_name(sym)
        if sym not in dem:
            return None
        cands = by_norm.get(norm(dem[sym]), set())
        own = {c for c in cands if c in syms.get(unit, ())}
        pick = own or cands
        return next(iter(pick)) if len(pick) == 1 else None

    done = left = 0
    unmatched = []
    for src, p in sites:
        unit = src if not src.endswith(".h") else None
        lines = open(p, encoding="latin-1").read().split("\n")
        out = []
        changed = False
        for i, line in enumerate(lines):
            m = PRAGMA.match(line)
            already = i > 0 and lines[i - 1].strip() == "#else"
            if not m or already:
                out.append(line)
                continue
            ind, a, b = m.groups()
            a64, b64 = x64_of(a, unit), x64_of(b, unit)
            if not a64 or not b64:
                unmatched.append("%s: %s=%s" % (src, a, b))
                out.append(line)
                left += 1
                continue
            out += ["%s#ifdef _WIN64" % ind, '%s#pragma comment(linker, "/alternatename:%s=%s")' % (ind, a64, b64),
                    "%s#else" % ind, line, "%s#endif" % ind]
            changed = True
            done += 1
        if changed and not dry:
            open(p, "w", encoding="latin-1", newline="").write("\n".join(out))
    print("%d pragmas given x64 names, %d left" % (done, left))
    for u in unmatched:
        print("  left: " + u)


if __name__ == "__main__":
    main()
