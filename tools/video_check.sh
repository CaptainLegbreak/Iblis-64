#!/bin/bash
# Checks x64/video's Bink decoder against FFmpeg's C decoders, movie by movie: every frame byte for byte
# (yuv420p) and the first audio track sample by sample (largest difference). The movies are the user's own,
# extracted from their MPQs; nothing from them is committed.
#   tools/video_check.sh MOVIE.bik...
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
g++ -O2 -o "$TMP/bink_dump" "$ROOT/x64/video/test/bink_dump.cpp" "$ROOT/x64/video/BinkDecoder.cpp"
for m in "$@"; do
  info=$("$TMP/bink_dump" "$m" "$TMP/a.yuv" "$TMP/a.f32")
  ffmpeg -v error -cpuflags 0 -i "$m" -map 0:v -fps_mode passthrough -f rawvideo -pix_fmt yuv420p -y "$TMP/b.yuv" \
    -map 0:a -f f32le -y "$TMP/b.f32"
  if cmp -s "$TMP/a.yuv" "$TMP/b.yuv"; then v="video identical"; else v="VIDEO DIFFERS"; fi
  a=$(python3 -c "
import numpy as np,sys
a=np.fromfile('$TMP/a.f32',np.float32); b=np.fromfile('$TMP/b.f32',np.float32)
n=min(len(a),len(b)); d=float(np.abs(a[:n]-b[:n]).max()) if n else 0.0
print('audio %d/%d samples, largest difference %.2g' % (len(a), len(b), d) + ('' if len(a)==len(b) and d < 1e-5 else ' AUDIO DIFFERS'))")
  echo "$(basename "$m"): $info; $v; $a"
done
