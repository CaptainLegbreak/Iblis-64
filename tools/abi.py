#!/usr/bin/env python3
"""Calling convention, argument bytes and return register of a symbol, for tools/link_aliases.py.

A C++ name is read through MSVC's undname (the toolchain's own demangler: `undname` on PATH, or under wine on other
systems, where IBLIS_UNDNAME gives its path). A C name says less: `_f@N` is __stdcall with N bytes, `@f@N` __fastcall
with N bytes, `_f` __cdecl or data; for those the declaration's source text gives the parameters.
"""
import os, re, subprocess, shutil

SLOT8 = ("__int64", "long long", "double")
SMALL = ("char", "bool", "short", "wchar_t", "int", "long", "float", "enum ", "unsigned", "signed", "BOOL", "DWORD",
         "WORD", "BYTE", "UINT", "ULONG", "LONG", "HANDLE", "HWND", "HINSTANCE", "HMODULE", "size_t", "LPARAM", "WPARAM")
CONVS = ("__cdecl", "__stdcall", "__fastcall", "__thiscall")


class Sig:
    """kind: 'func' or 'data'; conv; params: list of slot sizes (4, 8, or 'S:<type>' for a struct by value) or
    None when unknown; nbytes for stdcall/fastcall when known; variadic; ret: 'void', 'eax', 'edx:eax', 'st0',
    'struct' or None."""

    def __init__(self, kind, conv=None, params=None, nbytes=None, variadic=False, ret=None, text=""):
        self.kind, self.conv, self.params, self.nbytes, self.variadic, self.ret, self.text = \
            kind, conv, params, nbytes, variadic, ret, text

    def bytes(self):
        if self.nbytes is not None:
            return self.nbytes
        if self.params is None or any(not isinstance(p, int) for p in self.params):
            return None
        return sum(self.params)


def split_params(s):
    out = []; depth = 0; cur = ""
    for c in s:
        if c in "(<[":
            depth += 1
        elif c in ")>]":
            depth -= 1
        if c == "," and depth == 0:
            out.append(cur.strip()); cur = ""
        else:
            cur += c
    if cur.strip():
        out.append(cur.strip())
    return out


TYPE_WORDS = {"unsigned", "signed", "char", "short", "int", "long", "float", "double", "bool", "wchar_t", "__int8",
              "__int16", "__int32", "__int64", "void", "struct", "union", "class", "enum", "const", "volatile"}


def slot(t):
    """The stack bytes one parameter takes: 4, 8, or 'S:<type>' for a struct by value (size not known here)."""
    t = re.sub(r"=.*$", "", t).strip()                          # a default argument
    if "*" in t or "&" in t or "[" in t or "(" in t:
        return 4
    words = [w for w in re.sub(r"\b(const|volatile)\b", " ", t).split() if w not in ("struct", "union", "class")]
    if len(words) >= 2 and words[-1] not in TYPE_WORDS and re.match(r"^[A-Za-z_]\w*$", words[-1]):
        words = words[:-1]                                      # the parameter's name, in source text
    t = " ".join(words)
    if any(k in t for k in SLOT8):
        return 8
    if t.startswith("enum") or any(re.search(r"\b%s\b" % re.escape(k.strip()), t) for k in SMALL):
        return 4
    return "S:" + t if t else None


def ret_class(t):
    t = re.sub(r"\b(const|volatile|static|virtual|extern|inline|__declspec\(\w+\)|public:|private:|protected:)\s*", "", t).strip()
    if t in ("void", ""):
        return "void"
    if "*" in t or "&" in t:
        return "eax"
    if any(k in t for k in ("float", "double")):
        return "st0"
    if any(k in t for k in SLOT8):
        return "edx:eax"
    if re.match(r"^(struct|union|class)\s", t):
        return "struct"
    return "eax"


