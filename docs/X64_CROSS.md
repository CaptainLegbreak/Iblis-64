# Saves and multiplayer across builds (step 7)

The x64 build and stock 1.14d play together over TCP/IP in both directions, and each loads the other's saves.
Patch 0033 holds the fixes; this page says how it was run and what each fix is.

## Running two games

`tools/x64_pair.py` runs two games side by side under Wine, each on its own Xvfb display, and takes commands
from a FIFO:

    python3 tools/x64_pair.py A_DIR A_EXE B_DIR B_EXE &
    echo "A click:512,512" > /tmp/pair.fifo      # A|B click:X,Y / key:NAME / type:TEXT / wait:S, shot:NAME, quit

- Game A runs on `:77` with the default Wine prefix, game B on `:78` with `WINEPREFIX_B` (default `~/.wine2`).
  1.14d allows only one copy per machine ("Only one copy of Diablo II may run at a time"), so the second game
  needs its own prefix.
- Shots go to `/tmp/pair_A_NAME.png` and `/tmp/pair_B_NAME.png`, and each game's Wine log to `/tmp/pair_A.log`
  and `/tmp/pair_B.log`.
- `ARGS_A` and `ARGS_B` add game arguments. `DBG_A=1` (or `DBG_B=1`) runs that game under winedbg, because
  1.14d refuses an attach.
- The game directories hold the user's own 1.14d install. Nothing from them is committed.

Menu path (1024×768): Other Multiplayer (512,512), TCP/IP (512,428). The host clicks Host Game (512,284), its
character, then OK (802,652). The joiner clicks Join Game (512,342), OK on the address dialog (580,420), then
OK on character select. `p` opens the party screen; Esc then (512,357) is Save and Exit.

## What was checked

| Run | Result |
|---|---|
| Stock host, x64 client | Both in the Rogue Encampment; each party screen lists the other; both save on exit. |
| x64 host, stock client | The same. |
| Single player, x64 → stock → x64 → stock | Each build loads the save the other wrote, plays it and writes it again. |
| Replays | All 14 cases identical with stock 1.14d, so save bytes didn't move. |

## What was wrong

**Windows ABI mirrors.** The source writes some Windows records out by hand with their x86 sizes.
- `D2FdSetStrc` is winsock's `fd_set`, whose `SOCKET`s are pointer-wide on x64. The x64 client's `select` failed
  with an invalid handle and sat at "Please Wait".
- The completion-port declarations take a `ULONG_PTR` key and a `HANDLE` (`INVALID_HANDLE_VALUE` is -1 at
  pointer width).
- QServer's per-bucket client lock, `D2QLockStrc`, is a `CRITICAL_SECTION` (0x18 bytes on x86, 0x28 on x64). With
  the x86 stride, removing a client locked the wrong bucket and the host's accept thread deadlocked.
- The IOCP code finds a client from its overlapped records at offsets 0x44 and 0x5C, and its write node's header
  is 16 bytes on x64. These now use the field offsets.

**Clears sized by x86 layouts.** The roster groups are cleared with `memset(pGroup, 0, 8)`: `wPartyId` plus
`pFirst` on x86. On x64, `pFirst` starts at 0x08, so it was never cleared and kept heap garbage, and the host crashed
sorting the roster when a player joined.

**One x86 address, two x64 objects.** The x86 link places each global at its 1.14d address. Some addresses are
defined in two files (a static here, a global there) or under two names, and on x86 they are one variable. On x64
each file had its own copy. `tools/x64_shared.py` finds them; 19 such addresses have two or more copies in use,
and each is now one object on x64. The rest are named in other files but unused there. The ones play showed:
- `gnSaveBufferSize`: the save-chunk handler counted into its own copy and the writer saw 0, so the x64 game never
  wrote its character on exit.
- The inventory's hover item, mouse position, hover-in-grid flag and its three cel archives are split between
  `inv.cpp` and `inv_0048DD90.cpp`; the trade, stash and cube button states are split three ways.
- The automap scale and offset are shared with `Object.cpp`.

**Records that run into the next global.** The same tool also lists struct globals whose x86 size reaches the next
global's address.
- The Esc menu's option headers are split: `{ 3 }` here, with the item height and offsets in the blob that follows.
  On x64 the height was 0 and every item drew on one line. The five split headers now hold their fields.
- On x86, `gpWeaponsTxt`, `gpArmorTxt`, `gpMiscTxt` and two counts are fields of `gItemDataTables`, which D2Game
  reads through `DATATBLS_GetItemDataTables()` to pick random armor, weapons and misc items. On x64 those names
  now refer to the fields.
- `gaDialogHandlers[0]` and `[1]`'s key codes are the ints `gnGlobal_007273F4` and `gnGlobal_00727400` (both 27,
  Esc). The x64 table had 0 there, so Esc didn't close dialogs and a rebound key was lost. The table holds 27, and
  the hotkey loader writes the table.

**One list, two record types.** QServer's `pFreeClients` and `pFreeMessages` share a slot. The list holds freed
messages, but shutdown walks it through `D2QClientStrc::pNextQueued`. Both next fields are at 0x5BC on x86;
on x64 they differ (0x5C0 and 0x608), and leaving a single-player game crashed in `FOG_ShutdownServer`. On x64 it
walks the messages by their own `pNext`.

## Left

- `BnDownload.cpp` allocates and clears its download record as 0x230 bytes. That is Battle.net only and goes with
  the Battle.net views.
- `x64_shared.py --layouts` needs an x86 class-layout dump (`cl /d1reportAllClassLayout`) to list overlays. After a
  sync, the overlay list should be the five option headers and `gItemDataTables`. A new entry, or an OPEN shared group, is a new case to fix.
