# Linking for x64

The x64 build of `x64/tree` (Source/ with x64/patches applied) as one program, and what still keeps it from
linking. Iblis-Engine's link of the same source for 32 bits (its docs/PORT_LINK.md) is the model: the same tools,
the same link lists, made to speak x64.

## Building

    python3 tools/x64_apply.py
    cmake -G "Visual Studio 17 2022" -A x64 -S . -B build      # or, with msvc-wine's bin/x64 first in PATH:
    cmake --build build --config Release                      # CC=cl CXX=cl cmake -G Ninja -S . -B build
                                                              #   -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_BUILD_TYPE=Release
                                                              # ninja -C build -k 0

`cmake/Sources.cmake` (from `tools/cmake_sources.py CODEX_DIR`) gives every file its 1.14d compiler options, less
the x86-only ones (`/Oy`, `/Gd`). Every one of the 507 game files and the runtime and PKWARE files compiles.

## The link lists (x64/link)

As Iblis-Engine's, regenerated after each sync, in this order, each from a link without its own list:

| Step | Writes | What it does |
|---|---|---|
| `tools/dup_report.py BUILD LOG OUT --list x64/link/comdat_any.txt --codex CODEX [--merge]` | `comdat_any.txt` | copies of one function: identical ones folded, others dropped for the copy Codex places or kept local |
| `tools/static_export.py BUILD LOG_REPORT CODEX >> x64/link/comdat_any.txt` | `comdat_any.txt` | statics of one 1.14d object shared by its pieces |
| `tools/link_aliases.py BUILD LOG CODEX --map CODEX_MAP` | `link_aliases.cpp`, `link_retarget.txt`, `link_layout.txt`, `link_bss.txt` | references named differently from their definitions bound to the definition at the declared address |

`BUILD` must be an absolute path. `link_aliases.py` reads C++ names through MSVC's `undname` under Wine: set `IBLIS_UNDNAME` to the x64 one (`.../bin/Hostx64/x64/undname.exe`; the x86 tools take `Hostx64/x86`). Without it every C++ name's signature is unknown and the list comes out about 150 aliases short of 950, with no error. `CODEX` is a Codex checkout built at the synced commit (`python tools/build.py`), whose `out/link/linked.map` the tool reads. `tools/comdat_any.py` applies the lists to every library's objects before it is
archived (a list that changes needs the libraries archived again). `tools/link_report.py BUILD LOG CODEX` sorts
what is left.

What is different on x64:

- **Names.** Codex's link map names 1.14d's functions and data with x86 decorations (`_memcpy`, `_recv@16`,
  `?gpAct@@3PAUD2DrlgActStrc@@A`). `tools/x64names.py` gives each the x64 build's own name: a C name loses its
  underscore and `@N`, and a C++ name is matched to the x64 symbol with the same demangled signature once calling
  conventions and `__ptr64` are set aside.
- **The call check** is `tools/abi64.py`, not `tools/abi.py`: x64 has one calling convention, so `__stdcall` vs
  `__fastcall` no longer matters. What matters is that every argument the definition reads is passed, in the same
  register file (integer or XMM), and **as wide**. An `int` where the definition takes a pointer leaves the upper 32
  bits undefined. The value has to come back where and as wide as the caller reads it, and struct returns have to
  agree on the hidden pointer.
- **No 1.14d .bss image.** On 32 bits every zero-initialised global sits at its 1.14d offset in one block, so code
  that reads one global as part of the next keeps working. On x64, a global holding a pointer is larger than its
  1.14d slot: measured on this build, 180 of the 1,427 image globals whose size can be read differ. So each global
  keeps its own definition.
- **Retargets only into globals of the same size.** A reference to a place inside a global (`TARGET+OFFSET`) is
  kept only where the global's x64 size is its 1.14d size. Otherwise the offset may name another field.
- **Data order without cutting.** `comdat_any.py` still names each global's section after its 1.14d address. On
  x64 it never cuts a global down to its 1.14d slot (a pointer-holding global is longer, and its zero tail is its
  own); it only pads.
