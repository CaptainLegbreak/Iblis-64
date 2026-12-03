#!/usr/bin/env python3
"""Finds places where the source defines one 1.14d variable twice (docs/SPLIT_GLOBALS.md).

The source labels each global with its 1.14d address (`int gnFoo; // 0x007A6AD8`, or a `gData_007A6AD8` name). Two
definitions at one address, or a definition whose address falls inside an array defined elsewhere, are one
variable in 1.14d but two in the source: code that writes one and code that reads the other no longer meet.

    python3 tools/split_globals.py [SOURCE_DIR]      (default: Source/, or x64/tree/Source with --x64)

Prints each finding with the files and lines. Exit status 1 if there are findings not listed in
tools/split_globals_known.txt (address per line, with a note: ones checked and left as they are).
"""
import os, re, sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
args = [a for a in sys.argv[1:] if not a.startswith('--')]
X64 = '--x64' in sys.argv or 'x64' in (args[0] if args else '')
SRC = args[0] if args else os.path.join(ROOT, 'x64/tree/Source' if '--x64' in sys.argv else 'Source')

SIZES = {'char': 1, 'unsigned char': 1, 'signed char': 1, 'BYTE': 1, 'uint8_t': 1, 'bool': 1,
         'short': 2, 'unsigned short': 2, 'WORD': 2, 'wchar_t': 2, 'Unicode': 2, 'uint16_t': 2,
         'int': 4, 'unsigned int': 4, 'unsigned': 4, 'long': 4, 'unsigned long': 4, 'DWORD': 4, 'BOOL': 4,
         'float': 4, 'uint32_t': 4, 'int32_t': 4, 'D2_INTPTR': 4, 'D2_UINTPTR': 4, 'HWND': 4, 'HANDLE': 4,
         'double': 8, '__int64': 8, 'unsigned __int64': 8, 'int64_t': 8, 'uint64_t': 8}

# name = value constants (#define and enum members), for array sizes
CONST = {}
DECL = re.compile(r'^\s*(?P<pre>(?:static\s+|extern\s+(?:"C"\s+)?|const\s+|volatile\s+|__declspec\(\w+\)\s+)*)'
                  r'(?P<type>(?:const\s+|unsigned\s+|signed\s+|struct\s+|volatile\s+)*[A-Za-z_]\w*(?:\s+(?:int|long|char|short|__int64))?)'
                  r'\s*(?P<ptr>[\s*]*)(?:const\s+)?(?P<name>[A-Za-z_]\w*)\s*(?P<dims>(?:\[[^\]]*\])*)\s*(?P<init>=[^;]*)?;'
                  r'\s*//\s*0x(?P<addr>[0-9A-Fa-f]{8})\b')
GDATA = re.compile(r'^\s*(?P<pre>(?:static\s+|extern\s+(?:"C"\s+)?|const\s+)*)[^=;()]*?\bgData_(?P<addr>[0-9A-Fa-f]{8})\s*(?P<dims>(?:\[[^\]]*\])*)\s*=')


def evaluate(expr):
    expr = expr.strip()
    if not expr:
        return None
    expr = re.sub(r'\b[A-Za-z_]\w*\b', lambda m: str(CONST[m.group(0)]) if m.group(0) in CONST else m.group(0), expr)
    if not re.fullmatch(r'[0-9a-fA-FxX+\-*/() ]+', expr):
        return None
    try:
        return int(eval(expr.replace('/', '//')))
    except Exception:
        return None


files = []
for d, _, fs in os.walk(SRC):
    for f in fs:
        if f.endswith(('.cpp', '.h', '.c')):
            files.append(os.path.join(d, f))
