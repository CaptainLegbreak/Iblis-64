# The first x64 run

The x64 Game.exe (built as in docs/X64_LINK.md) reaches the 1.14d main menu in windowed GDI mode (`-w`) under
Wine, with every MPQ loaded and the menu's sprites, fonts and blended buttons drawn. Movies play in the D3D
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
| D2Win `CreateComposite` (the class screen) | The weapon-class table, one entry short, overwrote the composite list head. | 0024 |
| D2CMP `CodecEncodeSprite` | Its view of the DCC frame read the pixel pointer at x86's offset. | 0025 |
| Fog `ASYNCDATA_Finish` | `OVERLAPPED` mirrors with 32-bit fields; D2CMP's load descriptor, longer on x64 than Fog's copy of it, wrote its size over the event slot. | 0025 |
| D2Hell `Unlink`, then the error reporter | The string callback was stored at +8, inside the x64 list link. | 0026 |
| D2Common `DATATBLS_LoadGambleTxt` halt | `FOG_AddLinkCode` read its code from the stack after its first argument, so the items linker held garbage codes. | 0026 |
| D2CMP `GfxHashRemove` | The sprite cache passed its record to the release callback through a 32-bit key. | 0026 |
| D2Client launch states, `CURSOR_InitCursor` | Generated data read as pointer tables kept x86's 4-byte slots. | 0026 |

The run at the menu shows one exception, a debug print (`DBG_PRINTEXCEPTION_C`), and no faults in the game's code.
Until 0023, Wine also reported handled faults inside user32 for `WM_NCCREATE` and similar messages: the game's
window procedures took `wParam` and `lParam` as 32-bit integers, which cut the pointers those messages carry. With
0023 there are none.

## How far it gets

`tools/x64_drive.py GAMEDIR STEP...` plays clicks and keys into the windowed game (XTEST) and takes screenshots. With
0001–0026: main menu → Single Player → character selection (the saves load and draw) → OK → the client loads its
data tables and starts `GAME_RunGameSession` (cursor, handlers, the local game), then the session's message loop
ends and the program exits cleanly, with no fault and no halt. That exit is the next thing to find.

One class of fault is not finished: **generated data blobs** (`struct d2data_<ADDR>_t gData_<ADDR>`), 1.14d's bytes in
x86 order, which typed declarations read through `/alternatename`. Where the type holds pointers, x64's 8-byte
pointers no longer line up with the blob's 4-byte slots. 61 blobs mix byte runs and pointers; two are converted
(0026). `tools/x64_blob.py` re-lays one as typed x64 records; an audit should list every blob whose aliased type has
pointer members and convert them all.