def parse_text(text):
    """A demangled name or a source declaration -> Sig."""
    s = text.strip().rstrip(";{").strip()
    s = re.sub(r"//.*$", "", s).strip()
    s = re.sub(r"^(extern\s+\"C\"\s+|extern\s+|static\s+|inline\s+|__declspec\(\w+\)\s+)+", "", s)
    s = re.sub(r"^(public|private|protected):\s*", "", s)
    s = re.sub(r"^(static|virtual)\s+", "", s)
    # the function's own convention is the one right before its name and argument list; one inside a
    # function-pointer type (a pointer return or parameter) is not
    m = re.search(r"\b(__cdecl|__stdcall|__fastcall|__thiscall)\s+(?:[\w:~]+::)*[\w~]+\s*\(", s)
    for mm in ([] if m else re.finditer(r"\b(__cdecl|__stdcall|__fastcall|__thiscall)\b", s)):
        # skip a convention inside parentheses (a function-pointer return or parameter type)
        if s[:mm.start()].count("(") == s[:mm.start()].count(")"):
            m = mm; break
    p = s.find("(") if not m else (m.end() - 1 if s[m.end() - 1] == "(" else s.find("(", m.end()))
    if p < 0 or (m is None and not re.search(r"\w\s*\(", s)):
        return Sig("data", text=text)
    conv = m.group(1) if m else "__cdecl"
    ret = ret_class(s[:m.start()] if m else s[:p].rsplit(None, 1)[0] if " " in s[:p].strip() else "")
    depth = 0; q = p
    for i in range(p, len(s)):
        if s[i] == "(":
            depth += 1
        elif s[i] == ")":
            depth -= 1
            if depth == 0:
                q = i; break
    inner = s[p + 1:q].strip()
    params = [] if inner in ("", "void") else split_params(inner)
    variadic = bool(params) and params[-1] == "..."
    if variadic:
        params = params[:-1]
    return Sig("func", conv, [slot(x) for x in params], None, variadic, ret, text)


def c_name(sym):
    """What a C symbol's name tells: (kind, conv, nbytes) or None for a C++ name."""
    if sym.startswith("?"):
        return None
    m = re.match(r"^@\w+@(\d+)$", sym)
    if m:
        return ("func", "__fastcall", int(m.group(1)))
    m = re.match(r"^_\w+@(\d+)$", sym)
    if m:
        return ("func", "__stdcall", int(m.group(1)))
    return ("?", "__cdecl", None)


_cache = {}


def undname(syms):
    """{decorated: demangled} through MSVC's undname."""
    todo = [s for s in syms if s.startswith("?") and s not in _cache]
    exe = os.environ.get("IBLIS_UNDNAME") or "undname"
    wine = [] if os.name == "nt" else ["wine"]
    for i in range(0, len(todo), 200):
        chunk = todo[i:i + 200]
        try:
            out = subprocess.run(wine + [exe] + chunk, capture_output=True, text=True, errors="replace",
                                 stdin=subprocess.DEVNULL, timeout=120, env=dict(os.environ, WINEDEBUG="-all")).stdout
        except subprocess.TimeoutExpired:
            out = ""
        # pairs, so one name undname can't read doesn't shift the others
        got = dict(re.findall(r'Undecoration of :- "(.*)"\r?\nis :- "(.*)"', out))
        for s in chunk:
            _cache[s] = got.get(s, "")              # "" = undname gave nothing: not asked again
    return {s: (_cache.get(s) or None) for s in syms if s.startswith("?")}


def sig_of(sym, source_text=None):
    """The Sig of a decorated symbol; source_text (its declaration in the source) fills in a C name's parameters."""
    c = c_name(sym)
    if c is None:
        d = _cache[sym] if sym in _cache else undname([sym]).get(sym)
        if not d:
            return None
        d = re.sub(r"`(default constructor closure|vector deleting destructor|scalar deleting destructor|vector constructor iterator|eh vector constructor iterator|vector destructor iterator|eh vector destructor iterator)'",
                   lambda m: m.group(1).replace(" ", "_"), d)       # compiler-generated methods: still functions
        if "`" in d or re.match(r"^\?[A-Za-z_0-9]+(?:@[A-Za-z_0-9]+)*@@[23]", sym):   # @@3 global, @@2 static member
            return Sig("data", text=d)
        sg = parse_text(d)
        if sg.kind == "func" and re.search(r"\b(public|private|protected):", d) and "static" not in d:
            # a non-static member: `this` comes first. __thiscall passes it in ECX; a member declared __stdcall or
            # __cdecl pushes it as the first stack argument
            if re.search(r"\b(__stdcall|__cdecl)\b", d.split("(")[0]):
                if sg.params is not None:
                    sg.params = [4] + sg.params
            else:
                sg.conv = "__thiscall"
        return sg
    kind, conv, nbytes = c
    if source_text:
        sg = parse_text(source_text)
        if kind == "func":
            sg.kind, sg.conv, sg.nbytes = "func", conv, nbytes
        return sg
    return Sig(kind, conv, None, nbytes)


