#!/usr/bin/env python3
"""Compares x64/video's Bink copies with binkw32.dll's (docs/X64_VIDEO.md, "The game-facing API").

    bink_api_compare.py WIDTH HEIGHT API.raw ORACLE.raw

Both files hold the same frames as 32-bit copies (type 2), from x64/video/test/bink_api_test.exe and
x64/video/test/bink_oracle.exe. binkw32 copies only the blocks that changed since its last copy and leaves the rest of
the buffer at 0xCD, so the comparison covers the pixels it wrote.
"""
import sys
import numpy as np

w, h = int(sys.argv[1]), int(sys.argv[2])
size = w * h * 4
api = np.memmap(sys.argv[3], np.uint8, 'r')
ora = np.memmap(sys.argv[4], np.uint8, 'r')
frames = min(len(api), len(ora)) // size
written = differ = 0
worst = 0
for k in range(frames):
    a = np.asarray(api[k * size:(k + 1) * size]).reshape(h, w, 4)[:, :, :3].astype(int)
    o = np.asarray(ora[k * size:(k + 1) * size]).reshape(h, w, 4)[:, :, :3].astype(int)
    mask = ~np.all(o == 0xCD, axis=2)
    d = np.abs(a - o)[mask]
    written += int(mask.sum())
    differ += int((d.max(axis=1) > 0).sum()) if d.size else 0
    worst = max(worst, int(d.max()) if d.size else 0)
print('%d frames, %d pixels written by binkw32, %d differ, largest difference %d' % (frames, written, differ, worst))
sys.exit(1 if differ else 0)
