// Decodes a Bink movie with x64/video/BinkDecoder and writes its frames as raw yuv420p and its first audio
// track as f32le, to compare with FFmpeg (tools/video_check.sh). Builds and runs on the host.
#include "../BinkDecoder.h"
#include <stdio.h>
#include <stdlib.h>

static bool ReadFile(void* pUser, uint64_t nPos, void* pDst, uint32_t nSize)
{
    FILE* f = (FILE*)pUser;
    if (fseeko(f, (off_t)nPos, SEEK_SET))
        return false;
    return fread(pDst, 1, nSize, f) == nSize;
}

int main(int argc, char** argv)
{
    if (argc < 4)
    {
        fprintf(stderr, "usage: bink_dump MOVIE.bik OUT.yuv OUT.f32 [frames]\n");
        return 2;
    }
    FILE* f = fopen(argv[1], "rb");
    if (!f)
        return 1;
    iblis::BinkDecoder d;
    if (!d.Open(ReadFile, f))
    {
        fprintf(stderr, "not a playable Bink movie\n");
        return 1;
    }
    uint32_t nFrames = d.Frames();
    if (argc > 4 && (uint32_t)atoi(argv[4]) < nFrames)
        nFrames = (uint32_t)atoi(argv[4]);
    printf("BIK%c %ux%u %u frames %u/%u fps audio %u Hz x%d\n", d.Revision(), d.Width(), d.Height(), d.Frames(),
        d.FpsNum(), d.FpsDen(), d.AudioRate(), d.AudioChannels());
    FILE* fy = fopen(argv[2], "wb");
    FILE* fa = fopen(argv[3], "wb");
    const int w = (int)d.Width(), h = (int)d.Height();
    const int cw = (w + 1) / 2, ch = (h + 1) / 2;
    for (uint32_t i = 0; i < nFrames; ++i)
    {
        if (!d.DecodeFrame(i))
        {
            fprintf(stderr, "frame %u failed\n", i);
            return 1;
        }
        for (int y = 0; y < h; ++y)
            fwrite(d.Plane(0) + y * d.Stride(0), 1, w, fy);
        for (int p = 1; p < 3; ++p)
            for (int y = 0; y < ch; ++y)
                fwrite(d.Plane(p) + y * d.Stride(p), 1, cw, fy);
        std::vector<float>& a = d.AudioQueue();
        fwrite(a.data(), sizeof(float), a.size(), fa);
        a.clear();
    }
    fclose(fy);
    fclose(fa);
    return 0;
}