- **The game source's own `/alternatename` pragmas** (94, written with x86 names) get their x64 names in patch 0017
  (`tools/x64_pragmas.py`). Six are left as they are: their names appear in no x64 object.

`x64/link/shims.cpp` fills the import slots no x64 library has:

- Kernel32's `Interlocked*`: intrinsics on x64, not imports.
- Smacker: a 32-bit DLL only; opening a Smacker file fails until it is replaced. Bink and the Intel JPEG Library are
  replaced in `x64/video` (docs/X64_VIDEO.md).

## Result

Measured 2026-12-01, Source/ at Codex 3cdf1e5, patches 0001–0018, `link` 14.44 x64: **Game.exe links** (PE32+,
5.9 MB), no unresolved symbol, no symbol defined twice.

| | Unresolved symbols | Defined twice |
|---|---:|---:|
| no lists | 1,205 | 262 lines |
| copies folded, statics exported, the source's pragmas renamed | 1,092 | 3 |
| with the aliases, retargets and shims (before patch 0018) | 87 | 0 |
| patch 0018, the aliases regenerated | **0** | **0** |

The lists (Codex ef352f8, #576): 942 aliases (109 for an address only; 945 at f16449d, 950 at 7feed92, 1,020 at #572), 54 C runtime routines and imports, 18 references only dead
code makes bound to a trap (`iblis_unreachable_emit`), 19 retargets, 16 zero-initialised globals no source defines.

### What the x64 check found (patch 0018)

The 99 pairs the check refused on the first link were places where 1.14d's source reaches a function or a global
through a declaration of another width. On 32 bits that is harmless (an `int` and a pointer are both 4 bytes). On
x64 it truncates a pointer or reads half of one. Patch 0018 fixes them in the patch layer:

- **Arguments passed as `int` where the definition reads a pointer** (about 70 declarations, `tools/x64_widen.py`):
  the caller's declarations take `D2_INTPTR`/`D2_UINTPTR` there. That is `int` on 32 bits, so the 2005 build means
  the same. Every declaration of the function in the unit's reach is changed, so no unit sees two overloads.
- **Globals declared `int` in one file and a pointer in another** (20 globals: the UI cel files, the COM interface,
  the memory pool, D2Gdi's window and surface, the game-handle table): `tools/x64_widen.py --data` gives every
  declaration and the definition the pointer-wide type, so the storage is 8 bytes.
- **Functions that return a pointer as `int`** (the UI cel getters, `GAME_GetComInterface`, `GAME_GetExeInfo`,
  the D3D cache initialisers that do address arithmetic in `unsigned int`, `GFXUTIL_GetBodyLocItemShift` with
  `ITEMS_GetColor`'s result, and a few that return a value a caller reads as a pointer) return `D2_INTPTR`.
- **Calls whose arguments x86 placed by register and x64 places by position** (thiscall views of fastcall
  functions: `BNDOWNLOAD_InitCipherKeys`, `GfxHashFreeEntry`, `SKILLS_SpawnOffsetMissile`; an 8-byte struct
  passed as two ints, `UNITS_InitializeStaticPath`; two unions passed as four words,
  `PATH_ComputeDirectionFromPreciseCoords`; the start point named first by the callers and third by the definition,
  `PATH_SimplifyToLines`): under `_WIN64` an inline forwarder calls the definition as it is declared.
- **One 1.14d `memset` over a run of globals** (`TEXT_LoadTextSettings` clears the 0x9F bytes from
  `gpListDialog` to the end of `gtTextState`): on x64 each of those globals is cleared.

The check counts only calls and jumps as going through a file's declaration of a function. Where a file only takes
the function's address (a callback), the call goes through the pointer's type, not that declaration.

### Not checked yet

The link proves the names bind and the calls agree on widths; it doesn't run anything. A first run under wine
reaches Storm's heap (`AllocBlock`) and faults reading a 64-bit pointer with garbage in its upper half: the next
step is running it.
