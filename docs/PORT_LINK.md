# Linking with a current linker

> The 32-bit 1:1 port, the x86 build of this repo (`x86/build.cmake`, configured with `-A Win32`). It moved here from Iblis-Engine on 2026-12-02, and "the engine" below means this 32-bit build.

What keeps the engine from linking as an ordinary program: every unresolved and duplicate symbol of the link with
the modern linker, sorted the way Iblis Codex's `tools/linkdebt.py` sorts its link debt. A measurement: nothing in
the game source is fixed here. The Codex lanes fix the source in Codex (lanes 11 and 12 on link debt), and the
fixes come back with the next sync. Remeasure after each sync:

    ninja -C build -k 0 2> link.log                       # or the Visual Studio build's output
    python x86/tools/link_report.py build link.log ../Iblis-Codex --md links.md

Last measured: 2026-12-01, Source/ at Codex 3cdf1e5 (#572) (tools/CODEX_SYNC), `link` 14.44.35230.0, the CMake build of
docs/PORT_COMPILE.md (every object of the 22 module libraries and the program, `/WHOLEARCHIVE`).

## Result

Without the link lists (an empty `link_aliases.cpp`), the link of Game.exe fails with **1,077 unresolved symbols**
(LNK2001/LNK2019) and **no symbol defined more than once** (LNK2005). Counted as references, one per symbol and file
that asks for it: **1,358**. With the lists regenerated (`link_aliases.py` with Codex's link map: 886 aliases, and
`x86/cmake/link_retarget.txt`, `link_layout.txt`, `link_bss.txt`): **unresolved 0, defined twice 0, Game.exe links**.

(At Codex ce6a7ea, #561: 398 unresolved and 203 defined twice, 919 references, measured with the aliases of that time.)

Codex's count (21,648 references on Codex #492) counts every place in the code that uses a symbol; this report
counts each symbol once per file. The categories are the same, with three differences:

- Codex's `data_cluster` (runs of globals the code treats as one object) needs Game.exe to see; those references
  appear here as `interior`, `placeholder` or `type_disagreement`.
- `pkware` is gone: the engine has its own PKWARE routines (Source/Storm/pklib).
- `no_address` is this report's own: a reference whose declaration carries no `// 0x` address, so where it should
  bind can't be told from the source.

How a reference is placed: the declaration the file sees (in the file or a header it includes) gives the address it
means; Codex's `build/functions.json` and data plan, and the source's own address markers, give the definition
there. `renamed_definition` means the definition exists under that name but no object exports it (static or
inline); `import` is empty because the Bink, Smacker and IJL imports link against the engine's import libraries
(PR #5), and the Windows SDK and C runtime cover the rest, with `legacy_stdio_definitions`.

## Link aliases (Source/Main/link_aliases.cpp)

Before measuring, the build links `Source/Main/link_aliases.cpp`, which `x86/tools/link_aliases.py` regenerates after each
sync. It binds each reference whose name differs from its definition's (type, ident, placeholder) to the definition at
the address the reference's declaration names, as Codex's linker binds by address. It aliases only where the two agree
on calling convention, argument bytes and return register (`x86/tools/abi.py`); a reference used only from data (a table
of function pointers) is bound for its address alone. No game source is changed, and an alias drops out when Codex
fixes the declaration.

At Codex ef352f8 (#576): **813 aliases** (81 of them address-only), with Codex's map; at f16449d (#575): 818; at 7feed92 (#573): 822; at 3cdf1e5 (#572): 886 (82 address-only); at ce6a7ea: 1197 aliases (311 of them address-only), unresolved symbols with them **398** (1222 at 16572ad). Checked against
Codex's own `LINK_DEBT.json` (linkdebt.py with the user's Game.exe): 2803 agree; 3 bind the same address through the
one external definition where Codex names it differently (`gpHoverItem`, `gbGoldButtonDisabled`); 25 aren't in Codex's
list (references in code Codex's ordinary link leaves out, or tables the engine holds as source) and were checked by
hand: each binds to the definition carrying the declared address.

Not aliased because the reference and the definition disagree on the calling interface (a real ABI disagreement, a
crash risk, for Codex lane 12): **77**, by kind: calling convention 43, return eax 12, argument bytes 22. They are listed, each with both prototypes, on the lane 14 board and Codex `lanes/from-lane14.md` (coord branch).

## How the alias check decides a call is safe (x86/tools/abi.py)

An alias binds a call to a definition whose declaration differs, so `x86/tools/abi.py` checks that the call still
works: by what the x86 calling conventions do at the call, not by their names. The definition must pop the stack
bytes the caller expects popped, read only registers the caller sets (ECX, EDX) and stack bytes the caller pushes,
and return a value in EAX where the caller reads one. So:

- a function of no arguments is called the same way under `__cdecl`, `__stdcall` and `__fastcall` (no stack
  arguments, nothing to pop, no register read);
- a caller that passes `__fastcall` register arguments to a definition that takes none is safe (the definition
  never reads ECX or EDX);
- a member declared `__stdcall` pushes `this` as its first stack argument, as a free `__stdcall` function whose
  first argument is the object does;
- how the stack bytes are split into parameters doesn't matter to the call (two `int`s and an `__int64`), only that
  the definition reads no more than the caller pushes.

Many of these pairs can't be made to agree in Codex: the 2005 compiler schedules a caller's code differently for a
`__fastcall` declaration even with no arguments, so 1.14d's callers saw one declaration and the definition another
(they were separate DLLs before 1.14). Two more cases are safe:

- a register the declaration names as an argument but the definition's code never reads: `abi.reg_dead_on_entry`
  proves it from the engine's own object (llvm-objdump with relocations), following every path from the entry:
  the register must be written, or clobbered by a call to a `__cdecl`/`__stdcall` function (read from the call's
  relocation), before anything reads it. A call whose convention can't be told, an indirect jump or a partial
  write leaves the refusal in place;
- a struct or union passed by value whose size the source defines: `abi.struct_size` sizes it from its definition
  in Source/ (natural alignment; left unknown where packing would give another size), so `D2CoordStrc` is the same
  8 stack bytes as two `int`s, and a one-byte struct the same slot as an `unsigned char`. Under `__fastcall` a
  struct still never goes in a register.

Measured on Codex ce6a7ea (#561) with the old check: 77 refused. With this one, and Codex lanes14/abi-1 to abi-3
(declaration fixes made in Codex, byte-exact) on top: **2 refused, unresolved 323** (398 on #561 with the old
check). The two left are 1.14d's own calls, not declaration errors:

- D2Client `SCMD_ShowPopUpText` (0x00452510, `__stdcall`, four stack arguments) calls D2Win's
  `D2Win_10130_DrawFramedTextEx` (0x005022F0), a `__fastcall` function that reads its first two arguments from
  ECX and EDX, which the caller never sets.
- D2Game `sub_005776E0` (`__stdcall`, one argument) calls `ITEMS_Duplicate` (0x0055A2A0, `__fastcall`), which reads
  ECX and EDX the same way.

Codex's byte-exact build shows both callers are compiled exactly so in 1.14d: whatever ECX and EDX held at those
calls is what 1.14d passed. Neither caller is ever called: nothing in Codex's source, data tables or data plan
refers to `SCMD_ShowPopUpText` or `sub_005776E0` by name or address (they were DLL exports before 1.14). So the
two are unreachable, and the engine leaves them unbound rather than guess a register's contents.

## Runtime routines and import thunks; emit-helper sinks

Codex's source names some C runtime routines and Windows import thunks by their 1.14d address
(`sub_006829C0_Copy // 0x006829C0`, `sub_006B0174_Receive // 0x006B0174`); Codex's linker binds the name to the
address. `link_aliases.py` reads the name the library itself gives the function at that address from Codex's own link
map (`out/link/linked.map`, written by Codex's build: `_memcpy`, `_recv@16`, `_DirectDrawCreate@12`; Microsoft's
names, from the 2005 C runtime and the import libraries) and binds the reference to it, after the same calling-interface
check. Data the libraries hold is bound the same way: a vftable by its own symbol (`??_7type_info@@6B@`: Storm's type
descriptors point at it), and a string literal the game's data points at (ErrorManager's month-name table points at
strftime's names; `gszEmptyAssertText` is the runtime's "") is defined by the engine in the generated file, its text
read from the literal's symbol (`??_C@_03MKABNOCG@Dec?$AA@` holds "Dec"): the engine's runtime is a DLL, and its
literals aren't there to bind to. With `--map FILE` another map can be given; with none the references stay unresolved as before.

Codex's emit helpers (`sub_K06_Emittier1`, `sub_M127_Emit_00402B50`, ...) exist so a 2005-compiled file keeps a static
1.14d had; no game code calls them, and the sinks they call (`sub_K06_EmitGettier1`, `sub_M127_EmitSink`) have no
address in 1.14d. A sink the link reports as referenced only from emit helpers is bound to `iblis_unreachable_emit`,
which fails fast: reaching it would be a bug, not 1.14d behaviour.

Measured on a tree synced from Codex lane14/data-2 with lane14/addr-2 (Fault.cpp), with #63/#64's lists: 52 runtime routines and
library data and 13 sinks bound, **unresolved 227 → 112**, and with the map's globals and #64's retargets and exports **→ 26** (plus the 4 duplicates) (one runtime reference refused: grid.cpp's `sub_006829C0_CopyBuffer`, whose declaration the check can't
read), the two documented refusals unchanged.

## Globals by Codex's map

Codex gives each 1.14d global its own section in its link (`.bss$d2<VA>`, `.data$d2<VA>`), so its map holds 1.14d's
data layout and every name Codex binds to each address. `link_aliases.py` uses it for the data references no
source defines under their name:

- a name the engine defines at the same address (another file's name for the same global) binds to it;
- a place inside a global the engine defines (`gnGlobal_007BCA34`, a field of `gtTradePage2Grid`; `gaResourceGroups`
  inside `gLargePool`) is pointed at that global plus the offset (`x86/cmake/link_retarget.txt`, applied by #64's
  `comdat_any.py`);
- a zero-initialised global no source defines is defined by the engine, its 1.14d size (`iblis_bss_<VA>`), and
  every name in it points into it (ChatDlg's `gaNewGames`, `gatReplyEntries` and `gaGames` share one block, as in
  1.14d);
- a string literal or float constant of Codex's source (`??_C@...`, `__real@42c80000`) is defined from its symbol.

Functions likewise: where a reference's definition can't be found by name, the name the map gives the address and
the engine defines is used, through the usual check (0x0042F530 is the compiler's default-constructor closure
`??_FUnicode@@QAEXXZ`, which Codex's source calls `NPCMENU_ClearUnicode` and `UnicodeChar::UnicodeChar`).

Names Codex's map places but no declaration gives an address (a reference from code Codex's link drops) take the
map's address; a placeholder name carries its own (`gwValue_0077905C`). Compiler-generated helpers bind across the
two compilers' decorations (`??_H`, the vector constructor iterator, takes `int` in 2005 and `size_t` now). The game
links `wintrust` (1.14d imports WinVerifyTrust from it).

A reference still unbound after all of that, made only by Codex's emit helpers, by functions Codex's link leaves out
of 1.14d's image (its map lists them `<absolute>`), or by functions nothing refers to (no object asks for them, their
file names them once: dead in 1.14d too), binds to the trap. That covers the two calling-interface refusals:
`SCMD_ShowPopUpText` and `sub_005776E0` are called by nothing.

**Measured, earlier** on a tree synced from Codex lane14/data-2 + addr-2 (+ two address markers of addr-3, Storm.h and
Unknown_0045FB80.cpp), with #63/#64's lists: **unresolved 7, defined twice 4** (from 299 and 203 this morning).
Left: the two documented calling-interface refusals; `SubTileConvertPixels24To8` (declared with other struct types
than its definition); two destructors CelCmp's copy of a Storm container calls that nothing defines;
`sub_006C9B7C_SetLastSocketError`, a WS2_32 import by ordinal that Codex's map names only by Codex's own name; and
MainMenus.cpp's `gControl`, which no file defines. The four duplicates are Codex's.

**Measured** on a tree synced from Codex lane14/link-1 (main #562 + addr-2, addr-3, link-1), with #64's lists:
**unresolved 0, defined twice 0: Game.exe links**, no linker warnings.

## Copies of one function (x86/tools/comdat_any.py)

Iblis Codex keeps some functions in more than one file: a copy compiled next to its call sites so their code comes
out as 1.14d's did. Codex's byte-exact build places only the one at the function's address; an ordinary link sees
two definitions of one name (LNK2005). `x86/tools/dup_report.py` compares the engine-compiled code of every copy
(llvm-objdump, jump targets and object-local labels taken out, relocations compared by the symbol they name) and
writes `x86/cmake/comdat_any.txt`; before each library (and the program) is archived or linked, `x86/tools/comdat_any.py`
applies it:

- **identical copies** are one function, as in 1.14d: their COMDAT sections are marked select-any, and the linker
  keeps one;
- **copies that differ** from the one Codex places (Codex's `build/units.json` names the unit that verifies each
  function) are dropped in the other files: the copy's symbol becomes local, and a new external reference of the
  same name takes over every relocation that pointed at it, so the file's calls bind to the real definition by
  name. (A placeholder constructor's stub body in one file no longer stands in for the real one.)

Copies that differ with no copy Codex places (Codex's emit helpers, which nothing calls; D2Hell's two classes under
one placeholder name; Fog's `ERRORMANAGER_VisitModule` copies, each compiled for its file) are **local**: every copy
but one becomes local to its object (`local SOURCE SYMBOL`), so each file keeps calling its own, as it was compiled
to. Duplicate data is fixed in Codex. `--merge` keeps the lines other tools write (static_export's). The list is regenerated after
each sync from a link without it, like the aliases. Needs Python 3 at build time (CMake warns if it isn't found).

Measured on Codex lane14/dup-2 (Codex's own duplicate-data fixes, on abi-1..3, addr-1, dup-1), with the alias check
of PR #62: 184 symbols defined more than once by code: 142 with identical copies (folded), 42 with copies that differ,
38 of them with the copy Codex places (found by decorated name in units.json, or by the address names.csv gives the
name; 47 copies dropped). **Defined twice 203 → 6**; unresolved 299 (unchanged by the drops: every dropped copy's
references found the definition). The 6 left: D2Hell's `D2ListStrc` constructor (one placeholder type for two
classes), Fog's three `ERRORMANAGER_VisitModule` copies, two emit helpers (`sub_M106_Emit_0051DC70`,
`sub_M117_Emit_0050F150`), none of which Codex places. (`Unicode::isWhitespace` and `SEED_RollRandomNumber` were
third copies, which a link reports only once the first two are settled: `dup_report.py --merge` adds them; with them,
**defined twice 203 → 4**.)

## Statics of one 1.14d object (x86/tools/static_export.py)

Some 1.14d objects had file-local (static) globals and functions that every function of the object used. Codex
splits a few of those objects into pieces (`inv.cpp`, `inv_0048BC10.cpp`, `CharSel.cpp`, `CharSel_0042E600.cpp`, ...)
so each piece compiles as 1.14d's code did, and a piece names its object's statics as externals. The byte-exact build
places the pieces into one image by address. An ordinary link sees an undefined external (`renamed_definition`), and
where a piece keeps its own static copy, two separate variables where 1.14d had one: an inventory hover flag set in
one piece and read in another would never change. Removing `static` in Codex changes the 2005 compiler's code for the
home file (measured: 9 of 13 units flip), so the link does it. `x86/tools/static_export.py` writes two more kinds of line
for `x86/cmake/comdat_any.txt`:

- `export SOURCE SYMBOL`: the home object's static definition becomes external;
- `drop SOURCE SYMBOL` (as for functions, now also for a static): another piece's own copy becomes a reference to
  the exported one, so all pieces share one variable or function, as 1.14d's object did.

The home is the copy Codex places at the address (`build/units.json`, by name or names.csv address), else the piece
without an address suffix. Measured on a tree synced from Codex lane14/data-1: 27 statics exported, 13 copies dropped;
**unresolved 303 → 227** (renamed_definition 44 → 15, with data-1's literals unsourced_data 128 → 85), no new
duplicates. Codex lane14/data-2 takes the rest of renamed_definition except 7: `SubTileConvertPixels24To8` and
`NPCMENU_ClearUnicode` (declared with other types than their definitions), `GrowListArray` (a placeholder struct for
Storm's hash-table template), and Ignorelist's three RTTI type-name strings (as literals, Codex's borrowed data rises).

A static that a file names under another name (link_report's placeholder and different_identifier: CharSel.cpp's
`gpCurrentCharEntry`, which another piece calls `gpCharEntry_00779DC0`) is exported the same way, so the alias check
of #62/#65 can bind the other name to it: 21 more exports and drops.

`comdat_any.py` also applies `x86/cmake/link_retarget.txt` (written by #65's `link_aliases.py`): `SYMBOL TARGET OFFSET`
points every reference to SYMBOL at TARGET+OFFSET, for a name that is a place inside a global (1.14d's
`gnGlobal_007BCA34` is a field of `gtTradePage2Grid`), which `/alternatename` can't express. The undefined symbol
is renamed to the target and the offset added to each relocation's in-place addend.

## Totals

| Category | References | Symbols |
|---|---:|---:|
| import | 0 | 0 |
| runtime_library | 2 | 1 |
| type_disagreement | 637 | 509 |
| different_identifier | 88 | 69 |
| placeholder | 476 | 361 |
| renamed_definition | 21 | 21 |
| interior | 6 | 6 |
| unsourced_data | 95 | 83 |
| no_address | 33 | 29 |
| duplicate_data | 0 | 0 |
| local_copy | 0 | 0 |
| **total** | 1358 | 1077 |

## By module (references)

| Module | import | crt | type | ident | plchld | renamed | inter | unsrc | noaddr | dup | copy | total |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| D2Client | 0 | 0 | 255 | 15 | 208 | 6 | 0 | 21 | 15 | 0 | 0 | 520 |
| D2Game | 0 | 2 | 173 | 26 | 51 | 1 | 0 | 3 | 1 | 0 | 0 | 257 |
| D2Common | 0 | 0 | 60 | 8 | 16 | 4 | 0 | 12 | 2 | 0 | 0 | 102 |
| D2Direct3D | 0 | 0 | 26 | 20 | 39 | 2 | 0 | 6 | 2 | 0 | 0 | 95 |
| D2Launch | 0 | 0 | 17 | 3 | 50 | 3 | 4 | 2 | 1 | 0 | 0 | 80 |
| D2Multi | 0 | 0 | 15 | 1 | 38 | 0 | 2 | 6 | 0 | 0 | 0 | 62 |
| Fog | 0 | 0 | 12 | 0 | 4 | 3 | 0 | 30 | 5 | 0 | 0 | 54 |
| D2Win | 0 | 0 | 27 | 2 | 18 | 0 | 0 | 0 | 0 | 0 | 0 | 47 |
| D2CMP | 0 | 0 | 18 | 2 | 4 | 1 | 0 | 4 | 4 | 0 | 0 | 33 |
| D2Hell | 0 | 0 | 4 | 1 | 15 | 0 | 0 | 3 | 0 | 0 | 0 | 23 |
| D2BNClient | 0 | 0 | 11 | 3 | 5 | 0 | 0 | 2 | 1 | 0 | 0 | 22 |
| D2Gdi | 0 | 0 | 4 | 0 | 12 | 0 | 0 | 0 | 0 | 0 | 0 | 16 |
| Storm | 0 | 0 | 1 | 6 | 1 | 1 | 0 | 3 | 2 | 0 | 0 | 14 |
| D2Glide | 0 | 0 | 4 | 0 | 6 | 0 | 0 | 0 | 0 | 0 | 0 | 10 |
| D2MCPClient | 0 | 0 | 4 | 0 | 1 | 0 | 0 | 2 | 0 | 0 | 0 | 7 |
| D2Sound | 0 | 0 | 2 | 0 | 2 | 0 | 0 | 1 | 0 | 0 | 0 | 5 |
| D2DDraw | 0 | 0 | 1 | 0 | 3 | 0 | 0 | 0 | 0 | 0 | 0 | 4 |
| D2Lang | 0 | 0 | 0 | 1 | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 3 |
| D2Gfx | 0 | 0 | 2 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 3 |
| Main | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |

## Examples, per category

**runtime_library** (1 symbols)

- `exit` at 0x00681E09, in Source/D2Game/UNIT/SUnitDmg.cpp
- `exit` at 0x00681E09, in Source/D2Game/Ai/AiThink.cpp

**type_disagreement** (80 symbols)

- `ACT2Q1_OnRadamentCreated` at 0x005991B0 -> `ACT2Q1_OnRadamentCreated`, in Source/D2Game/Quests/QUESTS.CPP
- `ACT2Q5_OnSummonerCreated` at 0x0059C3B0 -> `ACT2Q5_OnSummonerCreated`, in Source/D2Game/Quests/QUESTS.CPP
- `ACT3Q4_UnitIterate_UpdateCurrentQuestState` at 0x005BA290 -> `ACT3Q4_UnitIterate_UpdateCurrentQuestState`, in Source/D2Game/Quests/a3q4.cpp
- `ACT3Q6_SetObjectModes` at 0x005BCFD0 -> `ACT3Q6_SetObjectModes`, in Source/D2Game/Quests/QUESTS.CPP
- `ACT5Q3_RemoveNihlathakFromTown` at 0x00589540 -> `ACT5Q3_RemoveNihlathakFromTown`, in Source/D2Game/Quests/QUESTS.CPP
- `ACT5Q4_OnNihlathakActivated` at 0x0058BC40 -> `ACT5Q4_OnNihlathakActivated`, in Source/D2Game/Ai/AiThink4.cpp
- `ANIMIMAGE_Destroy` at 0x00500300 -> `ANIMIMAGE_Destroy`, in Source/D2Win/Src/D2WinMain.cpp
- `BNDOWNLOAD_DecodeCDKey` at 0x00522AE0 -> `BNDOWNLOAD_DecodeCDKey`, in Source/D2BNClient/BnSend.cpp

**different_identifier** (84 symbols)

- `UnicodeChar::UnicodeChar` at 0x0042F530 -> `NPCMENU_ClearUnicode`, in Source/D2Lang/Unknown_00527090.cpp
- `UnicodeChar::UnicodeChar` at 0x0042F530 -> `NPCMENU_ClearUnicode`, in Source/D2Win/Src/D2WinEditBox.cpp
- `D2Object00610D30Strc::~D2Object00610D30Strc` at 0x00610AA0 -> `D2CommonIgnoreListStrc::~IgnoreList`, in Source/D2Common/Chat/Ignorelist.cpp
- `AIGENERAL_GetAiControlFromUnit` at 0x00541860 -> `__declspec`, in Source/D2Game/Unknown_005D1080.cpp
- `AIGENERAL_GetAiControlFromUnit` at 0x00541860 -> `__declspec`, in Source/D2Game/SKILLS/SkillSor.cpp
- `AIGENERAL_GetAiControlFromUnit` at 0x00541860 -> `__declspec`, in Source/D2Game/SKILLS/SkillItem.cpp
- `AIGENERAL_GetAiControlFromUnit` at 0x00541860 -> `__declspec`, in Source/D2Game/Ai/AiThink4.cpp
- `AIGENERAL_GetCurrentAiCommandFromUnit` at 0x0058EE80 -> `__declspec`, in Source/D2Game/Unknown_005EFB80.cpp

**placeholder** (140 symbols)

- `WardenModule::~WardenModule` at 0x004E06A0 -> `sub_004E06A0_FreeModules`, in Source/D2Client/WARDEN/WardenClient.cpp
- `WardenModule::~WardenModule` at 0x004E06A0 -> `sub_004E06A0_FreeModules`, in Source/D2Client/Unknown_004DF1C0.cpp
- `D2COMMON_10254_Return0` at 0x0063BE30 -> `sub_0063BE30_Return`, in Source/D2Game/ITEMS/ItemMode.cpp
- `FOG_SOCKET_WSACleanup` at 0x0040D8D0 -> `sub_0040D8D0`, in Source/Fog/Src/ErrorManager.cpp
- `distfix` at 0x006D0B00 -> `distfix_006D0B00`, in Source/Storm/zlib/inflate.c
- `gCharacterClass` at 0x0074C5C8 -> `gCharacterClass_0074C5C8`, in Source/D2Hell/Unknown_006C9A38.cpp
- `gDSPROPSETID_EAX20_ListenerProperties_006DE460` at 0x006DE460 -> `gtEaxListener20PropertySet`, in Source/D2Sound/Unknown_00513BC0.cpp
- `gDSPROPSETID_EAX_ReverbProperties_006DE480` at 0x006DE480 -> `gtEaxListener10PropertySet`, in Source/D2Sound/Unknown_00513BC0.cpp

**renamed_definition** (61 symbols)

- `BigAdd` at 0x00422300 -> `BigAdd`, in Source/Storm/SOURCE/SBig_00425350.cpp
- `EDITBOX_UpdateVisibleChars` at 0x004FE7C0 -> `EDITBOX_UpdateVisibleChars`, in Source/D2Win/Src/D2WinEditBox.cpp
- `ERRORMANAGER_FindCodeView` at 0x00404900 -> `ERRORMANAGER_FindCodeView`, in Source/Fog/Unknown_00404AB0.cpp
- `ERRORMANAGER_GetDebugDirectory` at 0x004047D0 -> `ERRORMANAGER_GetDebugDirectory`, in Source/Fog/Unknown_00404AB0.cpp
- `ERRORMANAGER_GetImageKind` at 0x00404730 -> `ERRORMANAGER_GetImageKind`, in Source/Fog/Unknown_00404AB0.cpp
- `ERRORMANAGER_IsDosHeaderValid` at 0x00404760 -> `ERRORMANAGER_IsDosHeaderValid`, in Source/Fog/Unknown_00404AB0.cpp
- `ERRORMANAGER_ReadNb10` at 0x00404F80 -> `ERRORMANAGER_ReadNb10`, in Source/Fog/Unknown_004049A0.cpp
- `ERRORMANAGER_ReadNb10` at 0x00404F80 -> `ERRORMANAGER_ReadNb10`, in Source/Fog/Unknown_004047D0.cpp

**interior** (6 symbols)

- `gdwBitMask5` at 0x006CE27C -> `gdwBitMasks+0x14`, in Source/D2Launch/Src/CharSel.cpp
- `gdwBitMask7` at 0x006CE284 -> `gdwBitMasks+0x1C`, in Source/D2Multi/Src/ComCallback.cpp
- `gdwTitleMaskA` at 0x006CE280 -> `gdwBitMasks+0x18`, in Source/D2Multi/Src/ComCallback.cpp
- `gnFlagClear0` at 0x006CE2F8 -> `gdwInvBitMasks+0x10`, in Source/D2Launch/Src/CharSel.cpp
- `gnFlagClear1` at 0x006CE2FC -> `gdwInvBitMasks+0x14`, in Source/D2Launch/Src/CharSel.cpp
- `gnFlagSet0_006CE278` at 0x006CE278 -> `gdwBitMasks+0x10`, in Source/D2Launch/Src/CharSel.cpp

**unsourced_data** (399 symbols)

- `gAvailableMemory` at 0x0096F4D0, in Source/D2Direct3D/Src/d3dCore.cpp
- `gBufferCopies` at 0x00970E80, in Source/D2Direct3D/Src/d3dCore.cpp
- `gCmpPool` at 0x0088CAE0, in Source/D2CMP/SRC/SpriteCache.cpp
- `gCmpPool` at 0x0088CAE0, in Source/D2CMP/SRC/CelCmp.cpp
- `gCmpTilePool` at 0x0088DB20, in Source/D2CMP/SRC/SpriteCache.cpp
- `gCmpTilePool` at 0x0088DB20, in Source/D2CMP/SRC/CelCmp.cpp
- `gIndexStrips` at 0x009716B0, in Source/D2Direct3D/Unknown_006B7530.cpp
- `gLargeBudget` at 0x007C90E0, in Source/D2Direct3D/Src/d3dCore.cpp

**no_address** (148 symbols)

- `ListBoxWrapper::ListBoxWrapper`, in Source/D2Client/UI/text.cpp
- `ListBoxWrapper::ListBoxWrapper`, in Source/D2Client/UI/npcmenu_004B5C60.cpp
- `UnicodeChar::UnicodeChar`, in Source/D2Launch/Unknown_0043B7A0.cpp
- `UnicodeChar::UnicodeChar`, in Source/D2Multi/Src/ChatDlg.cpp
- `D2SGameDataStrc::~D2SGameDataStrc`, in Source/D2CMP/SRC/CelCmp.cpp
- `D2StormGameArrayStrc::~D2StormGameArrayStrc`, in Source/D2CMP/SRC/CelCmp.cpp
- `WardenModule::~WardenModule`, in Source/D2CMP/SRC/CelCmp.cpp
- `WardenModule::~WardenModule`, in Source/D2Client/GAME/Game.cpp

**duplicate_data** (79 symbols)

- `gpfnMcpMotdCallback`, in Source/D2Client/CORE/WINMAIN.CPP, Source/D2Client/Unknown_0044B400.cpp, Source/D2Client/Unknown_0044BA20.cpp, Source/D2M
- `gGameListLock`, in Source/D2Game/GAME/Clients.cpp, Source/D2Game/GAME/Game.cpp, Source/D2Game/OBJECTS/objrgn.cpp
- `gaStateStack`, in Source/D2Client/CORE/WINMAIN.CPP, Source/D2Client/GAME/Game.cpp, Source/D2Client/GAME/Game_0044B7B0.cpp
- `gbQuestDebug`, in Source/D2Game/MONSTER/MonsterRegion.cpp, Source/D2Game/OBJECTS/objrgn.cpp, Source/D2Game/Quests/QUESTS.CPP
- `gdwGlobal_00882D14`, in Source/D2Game/GAME/Clients.cpp, Source/D2Game/GAME/Game.cpp, Source/D2Game/OBJECTS/objrgn.cpp
- `gdwLastClientsUpdateTick`, in Source/D2Game/GAME/Clients.cpp, Source/D2Game/GAME/Game.cpp, Source/D2Game/OBJECTS/objrgn.cpp
- `gdwPlayerPos`, in Source/D2Game/GAME/Clients.cpp, Source/D2Game/GAME/Game.cpp, Source/D2Game/OBJECTS/objrgn.cpp
- `gnAct`, in Source/D2Game/GAME/Clients.cpp, Source/D2Game/GAME/Game.cpp, Source/D2Game/OBJECTS/objrgn.cpp

**local_copy** (317 symbols)

- `ACT3Q7_StatusFilterCallback`, in Source/D2Game/Quests/a2q0.cpp, Source/D2Game/Quests/a2q7.cpp, Source/D2Game/Quests/a2q8.cpp, Source/D2Game/Quests/a3q0.c
- `sub_M106_Emit_0051DC70`, in Source/Bnclient/Unknown_00520DC0.cpp, Source/Bnclient/Unknown_00527BE0.cpp, Source/D2BNClient/BnDownload.cpp, Source/D2B
- `ACT3Q5_Callback10_PlayerLeavesGame`, in Source/D2Game/Quests/a2q1.cpp, Source/D2Game/Quests/a2q2.cpp, Source/D2Game/Quests/a2q4.cpp, Source/D2Game/Quests/a2q5.c
- `ERRORMANAGER_UnlockSymbols`, in Source/Fog/Unknown_00401010.cpp, Source/Fog/Unknown_00401DF0.cpp, Source/Fog/Unknown_00402280.cpp, Source/Fog/Unknown_00
- `D2ChatStormListCStrc::D2ChatStormListCStrc`, in Source/D2Client/GAME/Game.cpp, Source/D2Common/Chat/Ignorelist.cpp, Source/Storm/SOURCE/SERR.CPP, Source/Storm/SOURCE/SE
- `D2Storm4167B0Strc::~D2Storm4167B0Strc`, in Source/D2CMP/SRC/CelCmp.cpp, Source/D2Client/GAME/Game.cpp, Source/D2Common/DRLG/Preset.cpp, Source/D2Game/GAME/Game.cpp
- `D2Storm4168F0Strc::~D2Storm4168F0Strc`, in Source/D2CMP/SRC/CelCmp.cpp, Source/D2Client/GAME/Game.cpp, Source/D2Common/DRLG/Preset.cpp, Source/D2Game/GAME/Game.cpp
- `DRLGPRESET_GetLinkRawNext`, in Source/D2Client/GAME/Game.cpp, Source/D2Common/DRLG/Preset.cpp, Source/D2Common/Unknown_00650D70.cpp, Source/D2Game/GAME


## 1.14d's data order (x86/cmake/link_layout.txt)

Some of the game's code reads past one global into the next, as 1.14d's compiler laid them out: a table indexed
from its middle (Outdoors.cpp's `gaBorderIndices[nA + 3 * nB]` reads the four entries before it, Codex's
`gData_006F0FC0`), a record list that runs into its neighbour. An ordinary link puts globals in its own order, so
such a read finds something else: the drlg replay crashed on Act I's Cold Plains with a preset index from the
wrong bytes. So the engine lays its data out in 1.14d's order:

- every global is compiled into a section of its own (`/Gw`);
- `comdat_any.py` names each global's section after its 1.14d address, read from Codex's map
  (`x86/cmake/link_layout.txt`, written by #65's `link_aliases.py`): `.rdata$d2006F0FC0`, `.data$d2...`, `.bss$d2...`;
  the linker sorts a section's `$` parts by name, so the globals come out in 1.14d's order, each next to its 1.14d
  neighbour;
- the program links with `/OPT:NOREF /OPT:NOICF`: no global is dropped for having no reference (`gData_006F0FC0`
  is only ever read through its neighbour) and none is folded into an identical one.

With it the drlg replay is identical to 1.14d (docs/REPLAY.md).
