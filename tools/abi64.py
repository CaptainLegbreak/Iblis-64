#!/usr/bin/env python3
"""Whether a call through one declaration reaches a definition declared another way, on x64 (for
tools/link_aliases.py; tools/abi.py is the x86 version Iblis-Engine uses).

x64 has one calling convention: the first four arguments in RCX, RDX, R8, R9 (or XMM0-3 for float and double, by
position), the rest in 8-byte stack slots the caller cleans up; a value comes back in RAX (XMM0 for float and
double); a member function gets `this` first; a struct returned by value that isn't 1, 2, 4 or 8 bytes comes back
through a hidden pointer, passed first. So, unlike x86, the names __cdecl, __stdcall and __fastcall don't matter.
What does:

- every argument the definition reads, the caller passes, in the same register file (integer or XMM);
- an argument the definition reads 64 bits wide (a pointer, `__int64`) the caller passes 64 bits wide: a caller
  that sets only 32 bits (an `int`) leaves the upper half undefined. The reverse (the caller passes a pointer, the
  definition reads an `int`) reads the low 32 bits, as the 32-bit build read the whole value;
- a value the caller reads comes back where the definition puts it, as wide as the caller reads it;
- a struct by value or returned by value is the same struct on both sides.
"""
import re

import abi

PTRWIDE = ("__int64", "long long", "D2_INTPTR", "D2_UINTPTR", "D2_LONGPTR", "D2_ULONGPTR", "D2_SIZE_T", "size_t",
           "intptr_t", "uintptr_t", "ptrdiff_t", "LPARAM", "WPARAM", "LRESULT", "HANDLE", "HWND", "HINSTANCE",
           "HMODULE", "HKEY", "HDC", "HGDIOBJ", "HBITMAP", "HICON", "HCURSOR", "HMENU", "HBRUSH", "HFONT", "HPALETTE",
           "HGLOBAL", "HRGN", "LPVOID", "LPCSTR", "LPSTR", "LPCWSTR", "LPWSTR", "SOCKET", "ULONG_PTR", "LONG_PTR",
           "DWORD_PTR", "UINT_PTR", "INT_PTR", "SIZE_T", "FARPROC")
FLOAT = ("float", "double")


class Sig64:
    """kind: 'func', 'data' or '?'; params: list of classes ('p' pointer-wide, 'i' 32 bits or less, 'f' XMM,
    'S:<type>' a struct by value) or None when unknown; variadic; ret: 'v', 'p', 'i', 'f', 'S:<type>' or None."""

    def __init__(self, kind, params=None, variadic=False, ret=None, text=""):
        self.kind, self.params, self.variadic, self.ret, self.text = kind, params, variadic, ret, text


def klass(t):
    """The class of one parameter or return type, as text from a declaration or a demangled name."""
    t = re.sub(r"=.*$", "", t).strip()
    t = re.sub(r"\b(const|volatile|__ptr64|struct|union|class|enum)\b", " ", t)
    if "*" in t or "&" in t or "[" in t or "(" in t:
        return "p"
    words = t.split()
    if len(words) >= 2 and not re.search(r"\b(int|char|short|long|float|double|bool|__int\d+|unsigned|signed)$",
                                         words[-1]) and re.match(r"^[A-Za-z_]\w*$", words[-1]) and \
            words[-2] not in ("unsigned", "signed"):
        words = words[:-1]                       # the parameter's name, in source text
    t = " ".join(words)
    if t in ("", "void"):
        return "v"
    if any(re.search(r"\b%s\b" % k, t) for k in FLOAT):
        return "f"
    if any(re.search(r"\b%s\b" % re.escape(k), t) for k in PTRWIDE):
        return "p"
    if re.search(r"\b(char|short|int|long|bool|wchar_t|__int8|__int16|__int32|unsigned|signed|BOOL|DWORD|WORD|BYTE|"
                 r"UINT|ULONG|LONG|INT|USHORT|UCHAR|CHAR|SHORT|COLORREF|HRESULT|MMRESULT|ATOM|Unicode)\b", t):
        return "i"
    name = words[-1] if words else t
    if name in abi._struct_index():
        return "S:" + name
    if re.match(r"^D2\w+$|^\w+Strc$", name):
        return "i"                               # an enum (D2C_..., an enum the source declares without the keyword)
    return "S:" + name


