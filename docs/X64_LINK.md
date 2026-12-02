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

`BUILD` must be an absolute path. `tools/comdat_any.py` applies the lists to every library's objects before it is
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
- Bink, Smacker and the Intel JPEG Library: 32-bit DLLs only. Until PLAN step 5 replaces them (docs/PLAN.md), opening a movie fails
  and a screenshot's JPEG encoder reports an error.

## Result

Measured 2026-12-01, Source/ at Codex 3cdf1e5, patches 0001–0017, `link` 14.44 x64:

| | Unresolved symbols | Defined twice |
|---|---:|---:|
| no lists | 1,205 | 262 lines |
| copies folded, statics exported, the source's pragmas renamed | 1,092 | 3 |
| with the aliases, retargets and shims | **87** | **0** |

The aliases: 935 (83 used for their address only), 53 C runtime routines and imports, 35 sinks only Codex's emit
helpers call bound to a trap, 13 retargets, 16 zero-initialised globals no source defines.

Left (87) are the references the x64 call check refuses: 99 pairs, where 1.14d's source calls a function through a
declaration that differs from its definition in a way x64 can't take:

| Why | Pairs |
|---|---:|
| an argument the definition reads 64 bits wide (a pointer), the caller passes as an `int` | 64 |
| a return the caller reads 64 bits wide, the definition sets 32 | 16 |
| a struct by value on one side, not the other | 8 |
| an argument the definition reads that the caller doesn't pass | 5 |
| a struct return through a hidden pointer on one side only | 5 |
| the caller reads a value the definition doesn't set | 1 |

plus a few that aren't calls (constants declared in one file and defined in none, `SubTileConvertPixels24To8`
declared with other types). They are fixed in the patch layer: the caller's declaration given the definition's
widths (next step).
