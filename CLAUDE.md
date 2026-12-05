# Iblis 64: rules for sessions working here

- This repo is the 64-bit build of 1.14d (README.md): Source/ plus x64/patches, built from x64/tree. The 32-bit
  1:1 port was dropped on 2026-12-05 (the owner's call); the only 32-bit program left is the replay oracle
  (tools/oracle), which runs the cases on the player's stock Game.exe. Iblis-Engine bases on this repo and pulls
  from it; engine features (renderer, options, mods) go there, not here. Native resolutions and the scaled HUD are
  the exception, here since 2026-12-05 (the owner's call): x64/patches/0054-native-resolution.patch and the
  platform layer in engine/platform/ (SDL video, settings).
- Game behaviour stays 1.14d's. The replay cases and their expected outputs (from stock 1.14d) are the judge.
- Iblis-Codex stays strictly the 1.14d source reconstruction (the owner's ruling): nothing 64-bit goes into it.
- Source/ is a copy synced from Codex: don't hand-edit it. Every 64-bit change to the game source is a patch in
  x64/patches/, applied in order by tools/x64_apply.py into x64/tree/ (build output, never committed). A patch
  that stops applying after a sync is fixed in x64/patches/ (edit x64/tree, then `x64_apply.py --refresh NAME`).
- Never commit Blizzard data: no game files, art, sound, video, MPQ/CASC contents, keys. Never commit build
  output.
- One PR per step, each with a "What was checked" section. Sessions may merge their own PRs once the checks pass
  (the owner's permission, Dec 1 2026).
