#!/usr/bin/env python3
"""Lists structures in the patched tree that look like partial views of another record: a padding array
(`char unk..[N]`, `pad..`, `unused..`, `reserved..`, `unknown..`, `opaque..`) followed by named fields, with more than
8 bytes of padding, and no `#ifdef _WIN64` of their own yet (docs/X64_VIEWS.md). A view's padding keeps x86's
offsets; if the record it stands for holds pointers before those offsets, x64 reads the wrong field.

    python3 tools/x64_views.py [--all]     (--all: also list views already given an x64 branch)
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, 'x64', 'tree', 'Source')
PAD = re.compile(r'char\s+(?:unk|pad|_unk|unused|reserved|unknown|opaque)\w*\s*\[\s*(0x[0-9A-Fa-f]+|\d+)\s*\]')
STRUCT = re.compile(r'^(?:struct|class)\s+(\w+)(?:\s*:\s*[^{\n]+)?\s*\n?\{(.*?)\n\};', re.S | re.M)


def main():
    show_all = '--all' in sys.argv
    for d, _, fs in sorted(os.walk(SRC)):
        for f in sorted(fs):
            if not f.lower().endswith(('.cpp', '.h', '.c')):
                continue
            p = os.path.join(d, f)
            s = open(p, errors='ignore').read()
            for m in STRUCT.finditer(s):
                body = m.group(2)
                pads = [int(x, 0) for x in PAD.findall(body)]
                if sum(pads) <= 8 or body.count(';') - len(pads) < 1:
                    continue
                if '_WIN64' in body and not show_all:
                    continue
                print('%s:%d %s padding %d' % (os.path.relpath(p, SRC), s.count('\n', 0, m.start()) + 1, m.group(1),
                                             sum(pads)))


if __name__ == '__main__':
    main()
