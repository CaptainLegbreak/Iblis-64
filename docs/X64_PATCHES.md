# The 64-bit patch layer

Iblis-Codex stays strictly the 1.14d source reconstruction (the owner's ruling, Dec 1 2026). Everything the 64-bit
build needs changed in the game source lives here, as ordered patches over the synced `Source/`:

    python3 tools/x64_apply.py          # Source/ + x64/patches/*.patch -> x64/tree/Source (never committed)

| Patch | What it does |
|---|---|
| 0001-size-t | `size_t` and the C runtime / `operator new` sizes through `D2_SIZE_T` (`unsigned int` unless defined; x64 defines `unsigned __int64`). 358 files. |
| 0002-unicode-strncmp | `Unicode::strncmp`'s count as `D2_SIZE_T` too. |
| 0003-layout-checks | Every 32-bit size/offset check ends in `D2_LAYOUT_CHECK_FAIL` (`-1` unless defined). 47 files. Since 0013 the x64 build no longer defines it: these checks are hard again. |
| 0004-asm-x64 | The 14 inline-assembly sites and the 2 naked atomics get `#ifdef _WIN64` versions (intrinsics, C++). |
| 0005-storm | Storm: list sentinels, SEvt subtypes, file requests, handles and string ends at pointer width; the heap signature holds a slot in a table under `_WIN64`. |
| 0006-ui | D2Multi, D2Win, D2Launch, D2MCPClient: control-table callbacks, string and handle parameters at pointer width. |
| 0007-game | D2Client, D2Game, D2Common: the missile init callback family, widget and dialog callbacks, units passed as `int`; Warden loading fails under `_WIN64` (its modules are 32-bit code). |
| 0008-platform | D2Net, D2Hell, D2Lang, D2Gfx, Main, D2BNClient and the renderers; the Battle.net socket in a `D2_LONGPTR` exchanged 64 bits wide. |
| 0009-fog | Fog's pool links and crash reports (AMD64 context, gs-based TEB, RtlCaptureStackBackTrace, dbghelp's "64" API); D2CMP's handles, DCC results and the old cel-file converter. |
| 0010-address-casts | The initialised data's function addresses through `D2_UINTPTR` (629 sites), handles of -1 as `(T)(D2_INTPTR)-1`. |
| 0011-runtime | The engine's runtime header (`Source/Runtime/runtime2005.h`) with `D2_SIZE_T` counts. |
| 0012-last-pointers | Storm's hash list (`stplhash.h`) and D2Game's hash list at pointer width; D2Client's unit-event argument array and its argument structs as `D2_INTPTR`; the skill function that returned a pointer as its flag returns `!= 0` under `_WIN64`; the logical room's index grid keeps a creation number per cell under `_WIN64` instead of a pointer. 11 files. |
| 0013-layout-classes | The layout checks in three classes (below): 464 checks on structures that only live in memory move to `D2_CHECK_MEM_*` / `D2_MEM_LAYOUT_CHECK_FAIL`; the file images the x64 loaders don't convert yet move to `D2_CHECK_IMAGE_*` / `D2_IMAGE_LAYOUT_CHECK_FAIL` (and the DC6 frame and file headers get the image checks they lacked). Every other check stays hard on x64. 101 files. |
| 0014-bin-tables | `DATATBLS_CompileTxt` under `_WIN64`: LvlSub and Sets are compiled, written and read in their 1.14d image (0x15C, 0x128), then widened run by run into x64 records; the .bin buffer keeps its 4-byte count prefix so `DATATBLS_UnloadBin` is unchanged. Their size checks become memory checks; the image field offsets get hard checks. |
| 0015-dc6 | DC6 cel files under `_WIN64`: `CelFileNormalize` rebuilds the file with an 8-byte frame-pointer table and the frames after it byte for byte; `D2CelStrc` keeps the frame header's layout, with the block pointer's 4 bytes at 0x18 holding a handle (`CelBlockGet`/`CelBlockRegister`/`CelBlockRelease`, a table in CelCmp.cpp), so the sprite cache's in-place DC6 frames work unchanged; `CelFileSerialize` writes the 1.14d image (4-byte offsets). All block-pointer uses go through `D2_CEL_BLOCK`, `D2_CEL_SET_BLOCK`, `D2_CEL_CLEAR_BLOCK`. The DC6 frame and header checks are hard. |
| 0016-dt1-cof | DT1 tile libraries and the COF pack under `_WIN64`. `TileProjectNormalizeHeaders` rebuilds the 0x114-byte header and 0x60-byte tile headers as x64 records; `D2CMPGetTileHeadersSize` gives the file's size; `D2CMPTileValidate` reads a tile's blocks after room for the 0x18-byte x64 block headers and widens the file's 0x14-byte ones in place. The whole-file DT1 tools `TileProjectNormalize` and `TileProjectSerialize` (exports no game code calls) assert on x64 rather than read or write x64 records. `GFX_LoadHashedFile` builds the COF pack's entries apart from the pack (data left in place, hashed in the same order). The file-field offsets get hard checks. |
| 0017-alternatenames | The game source's 94 `/alternatename` pragmas (x86 names) get x64 names under `_WIN64` (`tools/x64_pragmas.py`; 6 name nothing on x64 and are left). |
| 0018-x64-declarations | What the x64 link's call check found (docs/X64_LINK.md): caller declarations given the definition's widths, `int` globals that hold pointers made pointer-wide, pointer-returning `int` functions made `D2_INTPTR`, inline forwarders where x86 placed arguments by register and x64 by position, and one `memset` over a run of globals split. 83 files. |
| 0019-storm-heap | Storm's small-block heap (`SMEM.CPP`) under `_WIN64`: a free block's next link and the heap's nine free-list heads are 4-byte offsets from the heap (`SMEMLINK`, `SMEM_BLOCK_AT`, `SMEM_LINK_TO`), since a block's link shares its 4 bytes with the block's data; the heap header's size comes from the x64 structure (the name after `szFile`, rounded to 8) instead of 1.14d's 0x63. |
| 0020-fog-pools | Fog's pool blocks (`ErrorManager.cpp`): a new block's counters and links are cleared from `nUsed` to the end of `pNext`, which on x64 takes in the 4 padding bytes after `nUsed` (the summed `sizeof`s left the top half of `pNext` unset). |
| 0021-celdraw-tables | The sprite drawers' table pointers: `CelDraw` argument 10, `CelDrawEx` arguments 9, 10 and 13, and the `CELDRAWFN` table entries are `D2_INTPTR`, and the GDI and DirectDraw callers keep the blend table from `GDICORE_GetSetting` / `DDCORE_GetDrawModePalette` at that width. 9 files. |
| 0022-win32-msg | The Win32 records the modules declare for themselves, at x64's size where Windows writes them: `D2WinMsgStrc` and `tagMSG` (GetMessage and PeekMessage write 48 bytes; the 28-byte records overran the stack when a message was waiting) and `D2SystemInfoStrc`'s processor mask (`DWORD_PTR`). |
| 0023-message-widths | Window-message parameters at pointer width (`D2_UINTPTR` wParam, `D2_INTPTR`/`D2_LONGPTR` lParam and result): the game's window procedures (`D2Win_MAINWINDOW_WndProc`, D2Client's `SCMD_WindowProc`, Storm's `DispatcherWindowProc`), their `WNDPROC` typedefs and the window class, the modules' `DefWindowProcA` and `SendMessageA` declarations, D2Direct3D's own `WPARAM`/`LPARAM`/`LRESULT`, Storm's `SMsgDispatchMessage` and its `SMSGHANDLER_PARAMS`. Messages that carry pointers (`WM_NCCREATE`, `WM_CREATE`, `WM_GETMINMAXINFO`, ...) reached `DefWindowProcA` cut to 32 bits. 16 files; `x64/link/link_layout.txt` takes the two window-procedure globals' new names. |
| 0024 (removed) | Was the weapon-class table at 255 entries; Codex has it at 255 since lane 1's x64-findings-1. |
| 0025-shared-record-views | Records two modules or Windows read through different declarations, at one x64 layout: D2CMP's sprite view of a DCC frame (`D2SpritePixelsStrc` = `D2DccFrameStrc`), the three `OVERLAPPED` mirrors (`ULONG_PTR` Internal fields), and Fog's async load descriptor (`AsyncDataLoadFileCallback` = D2CMP's `D2CmpLoadDescStrc`, whose callback wrote its size over the event slot). Offsets checked on both sides. |
| 0026-pointer-slots | Values x86 kept in 4-byte slots: D2Hell's string callback stored after the 16-byte list link; arguments read by address (`FOG_AddLinkCode`'s code, the DbgHelp size out-pointer, D2Hell's three message formatters' 8-byte variadic slots); the sprite cache's record key (`D2_UINTPTR`); and two generated data tables read as pointer arrays, given x64 records: the client's launch states (two empty 8-byte slots first) and the cursor table `gaPanelAnim` (`tools/x64_blob.py`). |
| 0027-generated-blobs | The rest of the generated data blobs read as records with pointers, given typed x64 definitions by `tools/x64_blob.py` (the original blob kept for x86 under `#ifndef _WIN64`): the client's UI, mini-panel, help, mouse, chat and dialog handler tables, the chat dialog's control templates, the aux level entries, key-config buttons, panel cels and cursor animations, and D2Game's skill event callbacks. |
| 0028-in-game | What stood between OK on the character screen and walking in the Rogue Encampment. Windows mirrors: `MEMORYSTATUS` (`SIZE_T` fields; the low-memory check exited) and Fog's system-info record assembled from its four globals. Storm-template views at the compiler's x64 layout: `D2GameDataTableStrc` (= `TSExportTableSync<SGAMEDATA,…>`, 184 bytes, lock at 144) and `SGAMEDATA`'s x64 size (0x3898 = `D2GameStrc`). Blocks x86 cleared as one range of separate globals, cleared by name (the client state at 0x7A0480, which wiped `gpClientConfig`). Allocations and clears sized by 1.14d constants, now `D2_X86_SIZE(T, n)` (`sizeof(T)` on x64): stat lists, units, monster data, outdoor info and its vertices, unit packet lists, quest data, the char entry, the D3D lock, renderer info, text boxes, tasks, text nodes, client packet lists, sounds, async event slots, NPC menu, config, data arrays, inactive lists and the row controls. Local partial views of shared records at x64 offsets, with checks: DrlgWarp's level, room, tile data and DRLG views, the quest file's game and monster views, D2Sound's roster and client views, the client's tile-record view (`D2GridUnitStrc`) and the floor view's grid-light twin (its seed slot is a pointer). Pointer values that crossed `int` declarations: `GFX_GetNodeValue` (a union's pointer, not its low half), `SPELLSEL_GetSkillIconCel`, `PLRSKILLS_SetStateStat`, `CelDrawShadow`'s shadow table; the client-notify and launch function tables' unused slots are pointer-wide. |
| 0029 (removed) | Was the argument order of the row-limited cel draws; Codex reads the row count into a const before the call since lane 1's x64-findings-3. |
| 0030-replay-cases | What the replay cases found (docs/X64_REPLAY.md): the NPC record read by 1.14d byte offsets in `SUNITPROXY_FreeNpcControl`; `CLIENTS_SetGameData`, handed the game as a client record, writes the game's fields by name (its client offsets fell on the difficulty); two `__fastcall` declarations of `__stdcall` functions with two extra leading arguments (`D2GAME_SAVE_SerializeItem`, `MISSMODE_FillDamageParams`) forward the real arguments; the spinner's click method forwards to `EDITBOX_HandleSpinnerPress`, and its record view takes the class's x64 layout. |
| 0031-alias-widths | The link-alias pairs where a pointer crossed an `int` declaration (docs/X64_ALIASES.md): the automap move's room, the client missile's room, the client unit event's callback and its unit argument, the realm character-creation name, and the sound channel lookup's return, all `D2_INTPTR`. The other 50 pairs were reviewed and need nothing. |
| 0032-record-views | Partial views of records the file doesn't own, at x64 offsets with checks (docs/X64_VIEWS.md): ItemMode's game, unit and path views (expansion inventory grids), character selection's view of the config, Storm's option string (pointer-wide) and the two views of it, the client's view of the com interface, and the shadow warrior's AI views of its tick and AI records. |
| 0033-cross-build | What step 7's cross-build play found (docs/X64_CROSS.md). Windows mirrors: winsock's `fd_set` (pointer-wide `SOCKET`s), the completion port's `ULONG_PTR` key and `HANDLE`, QServer's bucket lock (`CRITICAL_SECTION`, 0x28 bytes) and the IOCP record offsets. The roster groups' clear, sized by x86's 8 bytes. Addresses defined twice, one variable on x86 and two on x64, joined into one object (19, found by tools/x64_shared.py), among them the save-chunk size (the x64 game never wrote its save) and the inventory's hover and button state. Records that run into the next global: the Esc menu's split option headers (every item drew on one line), the item tables' five field globals, and the dialog handlers' two key codes (Esc). QServer's shutdown walks its freed messages by their own next field. |
| 0034-precise-direction | D2Common's `PATH_ComputeDirectionFromPreciseCoords` (0x0064FE10) reads each X argument and the Y after it as one `D2FP32_16`, as they lie together in x86's argument area. x64's argument slots are 8 bytes apart, so the Y was the X slot's undefined upper half: a wrong facing, or a read far past `gaTanToDirectionTable` (a crash on Shift-attacking in town). Under `_WIN64` the pairs are built from the arguments. |
| 0035-skill-args-width | The unit event's 7 argument slots are pointer-wide on x64 (`D2UnitEventArgsStrc`, `D2UnitTargetStrc`, `D2MonCommandStrc`), but the skill code read them through `D2ClientSkillArgsStrc` and `D2SkillRefStrc` with `int` fields, and Player.cpp built two of the blocks as `int[7]`. A skill aimed at a place read its X and Y from the skill owner's slot (every attack faced one way), and one aimed at a unit read the wrong unit. Under `_WIN64` both views and both arrays are pointer-wide. |
| 0036-dsound-desc-size | DirectSound's buffer description (`DSBUFFERDESC1`) holds a format pointer, so it is 24 bytes on x64. D2Sound (the primary buffer, the EAX buffer, every sample buffer) and Storm's stream player wrote 1.14d's `dwSize` of 20, and DirectSound refused every buffer (`DSERR_INVALIDPARAM`): no sound at all. Under `_WIN64` `dwSize` is `sizeof` the record. |
| 0037-anim-descriptors | D2Launch's animation descriptors (the class screen's seven characters and the main menu's two logo flames, `gData_00708A00`..`00708C80`) are 1.14d's bytes: each entry a cel-file handle and packed bytes for the second handle, the draw mode and the speed. D2Win reads them as `D2AnimatedImageDescriptor` with pointer-wide handles, so on x64 a class entry's second handle was its zero and draw mode together (0x0000000500000000), and the class screen crashed. Under `_WIN64` each table is the five entries typed, with the bytes after the last table kept. |
| 0038-shared-tabs | Two more addresses that are one variable on x86 and two on x64, missed by tools/x64_shared.py because inv.cpp defines them as `extern "C" { int x; }` (the tool now reads that form): `gRequest` (0x007BCC0C), the store's request to pick its first page, set in inv.cpp and read in inv_0048DD90.cpp, so on x64 a store opened with no page tab selected and drew no tabs; and `gbTradeFlag` (0x007BCE28). Joined as 0033 joins the others. |
| 0039-waypoint-cel | The waypoint panel's file (text_0049C9C0.cpp) declares its own `D2GfxDataStrc`, x86's layout with the cel file at 0x34. On x64 the shared struct has a pointer-wide `szName`, which moves the cel file to 0x40, so the panel passed its background in a field D2CMP doesn't read. D2CMP then took the panel for a unit sprite with no file and crashed in `GfxHashGetDirectionKey` (every waypoint, every time). Under `_WIN64` the file uses the shared struct. |
| 0040-wndproc-crash | A fault in the game's window procedure (key and mouse handling) never reached Fog's crash handler on x64: Windows calls the procedure from a kernel callback, and a 64-bit process dies there without the unhandled-exception filter, so a crash on a key press left no BlizzardError report. 32-bit 1.14d under WOW64 reached the handler. Under `_WIN64` the registered procedure is a guard that runs the game's in `__try` and passes a fault to the installed filter. |
| 0041-item-palette | `GFX_DrawItemCel` kept the item's color palette (`ITEMS_GetColor`, a pointer) in an `int`, so on x64 every recolored item (dyed armor, many store items) was drawn through a truncated pointer and crashed in `CelDrawRleShift`. It's `D2_INTPTR` now. And Fog's `D2CrashHandlerInfoStrc`, which the crash handler reads as `D2CrashInputStrc`, had an `int` where that struct has `pFrames`. On x64 the handler then read its exception pointers from the wrong place and crashed itself, so faults wrote no BlizzardError report. That field is pointer-wide under `_WIN64`. |

Every macro defaults to the 2005 type (`int`, `unsigned int`, `long`, `unsigned long`), so the patched tree still
means the same on 32 bits; the x64 build defines them 64 bits wide:

    /DD2_SIZE_T="unsigned __int64" /DD2_INTPTR=__int64 /DD2_UINTPTR="unsigned __int64" /DD2_LONGPTR=__int64
    /DD2_ULONGPTR="unsigned __int64" /DD2_MEM_LAYOUT_CHECK_FAIL=1

(`D2_IMAGE_LAYOUT_CHECK_FAIL` was defined too until 0016 converted the last file image; no check is in that class now,
so a new one fails the x64 build until its loader is converted.)

## Layout checks on x64 (step 2)

The 1.14d layouts that leave the process stay fixed on x64: packets, saves, and the files the game reads and
writes. Since 0013 a check is in one of three classes:

| Class | Fails with | On x64 |
|---|---|---|
| hard: `D2_CHECK_SIZE` / `D2_CHECK_OFFSET`, `typedef char …[… ? 1 : D2_LAYOUT_CHECK_FAIL]` | `D2_LAYOUT_CHECK_FAIL` | always checked. Every packet, save, `.bin`-loaded record without pointers, string-table, font, COF, animdata, key-config and DCC header check is here, and all of them hold on x64. A new check is hard unless it is put in another class. |
| memory: `D2_CHECK_MEM_*` | `D2_MEM_LAYOUT_CHECK_FAIL` | switched off: the structure never leaves the process (units, rooms, UI controls, caches, vtables), so pointer-wide members may move it. 464 checks. |
| file image, not converted yet: `D2_CHECK_IMAGE_*` | `D2_IMAGE_LAYOUT_CHECK_FAIL` | for a file format whose x64 loader has not landed. Empty since 0016 (x64 no longer defines the switch); a converted format's in-memory record is a memory check and the file fields it shares with the image get hard checks. |

The file images x64 converts on load (each read raw from the file and given pointers in place in 1.14d):

| Format | Structures | Loader |
|---|---|---|
| `.bin` tables (done, 0014) | `D2LvlSubTxt` (0x15C; a file pointer and 10 grids from 0x50), `D2SetsTxt` (0x128; 6 set-item pointers at 0x110) | `DATATBLS_CompileTxt` |
| DT1 tile libraries (done, 0016) | `D2TileLibraryHeaderStrc`, `D2TileLibraryEntryStrc` (0x60), `D2GlideTileStrc` (0x14) | `TileProjectNormalizeHeaders`, `D2CMPTileValidate` |
| DC6 cel files (done, 0015) | `D2CelFileStrc` (frame offsets at 0x18), `D2CelStrc` (block pointer kept at 0x18) | `CelFileNormalize`; the sprite cache's DC6 frames |
| COF pack (done, 0016) | `D2HashedFileEntryStrc` (0x18-byte entry headers with a next pointer and a data pointer) | `GFX_LoadHashedFile` |

Found by compiling every unit with each failing check turned into a warning (so no unit stops at 100 errors):
470 failing sites in 368 structures, then by reading every place a game file is read into memory (35 files) for
structures cast over the bytes. Packets and saves hold no pointers; the only packet-named failure,
`D2PacketDataStrc`, is D2Game's outgoing queue node (its 512 data bytes are what is sent).

Patches 0001–0009 were first written and verified in Codex branches (each kept the 2005 build byte-identical,
0 NOT_ALL_EQUAL, no audit, name-count or link-debt rise); with the ruling they moved here, re-based onto this
repository's sync (initialised data in the files, build markers dropped).

## Measured (pass 10)

`tools/x64_measure.py --root x64/tree` with the defines above, MSVC 14.44 x64, on Source/ synced to Codex
3cdf1e54d: **514 of 514 files compile**. Pointer truncations 1,295 → 37 and widenings 825 → 14, every one of them
a 32-bit layout check (passing on x64 by the switch) or a value measured to be an integer carried in a pointer
(client ids, hash keys, socket handles).

One site is left as it is, with its reason: `Preset.cpp` reads `D2DrlgMapStrc::pMapGrid` back as a grid pointer
from an `int` flag (`(D2DrlgGridStrc*)nMapFlags`). Nothing in the source writes `pVertices` or `pMapGrid`, so the
value is always 0 and the cast loses nothing.

Step 1 (the last pointer sites) is done with this pass. Step 2 keeps the save and packet layouts fixed.
