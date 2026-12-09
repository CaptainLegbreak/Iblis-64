# Movies, screenshots and the ad banner on x64 (PLAN step 5)

1.14d imports three 32-bit-only DLLs: `binkw32.dll` (the cinematics), `ijl11.dll` (the screenshot's JPEG encoder)
and `SmackW32.dll` (the Battle.net ad banner). A 64-bit process can't load them, so the x64 build provides their
entry points itself, in `x64/video` (the `IblisVideo` library, linked into Game.exe). The game source is unchanged:
its `__declspec(dllimport)` calls go through the `__imp_<name>` slots these files define.

| DLL | Replaced by | State |
|---|---|---|
| binkw32 (9 imports) | `BinkDecoder.cpp` (FFmpeg's Bink decoder, ported) and `BinkApi.cpp` | Done: frame-exact with FFmpeg, pixel-exact with binkw32 |
| ijl11 (3 imports) | `JpegApi.cpp` (the Windows Imaging Component's JPEG encoder) | Done: Print Screen writes `ScreenshotNNN.jpg` |
| SmackW32 (6 imports) | stubs in `x64/link/shims.cpp` (SmackOpen gives 0) | Pending: no Smacker file ships in the MPQs; the decoder below is ready for it |
| (Smacker movies through the Bink API) | `SmackerDecoder.cpp` (FFmpeg's Smacker demuxer and decoders, ported), in `BinkApi.cpp` | Done: frame-exact and sample-exact with FFmpeg on Diablo's and Hellfire's eleven movies |

## Bink

**Decoder** (`BinkDecoder.h/.cpp`, `BinkData.h`). A port of FFmpeg 7.1's Bink demuxer, Bink 1 video decoder
(revisions c to i) and RDFT audio decoder to one C++ class with no libav dependencies, under the LGPL 2.1 or later
(`x64/video/NOTICE.md`). Revision 'b' and DCT audio are left out: 1.14d's movies are all `BIKi` with RDFT audio.
The inverse real FFT is our own (double precision); everything else follows FFmpeg line for line.

**The game-facing API** (`BinkApi.cpp`). The nine functions behave as 1.14d's binkw32 does where the game can see
it. What follows was measured against that DLL (the user's own copy, loaded by `x64/video/test/bink_oracle.c`):

- The handle starts with width, height, frame count and the current frame (1-based, 1 after `BinkOpen`): the four
  fields the game reads (`D2BinkStrc`).
- `BinkOpen` takes a file handle positioned at the movie (flag `0x00800000`; Storm's `SFileOpenFileEx` flag 4 gives
  one into the MPQ, or a loose file's) or a file name. Its top four flag bits scale the copy, and the handle reports the
  scaled size: 1 double height, 2 double height on even lines only, 3 double width, 4 both, 5 both on even lines
  only. 1.14d uses 0 (the 640x292 and 640x480 movies) and 2 (the half-height movies of the low-end setting).
- `BinkCopyToBuffer`'s surface types (low four bits): 1 = 24-bit BGR, 2 = 32-bit BGRX, 3 = RGB 555, 4 = RGB 565, by
  truncation; `BinkDDSurfaceType` gives these for a DirectDraw surface's pixel format.
- Colours: `TY = max(0, floor(1.16438 (Y - 16)))`, then `R = TY + trunc(1.596 V')`,
  `G = TY + trunc(-0.391762 U') + trunc(-0.812968 V')`, `B = TY + trunc(2.0174 U')` with `U' = U - 128`,
  `V' = V - 128`, chroma nearest-neighbour, then clamped to 0..255. This was fitted to 110,000 distinct
  (Y, U, V) samples of the intro, and it matches every one.
- binkw32 copies only the blocks that changed since the last copy. These functions copy the whole frame, a superset
  the renderers draw the same.

Timing: frame *n* is due *(n - 1) / fps* seconds after the first `BinkWait`. Sound: the first audio track goes to the
default device through waveOut and starts with the first frame.

Where movies play: the D3D renderer (fullscreen, 1.14d's default) and the DirectDraw and Glide renderers. GDI (`-w`)
has no movie path in 1.14d (its `pfPlayCutscene` returns 0) and skips them, as stock 1.14d does.

## Smacker

1.14d plays only Bink, but a mod can bring Smacker movies (SMK2, SMK4): Diablo's and Hellfire's are all Smacker.
`BinkOpen` tries Bink first and then `SmackerDecoder`, so the game's movie code plays either through the same
nine functions. `BinkCopyToBuffer` draws a Smacker frame's palette indexes in their colours, with the same scaling
and surface types as for Bink.

**Decoder** (`SmackerDecoder.h/.cpp`). A port of FFmpeg 7.1's Smacker demuxer and video and audio decoders to one
C++ class with no libav dependencies (`x64/video/NOTICE.md`). The Huffman trees are walked bit by bit as Smacker
stores them; FFmpeg builds its tables from their leaves in the same order, so the codes are the same. Frames are
drawn over the one before (4 x 4 blocks: mono, full, skip, fill; SMK4's full-block modes), the palette changes as
the file says, and the first audio track (packed 8- or 16-bit, mono or stereo, or plain PCM) goes to the same
sample queue as Bink's. Timing: Smacker's time base is 1/100000 s (a negative frame time is in it, a positive one in
milliseconds); 10 frames a second when the file gives none.



D2Win's screenshot fills IJL's `JPEG_CORE_PROPERTIES` with a top-down 24-bit RGB picture and calls
`ijlWrite(..., IJL_JFILE_WRITEWHOLEIMAGE)` at quality 100. `JpegApi.cpp` writes the same picture with WIC's JPEG
encoder. The file's bytes differ from IJL's encoder; the picture does not.

## Checks

- **Decoder against FFmpeg**: `tools/video_check.sh MOVIE.bik...` builds `x64/video/test/bink_dump.cpp` on the
  host and compares every frame (yuv420p, byte for byte) and the first audio track (largest sample difference)
  with `ffmpeg -cpuflags 0`. On 1.14d's nine movies (39,701 frames): every frame identical, audio within
  2.4e-7 (float rounding of the FFT).
- **API against binkw32**: `x64/video/test/bink_api_test.cpp` (x64) drives the API as the renderers do, through a
  handle into `d2video.mpq`, and `x64/video/test/bink_oracle.c` (x86) copies the same frames through binkw32.dll.
  `tools/bink_api_compare.py` compares them. On every 25th frame of the intro (111 frames), all 7,651,072 pixels
  binkw32 wrote are identical. Paced by `BinkWait`, 240 frames took 9.96 s (24.09 fps).
- **Smacker against FFmpeg**: `tools/video_check.sh MOVIE.smk...` builds `x64/video/test/smk_dump.cpp` on the host and
  compares every frame (rgb24, through the palette, byte for byte) and the first audio track (s16le, byte for byte)
  with FFmpeg 6.1. On Diablo's and Hellfire's eleven movies (logo, diablo1, diabvic1 to 3, diabend, loopdend, doom,
  fbutch3, fprst3, hellfire: 7,112 frames; 8- and 16-bit, mono and stereo audio): every frame and every sample
  identical.
- **JPEG**: `x64/video/test/jpeg_api_test.cpp` writes a known picture and reads it back (mean error 1–2.5 levels,
  JPEG's own loss). In the game, Print Screen at the main menu wrote a correct `Screenshot001.jpg`.

The movies and DLLs are the user's own, read in place; nothing from them is committed.
