# Third-party notice: FFmpeg

`BinkDecoder.h`, `BinkDecoder.cpp` and `BinkData.h` are ported from FFmpeg 7.1 (https://ffmpeg.org,
release/7.1 at bfc1195a2bc9):

- `libavformat/bink.c`: Copyright (c) 2008-2010 Peter Ross, Copyright (c) 2009 Daniel Verkamp
- `libavcodec/bink.c`: Copyright (c) 2009 Konstantin Shishkov, Copyright (C) 2011 Peter Ross
- `libavcodec/binkdsp.c`: Copyright (c) 2009 Konstantin Shishkov
- `libavcodec/binkaudio.c`: Copyright (c) 2007-2011 Peter Ross, Copyright (c) 2009 Daniel Verkamp
- `libavcodec/binkdata.h`: Copyright (C) 2009 Konstantin Shishkov

FFmpeg's code is free software under the GNU Lesser General Public License, version 2.1 or (at your option) any
later version; its text is in `COPYING.LGPLv2.1` in this folder. These files keep that licence. Iblis-64 as a whole
is distributed under the GPLv3, which the LGPL 2.1 permits (its section 3).

What changed in the port (2026): the demuxer and the two decoders are one C++ class with no libav dependencies (its
own bit reader, VLC tables and inverse real FFT). Bink revision 'b', revision 'k' and DCT audio are left out.

`SmackerDecoder.h` and `SmackerDecoder.cpp` are ported from FFmpeg 7.1 (tag n7.1, b08d7969c550):

- `libavformat/smacker.c`: Copyright (c) 2006 Konstantin Shishkov
- `libavcodec/smacker.c`: Copyright (c) 2006 Konstantin Shishkov

Same licence. What changed in the port (2026): the demuxer and the video and audio decoders are one C++ class with
no libav dependencies; the Huffman trees are walked as Smacker stores them (FFmpeg builds its VLC tables from their
leaves in order, so the codes are the same); only the first audio track is decoded, and Bink audio inside a Smacker
file is left out.
