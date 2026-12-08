# Iblis 64: rules for sessions working here

- This repo has two builds of the same Source/ (README.md): the 64-bit build (x64/, the main work: Source/ plus
  x64/patches, built from x64/tree) and the 32-bit 1:1 port (x86/build.cmake, Source/ unpatched, the reference),
  restored on 2026-12-06 after being dropped on 2026-12-05 (the owner's calls). The replay oracle (tools/oracle),
  which runs the cases on the player's stock Game.exe, is built with the 32-bit port. Iblis-Engine bases on this repo
  and pulls from it; engine features (renderer, options, mods) go there, not here. Native resolutions and the scaled
  HUD are the exception, here since 2026-12-05 (the owner's call): x64/patches/0054-native-resolution.patch and the
  platform layer in engine/platform/ (SDL video, settings).
- The 32-bit port gets no x64/patches. Its own files are x86/ and Source/Main/link_aliases.cpp (its link list,
  written by x86/tools/link_aliases.py after a sync). Its replays (all 17 cases, crt and eax included) must stay as
  they are.
- Game behaviour stays 1.14d's. The replay cases and their expected outputs (from stock 1.14d) are the judge.
- Iblis-Codex stays strictly the 1.14d source reconstruction (the owner's ruling): nothing 64-bit goes into it.
- Source/ is a copy synced from Codex: don't hand-edit it. Every 64-bit change to the game source is a patch in
  x64/patches/, applied in order by tools/x64_apply.py into x64/tree/ (build output, never committed). A patch
  that stops applying after a sync is fixed in x64/patches/ (edit x64/tree, then `x64_apply.py --refresh NAME`).
- Never commit Blizzard data: no game files, art, sound, video, MPQ/CASC contents, keys. Never commit build
  output.
- One PR per step, each with a "What was checked" section. Sessions may merge their own PRs once the checks pass
  (the owner's permission, Dec 1 2026).
