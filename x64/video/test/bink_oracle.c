// The 32-bit reference for tools/bink_api_compare.py: copies frames of a movie through the user's own binkw32.dll
// (1.14d's), the way 1.14d's renderers copy them. Build with the 32-bit compiler; run under Wine or on Windows.
// Nothing from the DLL or the movies is kept in the repository.
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
typedef struct { unsigned W, H, Frames, FrameNum; } BH;
typedef BH* (__stdcall* OpenFn)(const char*, unsigned);
typedef int (__stdcall* DoFn)(BH*);
typedef void (__stdcall* NextFn)(BH*);
typedef int (__stdcall* CopyFn)(BH*, void*, int, unsigned, unsigned, unsigned, unsigned);
static unsigned char buf[4096 * 1000];
//   bink_oracle binkw32.dll MOVIE TYPE BPP STEP COUNT OUT: copies frame k*STEP+1 (k < COUNT) as TYPE into OUT, rows of W*BPP
int main(int argc, char** argv)
{
    HMODULE h = LoadLibraryA(argv[1]);
    OpenFn Open = (OpenFn)GetProcAddress(h, "_BinkOpen@8");
    DoFn Do = (DoFn)GetProcAddress(h, "_BinkDoFrame@4");
    NextFn Next = (NextFn)GetProcAddress(h, "_BinkNextFrame@4");
    CopyFn Copy = (CopyFn)GetProcAddress(h, "_BinkCopyToBuffer@28");
    unsigned type = atoi(argv[3]), bpp = atoi(argv[4]), step = atoi(argv[5]), count = atoi(argv[6]);
    BH* b = Open(argv[2], 0);
    FILE* f = fopen(argv[7], "wb");
    for (unsigned k = 0; k < count; ++k)
    {
        while (b->FrameNum < k * step + 1) { Next(b); Do(b); }
        if (k == 0) Do(b);
        memset(buf, 0xCD, sizeof(buf));
        Copy(b, buf, 4096, b->H, 0, 0, type);
        for (unsigned y = 0; y < b->H; ++y) fwrite(buf + y * 4096, 1, b->W * bpp, f);
    }
    fclose(f);
    return 0;
}