def layout(sg):
    """How a call with this signature passes its arguments on x86: (registers, stack slots, bytes the callee pops),
    or None where the parameters aren't known. Registers is a list like ['ecx', 'edx']; stack slots a list of
    sizes (4, 8 or 'S:<type>')."""
    if sg.params is None:
        if sg.nbytes is None:
            return None
        n = sg.nbytes
        if sg.conv == "__fastcall":       # a C name @f@N: up to two 4-byte arguments in ECX and EDX, the rest pushed
            regs = ["ecx", "edx"][:min(n // 4, 2)]
            rest = n - 4 * len(regs)
            return regs, [4] * (rest // 4), rest
        if sg.conv == "__stdcall":
            return [], [4] * (n // 4), n
        return None
    regs, stack = [], []
    params = list(sg.params)
    by_value = set()                                # structs by value: always on the stack, even under __fastcall
    for i, x in enumerate(params):
        if isinstance(x, str) and x.startswith("S:"):
            name = x[2:].split()[-1]
            if name in _struct_index():
                by_value.add(i)                    # a struct or union the source defines (not a typedef'd pointer)
            sz = struct_size(name)
            if sz is not None:
                params[i] = (sz[0] + 3) // 4 * 4   # a struct by value fills whole 4-byte stack slots
    unknown = [i for i, x in enumerate(params) if not isinstance(x, int)]
    if len(unknown) == 1 and sg.nbytes is not None:
        # a C name's @N counts every argument: one parameter of unknown size (a typedef'd pointer, a small struct)
        # is the rest, and is then placed like any argument of that size
        rest = sg.nbytes - sum(x for x in params if isinstance(x, int))
        if rest > 0 and rest % 4 == 0:
            params[unknown[0]] = rest
    if sg.conv == "__thiscall":
        regs.append("ecx")
    for i, x in enumerate(params):
        if sg.conv == "__fastcall" and x == 4 and len(regs) < 2 and i not in by_value:
            regs.append(["ecx", "edx"][len(regs)])
        else:
            stack.append(x)
    if any(not isinstance(x, int) for x in stack):
        nbytes = sg.nbytes if sg.conv != "__cdecl" else None
        if nbytes is not None:
            nbytes -= 4 * len(regs)
    else:
        nbytes = sum(stack)
    pops = 0 if sg.conv == "__cdecl" or sg.variadic else nbytes
    return regs, stack, pops


def compatible(ref, dfn, dead=None):
    """'' when an alias ref -> dfn keeps the call right, else why not.

    Decided by what the x86 calling conventions do at the call, not by their names: the callee must pop the bytes
    the caller expects popped, read only registers the caller sets and stack slots the caller pushes, and give a
    value in EAX if the caller reads one. So a function of no arguments is called the same way under __cdecl,
    __stdcall and __fastcall, and a __stdcall member (`this` pushed first) the same way as a free __stdcall
    function whose first argument is the object."""
    if ref is None or dfn is None:
        return "signature unknown"
    if ref.kind == "data" and dfn.kind == "data":
        return ""
    if ref.kind == "?" or dfn.kind == "?":
        return "" if "data" in (ref.kind, dfn.kind) and "func" not in (ref.kind, dfn.kind) else \
            ("signature unknown" if ref.params is None and dfn.params is None else "")
    if ref.kind != dfn.kind:
        return "function and data"
    if ref.variadic or dfn.variadic:
        if ref.conv != dfn.conv or ref.variadic != dfn.variadic:
            return "variadic vs not"
    la, lb = layout(ref), layout(dfn)
    if la is None or lb is None:
        if ref.conv == dfn.conv and ref.params is not None and ref.params == dfn.params:
            pass
        else:
            return "argument bytes unknown"
    else:
        (ra, sa, pa), (rb, sb, pb) = la, lb
        if pa is None or pb is None:
            if sa != sb:
                return "argument bytes unknown"
        elif pa != pb:
            return "callee pops %d vs %d bytes (%s vs %s)" % (pa, pb, ref.conv, dfn.conv)
        for r in rb:
            if (r not in ra or ra.index(r) != rb.index(r)) and dead is not None and dead(r):
                continue        # declared as an argument, but the definition's code never reads it (see reg_dead_on_entry)
            if r not in ra:
                return "definition reads %s, the caller doesn't set it (%s vs %s)" % (r.upper(), ref.conv, dfn.conv)
            if ra.index(r) != rb.index(r):
                return "register arguments in another order (%s vs %s)" % (ref.conv, dfn.conv)
        # the stack bytes the definition reads must be bytes the caller pushes. How they are split into
        # parameters doesn't matter to the call (two ints and one __int64 are the same 8 bytes); what they mean is
        # the source's business, and Codex's byte-exact build already shows each side reads what 1.14d's did
        known = lambda sl: all(isinstance(s, int) for s in sl)
        if known(sa) and known(sb):
            if sum(sb) > sum(sa):
                return "definition reads %d stack bytes, the caller pushes %d (%s vs %s)" % (
                    sum(sb), sum(sa), ref.conv, dfn.conv)
        elif sa != sb:
            # equal up to the first slot of unknown size, and the same unknown type there
            return "argument bytes unknown"
    r, d = ref.ret, dfn.ret
    if r == d or r == "void" or r is None or d is None:
        return ""
    if r == "eax" and d == "eax":
        return ""
    return "return %s vs %s" % (r, d)


def code_references(obj_path):
    """The symbols an object file refers to from code (relocations in sections marked as code). A symbol referred to
    only from data (a table of function pointers, an initialiser) is used for its address, never called through
    this object's declaration of it."""
    import struct
    d = open(obj_path, "rb").read()
    if d[:2] == b"\0\0":                                     # /bigobj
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
        rel = struct.unpack_from("<I", d, h + 24)[0]; nrel = struct.unpack_from("<H", d, h + 32)[0]
        for r in range(nrel):
            out.add(name(struct.unpack_from("<I", d, rel + 10 * r + 4)[0]))
    return out

_STRUCTS = None
STRUCT_ROOT = "Source"                          # where struct definitions are read (tools/abi64.py: x64/tree)
PTR = 4                                         # a pointer's size in a struct (tools/abi64.py: 8)
_PRIM = {"char": 1, "bool": 1, "short": 2, "wchar_t": 2, "int": 4, "long": 4, "float": 4, "double": 8,
         "__int64": 8, "BYTE": 1, "WORD": 2, "DWORD": 4, "BOOL": 4, "UINT": 4, "ULONG": 4, "LONG": 4}


def _struct_index():
    """{name: body} for every struct or union the engine's source defines (Source/, from the current directory)."""
    global _STRUCTS
    if _STRUCTS is None:
        _STRUCTS = {}
        for dp, _, fs in os.walk(STRUCT_ROOT):
            for f in fs:
                if not f.endswith((".h", ".cpp", ".H", ".CPP")):
                    continue
                try:
                    s = open(os.path.join(dp, f), encoding="latin-1").read()
                except OSError:
                    continue
                for m in re.finditer(r"^(struct|union)\s+(\w+)\s*\{", s, re.M):
                    depth, i = 0, m.end() - 1
                    for j in range(i, len(s)):
                        if s[j] == "{":
                            depth += 1
                        elif s[j] == "}":
                            depth -= 1
                            if depth == 0:
                                _STRUCTS.setdefault(m.group(2), (m.group(1), s[i + 1:j]))
                                break
    return _STRUCTS


def _fields(body):
    """[(size, align)] of a struct body's members, or None if one isn't understood. Nested anonymous
    structs/unions are members of their own."""
    out = []
    body = re.sub(r"//[^\n]*", "", body)
    i = 0
    while i < len(body):
        m = re.compile(r"\s*(struct|union)\s*\{").match(body, i)
        if m:
            depth, j = 0, m.end() - 1
            for k in range(j, len(body)):
                if body[k] == "{":
                    depth += 1
                elif body[k] == "}":
                    depth -= 1
                    if depth == 0:
                        break
            inner = _aggregate(m.group(1), body[j + 1:k])
            if inner is None:
                return None
            out.append(inner)
            e = body.index(";", k)
            i = e + 1
            continue
        e = body.find(";", i)
        if e < 0:
            if body[i:].strip():
                return None
            break
        decl = body[i:e].strip()
        i = e + 1
        if not decl:
            continue
        if "(" in decl or ":" in decl or decl.startswith(("static", "typedef", "enum")):
            return None                            # methods, bit fields, statics: not handled
        n = 1
        for a in re.findall(r"\[(\w+)\]", decl):
            if not a.isdigit():
                return None
            n *= int(a)
        decl = re.sub(r"\[\w+\]", "", decl)
        if "*" in decl:
            out.append((PTR * n, PTR))
            continue
        words = [w for w in re.sub(r"\b(const|volatile|unsigned|signed|struct|union)\b", " ", decl).split()]
        if len(words) < 2:
            return None
        ty = words[-2]
        if ty in _PRIM:
            sz = _PRIM[ty]
            out.append((sz * n, sz))
        else:
            sub = struct_size(ty)
            if sub is None:
                return None
            out.append((sub[0] * n, sub[1]))
    return out


def _aggregate(kind, body):
    """(size, align) of a struct or union body, or None. Natural alignment; refused (None) where packing would
    give another size, since this doesn't see #pragma pack."""
    fs = _fields(body)
    if not fs:
        return None
    if kind == "union":
        size = max(s for s, _ in fs); align = max(a for _, a in fs)
        return ((size + align - 1) // align * align, align)
    off = 0; packed = 0; align = 1
    for s, a in fs:
        off = (off + a - 1) // a * a + s
        packed += s
        align = max(align, a)
    size = (off + align - 1) // align * align
    if size != packed:
        return None
    return (size, align)


def struct_size(name):
    """(size, align) of a struct or union by name, from the engine's own definitions, or None."""
    d = _struct_index().get(name)
    return _aggregate(*d) if d else None


_ALIAS = {"ecx": ("ecx", "cx", "cl", "ch"), "edx": ("edx", "dx", "dl", "dh")}


def reg_dead_on_entry(obj_path, symbol, reg):
    """True only when, on every path from the definition's entry, its compiled code (the engine's own object) writes
    `reg` (or calls a function that clobbers it without reading it) before any instruction reads it. A register
    argument the declaration names but the code never reads is then safe to leave unset. Paths are followed through
    branches; a call's callee is read from its relocation: a __cdecl or __stdcall callee neither reads ECX/EDX nor
    keeps them, a __fastcall or __thiscall one may read them. Anything this can't decide is False."""
    exe = shutil.which("llvm-objdump")
    if not exe or not obj_path or not os.path.exists(obj_path):
        return False
    out = subprocess.run([exe, "-d", "-r", "--x86-asm-syntax=intel", "--no-show-raw-insn",
                          "--disassemble-symbols=" + symbol, obj_path],
                         capture_output=True, text=True, errors="replace").stdout
    names = _ALIAS[reg]
    mention = re.compile(r"\b(%s)\b" % "|".join(names))
    code, order, started, last = {}, [], False, None
    for line in out.splitlines():
        if line.rstrip().endswith(">:"):
            started = True
            continue
        if not started:
            continue
        r = re.match(r"\s*([0-9a-f]+):\s+IMAGE_REL_I386_\w+\s+(\S+)", line)
        if r and last is not None:
            code[last]["reloc"] = r.group(2)
            continue
        m = re.match(r"\s*([0-9a-f]+):\s+(\S+)\s*(.*)$", line)
        if not m:
            continue
        a = int(m.group(1), 16)
        args = m.group(3).split("<")[0].strip()
        code[a] = {"op": m.group(2), "args": args}
        order.append(a); last = a
    if not order:
        return False
    nxt = {order[k]: order[k + 1] for k in range(len(order) - 1)}

    def step(a):
        """'read', 'dead' (written, or clobbered by a call), or the list of next addresses."""
        ins = code[a]; op, args = ins["op"], ins["args"]
        if op == "call":
            callee = ins.get("reloc")
            sg = sig_of(callee) if callee else None
            if sg is not None and sg.kind == "?" and sg.conv == "__cdecl" and callee.startswith("_"):
                return "dead"                              # a C name `_f` called: __cdecl, takes nothing in registers
            if sg is None or sg.kind != "func" or sg.conv is None:
                return "read"                              # unknown callee: can't tell
            lay = layout(sg)
            if sg.conv in ("__fastcall", "__thiscall") and (lay is None or reg in lay[0]):
                return "read"                              # the callee may take it as an argument
            return "dead"
        if op in ("ret", "retn"):
            return "dead"                                  # leaves without having read it
        if op in ("int3", "ud2"):
            return "read"
        if mention.search(args):
            dst, _, src = args.partition(",")
            dst, src = dst.strip(), src.strip()
            if dst == reg and not mention.search(src) and op in ("mov", "movzx", "movsx", "lea", "pop"):
                return "dead"
            if op in ("xor", "sub") and dst == reg and src == reg:
                return "dead"
            return "read"
        if op == "cdq" and reg == "edx":
            return "dead"
        if op.startswith("j"):
            tm = re.match(r"(0x[0-9a-f]+)$", args)
            if not tm:
                return "read"                              # an indirect jump: can't follow
            target = int(tm.group(1), 16)
            if op == "jmp":
                return [target]
            return [target] + ([nxt[a]] if a in nxt else [])
        return [nxt[a]] if a in nxt else "read"

    todo, seen = [order[0]], set()
    while todo:
        a = todo.pop()
        if a in seen:
            continue
        seen.add(a)
        if a not in code:
            return False
        res = step(a)
        if res == "read":
            return False
        if res == "dead":
            continue
        todo.extend(res)
    return True
