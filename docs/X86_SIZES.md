# 32-bit sizes and shared code

These are two checks for x64 bugs that the replay cases don't reach. Each one already let a bug reach the user first.

## Sizes: tools/x86_sizes.py

    python3 tools/x86_sizes.py [BUILD_DIR] [-j N] [--only SUBSTRING]     # needs: pip install libclang

The tool parses every x64 translation unit twice with libclang, once as x86 and once as x64. It uses the build's own
include paths and defines (from build/build.ninja). It looks at every `memset`/`memcpy`/`memmove` and every allocator
call with a constant size, and reports one of these:

- **The size is 1.14d's 32-bit size of the type it points to, not the x64 size.** For example,
  `memset(pUnit, 0, 0xF4)`.
- **The destination is a member, and the bytes from it cover different members on x64.** For example,
  `memset(&pNew->fSaved, 0, 5 * sizeof(int))` covers `fSaved` and four cell roots on x86, but `fSaved`, two roots and
  half of a third on x64. That was the automap crash (0045-automap-layer).
- **An allocation's size is the x86 size of the type its result is cast to or stored as.**

Sizes already written for both builds (`D2_X86_SIZE(T, n)`) are skipped. Exit status is 1 when a finding isn't
listed in tools/x86_sizes_known.txt (`file:line  note`).

At the time of writing it reports nothing on the x64 tree. Earlier work already wrote these sizes with
`D2_X86_SIZE`, and 0045 fixed the automap one. With 0045 taken out it reports that site, which is how the check
itself was tested. It runs in under a minute.

What it doesn't see:

- copies into `void*` or byte buffers, where the type isn't known;
- sizes computed at run time;
- loops that copy fields one by one.

## Shared code: tools/folded_aliases.py

    python3 tools/folded_aliases.py

1.14d's linker folded functions with identical code into one function. The source keeps both names, and
x64/link/link_aliases.cpp binds the name that has no definition to the other one. That binding is only right on x64
if both functions read the same offsets there too.

`INVENTORY_GetUnitGUIDFromCorpse` didn't. It was bound to `SKILLS_GetFirstSkillFromSkillList`. Both read the dword
at +4 on x86, but on x64 one field is at +4 and the other at +8. As a result, corpses were never found
(0046-corpse-guid).

The tool lists every binding between two differently named functions whose parameter or return structs differ, as
read from the mangled names. There are 54. tools/folded_aliases_known.txt records each one with why it's fine, or
that only its signature was checked.

Exit status is 1 when a binding isn't in that file. That's the signal to check a new one after tools/link_aliases.py
regenerates the list.
