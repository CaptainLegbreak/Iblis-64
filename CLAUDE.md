# Iblis 64: rules for sessions working here

- This is the raw 64-bit port (README.md). The 32-bit port lives in Iblis-Engine; don't change it from here.
- Game behaviour stays 1.14d's. The replay cases and their expected outputs (from stock 1.14d) are the judge.
- Iblis-Codex stays strictly the 1.14d source reconstruction (the owner's ruling): nothing 64-bit goes into it.
- Source/ is a copy synced from Codex: don't hand-edit it. Every 64-bit change to the game source is a patch in
  x64/patches/, applied in order by tools/x64_apply.py into x64/tree/ (build output, never committed). A patch
  that stops applying after a sync is fixed in x64/patches/ (edit x64/tree, then `x64_apply.py --refresh NAME`).
- Never commit Blizzard data: no game files, art, sound, video, MPQ/CASC contents, keys. Never commit build
  output.
- One PR per step, each with a "What was checked" section. Sessions may merge their own PRs once the checks pass
  (the owner's permission, Dec 1 2026).
