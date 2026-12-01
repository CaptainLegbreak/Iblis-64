# Plan: the raw 64-bit port

The goal is the 1.14d game, built from Codex's source for x64, giving the same replay results as stock 1.14d. The
detailed analysis is Iblis-Engine's docs/PORT_PLATFORM.md (§1: what 64-bit needs; §3: deterministic maths); this
is the order of work for this repository.

## Steps

| # | Step | Done when |
|---|---|---|
| 0 | **Licence decided** (see below), then the source sync (Codex's Source/ copied in by a sync tool, as Iblis-Engine does). | Source/ synced; the commit recorded. |
| 1 | **First x64 compile, measured.** Compile every file for x64 and count the errors by kind (inline assembly, pointer/int casts, calling conventions, structure sizes). | A table of counts per module, posted for the Codex lanes. |
| 2 | **Pointers kept in integers.** The audit over the synced source (casts between pointers and 32-bit ints, 32-bit fields assigned from pointers). Fixes go to Codex as `intptr_t`/pointer types, byte-exact for the 2005 build. | 0 left in the audit. |
| 3 | **Fixed-width wire and file structures.** Packets and save layouts use `uint32_t` and friends, with size checks, so a 64-bit client talks to a 32-bit server and reads its saves. | Every packet and save structure has its size checked on both builds. |
| 4 | **Inline assembly** (15 lines in 7 files, none of it gameplay) as intrinsics or C++. | x64 compiles with no assembly. |
| 5 | **Libraries that are 32-bit only**, replaced behind the seams 1.14d already has: video (binkw32, SmackW32), graphics (Glide/D2DX, DirectDraw), sound. | The game starts, plays its movies and draws on x64. |
| 6 | **Replays.** Every replay case runs on the x64 build against stock 1.14d's outputs. | All identical. |
| 7 | **Saves and multiplayer across builds.** A 64-bit client joins a 32-bit host and the reverse; saves load both ways. | Both directions play. |

## Video (step 5)

1.14d's movies are Bink (.bik) and Smacker (.smk); binkw32.dll and SmackW32.dll are 32-bit and can't load in a
64-bit process. Open decoders read both formats (FFmpeg's libavcodec has Bink and Smacker decoders), so one 64-bit
player covers the original movies.

The same player can also play D2R's cinematics when D2R is installed. Measured on the user's D2R install (Nov 30
2026), read in place through CascLib (175,824 files, 28 GB CASC store):

- **Story cinematics, 1920×1080 VP8 WebM**, in two sets: `data\hd\global\video` and `data\global\video` (intro,
  act 2–5 transitions, LoD intro and outro). Audio is separate FLAC, one file per language
  (`data\hd\local\video\…`, `locales\audio\<lang>\…`).
- **Logos:** `bliznorth.webm`, `new_bliz.webm`, 640×480 VP9 (1.14d's logo movies).
- **D2R-only videos 1.14d has no use for:** `creditsloop` (~6 min), `blizzardlogos` (24 s), `logoanim` (10 s),
  `logoloop` (6.6 s), 1920×1080 VP8.

As an option (off by default, presentation only): play D2R's 1080p cinematic in place of the original when D2R is
installed. Read from the player's install at run time; nothing from D2R is ever committed.

## Licence (open)

This repository was created with the MIT licence. Iblis-Engine, whose sync tool and build pieces this would reuse,
is GPLv3 (with D2MOO and Iblis-Codex notices). Before any source is copied in, the owner decides the licence so
the two agree.
