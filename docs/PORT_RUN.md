# Running the port (M1)

> The 32-bit 1:1 port, the x86 build of this repo (`x86/build.cmake`, configured with `-A Win32`). It moved here from Iblis-Engine on 2026-12-02, and "the engine" below means this 32-bit build.

M1 is the first Game.exe the ordinary toolchain links from Iblis Codex's source (docs/PORT_COMPILE.md,
docs/PORT_LINK.md). It is the 1.14d game, built by Visual Studio 2022 instead of 2005: no gameplay changes, no new
features. This checklist is how a build gets tried and what to report.

The engine ships no Blizzard data or art. The build runs from your own Diablo II 1.14d install.

## Setting up

1. Copy your Diablo II 1.14d folder somewhere new (keep your install untouched). It needs the files 1.14d itself
   uses: the `.mpq` archives (`d2data`, `d2exp`, `d2sfx`, `d2char`, `d2music`, `d2speech`, `d2video`, `Patch_D2`)
   and `binkw32.dll`, `ijl11.dll`, `SmackW32.dll`.
2. Put the M1 `Game.exe` in that copy, in place of the original. It must be the only `Game.exe` there, under that
   exact name: D2DX reads the version of the file called `Game.exe` in the folder, not of the exe that runs, so a
   stock `Game.exe` beside a renamed port makes D2DX take the port for 1.14d and patch it at 1.14d's code addresses
   (crashes at the first frame on every other start, black cinematics). With the port alone D2DX says "not
   supported"; click OK and it runs as a plain Glide wrapper, which is what the test wants.
3. Make a fresh `save` folder for the test (or back up yours): a test character should not touch real ones.

## Checklist

Tick each, or note where it stopped. Run windowed first (`Game.exe -w`), then full screen. Cinematics play only with a renderer that has them (`-3dfx`, or the default full-screen DirectDraw, or `-d3d`); `-w` alone is GDI, which skips every movie, as stock does.

| # | Check | 1.14d behaviour to compare against |
|---|-------|------------------------------------|
| 1 | The process starts; no error box | the intro or the title screen appears |
| 2 | Intro videos play, and Esc skips them | Blizzard/intro movies (`d2video.mpq`) |
| 3 | Title screen: menus respond, music plays | Single Player / Battle.net / Other Multiplayer / Exit |
| 4 | Video options: `-w`, full screen, 640×480 and 800×600 | same picture and speed in each |
| 5 | Single Player → create a character (each class preview animates) | class selection screen |
| 6 | Enter Act I (normal); walk around the Rogue Encampment | town, NPCs, sounds |
| 7 | Talk to an NPC; buy and sell an item | dialogue, trade screen |
| 8 | Leave town; fight in the Blood Moor; pick up drops and gold | combat, drops, sound effects |
| 9 | Open the inventory, skill tree, character screen, quest log, automap | panels and hotkeys |
| 10 | Use a waypoint and a town portal | level loads |
| 11 | Save and exit; load the character again | the character is as it was |
| 12 | Create an Expansion character of an expansion class (Assassin or Druid) and play a few minutes | expansion content (`d2exp.mpq`) |
| 13 | Other Multiplayer → Open Battle.net / TCP/IP: host a game, join from a second copy | game list, join, play together |
| 14 | Exit from the menu | the process ends cleanly |

## What to report

For anything that differs from 1.14d, or a crash:

- which check, and what you did just before;
- the error text, if a box appears (a screenshot helps);
- a crash with **exception code 0xC0000409** (shown by Windows or a debugger as "fast fail", code 7) is the engine's
  trap: code reached a function 1.14d never calls (docs/PORT_LINK.md, "emit-helper sinks"). Note what you were
  doing: that is a path to fix in Codex.
- `D2*.txt` / `*.log` files the game writes next to `Game.exe`.

## Build of each M1

Each M1 build is labelled with the Codex commit it was synced from and the engine PRs it includes, and the SHA-256
of its `Game.exe`, in the message that hands it over.
