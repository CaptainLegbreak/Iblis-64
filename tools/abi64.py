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
import os, re

import abi

abi.STRUCT_ROOT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "x64", "tree", "Source")
abi.PTR = 8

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
        self.dclass = "?"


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
        # a struct by value of 1, 2, 4 or 8 bytes goes in an integer register like an integer of that size; any
        # other size is passed as a pointer to a copy (kept as the struct, so only the same struct matches)
        sz = abi.struct_size(name)
        if sz is not None and sz[0] in (1, 2, 4):
            return "i"
        if sz is not None and sz[0] == 8:
            return "p"
        return "S:" + name
    return "?"                                   # a typedef or enum this can't see through: matches anything but XMM


def _untemplate(s):
    """Template arguments out of a name (their commas and spaces aren't the function's)."""
    out, depth = [], 0
    for c in s:
        if c == "<":
            depth += 1
        elif c == ">":
            depth -= 1
        elif depth == 0:
            out.append(c)
    return "".join(out)


def parse(text):
    """A demangled name or a source declaration -> Sig64."""
    text = _untemplate(text.replace("`default ctor closure'", "default_ctor_closure"))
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
    # no return type: a constructor or destructor (the caller doesn't read what comes back)
    return Sig64("func", [klass(x) for x in params], variadic, klass(rett) if rett.strip() else None, text)


_MANGLED = {"C": "i", "D": "i", "E": "i", "F": "i", "G": "i", "H": "i", "I": "i", "J": "i", "K": "i", "M": "f", "N": "f",
            "_N": "i", "_W": "i", "_J": "p", "_K": "p"}


def data_class(sym, text=None):
    """The width class of a global: 'p' (a pointer or 64-bit integer), 'i' (32 bits or less), 'f', 'A:<class>' (an
    array of those), 'S:<name>' (a struct), or '?'."""
    m = re.match(r"^\?[^@]+(?:@[^@]+)*@@3(.*)$", sym) if sym.startswith("?") else None
    if m:
        t = m.group(1)
        arr = False
        if re.match(r"^[PQ][AB]", t) and not re.match(r"^[PQ]E", t):
            arr, t = True, t[2:]                     # an array (a pointer without __ptr64): its element type next
        if re.match(r"^[PQ]E", t):
            k = "p"
        elif t[:2] in _MANGLED:
            k = _MANGLED[t[:2]]
        elif t[:1] in _MANGLED:
            k = _MANGLED[t[:1]]
        elif t[:1] in "UVT":
            k = "S:" + t[1:].split("@")[0]
        elif t.startswith("W4"):
            k = "i"                                  # an enum
        else:
            k = "?"
        return ("A:" + k) if arr else k
    if not text:
        return "?"
    t = re.sub(r"//.*$", "", text).strip().rstrip(";").strip()
    t = re.sub(r"=.*$", "", t).strip()
    t = re.sub(r"^(extern\s+\"C\"\s+|extern\s+|static\s+|__declspec\(\w+\)\s+)+", "", t)
    arr = "[" in t
    t = re.sub(r"\[[^\]]*\]", "", t).strip()
    words = t.split()
    base = " ".join(words[:-1]) if len(words) > 1 else t
    if "*" in t:
        k = "p"
    else:
        k = klass(base)
    return ("A:" + k) if arr else k