def parse(text):
    """A demangled name or a source declaration -> Sig64."""
    sg = abi.parse_text(text)
    if sg.kind != "func":
        return Sig64(sg.kind, text=text)
    s = text.strip().rstrip(";{").strip()
    s = re.sub(r"//.*$", "", s).strip()
    s = re.sub(r"^(extern\s+\"C\"\s+|extern\s+|static\s+|inline\s+|__declspec\(\w+\)\s+)+", "", s)
    s = re.sub(r"^(public|private|protected):\s*", "", s)
    s = re.sub(r"^(static|virtual)\s+", "", s)
    m = re.search(r"\b(__cdecl|__stdcall|__fastcall|__thiscall)\s+(?:[\w:~]+::)*[\w~`']+\s*\(", s)
    p = (m.end() - 1) if m else s.find("(")
    if m:
        rett = s[:m.start()]
    else:
        head = s[:p].strip()
        rett = head.rsplit(None, 1)[0] if " " in head else ""
    depth = 0; q = p
    for i in range(p, len(s)):
        if s[i] == "(":
            depth += 1
        elif s[i] == ")":
            depth -= 1
            if depth == 0:
                q = i; break
    inner = s[p + 1:q].strip()
    params = [] if inner in ("", "void") else abi.split_params(inner)
    variadic = bool(params) and params[-1] == "..."
    if variadic:
        params = params[:-1]
    return Sig64("func", [klass(x) for x in params], variadic, klass(rett) if rett.strip() else "i", text)


def sig_of(sym, source_text=None):
    """The Sig64 of an x64 symbol; source_text (its declaration) gives a C name's parameters."""
    if not sym.startswith("?"):
        if source_text:
            return parse(source_text)
        return Sig64("?")
    d = abi.undname([sym]).get(sym)
    if not d:
        return None
    d = re.sub(r"`(default constructor closure|vector deleting destructor|scalar deleting destructor|vector constructor iterator|eh vector constructor iterator|vector destructor iterator|eh vector destructor iterator)'",
               lambda m: m.group(1).replace(" ", "_"), d)
    if "`" in d or re.match(r"^\?[A-Za-z_0-9]+(?:@[A-Za-z_0-9]+)*@@[23]", sym):
        return Sig64("data", text=d)
    sg = parse(d)
    if sg.kind == "func" and re.search(r"\b(public|private|protected):", d) and "static" not in d.split("(")[0]:
        sg.params = ["p"] + (sg.params or [])        # `this`
    return sg


def _hidden(ret):
    return isinstance(ret, str) and ret.startswith("S:")


def compatible(ref, dfn):
    """'' when a call through ref reaches dfn correctly, else why not."""
    if ref is None or dfn is None:
        return "signature unknown"
    if ref.kind == "data" and dfn.kind == "data":
        return ""
    if "?" in (ref.kind, dfn.kind):
        if "func" not in (ref.kind, dfn.kind):
            return ""
        return "signature unknown"
    if ref.kind != dfn.kind:
        return "function and data"
    if ref.params is None or dfn.params is None:
        return "signature unknown"
    if _hidden(ref.ret) != _hidden(dfn.ret) and ref.ret != "v":
        return "return: struct by value vs not (%s vs %s)" % (ref.ret, dfn.ret)
    if _hidden(ref.ret) and ref.ret != dfn.ret:
        return "return: another struct (%s vs %s)" % (ref.ret, dfn.ret)
    if _hidden(dfn.ret) and ref.ret == "v":
        return "return: the definition writes a struct through a pointer the caller doesn't pass"
    for i, d in enumerate(dfn.params):
        if i >= len(ref.params):
            if ref.variadic:
                break
            return "argument %d: the definition reads it, the caller doesn't pass it" % (i + 1)
        r = ref.params[i]
        if (r == "f") != (d == "f"):
            return "argument %d: XMM vs integer register (%s vs %s)" % (i + 1, r, d)
        if d == "p" and r == "i":
            return "argument %d: the definition reads 64 bits, the caller passes 32" % (i + 1)
        if (r.startswith("S:") or d.startswith("S:")) and r != d:
            return "argument %d: struct by value vs %s" % (i + 1, r if d.startswith("S:") else d)
    if dfn.variadic and not ref.variadic:
        return "variadic vs not"
    r, d = ref.ret, dfn.ret
    if r in ("v", None) or d is None or r == d:
        return ""
    if (r == "f") != (d == "f"):
        return "return: XMM0 vs RAX (%s vs %s)" % (r, d)
    if r == "p" and d in ("i", "v"):
        return "return: the caller reads 64 bits, the definition sets %s" % ("32" if d == "i" else "nothing")
    if r == "i" and d == "v":
        return "return: the caller reads a value the definition doesn't set"
    return ""
