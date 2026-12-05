# The first x64 run

The x64 Game.exe (built as in docs/X64_LINK.md) runs in windowed GDI mode (`-w`) under Wine from the 1.14d main
menu into a single-player game in the Rogue Encampment ("How far it gets" below), with every MPQ loaded. Movies play in the D3D
renderer (docs/X64_VIDEO.md); `-w` is GDI, which has no movie path in 1.14d.

    tools/x64_run.sh GAMEDIR SECONDS

`GAMEDIR` is a folder with the user's own 1.14d MPQs (or links to them). With only the base MPQs the game
exits after loading; it needs d2char, d2music, d2speech, d2video, d2xtalk, d2xvideo and d2xmusic as well. The
script logs every exception (`WINEDEBUG=+seh`) and takes a screenshot of the virtual display.

## Faults found on the way, and their patches

| Where | What | Patch |
|---|---|---|
| Storm `SMEM.CPP`, the small-block allocator | A free block's next link (a pointer) shares 4 bytes with the block's data, and the header size was 1.14d's constant 0x63, so the heap header was overrun. | 0019-storm-heap |
| Fog `ERRORMANAGER_PoolAlloc` | A new pool block's links were cleared by summed field sizes, missing the padding x64 puts after `nUsed`; the top half of `pNext` was heap garbage (`0x2_00000000`). | 0020-fog-pools |
| D2CMP `CelDrawRleBlend` | The blend table reached the drawer through `int` arguments and an `int` local, cut to 32 bits. | 0021-celdraw-tables |
| D2Launch `MAINMENUS_FlushInput` (the intro's input flush) | `PeekMessageA` wrote x64's 48-byte `MSG` into the 28-byte `D2WinMsgStrc`, overwriting the return address, when a message was waiting. | 0022-win32-msg |
| user32, under the game's window procedures | `DefWindowProcA` got `WM_NCCREATE`'s `CREATESTRUCT` pointer (and others) cut to 32 bits. | 0023-message-widths |
| D2Win `CreateComposite` (the class screen) | The weapon-class table, one entry short, overwrote the composite list head. | 0024 (now in Codex) |
| D2CMP `CodecEncodeSprite` | Its view of the DCC frame read the pixel pointer at x86's offset. | 0025 |
| Fog `ASYNCDATA_Finish` | `OVERLAPPED` mirrors with 32-bit fields; D2CMP's load descriptor, longer on x64 than Fog's copy of it, wrote its size over the event slot. | 0025 |
| D2Hell `Unlink`, then the error reporter | The string callback was stored at +8, inside the x64 list link. | 0026 |
| D2Common `DATATBLS_LoadGambleTxt` halt | `FOG_AddLinkCode` read its code from the stack after its first argument, so the items linker held garbage codes. | 0026 |
| D2CMP `GfxHashRemove` | The sprite cache passed its record to the release callback through a 32-bit key. | 0026 |
| D2Client launch states, `CURSOR_InitCursor` | Generated data read as pointer tables kept x86's 4-byte slots. | 0026 |
| D2Client UI and chat handlers, D2Game skill callbacks | The remaining generated pointer tables (the audit below). | 0027 |
| D2Client `SKILLS_InitGfxCaches` exit | `MEMORYSTATUS` read with 32-bit fields: the game saw too little memory and exited. | 0028 |
| D2Game `sSrvSendGameInit` | The game table's lock and hash mask were read at x86 offsets of the Storm template; `SGAMEDATA` was smaller than `D2GameStrc`, so its clear overran. | 0028 |
| D2Client `CHAT_HandleBnetChatMessage` | `gpClientConfig` was 0: `GAME_InitGameState` cleared x86's 0x80-byte block of client globals, which on x64 holds other globals. | 0028 |
| D2Common `STATLIST_GetStatWithChildLists` | Stat lists were allocated with 1.14d's 0x3C bytes; the next allocation overlapped them. | 0028 |
| D2Common `DRLGWARP_GetLevelEntryRoom` | DrlgWarp's own view of the level read the tile list at x86 offsets: no entry room. | 0028 |
| D2Client `GFXUTIL_ResolveUnitCelContext` | A unit's gfx entry came back through the `int` half of a union. | 0028 |
| D2Client floor drawing | The floor view is also read as a grid-light record whose seed slot was 4 bytes; the tile-record view read flags at x86 offsets. | 0028 |
| D2CMP `CelGetHandle`, `CelDrawRleShadow` | The skill icon cel file and the shadow table crossed `int` declarations. | 0028 |
| Chat log | Every frame printed an empty `<BattleNet>:` line: the client's view of the Battle.net function table had 4-byte unused slots, so it called the wrong function. | 0028 |
| Life and mana globes drawn empty | The row-limited cel draw passed the draw-mode lookup's scratch value as the row count: argument order (x86 pushes right to left). | 0029 (now in Codex) |
| Crash attacking in place (Shift) in town, in `PATH_GetDirectionVector` | `PATH_ComputeDirectionFromPreciseCoords` read its arguments as two adjacent pairs, which they are only on x86's stack. | 0034 |
| Every attack faces one way; attacking a monster crashes | The skill code's views of the unit event's argument slots were 4-byte where the slots are 8. | 0035 |
| No sound at all | Every DirectSound buffer was refused: its description's `dwSize` was x86's 20, where x64's record is 24. | 0036 |
| Crash opening Create New Character (`ANIMIMAGE_Draw`) | The class screen's animation descriptors were 1.14d's packed bytes, read with pointer-wide handles. | 0037 |
| A store's page tabs (Armor, Weapons, Misc) missing | The store's request to pick its first page was two variables on x64: set in one file, read from another's copy. | 0038 |
| Crash on clicking a waypoint (`GfxHashGetDirectionKey`) | The waypoint panel used its own x86 copy of the cel struct, so its background went in the wrong field and was drawn as a unit with no sprite file. | 0039 |
| Crash opening a store with a recolored item (`CelDrawRleShift`), and no BlizzardError report for any crash | The item's palette pointer was kept in an `int`; the crash handler's input struct had an `int` where the reader has a pointer. | 0041 |

The run at the menu shows one exception, a debug print (`DBG_PRINTEXCEPTION_C`), and no faults in the game's code.
Until 0023, Wine also reported handled faults inside user32 for `WM_NCCREATE` and similar messages: the game's
window procedures took `wParam` and `lParam` as 32-bit integers, which cut the pointers those messages carry. With
0023 there are none.

## How far it gets

`tools/x64_drive.py GAMEDIR STEP...` plays clicks and keys into the windowed game (XTEST) and takes screenshots. With
0001–0029: main menu → Single Player → character selection → OK → the Rogue Encampment, drawn (floor, walls, units,
shadows, rain, the control panel and its globes) and playable: a click walks the barbarian. The run logs no fault.
Stock 1.14d run the same way (same MPQs, same save, `-w`) draws the same control panel, globes and skill icons; the
town's layout differs between the two runs only because each game rolls its own seed.

What is still wrong or unchecked there:

- **Link aliases with an `int` on one side and a pointer on the other** are reviewed (docs/X64_ALIASES.md). The 10
  where a pointer really crossed the `int` were fixed in 0028, 0030 and 0031. The other 50 carry integers, are never
  read, or (Warden) can't run on x64.
- **Local partial views** (`char unk0x..[N]` then a field) of shared records are reviewed (docs/X64_VIEWS.md,
  `tools/x64_views.py`): the ones with a twin in `Include/` were fixed in 0028 and 0030, the others in 0032; the
  Battle.net-only views wait until Battle.net is looked at.
- Smacker is still a stub (docs/X64_VIDEO.md).

**Generated data blobs** (`struct d2data_<ADDR>_t gData_<ADDR>`, 1.14d's bytes in x86 order read through typed
`/alternatename` views): 119 have typed views; 52 hold pointers. The ones read as records with pointers are now typed
x64 definitions (0026, 0027); the rest were already typed, are pure pointer arrays, or hold no pointers.
`python3 tools/x64_blob.py VIEW[:COUNT]...` converts one more.

## Direct3D (`-d3d`)

Under Wine on Xvfb, DirectDraw lists only the X screen's own size, so 1.14d's renderer finds none of the 640x480 and
800x600 modes it needs ("Couldn't find any valid display modes"). Run it in Wine's virtual desktop instead, which lists
the usual modes. Set `HKCU\Software\Wine\Explorer` `Desktop` = `Default`, and `HKCU\Software\Wine\Explorer\Desktops`
`Default` = the screen size. The game then draws at 800x600 in the desktop's top-left corner. x64/patches/0051 makes
it run: the menus, the intro movies, the town, panels, and Perspective on and off in Video Options.

On real 64-bit Windows, `-d3d` stops at "Failed to get D3D interface" (0x80004002). Windows ships the DirectX 6/7
Direct3D that 1.14d uses only for 32-bit programs.

## Glide (`-3dfx`)

x64/patches/0052 loads a 64-bit Glide from `Iblis64\glide3x.dll` next to the exe. On Windows that is dgVoodoo2's
`3Dfx\x64\Glide3x.dll` (dgVoodoo2's own `dgVoodoo.conf` sets its options; `3DfxWatermark = false` hides its logo).
Under Wine, dgVoodoo2's D3D11 output faults inside Wine's d3d11 (a dgVoodoo test program does the same), so the check
here uses `x64/glide/test/glide3x_stub.cpp`. That is a 64-bit Glide that draws nothing and counts what it is given.
With it, the menus, the intro, a single-player game, panels and walking run without a fault. In town it receives about
1,000 draw calls a frame, plus texture downloads.