def sig_of(sym, source_text=None):
    """The Sig64 of an x64 symbol; source_text (its declaration) gives a C name's parameters."""
    if not sym.startswith("?"):
        if source_text:
            sg = parse(source_text)
            if sg.kind == "data":
                sg.dclass = data_class(sym, source_text)
            return sg
        return Sig64("?")
    d = abi.undname([sym]).get(sym)
    if not d:
        return None
    d = re.sub(r"`(default constructor closure|vector deleting destructor|scalar deleting destructor|vector constructor iterator|eh vector constructor iterator|vector destructor iterator|eh vector destructor iterator)'",
               lambda m: m.group(1).replace(" ", "_"), d)
    if "`" in d or re.match(r"^\?[A-Za-z_0-9]+(?:@[A-Za-z_0-9]+)*@@[23]", sym):
        sg = Sig64("data", text=d)
        sg.dclass = data_class(sym, None)
        return sg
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
        a, b = getattr(ref, "dclass", "?"), getattr(dfn, "dclass", "?")
        wa, wb = a.split(":", 1)[-1] if a.startswith("A:") else a, b.split(":", 1)[-1] if b.startswith("A:") else b
        if {wa, wb} == {"p", "i"}:
            return "data: pointer-wide vs 32 bits (%s vs %s)" % (a, b)
        return ""
    if "?" in (ref.kind, dfn.kind):
        if "func" not in (ref.kind, dfn.kind):
            return ""
        return "signature unknown"
    if ref.kind != dfn.kind:
        return "function and data"
    if ref.params is None or dfn.params is None:
        return "signature unknown"
    if _hidden(ref.ret) != _hidden(dfn.ret) and ref.ret not in ("v", None) and dfn.ret is not None and \
            "?" not in (ref.ret, dfn.ret):
        return "return: struct by value vs not (%s vs %s)" % (ref.ret, dfn.ret)
    if _hidden(ref.ret) and ref.ret != dfn.ret:
        return "return: another struct (%s vs %s)" % (ref.ret, dfn.ret)
    if _hidden(dfn.ret) and ref.ret in ("v", None):
        return "return: the definition writes a struct through a pointer the caller doesn't pass"
    for i, d in enumerate(dfn.params):
        if i >= len(ref.params):
            if ref.variadic:
                break
            return "argument %d: the definition reads it, the caller doesn't pass it" % (i + 1)
        r = ref.params[i]
        if "?" in (r, d):
            if "f" in (r, d):
                return "argument %d: XMM vs integer register (%s vs %s)" % (i + 1, r, d)
            continue
        if (r == "f") != (d == "f"):
            return "argument %d: XMM vs integer register (%s vs %s)" % (i + 1, r, d)
        if d == "p" and r == "i":
            return "argument %d: the definition reads 64 bits, the caller passes 32" % (i + 1)
        if (r.startswith("S:") or d.startswith("S:")) and r != d:
            return "argument %d: struct by value vs %s" % (i + 1, r if d.startswith("S:") else d)
    if dfn.variadic and not ref.variadic:
        return "variadic vs not"
    r, d = ref.ret, dfn.ret
    if r in ("v", None) or d is None or r == d or (("?" in (r, d)) and "f" not in (r, d)):
        return ""
    if (r == "f") != (d == "f"):
        return "return: XMM0 vs RAX (%s vs %s)" % (r, d)
    if r == "p" and d in ("i", "v"):
        return "return: the caller reads 64 bits, the definition sets %s" % ("32" if d == "i" else "nothing")
    if r == "i" and d == "v":
        return "return: the caller reads a value the definition doesn't set"
    return ""


def called_references(obj_path):
    """The symbols an x64 object calls (or jumps to): REL32 relocations right after a `call`/`jmp rel32` opcode
    (E8, E9) or a `call`/`jmp [rip+x]` (FF 15, FF 25). A function whose address is only taken (`lea`, a table) is
    called through the type of the pointer it is stored in, not through this object's declaration of it."""
    import struct
    d = open(obj_path, "rb").read()
    if d[:4] == b"\0\0\xff\xff":                              # /bigobj
        nsec = struct.unpack_from("<I", d, 44)[0]; symptr = struct.unpack_from("<I", d, 48)[0]
        nsym = struct.unpack_from("<I", d, 52)[0]; sechdr = 56; size = 20
    else:
        nsec = struct.unpack_from("<H", d, 2)[0]; symptr = struct.unpack_from("<I", d, 8)[0]
        nsym = struct.unpack_from("<I", d, 12)[0]; sechdr = 20 + struct.unpack_from("<H", d, 16)[0]; size = 18
    strtab = symptr + size * nsym

    def name(i):
        o = symptr + i * size
        raw = d[o:o + 8]
        if raw[:4] == b"\0\0\0\0":
            k = struct.unpack_from("<I", raw, 4)[0]
            return d[strtab + k:d.index(b"\0", strtab + k)].decode("latin-1")
        return raw.rstrip(b"\0").decode("latin-1")
    out = set()
    for k in range(nsec):
        h = sechdr + 40 * k
        flags = struct.unpack_from("<I", d, h + 36)[0]
        if not flags & 0x20:                                    # IMAGE_SCN_CNT_CODE
            continue
        raw = struct.unpack_from("<I", d, h + 20)[0]
        rel = struct.unpack_from("<I", d, h + 24)[0]; nrel = struct.unpack_from("<H", d, h + 32)[0]
        for r in range(nrel):
            at, idx, typ = struct.unpack_from("<IIH", d, rel + 10 * r)
            if typ != 0x04:                                     # IMAGE_REL_AMD64_REL32
                continue
            p = raw + at
            if (p >= 1 and d[p - 1] in (0xE8, 0xE9)) or (p >= 2 and d[p - 2] == 0xFF and d[p - 1] in (0x15, 0x25)):
                out.add(name(idx))
    return out


def same_layout(sym, text=None):
    """Whether a global is laid out the same on x86 and x64 (so an offset into it names the same field): integers,
    floats, arrays of them, and structs with no pointer-wide member."""
    k = data_class(sym, text)
    k = k[2:] if k.startswith("A:") else k
    if k in ("i", "f"):
        return True
    if k.startswith("S:"):
        name = k[2:]
        abi.PTR = 4
        a = abi.struct_size(name)
        abi.PTR = 8
        b = abi.struct_size(name)
        return a is not None and a == b
    return False
