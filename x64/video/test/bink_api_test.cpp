#define _CRT_SECURE_NO_WARNINGS
// Drives x64/video/BinkApi.cpp the way 1.14d's renderers do (a file handle positioned inside the MPQ, then
// BinkWait / BinkDoFrame / BinkCopyToBuffer / BinkNextFrame), for tools/video_check.sh's API check under Wine.
//   bink_api_test ARCHIVE OFFSET STEP COUNT OUT.raw [realtime-frames]
// writes frames 1, STEP+1, 2*STEP+1, ... (COUNT of them) as 32-bit copies (type 2), and with realtime-frames
// plays that many frames paced by BinkWait and prints how long they took.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <vector>

struct Bink { unsigned int nWidth, nHeight, nFrames, nFrameNum; };
extern "C" void* __imp_BinkOpen;
extern "C" void* __imp_BinkClose;
extern "C" void* __imp_BinkWait;
extern "C" void* __imp_BinkDoFrame;
extern "C" void* __imp_BinkNextFrame;
extern "C" void* __imp_BinkCopyToBuffer;
typedef Bink* (__stdcall* OpenFn)(void*, unsigned int);
typedef void (__stdcall* CloseFn)(Bink*);
typedef int (__stdcall* WaitFn)(Bink*);
typedef int (__stdcall* DoFn)(Bink*);
typedef void (__stdcall* NextFn)(Bink*);
typedef int (__stdcall* CopyFn)(Bink*, void*, int, unsigned int, unsigned int, unsigned int, unsigned int);

static HANDLE OpenAt(const char* szArchive, long long nOffset)
{
    HANDLE h = CreateFileA(szArchive, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, 0);
    LARGE_INTEGER t;
    t.QuadPart = nOffset;
    SetFilePointerEx(h, t, 0, FILE_BEGIN);
    return h;
}

int main(int argc, char** argv)
{
    if (argc < 6)
        return 2;
    OpenFn Open = (OpenFn)__imp_BinkOpen;
    CloseFn Close = (CloseFn)__imp_BinkClose;
    WaitFn Wait = (WaitFn)__imp_BinkWait;
    DoFn Do = (DoFn)__imp_BinkDoFrame;
    NextFn Next = (NextFn)__imp_BinkNextFrame;
    CopyFn Copy = (CopyFn)__imp_BinkCopyToBuffer;
    const long long nOffset = _atoi64(argv[2]);
    const unsigned int nStep = atoi(argv[3]), nCount = atoi(argv[4]);

    HANDLE h = OpenAt(argv[1], nOffset);
    Bink* b = Open(h, 0x00800000);
    if (!b)
    {
        printf("BinkOpen failed\n");
        return 1;
    }
    printf("%u x %u, %u frames, frame %u\n", b->nWidth, b->nHeight, b->nFrames, b->nFrameNum);
    std::vector<unsigned char> aBuf((size_t)b->nWidth * 4 * b->nHeight * 2); // room for double height
    FILE* f = fopen(argv[5], "wb");
    for (unsigned int k = 0; k < nCount; ++k)
    {
        while (b->nFrameNum < k * nStep + 1)
        {
            Do(b);
            Next(b);
        }
        Do(b);
        Copy(b, aBuf.data(), b->nWidth * 4, b->nHeight, 0, 0, 2);
        fwrite(aBuf.data(), 1, (size_t)b->nWidth * 4 * b->nHeight, f);
    }
    fclose(f);
    Close(b);
    CloseHandle(h);

    if (argc > 6)
    {
        const unsigned int nFrames = atoi(argv[6]);
        h = OpenAt(argv[1], nOffset);
        b = Open(h, 0x10800000); // mode 2: double height, as the game opens its half-height movies
        printf("mode 2: %u x %u\n", b->nWidth, b->nHeight);
        LARGE_INTEGER t0, t1, fq;
        QueryPerformanceCounter(&t0);
        unsigned int nShown = 0;
        while (nShown < nFrames)
        {
            if (Wait(b))
            {
                Sleep(1);
                continue;
            }
            Do(b);
            Copy(b, aBuf.data(), b->nWidth * 4, b->nHeight, 0, 0, 2);
            ++nShown;
            if (b->nFrameNum == b->nFrames)
                break;
            Next(b);
        }
        QueryPerformanceCounter(&t1);
        QueryPerformanceFrequency(&fq);
        printf("played %u frames in %.2f s (%.2f fps)\n", nShown, (double)(t1.QuadPart - t0.QuadPart) / fq.QuadPart,
            nShown * (double)fq.QuadPart / (double)(t1.QuadPart - t0.QuadPart));
        Close(b);
        CloseHandle(h);
    }
    return 0;
}
