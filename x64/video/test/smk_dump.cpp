// Decodes a Smacker movie with x64/video/SmackerDecoder and writes its frames as raw rgb24 and its first audio
// track as s16le (16-bit tracks) or u8 (8-bit), to compare with FFmpeg (tools/video_check.sh). Builds and runs on
// the host.
#include "../SmackerDecoder.h"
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
        fprintf(stderr, "usage: smk_dump MOVIE.smk OUT.rgb OUT.pcm [frames]\n");
        return 2;
    }
    FILE* f = fopen(argv[1], "rb");
    if (!f)
        return 1;
    iblis::SmackerDecoder d;
    if (!d.Open(ReadFile, f))
    {
        fprintf(stderr, "not a playable Smacker movie\n");
        return 1;
    }
    uint32_t nFrames = d.Frames();
    if (argc > 4 && (uint32_t)atoi(argv[4]) < nFrames)
        nFrames = (uint32_t)atoi(argv[4]);
    printf("SMK%d %ux%u %u frames %u/%u fps audio %u Hz x%d\n", d.Version(), d.Width(), d.Height(), d.Frames(),
        d.FpsNum(), d.FpsDen(), d.AudioRate(), d.AudioChannels());
    FILE* fv = fopen(argv[2], "wb");
    FILE* fa = fopen(argv[3], "wb");
    const int w = (int)d.Width(), h = (int)d.Height();
    for (uint32_t i = 0; i < nFrames; ++i)
    {
        if (!d.DecodeFrame(i))
        {
            fprintf(stderr, "frame %u failed\n", i);
            return 1;
        }
        const uint8_t* px = d.Pixels();
        const uint8_t* pal = d.Palette();
        for (int n = 0; n < w * h; ++n)
            fwrite(pal + 3 * px[n], 1, 3, fv);
        std::vector<float>& a = d.AudioQueue();
        for (float s : a)
        {
            const int v = (int)(s * 32768.0f);
            const short sv = (short)v;
            fwrite(&sv, 2, 1, fa);
        }
        a.clear();
    }
    fclose(fv);
    fclose(fa);
    return 0;
}
