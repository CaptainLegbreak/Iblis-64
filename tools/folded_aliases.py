#!/usr/bin/env python3
"""Lists functions the x64 link list binds to a different function (docs/X86_SIZES.md, "Shared code").

1.14d's linker folded functions with identical code into one. The source keeps both names and x64/link/link_aliases.cpp
binds the one without a definition to the other. That's only right on x64 if both read the same fields at the same
offsets there too: INVENTORY_GetUnitGUIDFromCorpse was bound to SKILLS_GetFirstSkillFromSkillList (both the dword at
+4 on x86; +4 and +8 on x64), so 0046-corpse-guid gives it its own definition.

    python3 tools/folded_aliases.py

Prints each binding between two differently named functions whose parameter or return structs differ (from the
mangled names). Exit status 1 if any isn't listed in tools/folded_aliases_known.txt ("NAME  note" per line: ones
checked; a name with its own definition on x64 no longer appears).
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
known = {}
kp = os.path.join(ROOT, 'tools/folded_aliases_known.txt')
if os.path.exists(kp):
    for l in open(kp):
        l = l.split('#')[0].strip()
        if l:
            known[l.split()[0]] = l
new = 0
for l in open(os.path.join(ROOT, 'x64/link/link_aliases.cpp')):
    m = re.search(r'alternatename:(\?(\w+)@@(\S*?))=(\?(\w+)@@(\S*?))"', l)
    if not m or m.group(2) == m.group(5) or m.group(3).startswith(('3', '2')):
        continue   # same function, or data
    a = re.findall(r'U(\w+?)@@', m.group(3))
    b = re.findall(r'U(\w+?)@@', m.group(6))
    if a == b:
        continue
    mark = 'known' if m.group(2) in known else 'NEW'
    new += mark == 'NEW'
    print('%-36s -> %-40s %s / %s  [%s]' % (m.group(2), m.group(5), ','.join(a) or '-', ','.join(b) or '-', mark))
print('%d not in tools/folded_aliases_known.txt' % new)
sys.exit(1 if new else 0)
