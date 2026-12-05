#!/usr/bin/env python3
"""Finds places where two views of one object agree on x86 and disagree on x64 (docs/X64_LAYOUT_AUDIT.md).

    python3 tools/x64_layout_audit.py BUILD [OUT_DIR]

BUILD is the x64 build directory (its ninja file gives each translation unit's flags). clang (MSVC ABI) dumps
every record layout of every TU twice, for x86_64 and i686, and the report lists:

  ALIAS-SIZE   a link-list alias joins two types (a stand-in and the real one, e.g. a constructor) that are the same
               size on x86 and not on x64: new, arrays and copies through the stand-in are the wrong size
  ALIAS-FIELD  the same, where a field both types have at one x86 offset is at different x64 offsets
  TYPE-SIZE    one type name laid out with different sizes in different TUs on x64 only
  TYPE-FIELD   the same for a field at a shared x86 offset
  ALLOC        an allocation cast to a struct whose literal size (or #define) is below the struct's x64 size

Each needs a look: a smaller view is often deliberate (a TU that only reads the leading fields). Nothing here is
written to the tree; OUT_DIR (default /tmp/x64_layout_audit) keeps the layout dumps."""
import collections, glob, json, os, re, shlex, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

BUILD = os.path.abspath(sys.argv[1])
OUT = sys.argv[2] if len(sys.argv) > 2 else '/tmp/x64_layout_audit'
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.makedirs(OUT, exist_ok=True)
TARGETS = {'x64': 'x86_64-pc-windows-msvc', 'x86': 'i686-pc-windows-msvc'}

cmds = subprocess.run(['ninja', '-C', BUILD, '-t', 'commands', 'Game.exe'], capture_output=True, text=True).stdout
CMD = {}
for line in cmds.splitlines():
    if '/cl ' in line and ' -c ' in line:
        a = shlex.split(line)
        CMD[a[-1]] = a

def clang(src, arch, detailed):
    c = ['clang++', '-target', TARGETS[arch], '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=19.44',
         '-fsyntax-only', '-w', '-ferror-limit=0', '-Xclang',
         '-fdump-record-layouts' if detailed else '-fdump-record-layouts-simple', '-x', 'c' if src.endswith('.c') else 'c++']
    for x in CMD[src][1:]:
        if x[:2] in ('-D', '/D'):
            d = x[2:]
            if arch == 'x86':
                d = d.replace('unsigned __int64', 'unsigned int').replace('=__int64', '=int')
            c.append('-D' + d)
        elif x[:2] in ('-I', '/I'):
            c.append('-I' + x[2:])
        elif x.startswith('/FI'):
            c += ['-include', x[3:]]
    c.append(src)
    return subprocess.run(c, capture_output=True, text=True, errors='replace').stdout

def short(f):
    return f.split(ROOT + '/')[-1].replace('x64/tree/', '')

