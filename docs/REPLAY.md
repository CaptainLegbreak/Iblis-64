# Replay tests (M2)

> The 32-bit 1:1 port, the x86 build of this repo (`x86/build.cmake`, configured with `-A Win32`). It moved here from Iblis-Engine on 2026-12-02, was dropped on 2026-12-05 and restored on 2026-12-06 (the owner's calls); "the engine" below means this 32-bit build. The case code and the oracle live in `tools/oracle`, which the 64-bit replays share; `x86/tools/replay` holds the 32-bit runner.

How the engine proves it plays like 1.14d: the same inputs, run through stock 1.14d and through the engine, give
the same results. This is the design and the state of `x86/tools/replay/`, a developer tool. The engine never needs
it, and it needs neither Iblis Codex nor its tools at run time: only a developer's own 1.14d install.

## The two runners

Every test is a **case**: a function that takes fixed inputs (seeds, an act, a level, a script), calls the game's
own code, and writes what came out as text, one fact per line, in a canonical order. The same case runs twice:

- **The oracle**, `replay_oracle.exe`, runs the case against **stock 1.14d**. It maps the player's own `Game.exe`
  into its process (sections, relocations, imports from the DLLs next to it), without running the game's entry
  point, and calls the game's functions at their 1.14d addresses. The addresses, calling conventions and
  signatures are listed in `tools/oracle/entry_points.h`: facts about 1.14d (from Iblis Codex, copied once),
  not bytes of it. Nothing of Game.exe is stored.
- **The engine runner**, `replay_engine.exe`, runs the same case against the **engine's** code, calling the same
  functions by name.

`tools/replay/compare.py` diffs the two outputs. A case passes when they are identical.

Why in-process rather than driving the game: a test then needs no window, no input and no timing. It runs in a
second, it runs in CI on Windows (and under wine), and when it fails the first differing line points at the
function. Whole-game scenarios (a scripted save, a TCP/IP session) come later, on top of the same cases.

## What a case may touch

The game's code expects its process to be set up: the C runtime of Game.exe initialised (heap, locks, `_cinit`),
Fog's memory pools, Storm's archives, and the data tables. Cases are ordered by how much of that they need, and
each level of setup is one shared function on each side:

| Level | Setup on both sides | Cases |
|---|---|---|
| 0 | none | the random number generator |
| 1 | the game's C runtime and Fog (memory pools, the error handler) | string and bit-buffer helpers |
| 2 | Storm with the player's MPQs, D2Lang, the data tables (`DATATBLS_LoadAllTxts`) | table lookups, item and monster stats |
| 3 | a drlg act (`DUNGEON_AllocAct(act, seed, ...)`, 0x006194A0, as map tools do with 1.13c's D2Common) | map generation for a seed |
| 4 | a server game (`D2Game`) in single-player mode, no client | the drops of a seeded kill, a scripted save (`.d2s` bytes) |

## The cases, in order

1. **`rng` (level 0, passing).** For a list of low seeds, `SEED_InitLowSeed`, then a run
   of `SEED_RollRandomNumber` and of `SEED_RollLimitedRandomNumber` with several limits (powers of two and
   not, 0 and negative). Every drop, map and combat roll goes through these. Pure arithmetic: no setup at all,
   so it proves the runners themselves (mapping, calling conventions, 64-bit returns).
2. **`bitbuf` (level 0, passing).** The bit buffer every save, item and packet is written and read through
   (Fog's `BITMANIP_*`), over runs of 200 fields of 1 to 32 bits with byte alignments, one run written past its
   end; then reading back, signed reads, and `FOG_ComputeChecksum`, the `.d2s` checksum, over each buffer.
3. **`sfile` (level 1, oracle side passing).** Storm reading the player's archives through its own `SFile`
   functions: each archive's `(listfile)`, then the first 40 and every 25th file it lists, as name, size and
   CRC32. On the engine side this is the engine's Storm and its open PKWARE explode. The oracle reads the user's
   d2data.mpq (471 lines). The engine's Storm reads the listfile and the first six files identically, then stops:
   `GetCallerId` (SMEM.CPP) writes four globals no source defines (`gdwCallerId`, `gdwCallerWord`,
   `gnCallerLine`, `gszCallerFile`, 0x007768A8-0x007768B4: unsourced data, Codex lane 11), which the forced
   link leaves at address 0. It passes once those have definitions.
4. **`startup` (level 1, passing).** Game.exe's own C runtime started as at a stock start, then `rng` and
   `bitbuf` again: proves the level 1 setup.
5. **`crt` (level 1, passing with the engine's runtime replacements).** Every C runtime function the game calls,
   once through Game.exe's own 2005 libcmt and once through the engine's runtime, on the game's inputs and sweeps
   around them (`tools/oracle/crt_case.cpp`). docs/RUNTIME.md has the list, the results and what the engine does
   where they differed.
6. **`drlg` (level 3).** For each seed, each act and difficulty: allocate the act and its levels, initialise
   every level, and dump per level its id, size and position, its rooms (position, size, type, preset and file
   index) in a fixed order, and its exits. Map generation is where a wrong roll or a different
   evaluation order shows first.
7. **`drops` (level 4).** A server game on a fixed seed, a monster of a given class killed by a player of a given
   level and magic find: the item list (codes, qualities, affixes, sockets, the seeds of each item). Repeated
   for unique and champion monsters and for chests.
8. **`save` (level 4).** Create a character of each class, run a fixed script (move, pick up, equip, level up),
   save; compare the `.d2s` bytes, and load the stock save in the engine and save it again.

The roadmap's M2 check (map generation, drops, combat, saves) is these four, plus combat (a seeded hit table)
once `drops` stands.

## What is compared

Text, not memory: each case prints what the game computed (numbers, ids, codes) and never pointers, addresses
or uninitialised padding. A pointer field is printed as what it points at (a room as its position), or left out.
Where the original reads memory it doesn't own (a known 1.14d bug), the case says so and prints the result as the
original computes it: the engine must match the bug.

## Running

On Windows with the build configured with `-DIBLIS_REPLAY=ON`:

    replay_oracle.exe --game "C:\Games\Diablo II\Game.exe" --case rng > oracle.txt
    replay_engine.exe --case rng > engine.txt
    python tools\replay\compare.py oracle.txt engine.txt

Cases from level 2 up read the player's archives: pass each with `--mpq PATH` (d2data, d2exp, d2sfx, Patch_D2).

Under Linux the same with wine. The oracle checks that Game.exe is 1.14d (its size and a SHA-256) before it
maps it.

## Level 1 in the oracle

The oracle doesn't call the C runtime's init functions one by one: it runs Game.exe's own entry point, with
`WinMain` (0x004066E0) replaced in its in-memory copy by a jump to the case. The game's runtime starts exactly as
at a stock start (heap, locks, I/O, the static constructors of every module) and the case runs where the game
would begin. The case then leaves with `ExitProcess`, never returning into the game.

## The engine runner

`replay_engine` links the whole engine, as `Game.exe` links it: every module with `/WHOLEARCHIVE`, the game's
Main sources, the link aliases and the comdat lists (docs/PORT_LINK.md), `/OPT:NOREF /OPT:NOICF` so the data keeps
1.14d's order. It writes `replay_engine.map`; a case that crashes prints the faulting address and the frame chain
on stderr (`engine_crash.cpp`), to name the function with the map.

## State

Measured on a tree synced from Codex lane14/link-1 with Iblis-Engine #63–#65 (the engine links as a whole), MSVC
19.44 under wine, the user's 1.14d install (d2data, d2exp, d2sfx, Patch_D2):

| Case | Lines | Result |
|---|---|---|
| `rng` | 2,169 | identical |
| `bitbuf` | 1,993 | identical |
| `startup` | 4,163 | identical |
| `sfile` | 938 | identical (Storm's caller globals now have storage: #65's bss blocks) |
| `tables` | 1,094 | identical: the record counts, and lvlprest.txt record by record |
| `drlg` | 174,393 | **identical**: 3 difficulties × 5 acts × 8 seeds, every level initialised, every room's seed, position, size, type, flags and status |
| `sysinfo` | 2 | identical: Fog's system record as a game start reads it |
| `drops` | 11,578 | **identical**: 3 difficulties × 3 game seeds, 3 monsters each spawned at the Blood Moor's entrance, every 5th treasure class dropped from each (6,673 items: class, quality, level, seed, flags, affixes, graphics, every stat) |
| `save` | 1,416 | **identical**: a new character of each class, 3 difficulties × 2 game seeds (42 saves, all distinct), created as character creation creates it and written by `PLRSAVE2_CreateSaveFile`: every `.d2s` byte (958–981 bytes each: header, quests, waypoints, stats, skills, start items), with the last-played clock set to 0 and the checksum recomputed |
| `movement` | 3,332 | **identical**: a new player of each class spawned in the Rogue Encampment as a joining client is (2 game seeds), then a script of walk, run and Shift + left-click commands, each followed by server ticks: per tick the mode (town walk, run, town neutral: Shift stands the player still on the server, as in 1.14d), the 16.16 position and the path target. Per-tick server movement is 1.14d's; the Shift-walk animation the player sees is drawn by the client and isn't covered here |
| `combat` | 6,082 | **identical**: a new player of each class placed at the Blood Moor's entrance with a zombie, a fallen and a skeleton beside it (2 game seeds, all 42 monsters spawned); the player attacks with its left skill every 8 ticks while the monsters' AI fights back, up to 400 ticks: per tick the player's mode, life, experience and position and each monster's mode, life and position (attacks, hits, kills, experience, player deaths) |
| `skills` | 5,434 | **identical**: the combat scene with the right-button skill on the monster (packet 0x0D): Fire Bolt for the Sorceress, Raise Skeleton for the Necromancer (charstats.txt's start skills), the plain attack for the classes 1.14d gives none; per tick mana and the skill in hand as well (casts, mana spent, the skeleton fighting) |
| `roundtrip` | 465 | **identical**: a new player of each class fights a zombie at the Blood Moor's entrance for 160 ticks and is saved; a second game loads that save as a joining player's is loaded (`PLRSAVE_ReadSaveData`) and saves it again. Both saves byte for byte. In 1.14d itself save 2 differs from save 1 only where it must: the checksum, the map seed at 0xAB (the second game's) and the items' unit IDs (assigned again by the new game) |
| `state` | 13,904 | **identical**: the whole server game, tick by tick (F2's desync check in the replays). Two players at the Blood Moor's entrance with six monsters beside them (4 games: 2 game seeds, 8 classes; the Sorceress's Fire Bolt gives missiles), one attacking with its left skill and one casting its right, both walking or running somewhere new every 60 ticks, for 500 ticks. After each tick every unit (players, monsters, objects, missiles, items) is hashed from what the server keeps of it: class, GUID, mode, position, random seed, animation frame, owner, flags, base and full stats, item data. A unit's line is printed when it appears, changes or goes, and each tick's line holds the game's seed and all units' hash, so the first differing line names the tick and the unit |
| `crt` | 131,174 | identical but for 10 lines, none of them anything the game does (docs/RUNTIME.md) |
| `eax` | 791 | the values identical; what eax holds after the void calls differs (heap addresses), as expected: it records lane 12's question, not a game result |

`drlg` first crashed on Act I's Cold Plains: Outdoors.cpp reads its border table from the middle, into the global
before it, which an ordinary link places elsewhere. The engine now keeps 1.14d's data order (docs/PORT_LINK.md,
"1.14d's data order"), and the whole case is identical.

Level 4's setup (both runners): single player's local server (`SERVER_Initialize(1, 1)`), the game table and
`GAME_Initialize`, then per game `GAME_SetInitSeed` and `SrvCreateNewEmptyGame` as a realm server creates one, the
game locked and its first act allocated as the server allocates it; each game is freed after its case
(`SrvFreeGame`: the server holds only a few memory pools at once).

Next: the client's side of movement (the Shift-walk animation), and a stock-written save loaded and written again.
