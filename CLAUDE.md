# Iblis 64: rules for sessions working here

- This is the raw 64-bit port (README.md). The 32-bit port lives in Iblis-Engine; don't change it from here.
- Game behaviour stays 1.14d's. The replay cases and their expected outputs (from stock 1.14d) are the judge.
- Game source under Source/ is a copy synced from Iblis-Codex: don't hand-edit it. A game-code fix goes into
  Codex, keeping Codex's 2005 build byte-identical.
- Never commit Blizzard data: no game files, art, sound, video, MPQ/CASC contents, keys. Never commit build
  output.
- One PR per step, each with a "What was checked" section. Don't merge your own PRs.