def simple(job):
    src, arch = job
    types, cur, rec = {}, None, {}
    for l in clang(src, arch, False).splitlines():
        if l.startswith('Type: '):
            cur, rec = re.sub(r'^(struct|class|union) ', '', l[6:]), {}
            continue
        l = l.strip()
        if cur is None:
            continue
        if l.startswith('Size:'):
            rec['s'] = int(l[5:]) // 8
        elif l.startswith('FieldOffsets:'):
            if '(anonymous' not in cur and 'unnamed' not in cur and '<' not in cur:
                types[cur] = [rec.get('s'), [int(x) // 8 for x in l[13:].strip(' []>').split(',') if x.strip()]]
            cur = None
    return src, arch, types

L = {'x64': collections.defaultdict(dict), 'x86': collections.defaultdict(dict)}
with ThreadPoolExecutor(os.cpu_count()) as ex:
    for src, arch, types in ex.map(simple, [(s, a) for s in CMD for a in TARGETS]):
        for t, v in types.items():
            L[arch][t][short(src)] = v
json.dump({a: {t: d for t, d in L[a].items()} for a in L}, open(os.path.join(OUT, 'layouts.json'), 'w'))

def members(tu, t, arch, cache={}):
    """[(offset, text)] of t's top-level members in tu, from the detailed dump."""
    key = (tu, arch)
    if key not in cache:
        src = next(s for s in CMD if short(s) == tu)
        out = {}
        for b in clang(src, arch, True).split('*** Dumping AST Record Layout')[1:]:
            ls = b.strip('\n').splitlines()
            name = re.sub(r'^(struct|class|union) ', '', ls[0].split('|', 1)[1].strip())
            mem = []
            for l in ls[1:]:
                m = re.match(r'\s*(\d+)(?::\d+-\d+)? \|( +)(.*)$', l)
                if m and (len(m.group(2)) - 1) // 2 == 1:
                    mem.append((int(m.group(1)), m.group(3)))
            out[name] = mem
        cache[key] = out
    return cache[key].get(t)

def field_parts(t1, tu1, t2, tu2):
    """Fields at one x86 offset in both views that sit at different x64 offsets."""
    a86, a64, b86, b64 = (members(tu1, t1, 'x86'), members(tu1, t1, 'x64'), members(tu2, t2, 'x86'), members(tu2, t2, 'x64'))
    if not (a86 and a64 and b86 and b64) or len(a86) != len(a64) or len(b86) != len(b64):
        return []
    bmap = {o86: (o64, n) for (o86, n), (o64, _) in zip(b86, b64)}
    return ['%s: x86 +%d in both; x64 +%d here, +%d there (%s)' % (n, o86, o64, bmap[o86][0], bmap[o86][1])
            for (o86, n), (o64, _) in zip(a86, a64) if o86 in bmap and bmap[o86][0] != o64]

report = []

# link-list aliases that join different types
pairs = []
for f in [ROOT + '/x64/link/link_aliases.cpp']:
    for l in open(f):
        m = re.search(r'alternatename:([^=]+)=([^"]+)"', l)
        if m:
            pairs.append((m.group(1), m.group(2)))
refs, defs = collections.defaultdict(set), collections.defaultdict(set)
for obj in glob.glob(BUILD + '/CMakeFiles/**/*.obj', recursive=True):
    src = obj.split('.dir/')[-1][:-4].replace('x64/tree/', '')
    for l in subprocess.run(['llvm-nm', obj], capture_output=True, text=True, errors='replace').stdout.splitlines():
        p = l.split()
        if len(p) == 2 and p[0] == 'U':
            refs[p[1]].add(src)
        elif len(p) == 3 and p[1] in 'TtDdBbRr':
            defs[p[2]].add(src)
names = sorted({n for p in pairs for n in p})
dm, out = {}, subprocess.run(['llvm-undname'], input='\n'.join(names), capture_output=True, text=True).stdout.split('\n')
for i, l in enumerate(out[:-1]):
    if l.startswith('?') and l not in dm:
        dm[l] = out[i + 1]

def slots(sig):
    out = {}
    m = re.search(r'(\w+)::\w+\(', sig)
    if m:
        out['this'] = m.group(1)
    i = sig.find('(')
    if i < 0:
        n = re.findall(r'\b(?:struct|class|union) (\w+)', sig)
        return {'data': n[0]} if n else out
    depth, j = 0, i
    for j in range(i, len(sig)):
        depth += (sig[j] == '(') - (sig[j] == ')')
        if depth == 0:
            break
    depth, cur, args = 0, '', []
    for ch in sig[i + 1:j]:
        depth += (ch in '(<') - (ch in ')>')
        if ch == ',' and depth == 0:
            args.append(cur); cur = ''
        else:
            cur += ch
    args.append(cur)
    for k, a in enumerate(args):
        n = re.findall(r'\b(?:struct|class|union) (\w+)', a)
        if n and '(' not in a:
            out['arg%d' % k] = n[0]
    return out

def lay(arch, t, tu):
    return L[arch].get(t, {}).get(tu)

seen = set()
for a, b in pairs:
    sa, sb = slots(dm.get(a, a)), slots(dm.get(b, b))
    for k in sa:
        if k not in sb or sa[k] == sb[k]:
            continue
        x, y = sa[k], sb[k]
        for ua in refs.get(a, ()):
            for ub in defs.get(b, ()):
                v = (lay('x86', x, ua), lay('x64', x, ua), lay('x86', y, ub), lay('x64', y, ub))
                if not all(v) or (x, ua, y, ub) in seen:
                    continue
                seen.add((x, ua, y, ub))
                head = '%s (%s, %d/%d B) -> %s (%s, %d/%d B)  [x86/x64]\n    %s\n  = %s' % (
                    x, ua, v[0][0], v[1][0], y, ub, v[2][0], v[3][0], dm.get(a, a)[:160], dm.get(b, b)[:160])
                if v[0][0] == v[2][0] and v[1][0] != v[3][0]:
                    report.append(('ALIAS-SIZE', head))
                else:
                    parts = field_parts(x, ua, y, ub)
                    if parts:
                        report.append(('ALIAS-FIELD', head + '\n    ' + '\n    '.join(parts)))

# one type name, different layouts in different TUs (x64 only)
for t, d64 in L['x64'].items():
    sizes = collections.Counter(v[0] for v in d64.values())
    if len(sizes) < 2 and len({(v[0], tuple(v[1])) for v in d64.values()}) < 2:
        continue
    d86 = L['x86'].get(t, {})
    maj = sizes.most_common(1)[0][0]
    mtu = sorted(f for f, v in d64.items() if v[0] == maj)[0]
    for tu, v in sorted(d64.items()):
        if tu == mtu:
            continue
        if v[0] != maj and tu in d86 and mtu in d86 and d86[tu][0] == d86[mtu][0]:
            report.append(('TYPE-SIZE', '%s: %s %d B, %s %d B on x64 (both %d B on x86)' % (t, tu, v[0], mtu, maj, d86[tu][0])))
        elif v[0] == maj and v[1] != d64[mtu][1]:
            parts = field_parts(t, tu, t, mtu)
            if parts:
                report.append(('TYPE-FIELD', '%s: %s vs %s\n    %s' % (t, tu, mtu, '\n    '.join(parts))))

# allocations cast to a struct, with a literal size below the struct's x64 size
alloc = re.compile(r'\(\s*(?:struct\s+)?(\w+)\s*\*\s*\)\s*(FOG_Alloc\w*|SMemAlloc|SMemReAlloc|FOG_Realloc\w*|malloc|calloc)\s*\(([^;]*)')
for path in glob.glob(ROOT + '/x64/tree/Source/**/*', recursive=True):
    if not re.search(r'\.(cpp|CPP|c|h)$', path):
        continue
    tu = short(path)
    src = open(path, errors='replace').read()
    macros = {m.group(1): m.group(2) for m in re.finditer(r'#define\s+(\w+)\s+(0x[0-9A-Fa-f]+|\d+)\s*$', src, re.M)}
    for i, line in enumerate(src.split('\n'), 1):
        for m in alloc.finditer(line):
            t, fn, args = m.groups()
            if 'sizeof' in args or 'D2_X86_SIZE' in args:
                continue
            a = [x.strip() for x in args.split(',')]
            size = a[1] if fn.endswith('Pool') and len(a) > 1 else (a[2] if 'Realloc' in fn and len(a) > 2 else a[0])
            size = macros.get(size, size)
            v = L['x64'].get(t, {}).get(tu) or next(iter(L['x64'].get(t, {}).values()), None)
            if v and re.fullmatch(r'0x[0-9A-Fa-f]+|\d+', size) and int(size, 0) < v[0]:
                report.append(('ALLOC', '%s:%d %s: %s bytes, x64 sizeof %d | %s' % (tu, i, t, size, v[0], line.strip()[:120])))

order = ['ALIAS-SIZE', 'ALIAS-FIELD', 'TYPE-SIZE', 'TYPE-FIELD', 'ALLOC']
for kind in order:
    items = [r for k, r in report if k == kind]
    print('== %s (%d)' % (kind, len(items)))
    for r in items:
        print(r)
    print()
