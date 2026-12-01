# Step 1: the first x64 compile, measured

`tools/x64_measure.py` compiles every game source file (514 `.cpp`/`.c` under `Source/`) for x64 with
Iblis-Engine's options minus `/arch:IA32`, on its own, without linking, and counts what the compiler reports.
Measured Nov 30 2026 on Codex ce6a7ea (Step 0's sync), MSVC 14.44 x64.

## Pass 1: as synced

**481 of 514 files fail**; 318 stop at the compiler's 100-error limit, so shared header errors hide the rest. Two
causes, both in shared headers, account for almost all of it:

| Cause | Sites | What it is |
|---|---|---|
| `typedef unsigned int size_t;` | 16 headers/files (+17 `operator new` errors from it) | 1.14d's headers declare `size_t` as 32-bit; x64's is 64-bit. |
| Layout checks failing | 620 `D2_CHECK_SIZE` + 99 `D2_CHECK_OFFSET` (345+ fail) | The 32-bit layout checks trip because pointers are 8 bytes. Expected: that is their job. `D2_CHECK_OFFSET` also casts a pointer to `unsigned int`. |

## Pass 3: with those two neutralised (scratch copy, not committed)

`size_t` typedefs commented out, `D2_CHECK_SIZE` and `D2_CHECK_OFFSET` defined empty. **73 of 514 files fail**, none
stopped at the limit.

### What stops the 73 (first error per file)

| First error | Files | Cause | Fix (in Codex, byte-exact for 2005) |
|---|---|---|---|
| C2118 negative subscript | 29 | Layout checks written locally in `.cpp` files, outside the two macros | Use the shared macros, so one switch governs them |
| C2821 `operator new` | 26 | `operator new(unsigned int)` declared explicitly | `operator new(size_t)` |
| C2733 / C2556 / C2511 | 13 | Runtime functions (`memset`, `strlen`, `strncmp`, `Unicode::strnicmp`) declared with `unsigned int` where the CRT has `size_t` | Declare with `size_t` (the same type on the 2005 build) |
| C4235 inline assembly | 4 | `__asm` blocks: both `SCmd.cpp`, Fog's `ErrorManager.cpp` and `Exceptions.cpp` (14 sites in all with D2Hell) | Intrinsics or C++ (none is gameplay) |
| C2485 | 1 | `__declspec(naked)`-style attribute in Fog's `system.cpp` | As the assembly |

### Pointer width (warnings: compiles, but wrong at run time)

| | Sites |
|---|---|
| C4311/C4302: pointer truncated to a 32-bit integer | 1,184 |
| C4312: 32-bit integer widened to a pointer | 819 |

By module (distinct sites, C4311 + C4312):

| Module | Truncated | Widened |
|---|---|---|
| D2Client | 364 | 286 |
| D2Game | 192 | 132 |
| D2Launch | 176 | 178 |
| Storm | 141 | 87 |
| D2Multi | 103 | 2 |
| D2Common | 62 | 31 |
| D2CMP | 45 | 36 |
| Fog | 42 | 26 |
| others (D2BNClient, D2Net, D2Direct3D, D2Gdi, D2DDraw, D2Hell, D2Win, Main, D2Glide, D2MCPClient, D2Lang, D2Sound, D2Gfx, Include) | 75 | 41 |

Top files: D2Launch `MainMenus.cpp` (523), D2Client `ui.cpp` (363), D2Multi `ChatDlg.cpp` (208), D2Client
`Game.cpp` (173), Storm `SFILE.CPP` (132).

## What goes to Codex (steps 2–4 of PLAN.md)

1. **`size_t`:** the 16 `typedef unsigned int size_t;` become the compiler's own `size_t` (`<stddef.h>`); the
   explicit `unsigned int` in `operator new` and the CRT declarations become `size_t`. Same type on the 2005
   build, so byte-exact. Unblocks 39 of the 73 files.
2. **Layout checks:** one macro set, with the size/offset checks of in-memory structures under a
   "32-bit layout" switch (on for the 2005 build and the 32-bit port, off for x64) and wire/file structures always
   checked (packets, saves). `D2_CHECK_OFFSET` uses `offsetof`, not a pointer cast. Unblocks 29 files.
3. **Inline assembly** (14 sites in 6 files) as intrinsics or C++.
4. **Pointer width:** 1,184 truncations and 819 widenings, worked module by module (`intptr_t` or the real pointer
   type), in the order of the table above.

## Pass 5: with Codex lane14/size-t (5ff79a84b)

The `size_t` fix, done in Codex as `D2_SIZE_T` (byte-exact on the 2005 build, no unit moves): the 29 typedefs say
`typedef D2_SIZE_T size_t;` and 526 C-runtime / `operator new` declarations use `D2_SIZE_T`, which defaults to
`unsigned int`. Measured with `--define "D2_SIZE_T=unsigned __int64"`, the layout checks neutralised as in pass 3,
and the engine's runtime header (`Source/Runtime/runtime2005.h/.cpp`, engine-own, not Codex) declaring its two
counts as `D2_SIZE_T` too (scratch copy only; where Iblis-64's own runtime files live is decided with its build).

**38 of 514 files fail** (was 73): local layout checks 30, inline assembly 6, Unicode method declared with
`unsigned int` 1, the naked attribute 1. Pointer-width warnings unchanged (1,188 / 818).

## Pass 8: with all three Codex branches

Codex main #569 (`size_t`) plus lane14/size-t-2 (the Unicode declaration), lane14/layout-switch-2 (164 layout
checks in 47 files fail with `D2_LAYOUT_CHECK_FAIL`, default `-1`, x64 defines `1`) and lane14/asm-x64 (the 14
assembly sites and the 2 naked functions get `#ifdef _WIN64` versions using intrinsics; the 2005 code is untouched).
Each branch builds byte-identical on the 2005 compiler. Measured with `--define "D2_SIZE_T=unsigned __int64"
--define D2_LAYOUT_CHECK_FAIL=1` and the same scratch runtime header as pass 5.

**0 of 514 files fail.** What is left is the pointer width: C4311 1,295 and C4312 825 (step 4).

Units that include generated data (`gen/data/...inc`) need Codex's generation step run against the user's own
Game.exe first; that output is build output and is never committed here.

Reproduce: `python3 tools/x64_measure.py --cl PATH_TO_X64_CL --jobs 8 [--define NAME=VALUE] --out x64_report.json`.

**Since Dec 1 2026** the fixes below live in this repository as patches, not in Codex: see [X64_PATCHES.md](X64_PATCHES.md) (pass 9).