files.sort()
texts = {}
for p in files:
    t = open(p, encoding='latin-1').read()
    texts[p] = t
    for m in re.finditer(r'^\s*#define\s+(\w+)\s+\(?\s*((?:0x)?[0-9A-Fa-f]+)\s*\)?\s*$', t, re.M):
        try:
            CONST.setdefault(m.group(1), int(m.group(2), 0))
        except ValueError:
            pass
    for m in re.finditer(r'^\s*(\w+)\s*=\s*((?:0x)?[0-9A-Fa-f]+)\s*,', t, re.M):
        try:
            CONST.setdefault(m.group(1), int(m.group(2), 0))
        except ValueError:
            pass

defs = defaultdict(list)   # addr -> [(name, file, line, size or None)]
for p in files:
    rel = os.path.relpath(p, SRC)
    win64 = []   # per #if: 1 in a _WIN64-only branch, -1 in its other branch, 0 if the #if isn't about _WIN64
    for n, line in enumerate(texts[p].split('\n'), 1):
        s = line.strip()
        if s.startswith('#if'):
            win64.append(0 if 'WIN64' not in s else (-1 if s.startswith('#ifndef') or '!' in s else 1))
            continue
        if s.startswith('#el') and win64:
            win64[-1] = -win64[-1]
            continue
        if s.startswith('#endif') and win64:
            win64.pop()
            continue
        if (-1 if X64 else 1) in win64:
            continue   # the branch the other build compiles
        m = DECL.match(line)
        if m:
            pre, init = m.group('pre'), m.group('init')
            if 'extern' in pre and not init:
                continue
            if m.group('name').startswith('gData_'):
                continue   # handled by its own name below
            addr = int(m.group('addr'), 16)
            size = 4 if '*' in m.group('ptr') else SIZES.get(re.sub(r'\b(const|struct|volatile)\s+', '', m.group('type')).strip())
            for dim in re.findall(r'\[([^\]]*)\]', m.group('dims')):
                v = evaluate(dim)
                size = size * v if (size is not None and v) else None
            defs[addr].append((m.group('name'), rel, n, size, 'static' in pre, m))
            continue
        m = GDATA.match(line)
        if m:
            defs[int(m.group('addr'), 16)].append(('gData_' + m.group('addr').upper(), rel, n, None, 'static' in m.group('pre'), m))

known = {}
kp = os.path.join(ROOT, 'tools/split_globals_known.txt')
if os.path.exists(kp):
    for l in open(kp):
        l = l.split('#')[0].strip()
        if l:
            known[int(l.split()[0], 16)] = l

findings = []
# 1: one address, more than one variable (two names, or one static name defined in two files)
for addr, ds in sorted(defs.items()):
    # a static and an `extern ... = value` of one name in one file are one variable (the extern names the static)
    statics = {(d[0], d[1]) for d in ds if d[4]}
    keys = {(d[0], d[1] if (d[0], d[1]) in statics else '') for d in ds}
    if len(keys) > 1:
        findings.append((addr, 'defined %d times' % len(keys), ds))
# 2: an address inside an array or struct of known size defined at a lower address
starts = sorted(a for a in defs)
import bisect
for addr in starts:
    for d in defs[addr]:
        size = d[3]
        if not size or size <= 4:
            continue
        i = bisect.bisect_right(starts, addr)
        while i < len(starts) and starts[i] < addr + size:
            inner = starts[i]
            findings.append((inner, 'inside %s (0x%08X, %d bytes) at +0x%X' % (d[0], addr, size, inner - addr), defs[inner] + [d]))
            i += 1

new = 0
for addr, what, ds in findings:
    mark = 'known' if addr in known else 'NEW'
    new += mark == 'NEW'
    print('0x%08X  %s  [%s]' % (addr, what, mark))
    seen = set()
    for name, rel, n, size, static, _ in ds:
        if (name, rel, n) in seen:
            continue
        seen.add((name, rel, n))
        print('    %-36s %s:%d%s' % (name, rel, n, ' (static)' if static else ''))
print('%d findings, %d not in tools/split_globals_known.txt' % (len(findings), new))
sys.exit(1 if new else 0)
