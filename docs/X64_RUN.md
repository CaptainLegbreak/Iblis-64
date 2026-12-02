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

The run at the menu shows one exception, a debug print (`DBG_PRINTEXCEPTION_C`), and no faults in the game's code.
Until 0023, Wine also reported handled faults inside user32 for `WM_NCCREATE` and similar messages: the game's
window procedures took `wParam` and `lParam` as 32-bit integers, which cut the pointers those messages carry. With
0023 there are none, and a click on Single Player reaches the character-class screen.
