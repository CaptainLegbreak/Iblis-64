#!/usr/bin/env python3
"""32-bit symbol names to the x64 build's, for tools/link_aliases.py.

Codex's link map (out/link/linked.map) names every 1.14d function and global with Visual C++'s x86 decorations; the
x64 build's objects decorate the same declarations differently. A C name on x86 has a leading underscore, and
__stdcall and __fastcall add @N (`_memcpy`, `_recv@16`, `@MONSTER_GetHpBonus@8`); on x64 it is the bare name. A C++
name is mangled with 64-bit pointers on x64 (`?gpAct@@3PAUD2DrlgActStrc@@A` is `?gpAct@@3PEAUD2DrlgActStrc@@EA`), and
calling conventions are one. A C++ name is matched to the x64 symbol whose demangled form is the same once calling
conventions, `__ptr64` and the patch layer's pointer-wide integers (`__int64` for `int` and `long`) are set aside;
a name with no such symbol, or more than one, is left as it is (it then matches nothing in the x64 build).
"""
import collections, re, subprocess

_KEEP = ("??_C@", "__real@", "??_7", "??_R")      # literals, constants, vftables, RTTI: the same names on x64


def demangle(names):
    """{name: demangled} through llvm-undname (names it can't read map to themselves)."""
    names = [n for n in names if n.startswith("?")]
    out = {}
    for i in range(0, len(names), 5000):
        chunk = names[i:i + 5000]
        res = subprocess.run(["llvm-undname"], input="\n".join(chunk) + "\n", capture_output=True, text=True,
                             errors="replace").stdout.split("\n")
        k = 0
        for n in chunk:
            while k < len(res) and res[k] != n:
                k += 1
            out[n] = res[k + 1] if k + 1 < len(res) else n
            k += 2
    return out


def normal(d):
    d = re.sub(r"\b(__cdecl|__stdcall|__fastcall|__thiscall|__ptr64)\b", "", d)
    d = re.sub(r"\bunsigned __int64\b", "unsigned int", d)
    d = re.sub(r"\b__int64\b", "int", d)
    d = re.sub(r"\blong\b", "int", d)
    return re.sub(r"\s+", " ", d).replace(" ,", ",").replace("( ", "(").replace(" )", ")").strip()


def c_name(sym):
    """The x64 name of a 32-bit C name: `_f`, `_f@N`, `@f@N` -> `f`."""
    m = re.match(r"^@(\w+)@\d+$", sym) or re.match(r"^_(\w+?)@\d+$", sym) or re.match(r"^_(\w+)$", sym)
    return m.group(1) if m else sym


class Names:
    """x86 name -> x64 name, for the names the x64 build's objects use (`universe`)."""

    def __init__(self, universe):
        self.universe = set(universe)
        dem = demangle(sorted(self.universe))
        self.by_normal = collections.defaultdict(set)
        for s, d in dem.items():
            self.by_normal[normal(d)].add(s)
        self.cache = {}

    def prepare(self, names):
        todo = [n for n in set(names) if n.startswith("?") and not n.startswith(_KEEP) and n not in self.cache
                and n not in self.universe]
        for n, d in demangle(todo).items():
            hit = self.by_normal.get(normal(d), set())
            self.cache[n] = next(iter(hit)) if len(hit) == 1 else n

    def __call__(self, n):
        if n.startswith("__imp_"):
            return "__imp_" + self(n[6:])
        if n.startswith(_KEEP) or n in self.universe:
            return n
        if n.startswith("?"):
            if n not in self.cache:
                self.prepare([n])
            return self.cache[n]
        return c_name(n)
