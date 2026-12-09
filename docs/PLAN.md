# Plan: the raw 64-bit port

The goal is the 1.14d game, built from Codex's source for x64, giving the same replay results as stock 1.14d. The
detailed analysis is Iblis-Engine's docs/PORT_PLATFORM.md (§1: what 64-bit needs; §3: deterministic maths); this
is the order of work for this repository.

## Steps

| # | Step | Done when |
|---|---|---|
| 0 | **The source sync** (Codex's Source/ copied in by a sync tool, as Iblis-Engine does). | Source/ synced; the commit recorded. |
| 1 | **First x64 compile, measured.** Compile every file for x64 and count the errors by kind (inline assembly, pointer/int casts, calling conventions, structure sizes). | A table of counts per module, posted for the Codex lanes: docs/X64_MEASURE.md. |
| 2 | **Pointers kept in integers.** The audit over the synced source (casts between pointers and 32-bit ints, 32-bit fields assigned from pointers). Fixes are patches in `x64/patches/` (Codex stays the reconstruction), giving pointer-wide types on x64. | 0 left in the audit. **Done** (patches 0001–0012): 514/514 compile; the 37 C4311 and 14 C4312 left are layout checks or integers measured to ride in pointers (docs/X64_PATCHES.md). |
| 3 | **Fixed-width wire and file structures.** Packets and save layouts use `uint32_t` and friends, with size checks, so a 64-bit client talks to a 32-bit server and reads its saves. | Every packet and save structure has its size checked on both builds. **Done** (0013–0016): every check is hard on x64 unless its structure only lives in memory; packets and saves hold no pointers and all their checks hold; the file formats 1.14d loads in place (`.bin` LvlSub/Sets, DC6, DT1, the COF pack) are converted on load and written in the 1.14d format. |
| 4 | **Inline assembly** (15 lines in 7 files, none of it gameplay) as intrinsics or C++, as patches. | x64 compiles with no assembly. **Done** (0004). |
| 4a | **The x64 link.** The game as one x64 program: CMake build of x64/tree, Iblis-Engine's link lists made to speak x64 (names, the x64 call check), shims for imports x64 has no library for. | Game.exe links with no unresolved or duplicate symbol. **Done** (0017, 0018, x64/link): docs/X64_LINK.md. |
| 4b | **The first x64 run.** The linked Game.exe started in windowed GDI mode under Wine, faults fixed as patches. | The main menu draws. **Done** (0019–0021): docs/X64_RUN.md. |
| 5 | **Libraries that are 32-bit only**, replaced behind the seams 1.14d already has: video (binkw32, SmackW32), graphics (Glide/D2DX, DirectDraw), sound. | The game starts, plays its movies and draws on x64. **Bink and IJL done** (x64/video, docs/X64_VIDEO.md): the movies decode frame-exact with FFmpeg and copy pixel-exact with binkw32; screenshots write through WIC. Smacker movies decode frame-exact with FFmpeg through the Bink API (a mod's movies, 2026-12-09). Left: the SmackW32 API (the Battle.net ad banner), Glide. |
| 6 | **Replays.** Every replay case runs on the x64 build against stock 1.14d's outputs. | All identical. **Done** (0030, tools/replay, docs/X64_REPLAY.md): all 14 cases identical with stock 1.14d (the `crt` and `eax` cases measure the x86 runtime and registers and don't apply). |
| 7 | **Saves and multiplayer across builds.** A 64-bit client joins a 32-bit host and the reverse; saves load both ways. | Both directions play. **Done** (0033, tools/x64_pair.py, tools/x64_shared.py, docs/X64_CROSS.md): x64 and stock 1.14d play over TCP/IP with either one hosting, both save on exit, and each loads the other's saves. |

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

## Licence

GPLv3 (the owner's decision, Nov 30 2026), the same as Iblis-Engine, so its sync tool and build pieces can be
reused. The third-party notices Iblis-Engine carries (D2MOO, Iblis-Codex, zlib) come in with the source they cover
in step 0.
