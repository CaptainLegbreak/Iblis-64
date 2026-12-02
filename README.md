# Iblis 64

The raw 64-bit port of Diablo II 1.14d: the game code reconstructed in
[Iblis-Codex](https://github.com/CaptainLegbreak/Iblis-Codex), built for x64 with nothing added. Same game, same
rules, same results as stock 1.14d, as a 64-bit program.

It is one of three separate builds:

| Build | Repository | What it is |
|---|---|---|
| 32-bit port | Iblis-Engine | 1.14d's code as a 32-bit Game.exe, 1:1 with stock. The reference. |
| **Raw 64-bit port** | **Iblis-64** (this) | The same game code for x64, nothing added. |
| Iblis Engine | (its own, later) | The engine the Iblis mods run on: platform layer, new renderer, options, mod support. |

None of them waits on or can break another. They share the game source (from Codex, through a sync tool) and the
replay tests' expected outputs from stock 1.14d.

## Rules

- **Gameplay is 1.14d's.** Every replay case must give the same output as stock 1.14d. A difference is a bug.
- **No Blizzard data in the repository.** No game files, art, sound, video, MPQ or CASC contents, RSA keys. The
  game reads the player's own install at run time (1.14d's MPQs; optionally D2R's CASC store).
- **Codex stays strictly the 1.14d source reconstruction.** Nothing 64-bit goes into it. This repository holds a
  synced, untouched copy of Codex's source and, on top of it, the 64-bit port's changes as a patch layer.

See [docs/PLAN.md](docs/PLAN.md) for the steps. Building and the state of the x64 link: [docs/X64_LINK.md](docs/X64_LINK.md).

## Source

`Source/` is Iblis-Codex's game source as `tools/codex_sync.py` writes it (initialised data rendered into the
files, Codex build markers dropped); `tools/CODEX_SYNC` names the Codex commit. To update:
`python3 tools/codex_sync.py PATH_TO_CODEX_CHECKOUT`. Don't edit `Source/` by hand.

The 64-bit changes are the ordered patches in `x64/patches/` (see [docs/X64_PATCHES.md](docs/X64_PATCHES.md)).
`python3 tools/x64_apply.py` copies `Source/` to `x64/tree/Source` and applies them; the 64-bit build compiles
`x64/tree`. After a sync, a patch that no longer applies is fixed in place: edit `x64/tree`, then
`python3 tools/x64_apply.py --refresh NNNN-name.patch`.

## Licence

GPLv3, as Iblis-Engine. See [LICENSE](LICENSE). Third-party notices: NOTICE-D2MOO.txt, NOTICE-IBLIS-CODEX.txt
(the Codex version synced, MIT at that commit), NOTICE-ZLIB.txt.
