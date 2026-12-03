#!/usr/bin/env python3
"""Finds x86 data that is one object in 1.14d but two or more objects in the x64 build (docs/X64_CROSS.md).

The x86 link places every global at its 1.14d address (the "// 0x00XXXXXX" comment). Two kinds of source rely on
that and break on x64, where each definition gets its own storage:

  shared   one address defined in two or more places (a static in one file and a global in another, or two
           statics with different names). On x86 they are one variable; on x64 each file sees its own copy.
           Reported when two or more copies are used; a copy that is joined on x64 (its line follows "#else",
           as x64/patches/0033 writes it) is reported as joined.
  overlay  a struct global whose x86 size runs past the next global's address, so the next global is really one
           of its fields (or the rest of its initializer). Needs --layouts, an x86 /d1reportAllClassLayout dump.

Usage: python3 tools/x64_shared.py [--root x64/tree/Source] [--layouts all86.txt] [--all]
"""
import argparse, collections, os, re

ap = argparse.ArgumentParser()
ap.add_argument('--root', default='x64/tree/Source')
ap.add_argument('--layouts', help='x86 class layout dump (cl /d1reportAllClassLayout output)')
ap.add_argument('--all', action='store_true', help='also list shared groups with only one used copy')
a = ap.parse_args()

ADDR = r'//\s*(0x00[4-9A-Fa-f][0-9A-Fa-f]{5})\b'
DEF = re.compile(r'^(?!\s)(?!extern\s[^=]*;)(?:static\s+)?(?:extern\s+(?:"C"\s+)?)?(?:const\s+)?'
                 r'(?:struct\s+|unsigned\s+|signed\s+)*([\w:]+[\s\*]+)(\w+)\s*((?:\[[^\]]*\])*)\s*(=[^;]*)?[;{]?\s*(?:\{.*)?' + ADDR)
OPEN = re.compile(r'^(?:extern\s+)?(?:"C"\s+)?(?:static\s+)?(?:const\s+)?(?:struct\s+)?(\w+\s*\**)\s+(\**\s*\w+)\s*(\[[^\]]*\])?\s*=\s*\{\s*$')
CLOSE = re.compile(r'^\};\s*' + ADDR)

files = {}
for root, _, fs in os.walk(a.root):
    for f in fs:
        if f.endswith('.cpp'):
            p = os.path.join(root, f)
            files[p] = open(p, errors='replace').read().split('\n')

defs = collections.defaultdict(list)       # address -> [(name, type, array, file, line)]
for p, lines in files.items():
    pending = None
    for i, l in enumerate(lines):
        m = OPEN.match(l)
        if m:
            pending = (m.group(1).strip(), m.group(2).strip(), m.group(3), i)
            continue
        m = CLOSE.match(l)
        if m and pending:
            t, n, arr, j = pending
            defs[int(m.group(1), 16)].append((n, t, arr, p, j))
            pending = None
            continue
        if '(' in l.split('//')[0]:
            continue
        l = re.sub(r'^extern\s+"C"\s*\{\s*([^{}]*;)\s*\}', r'\1', l)   # extern "C" { int x; } // 0x...
        m = DEF.match(l)
        if m:
            defs[int(m.group(5), 16)].append((m.group(2), m.group(1).strip(), m.group(3), p, i))

def uses(name, p):
    return len(re.findall(r'\b%s\b' % re.escape(name), '\n'.join(files[p])))

print('== shared: one x86 address, several definitions')
open_groups = 0
for addr in sorted(defs):
    v = defs[addr]
    if len(v) < 2 or (len({x[0] for x in v}) < 2 and len({x[3] for x in v}) < 2):
        continue
    live = [x for x in v if uses(x[0], x[3]) > 1]
    if len(live) < 2 and not a.all:
        continue
    joined = all(files[x[3]][x[4] - 1].strip() == '#else' for x in live[1:]) or \
             sum(files[x[3]][x[4] - 1].strip() == '#else' for x in live) >= len(live) - 1
    if not joined:
        open_groups += 1
    print('0x%08X %s' % (addr, 'joined' if joined else 'OPEN'))
    for n, t, arr, p, i in v:
        print('    %-40s %5d %-28s uses %d' % (os.path.relpath(p, a.root), i + 1, n, uses(n, p)))
print('open shared groups: %d' % open_groups)

if a.layouts:
    sizes = {}
    for l in open(a.layouts, errors='replace'):
        m = re.match(r'(?:class|struct)\s+(\w+)\s+size\((\d+)\)', l)
        if m:
            sizes[m.group(1)] = int(m.group(2))
    flat = sorted((addr, x) for addr, v in defs.items() for x in v[:1])
    print('== overlay: struct globals that run into the next global')
    for k, (addr, (n, t, arr, p, i)) in enumerate(flat[:-1]):
        if '*' in t or t not in sizes:
            continue
        size = sizes[t]
        if arr:
            try:
                for d in re.findall(r'\[([^\]]*)\]', arr):
                    size *= int(d, 0)
            except ValueError:
                continue
        nxt_addr, nxt = flat[k + 1]
        if nxt_addr - addr < size:
            print('0x%08X %s %s (x86 size 0x%X) -> %s at 0x%08X  %s:%d' % (addr, t, n, size, nxt[0], nxt_addr,
                                                                          os.path.relpath(p, a.root), i + 1))
