# Iblis 64

The raw 64-bit port of Diablo II 1.14d: the game code reconstructed in
[Iblis-Codex](https://github.com/CaptainLegbreak/Iblis-Codex), built for x64 with nothing added. Same game, same
rules, same results as stock 1.14d, as a 64-bit program.

It builds one thing: the game for x64 (`-A x64`), Source/ plus the patch layer in `x64/patches/`, with the crash
fixes the move to 64 bits needed and no mod code. The only 32-bit program is the replay oracle (`tools/oracle`,
`-A Win32`), which runs the replay cases on the player's own stock Game.exe so the 64-bit build has stock's
outputs to match. (Until 2026-12-05 this repository also built a 32-bit 1:1 port; git history keeps it.)

[Iblis-Engine](https://github.com/CaptainLegbreak/Iblis-Engine), the engine the Iblis mods run on (platform layer,
new renderer, resolutions, options, mod support), is based on this repository and pulls from it.

## Rules

- **Gameplay is 1.14d's.** Every replay case must give the same output as stock 1.14d. A difference is a bug.
- **No Blizzard data in the repository.** No game files, art, sound, video, MPQ or CASC contents, RSA keys. The
  game reads the player's own install at run time (1.14d's MPQs; optionally D2R's CASC store).
- **Codex stays strictly the 1.14d source reconstruction.** Nothing 64-bit goes into it. This repository holds a
  synced, untouched copy of Codex's source and, on top of it, the 64-bit port's changes as a patch layer.

See [docs/PLAN.md](docs/PLAN.md) for the steps. Building and the state of the x64 link: [docs/X64_LINK.md](docs/X64_LINK.md); running:
[docs/X64_RUN.md](docs/X64_RUN.md); the replay tests: [docs/X64_REPLAY.md](docs/X64_REPLAY.md) (the cases:
[docs/REPLAY.md](docs/REPLAY.md)).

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
