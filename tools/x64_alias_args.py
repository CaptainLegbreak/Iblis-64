#!/usr/bin/env python3
"""Lists the link aliases (x64/link/link_aliases.cpp) whose two sides disagree in a way that matters on x64
(docs/X64_REPLAY.md, docs/X64_RUN.md):

  count    the reference has another number of parameters than the definition. Harmless when it only adds
           trailing ones; when the reference adds leading ones (a __fastcall declaration of a __stdcall function,
           x86 ignoring ecx/edx), x64 shifts every argument.
  width    a return or parameter is an integer on one side and a pointer on the other: a pointer that crosses
           the integer side is cut to 32 bits.

    python3 tools/x64_alias_args.py [count|width]

Needs llvm-undname (LLVM) to demangle the names.
"""
import os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
INT = re.compile(r'^(int|unsigned int|long|unsigned long|short|unsigned short|char|unsigned char|bool)$')
SIG = re.compile(r'^(?:(?:public|private|protected): )?(?:static )?(?:virtual )?(.*?) '
                 r'(?:__cdecl|__stdcall|__fastcall|__thiscall|__vectorcall) [^(]*\((.*)\)')


def split(sig):
    m = SIG.match(sig)
    if not m:
        return None
    parts, depth, cur = [], 0, ''
    for ch in m.group(2):
        depth += ch in '(<'
        depth -= ch in ')>'
        if ch == ',' and depth == 0:
            parts.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip() and cur.strip() != 'void':
        parts.append(cur.strip())
    return m.group(1).strip(), parts


def main():
    what = sys.argv[1:] or ['count', 'width']
    text = open(os.path.join(ROOT, 'x64', 'link', 'link_aliases.cpp')).read()
    pairs = [(a, b) for a, b in re.findall(r'/alternatename:([^=]+)=([^"]+)"', text) if a[0] == '?' and b[0] == '?']
    names = sorted({n for p in pairs for n in p})
    out = subprocess.run(['llvm-undname'], input='\n'.join(names), capture_output=True, text=True).stdout.splitlines()
    dem, cur = {}, None
    for line in out:
        if line.startswith('?'):
            cur = line.strip()
        elif cur:
            dem[cur], cur = line.strip(), None
    isptr = lambda t: '*' in t or '&' in t
    isint = lambda t: bool(INT.match(t.replace('const ', '').strip()))
    for a, b in pairs:
        sa, sb = split(dem.get(a, '')), split(dem.get(b, ''))
        if not sa or not sb:
            continue
        notes = []
        if 'count' in what and len(sa[1]) != len(sb[1]):
            notes.append('count %d -> %d' % (len(sa[1]), len(sb[1])))
        if 'width' in what:
            if (isptr(sa[0]) and isint(sb[0])) or (isint(sa[0]) and isptr(sb[0])):
                notes.append('width return %s / %s' % (sa[0], sb[0]))
            for i, (x, y) in enumerate(zip(sa[1], sb[1])):
                if (isptr(x) and isint(y)) or (isint(x) and isptr(y)):
                    notes.append('width p%d %s / %s' % (i, x, y))
        if notes:
            print('%s\n    defined %s\n    %s' % (dem[a], dem[b], '; '.join(notes)))


if __name__ == '__main__':
    main()
