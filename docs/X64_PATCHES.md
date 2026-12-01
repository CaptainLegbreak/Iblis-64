# The 64-bit patch layer

Iblis-Codex stays strictly the 1.14d source reconstruction (the owner's ruling, Dec 1 2026). Everything the 64-bit
build needs changed in the game source lives here, as ordered patches over the synced `Source/`:

    python3 tools/x64_apply.py          # Source/ + x64/patches/*.patch -> x64/tree/Source (never committed)

| Patch | What it does |
|---|---|
| 0001-size-t | `size_t` and the C runtime / `operator new` sizes through `D2_SIZE_T` (`unsigned int` unless defined; x64 defines `unsigned __int64`). 358 files. |
| 0002-unicode-strncmp | `Unicode::strncmp`'s count as `D2_SIZE_T` too. |
| 0003-layout-checks | Every 32-bit size/offset check ends in `D2_LAYOUT_CHECK_FAIL` (`-1` unless defined; x64 defines `1`), so x64 compiles past them. 47 files. |
| 0004-asm-x64 | The 14 inline-assembly sites and the 2 naked atomics get `#ifdef _WIN64` versions (intrinsics, C++). |
| 0005-storm | Storm: list sentinels, SEvt subtypes, file requests, handles and string ends at pointer width; the heap signature holds a slot in a table under `_WIN64`. |
| 0006-ui | D2Multi, D2Win, D2Launch, D2MCPClient: control-table callbacks, string and handle parameters at pointer width. |
| 0007-game | D2Client, D2Game, D2Common: the missile init callback family, widget and dialog callbacks, units passed as `int`; Warden loading fails under `_WIN64` (its modules are 32-bit code). |
| 0008-platform | D2Net, D2Hell, D2Lang, D2Gfx, Main, D2BNClient and the renderers; the Battle.net socket in a `D2_LONGPTR` exchanged 64 bits wide. |
| 0009-fog | Fog's pool links and crash reports (AMD64 context, gs-based TEB, RtlCaptureStackBackTrace, dbghelp's "64" API); D2CMP's handles, DCC results and the old cel-file converter. |
| 0010-address-casts | The initialised data's function addresses through `D2_UINTPTR` (629 sites), handles of -1 as `(T)(D2_INTPTR)-1`. |
| 0011-runtime | The engine's runtime header (`Source/Runtime/runtime2005.h`) with `D2_SIZE_T` counts. |

Every macro defaults to the 2005 type (`int`, `unsigned int`, `long`, `unsigned long`), so the patched tree still
means the same on 32 bits; the x64 build defines them 64 bits wide:

    /DD2_SIZE_T="unsigned __int64" /DD2_LAYOUT_CHECK_FAIL=1 /DD2_INTPTR=__int64 /DD2_UINTPTR="unsigned __int64"
    /DD2_LONGPTR=__int64 /DD2_ULONGPTR="unsigned __int64"

Patches 0001–0009 were first written and verified in Codex branches (each kept the 2005 build byte-identical,
0 NOT_ALL_EQUAL, no audit, name-count or link-debt rise); with the ruling they moved here, re-based onto this
repository's sync (initialised data in the files, build markers dropped).

## Measured (pass 9)

`tools/x64_measure.py --root x64/tree` with the defines above, MSVC 14.44 x64, on Source/ synced to Codex
3da4338b3 (main #571 with #569's `size_t` change reverted): **514 of 514 files compile**. Pointer truncations
1,295 → 48 and widenings 825 → 19, all of them 32-bit layout checks (passing on x64 by the switch) or values
measured to be integers carried in pointers (client ids, hash keys, socket handles).

Still to do before step 5: the DRLG grids that keep pointers in their cells (the logical room's index grid; the
preset map grid), Storm's hash list in Include/, D2Client's unit-event argument array, and one skill function that
returns a pointer as its success flag.
