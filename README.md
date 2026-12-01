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
- **Game-code fixes go into Codex**, under Codex's rules (its 2005 build stays byte-identical). This repository
  holds only a synced copy of Codex's source plus what a 64-bit build needs around it.

See [docs/PLAN.md](docs/PLAN.md) for the steps.

## Source

`Source/` is Iblis-Codex's game source as `tools/codex_sync.py` writes it (initialised data rendered into the
files, Codex build markers dropped); `tools/CODEX_SYNC` names the Codex commit. To update:
`python3 tools/codex_sync.py PATH_TO_CODEX_CHECKOUT`. Don't edit `Source/` by hand.

## Licence

GPLv3, as Iblis-Engine. See [LICENSE](LICENSE). Third-party notices: NOTICE-D2MOO.txt, NOTICE-IBLIS-CODEX.txt
(the Codex version synced, MIT at that commit), NOTICE-ZLIB.txt.
