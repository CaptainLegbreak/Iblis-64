#!/usr/bin/env python3
"""Finds struct copies whose x64 layout disagrees with the shared struct (docs/X64_LAYOUTS.md).

A file that declares its own copy of a struct (a partial view, older field names) agrees with the shared
definition on x86, where the copy was checked against the 1.14d image. On x64 a pointer-wide field moves everything
after it, and a copy that lags the shared struct reads the wrong field (the waypoint crash, 0039). This tool has the
compiler lay out every definition of each struct defined more than once, for x86 (the 32-bit port's build, Source/)
and for x64 (build/, x64/tree), and checks each copy against the canonical definition (the one in Source/Include,
or else the largest): a field at x86 offset O must sit at x64 offset C, where C is the x64 offset of the canonical
field that starts at O. A copy field that starts at an offset no canonical field starts at is reported as "inside".

    python3 tools/x64_layouts.py [--x64 build] [--x86 /path/to/build32] [--jobs 8] [--name NAME ...]

Needs both builds configured with Ninja (the commands are read from them). Reports MISMATCH lines (exit 1 if any), and copies smaller than the canonical on x64 only ("size", to check
by hand: harmless unless the copy's own size allocates, copies or embeds it). Fields named unk*/pad*/unused* are
padding and skipped. A copy whose x86 and x64 field lists differ was written for x64 (an #ifdef _WIN64) and is
listed for checking by hand.
"""
import argparse, collections, concurrent.futures, os, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ap = argparse.ArgumentParser()
ap.add_argument('--x64', default=os.path.join(ROOT, 'build'))
ap.add_argument('--x86', required=True)
ap.add_argument('--jobs', type=int, default=8)
ap.add_argument('--name', action='append')
ap.add_argument('--all', action='store_true', help='also structs without pointers in any definition')
a = ap.parse_args()

TREE64 = os.path.join(ROOT, 'x64', 'tree', 'Source')
TREE86 = os.path.join(ROOT, 'Source')

# 1. Struct definitions, by name, in the x64 tree.
defs = collections.defaultdict(list)          # name -> [(relpath, line, body)]
for r, _, fs in os.walk(TREE64):
    for f in fs:
        if not f.endswith(('.cpp', '.h', '.c')):
            continue
        p = os.path.join(r, f)
        s = open(p, errors='replace').read()
        for m in re.finditer(r'^\s*struct\s+(\w+)\s*\{', s, re.M):
            i, depth = m.end(), 1
            while depth and i < len(s):
                depth += {'{': 1, '}': -1}.get(s[i], 0)
                i += 1
            body = re.sub(r'\s+', ' ', re.sub(r'//[^\n]*', '', s[m.end():i - 1])).strip()
            defs[m.group(1)].append((os.path.relpath(p, TREE64), s[:m.start()].count('\n') + 1, body))
names = sorted(n for n, v in defs.items() if len({b for _, _, b in v}) > 1 and (a.all or any('*' in b for _, _, b in v)))
if a.name:
    names = [n for n in names if n in a.name]

# 2. The compile commands and header dependencies of both builds.
def commands(build):
    out = subprocess.run(['ninja', '-C', build, '-t', 'commands'], capture_output=True, text=True).stdout
    cmds = {}
    for l in out.splitlines():
        m = re.search(r' -c (\S+\.(?:cpp|c|CPP))\s*$', l)
        if m and '/cl ' in l:
            cmds[os.path.realpath(m.group(1))] = l
    return cmds

def deps(build):
    out = subprocess.run(['ninja', '-C', build, '-t', 'deps'], capture_output=True, text=True).stdout
    users = collections.defaultdict(list)     # header realpath -> [objects]
    obj = None
    for l in out.splitlines():
        if l and not l.startswith(' '):
            obj = l.split(':')[0]
        elif l.strip() and obj:
            users[os.path.realpath(l.strip())].append(obj)
    return users

cmd64, cmd86 = commands(a.x64), commands(a.x86)
users64 = deps(a.x64)
obj_to_src = {}
for src, c in cmd64.items():
    m = re.search(r'/Fo(\S+)', c)
    if m:
        obj_to_src[m.group(1)] = src

# 3. A translation unit for each definition: the .cpp itself, or a .cpp that includes the header and has no copy.
def tu_for(rel):
    p = os.path.realpath(os.path.join(TREE64, rel))
    if not rel.endswith('.h'):
        return p
    own = {os.path.realpath(os.path.join(TREE64, r)) for n2 in defs for r, _, _ in defs[n2] if r.endswith(('.cpp', '.c'))}
    for o in users64.get(p, []):
        src = obj_to_src.get(o)
        if src and src not in own and src in cmd64:
            return src
    for o in users64.get(p, []):
        if obj_to_src.get(o) in cmd64:
            return obj_to_src[o]
    return None

