# Iblis 64

The raw 64-bit port of Diablo II 1.14d: the game code reconstructed in
[Iblis-Codex](https://github.com/CaptainLegbreak/Iblis-Codex), built for x64 with nothing added. Same game, same
rules, same results as stock 1.14d, as a 64-bit program.

This repository holds two builds of the same game source:

| Build | Where | What it is |
|---|---|---|
| **64-bit build** | `x64/`, `-A x64` | The game for x64: Source/ plus the patch layer in `x64/patches/`, with the crash fixes the move to 64 bits needed, native resolutions, and no mod code. |
| 32-bit 1:1 port | `x86/build.cmake`, `-A Win32` | Source/ unpatched as a 32-bit Game.exe, 1:1 with stock 1.14d. The reference; it also builds the replay oracle. |

## Download and play

Get `Game64.exe` from [Releases](https://github.com/CaptainLegbreak/Iblis-64/releases), copy it into your Diablo II
folder (the one with the stock `Game.exe` and the `.mpq` files; it replaces nothing) and double-click it. You need
your own Diablo II: Lord of Destruction 1.14d install; nothing from Blizzard is included.

- No shortcut or switches are needed: it starts fullscreen at your desktop's size.
- It is DPI aware, so Windows display scaling (125%, 150%) doesn't hide your native resolution: 2560x1440 and the
  other sizes your screen supports are all in Video Options.
- Its resolution is kept apart from stock 1.14d's (registry value `Iblis Resolution Mode`), so running the stock
  `Game.exe` doesn't change it. Characters are the normal 1.14d saves, shared with the stock game.
- Battle.net doesn't work (its anti-cheat can't run in a 64-bit program); multiplayer is untested. The exe isn't
  signed, so Windows may ask you to confirm the first time ("More info", then "Run anyway").

## Playing at your screen's size

By default the game presents through SDL 3: fullscreen at the desktop's size, drawn 600 rows tall at the desktop's
shape and scaled up to fill the screen, so the HUD, panels and view keep 1.14d's share of the screen at every size
(`-w` for a window). Switches change that, on the command line or one per line in `IblisEngine.ini` next to
`Game.exe` (docs/ENGINE_SETTINGS.md):

| Switches | What you get |
|---|---|
| (none), or `-sdl -hud` | Fullscreen, the game scaled to fill the screen with the HUD at 1.14d's proportions. The side panels keep 1.14d's ornate 800×600 frame, each half at its own screen edge with the world showing between them, as Resurrected lays its panels out. |
| `-hudlayer` | As above, with the world drawn at the screen's full resolution under the scaled HUD (docs/ENGINE_HUD_LAYER.md). |
| `-res 1920x1080` | That size drawn 1:1: more of the world in view, panels at the screen's edges (docs/ENGINE_RESOLUTION.md). |
| `-nosdl` (or `-d3d`, `-3dfx`, `-opengl`) | 1.14d's own renderers, as stock (800×600; `-3dfx` at the chosen size, docs/ENGINE_GLIDE.md). |

Video Options' Resolution entry then steps through the sizes that fit the desktop. These change only how the game is
drawn and shown; the replay cases (game behaviour) stay identical to stock 1.14d. The replay oracle (`tools/oracle`,
built with the 32-bit port) runs the replay cases on the player's own stock Game.exe so both builds have stock's
outputs to match.

[Iblis-Engine](https://github.com/CaptainLegbreak/Iblis-Engine), the engine the Iblis mods run on (platform layer,
new renderer, resolutions, options, mod support), is based on this repository and pulls from it.

## Rules

- **Gameplay is 1.14d's.** Every replay case must give the same output as stock 1.14d. A difference is a bug.
- **No Blizzard data in the repository.** No game files, art, sound, video, MPQ or CASC contents, RSA keys. The
  game reads the player's own install at run time (1.14d's MPQs; optionally D2R's CASC store).
- **Codex stays strictly the 1.14d source reconstruction.** Nothing 64-bit goes into it. This repository holds a
  synced, untouched copy of Codex's source and, on top of it, the 64-bit port's changes as a patch layer.

See [docs/PLAN.md](docs/PLAN.md) for the steps. Building and the state of the x64 link: [docs/X64_LINK.md](docs/X64_LINK.md); running:
[docs/X64_RUN.md](docs/X64_RUN.md); the 32-bit port: [docs/PORT_LINK.md](docs/PORT_LINK.md) and
[docs/PORT_RUN.md](docs/PORT_RUN.md); the replay tests: [docs/X64_REPLAY.md](docs/X64_REPLAY.md) (the cases:
[docs/REPLAY.md](docs/REPLAY.md)).

`engine/platform/` holds the platform layer those switches use (SDL 3 presentation, the settings file); it is
modern code built with its own options, and SDL 3 is fetched and built at configure time.

## Source

`Source/` is Iblis-Codex's game source as `tools/codex_sync.py` writes it (initialised data rendered into the
files, Codex build markers dropped); `tools/CODEX_SYNC` names the Codex commit. To update:
`python3 tools/codex_sync.py PATH_TO_CODEX_CHECKOUT`. Don't edit `Source/` by hand.

The 64-bit changes are the ordered patches in `x64/patches/` (see [docs/X64_PATCHES.md](docs/X64_PATCHES.md)).
`python3 tools/x64_apply.py` copies `Source/` to `x64/tree/Source` and applies them; the 64-bit build compiles
`x64/tree`. After a sync, a patch that no longer applies is fixed in place: edit `x64/tree`, then
`python3 tools/x64_apply.py --refresh NNNN-name.patch`.

## Licence

GPLv3. See [LICENSE](LICENSE). Third-party notices: NOTICE-D2MOO.txt, NOTICE-IBLIS-CODEX.txt
(the Codex version synced, MIT at that commit), NOTICE-ZLIB.txt.