jobs = {}                                       # (name, rel) -> tu (x64 path)
for n in names:
    for rel, line, _ in defs[n]:
        tu = tu_for(rel)
        if tu:
            jobs[(n, rel)] = tu

# 4. Lay out every class of each needed TU, both architectures.
tmp = tempfile.mkdtemp(prefix='x64lay_')

def layout(cmd):
    c = re.sub(r'/Fo\S+', '/Fo' + os.path.join(tmp, 'x%d.obj' % (abs(hash(cmd)) % 10**9)), cmd)
    c = c.replace(' /showIncludes', '').replace(' /Z7', '') + ' /d1reportAllClassLayout'
    c = c.replace(' -c ', ' /Zs -c ') if False else c
    out = subprocess.run(c, shell=True, capture_output=True, text=True, errors='replace').stdout
    classes, cur = {}, None
    for l in out.splitlines():
        m = re.match(r'^(?:class|struct)\s+(\w+)\s+size\((\d+)\):', l)
        if m:
            cur = classes.setdefault(m.group(1), {'size': int(m.group(2)), 'fields': []})
            continue
        if cur is None:
            continue
        m = re.match(r'^\s*(\d+)\s*\|(.*)$', l)
        if m:
            rest = m.group(2)
            depth = rest.count('| ')
            nm = rest.replace('|', '').strip()
            if nm and not nm.startswith('+---') and not nm.startswith('<alignment'):
                cur['fields'].append((int(m.group(1)), depth, nm))
        elif not l.strip() or l.startswith('class ') or l.startswith('struct '):
            cur = None
    return classes

def src86(src64):
    return os.path.realpath(os.path.join(TREE86, os.path.relpath(src64, TREE64)))

tus = sorted(set(jobs.values()))
results = {}
with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
    futs = {}
    for tu in tus:
        futs[ex.submit(layout, cmd64[tu])] = (tu, 64)
        s86 = src86(tu)
        if s86 in cmd86:
            futs[ex.submit(layout, cmd86[s86])] = (tu, 86)
    for f in concurrent.futures.as_completed(futs):
        results[futs[f]] = f.result()

# 5. Compare each copy with the canonical definition.
PADDING = re.compile(r'^(unk|pad|unused|gap|_)', re.I)
bad = 0
for n in names:
    sites = [(rel, line) for rel, line, _ in defs[n] if (n, rel) in jobs]
    lays = {}
    for rel, line in sites:
        tu = jobs[(n, rel)]
        l64 = results.get((tu, 64), {}).get(n)
        l86 = results.get((tu, 86), {}).get(n)
        if l64 and l86:
            lays[(rel, line)] = (l86, l64)
    if len(lays) < 2:
        continue
    canon = [k for k in lays if k[0].startswith('Include/')] or sorted(lays, key=lambda k: -lays[k][0]['size'])
    ck = canon[0]
    c86, c64 = lays[ck]
    # canonical: x86 start offset -> x64 offset, top level and nested alike (first field at that offset)
    cmap = {}
    for (o86, d, nm), (o64, _, _) in zip(c86['fields'], c64['fields']):
        cmap.setdefault((o86, d), o64)
    for k, (l86, l64) in lays.items():
        if k == ck:
            continue
        if len(l86['fields']) != len(l64['fields']):
            print('%s  %s:%d  field lists differ between x86 and x64 (check by hand)' % (n, k[0], k[1]))
            continue
        for (o86, d, nm), (o64, _, _) in zip(l86['fields'], l64['fields']):
            if d:
                continue                       # nested members follow their parent
            if PADDING.match(nm.split()[-1]):
                continue                       # padding: only the named fields after it matter
            want = cmap.get((o86, 0))
            if want is None:
                # inside a canonical field: fine only if nothing before it widened
                below = [x for x in c86['fields'] if x[1] == 0 and x[0] <= o86]
                if below:
                    b86 = below[-1][0]
                    b64 = cmap[(b86, 0)]
                    if o64 != b64 + (o86 - b86):
                        bad += 1
                        print('MISMATCH %s  %s:%d  %s at x86 0x%X is x64 0x%X; canonical %s:%d puts x86 0x%X at x64 0x%X (inside)'
                              % (n, k[0], k[1], nm, o86, o64, ck[0], ck[1], o86, b64 + (o86 - b86)))
                continue
            if o64 != want:
                bad += 1
                print('MISMATCH %s  %s:%d  %s at x86 0x%X is x64 0x%X; canonical %s:%d has x64 0x%X'
                      % (n, k[0], k[1], nm, o86, o64, ck[0], ck[1], want))
        if l64['size'] < c64['size'] and l86['size'] >= c86['size']:
            # Only a problem where the copy is allocated, copied or embedded by its own size: check by hand.
            print('size     %s  %s:%d  x64 0x%X < canonical 0x%X (x86 sizes agree)' % (n, k[0], k[1], l64['size'], c64['size']))
print('%d structs checked, %d mismatches' % (len(names), bad))
sys.exit(1 if bad else 0)
