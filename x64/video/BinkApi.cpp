// The nine Bink entry points 1.14d imports from binkw32.dll, for the x64 build (PLAN step 5, docs/X64_VIDEO.md).
//
// binkw32.dll is 32-bit only. These functions play 1.14d's movies with x64/video/BinkDecoder (FFmpeg's decoder,
// ported) and behave as the game's binkw32 does where the game can see it, as measured against that DLL:
//  - the handle starts with width, height, frame count and the current frame (1-based), the four fields the game
//    reads (D2BinkStrc);
//  - BinkOpen's top four flag bits scale the copy: 1 = double height, 2 = double height on even lines only,
//    3 = double width, 4 = both, 5 = both on even lines only; the handle reports the scaled size;
//  - BinkCopyToBuffer's surface types: 1 = 24-bit BGR, 2 = 32-bit BGRX, 3 = RGB 555, 4 = RGB 565;
//  - colours: the luma table floor(1.16438 (Y - 16)) (0 below 16), plus chroma terms truncated toward zero
//    (R: 1.596 V', G: -0.391762 U' - 0.812968 V', B: 2.0174 U', with U' = U - 128, V' = V - 128), chroma
//    nearest-neighbour, then clamped: every pixel of the 111 measured intro frames matches.
// The game's binkw32 copies only the blocks that changed; these copy the whole frame, which the game's
// renderers draw the same.
//
// Sound: the first audio track goes to the default device through waveOut; frames are timed by the clock from the
// first BinkWait, which is when the sound starts.
//
// A Smacker movie (SMK2 or SMK4) opens through the same functions: BinkOpen reads it with x64/video/SmackerDecoder
// when it isn't Bink, and BinkCopyToBuffer draws its palette indexes in their colours. 1.14d's binkw32 opens only
// Bink; this lets a mod play Diablo's own movies, which are Smacker.

#include "BinkDecoder.h"
#include "SmackerDecoder.h"

#include <windows.h>
#include <ddraw.h>
#include <mmsystem.h>
#include <math.h>
#include <string.h>

namespace
{

struct IblisBink
{
    // The fields the game reads (D2BinkStrc), in binkw32's order.
    unsigned int nWidth;
    unsigned int nHeight;
    unsigned int nFrames;
    unsigned int nFrameNum;

    iblis::BinkDecoder tDecoder;
    iblis::SmackerDecoder tSmacker;
    bool bSmacker; // a Smacker movie: tSmacker plays it

    uint32_t Width() const { return bSmacker ? tSmacker.Width() : tDecoder.Width(); }
    uint32_t Height() const { return bSmacker ? tSmacker.Height() : tDecoder.Height(); }
    uint32_t Frames() const { return bSmacker ? tSmacker.Frames() : tDecoder.Frames(); }
    uint32_t FpsNum() const { return bSmacker ? tSmacker.FpsNum() : tDecoder.FpsNum(); }
    uint32_t FpsDen() const { return bSmacker ? tSmacker.FpsDen() : tDecoder.FpsDen(); }
    bool HasAudio() const { return bSmacker ? tSmacker.HasAudio() : tDecoder.HasAudio(); }
    uint32_t AudioRate() const { return bSmacker ? tSmacker.AudioRate() : tDecoder.AudioRate(); }
    int AudioChannels() const { return bSmacker ? tSmacker.AudioChannels() : tDecoder.AudioChannels(); }
    std::vector<float>& AudioQueue() { return bSmacker ? tSmacker.AudioQueue() : tDecoder.AudioQueue(); }
    bool DecodeFrame(uint32_t n) { return bSmacker ? tSmacker.DecodeFrame(n) : tDecoder.DecodeFrame(n); }
    HANDLE hFile;
    bool bOwnFile;
    unsigned long long nBase;
    unsigned int nDecoded; // frames decoded so far
    int nScaleX;
    int nScaleY;
    bool bInterlace;
    LARGE_INTEGER tStart;
    bool bStarted;

    HWAVEOUT hWave;
    static const int kBuffers = 24;
    static const int kBufferFrames = 2048;
    WAVEHDR aHeaders[kBuffers];
    short* apData[kBuffers];
    size_t nAudioRead; // samples of the decoder's queue already sent
};

bool ReadAt(void* pUser, uint64_t nPos, void* pDst, uint32_t nSize)
{
    IblisBink* b = (IblisBink*)pUser;
    OVERLAPPED tOv = {};
    const unsigned long long nAt = b->nBase + nPos;
    tOv.Offset = (DWORD)nAt;
    tOv.OffsetHigh = (DWORD)(nAt >> 32);
    DWORD nRead = 0;
    return ReadFile(b->hFile, pDst, nSize, &nRead, &tOv) && nRead == nSize;
}

// colour tables (see the header comment)
int gaLuma[256], gaRV[256], gaGU[256], gaGV[256], gaBU[256];
bool gbTables = false;

void BuildTables()
{
    if (gbTables)
        return;
    for (int i = 0; i < 256; ++i)
    {
        const int y = (int)floor(1.16438 * (i - 16));
        gaLuma[i] = y < 0 ? 0 : y;
        const int c = i - 128;
        gaRV[i] = (int)(1.596 * c);
        gaGU[i] = (int)(-0.391762 * c);
        gaGV[i] = (int)(-0.812968 * c);
        gaBU[i] = (int)(2.0174 * c);
    }
    gbTables = true;
}

inline int Clamp(int v) { return v < 0 ? 0 : v > 255 ? 255 : v; }

void PumpAudio(IblisBink* b)
{
    if (!b->hWave)
        return;
    std::vector<float>& q = b->AudioQueue();
    const int nChannels = b->AudioChannels();
    const size_t nChunk = (size_t)IblisBink::kBufferFrames * nChannels;
    for (int i = 0; i < IblisBink::kBuffers; ++i)
    {
        WAVEHDR& h = b->aHeaders[i];
        if (h.dwFlags & WHDR_PREPARED)
        {
            if (!(h.dwFlags & WHDR_DONE))
                continue;
            waveOutUnprepareHeader(b->hWave, &h, sizeof(h));
        }
        if (q.size() - b->nAudioRead < nChunk)
            break;
        short* pOut = b->apData[i];
        const float* pIn = q.data() + b->nAudioRead;
        for (size_t n = 0; n < nChunk; ++n)
        {
            const float f = pIn[n] * 32768.0f;
            pOut[n] = (short)(f > 32767.0f ? 32767 : f < -32768.0f ? -32768 : (int)lrintf(f));
        }
        b->nAudioRead += nChunk;
        memset(&h, 0, sizeof(h));
        h.lpData = (LPSTR)pOut;
        h.dwBufferLength = (DWORD)(nChunk * sizeof(short));
        waveOutPrepareHeader(b->hWave, &h, sizeof(h));
        waveOutWrite(b->hWave, &h, sizeof(h));
    }
    // drop what has been sent, now and then, so the queue does not grow for the whole movie
    if (b->nAudioRead > (1u << 20))
    {
        q.erase(q.begin(), q.begin() + b->nAudioRead);
        b->nAudioRead = 0;
    }
}

void OpenAudio(IblisBink* b)
{
    b->hWave = 0;
    if (!b->HasAudio())
        return;
    WAVEFORMATEX tFormat = {};
    tFormat.wFormatTag = WAVE_FORMAT_PCM;
    tFormat.nChannels = (WORD)b->AudioChannels();
    tFormat.nSamplesPerSec = b->AudioRate();
    tFormat.wBitsPerSample = 16;
    tFormat.nBlockAlign = (WORD)(tFormat.nChannels * 2);
    tFormat.nAvgBytesPerSec = tFormat.nSamplesPerSec * tFormat.nBlockAlign;
    if (waveOutOpen(&b->hWave, WAVE_MAPPER, &tFormat, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR)
    {
        b->hWave = 0;
        return;
    }
    for (int i = 0; i < IblisBink::kBuffers; ++i)
    {
        b->apData[i] = new short[(size_t)IblisBink::kBufferFrames * tFormat.nChannels];
        memset(&b->aHeaders[i], 0, sizeof(WAVEHDR));
    }
}

void CloseAudio(IblisBink* b)
{
    if (!b->hWave)
        return;
    waveOutReset(b->hWave);
    for (int i = 0; i < IblisBink::kBuffers; ++i)
    {
        if (b->aHeaders[i].dwFlags & WHDR_PREPARED)
            waveOutUnprepareHeader(b->hWave, &b->aHeaders[i], sizeof(WAVEHDR));
        delete[] b->apData[i];
    }
    waveOutClose(b->hWave);
    b->hWave = 0;
}

} // namespace

extern "C" void* __stdcall iblis_BinkOpen(void* hFile, unsigned int nFlags)
{
    IblisBink* b = new IblisBink();
    b->bOwnFile = false;
    if (nFlags & 0x00800000) // BINKFILEHANDLE: a handle positioned at the movie (Storm's SFileOpenFileEx flag 4)
    {
        b->hFile = (HANDLE)hFile;
        LARGE_INTEGER tZero = {}, tPos = {};
        if (!SetFilePointerEx(b->hFile, tZero, &tPos, FILE_CURRENT))
        {
            delete b;
            return 0;
        }
        b->nBase = (unsigned long long)tPos.QuadPart;
    }
    else // a file name
    {
        b->hFile = CreateFileA((const char*)hFile, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
        if (b->hFile == INVALID_HANDLE_VALUE)
        {
            delete b;
            return 0;
        }
        b->bOwnFile = true;
        b->nBase = 0;
    }
    b->bSmacker = false;
    bool bOpened = b->tDecoder.Open(ReadAt, b);
    if (!bOpened) // not Bink: a Smacker movie?
        bOpened = b->bSmacker = b->tSmacker.Open(ReadAt, b);
    if (!bOpened)
    {
        if (b->bOwnFile)
            CloseHandle(b->hFile);
        delete b;
        return 0;
    }
    BuildTables();
    const unsigned int nMode = nFlags >> 28;
    b->nScaleX = (nMode == 3 || nMode == 4 || nMode == 5) ? 2 : 1;
    b->nScaleY = (nMode == 1 || nMode == 2 || nMode == 4 || nMode == 5) ? 2 : 1;
    b->bInterlace = nMode == 2 || nMode == 5;
    b->nWidth = b->Width() * b->nScaleX;
    b->nHeight = b->Height() * b->nScaleY;
    b->nFrames = b->Frames();
    b->nFrameNum = 1;
    b->nDecoded = 0;
    b->bStarted = false;
    b->nAudioRead = 0;
    OpenAudio(b);
    return b;
}

extern "C" void __stdcall iblis_BinkClose(void* pBink)
{
    IblisBink* b = (IblisBink*)pBink;
    if (!b)
        return;
    CloseAudio(b);
    if (b->bOwnFile)
        CloseHandle(b->hFile);
    delete b;
}

// 1 while it is too early for the current frame, 0 once it is due.
extern "C" int __stdcall iblis_BinkWait(void* pBink)
{
    IblisBink* b = (IblisBink*)pBink;
    LARGE_INTEGER tNow, tFreq;
    QueryPerformanceCounter(&tNow);
    if (!b->bStarted)
    {
        b->tStart = tNow;
        b->bStarted = true;
    }
    PumpAudio(b);
    QueryPerformanceFrequency(&tFreq);
    const double fElapsed = (double)(tNow.QuadPart - b->tStart.QuadPart) / (double)tFreq.QuadPart;
    const double fDue = (double)(b->nFrameNum - 1) * b->FpsDen() / b->FpsNum();
    return fElapsed < fDue ? 1 : 0;
}

// Decodes the current frame (and any before it not decoded yet).
extern "C" int __stdcall iblis_BinkDoFrame(void* pBink)
{
    IblisBink* b = (IblisBink*)pBink;
    while (b->nDecoded < b->nFrameNum && b->nDecoded < b->nFrames)
    {
        if (!b->DecodeFrame(b->nDecoded))
            break;
        b->nDecoded++;
    }
    PumpAudio(b);
    return 0;
}

extern "C" void __stdcall iblis_BinkNextFrame(void* pBink)
{
    IblisBink* b = (IblisBink*)pBink;
    if (b->nFrameNum < b->nFrames)
        b->nFrameNum++;
}

extern "C" int __stdcall iblis_BinkCopyToBuffer(void* pBink, void* pDest, int nDestPitch, unsigned int nDestHeight,
    unsigned int nDestX, unsigned int nDestY, unsigned int nFlags)
{
    IblisBink* b = (IblisBink*)pBink;
    const unsigned int nType = nFlags & 0xF;
    const int nBpp = nType == 1 ? 3 : nType == 2 ? 4 : (nType == 3 || nType == 4) ? 2 : 0;
    if (!nBpp || !b->nDecoded)
        return 0;
    if (b->bSmacker) // palette indexes in their colours
    {
        const iblis::SmackerDecoder& sd = b->tSmacker;
        const int w = (int)sd.Width(), h = (int)sd.Height();
        const uint8_t* pPal = sd.Palette();
        for (int y = 0; y < h; ++y)
        {
            for (int r = 0; r < b->nScaleY; ++r)
            {
                if (b->bInterlace && r)
                    continue;
                const unsigned int nRow = (unsigned int)(y * b->nScaleY + r);
                if (nRow >= nDestHeight)
                    return 0;
                uint8_t* pRow = (uint8_t*)pDest + (size_t)(nDestY + nRow) * nDestPitch + (size_t)nDestX * nBpp;
                const uint8_t* px = sd.Pixels() + (size_t)y * w;
                for (int x = 0; x < w; ++x)
                {
                    const uint8_t* c = pPal + 3 * px[x];
                    const int R = c[0], G = c[1], B = c[2];
                    for (int s = 0; s < b->nScaleX; ++s)
                    {
                        switch (nType)
                        {
                        case 1: pRow[0] = (uint8_t)B; pRow[1] = (uint8_t)G; pRow[2] = (uint8_t)R; pRow += 3; break;
                        case 2: pRow[0] = (uint8_t)B; pRow[1] = (uint8_t)G; pRow[2] = (uint8_t)R; pRow[3] = 0; pRow += 4; break;
                        case 3: *(uint16_t*)pRow = (uint16_t)(((R >> 3) << 10) | ((G >> 3) << 5) | (B >> 3)); pRow += 2; break;
                        case 4: *(uint16_t*)pRow = (uint16_t)(((R >> 3) << 11) | ((G >> 2) << 5) | (B >> 3)); pRow += 2; break;
                        }
                    }
                }
            }
        }
        return 0;
    }
    const iblis::BinkDecoder& d = b->tDecoder;
    const int w = (int)d.Width(), h = (int)d.Height();
    const uint8_t* pY = d.Plane(0);
    const uint8_t* pU = d.Plane(1);
    const uint8_t* pV = d.Plane(2);
    for (int y = 0; y < h; ++y)
    {
        for (int r = 0; r < b->nScaleY; ++r)
        {
            if (b->bInterlace && r)
                continue;
            const unsigned int nRow = (unsigned int)(y * b->nScaleY + r);
            if (nRow >= nDestHeight)
                return 0;
            uint8_t* pRow = (uint8_t*)pDest + (size_t)(nDestY + nRow) * nDestPitch + (size_t)nDestX * nBpp;
            const uint8_t* py = pY + (size_t)y * d.Stride(0);
            const uint8_t* pu = pU + (size_t)(y >> 1) * d.Stride(1);
            const uint8_t* pv = pV + (size_t)(y >> 1) * d.Stride(2);
            for (int x = 0; x < w; ++x)
            {
                const int l = gaLuma[py[x]];
                const int u = pu[x >> 1], v = pv[x >> 1];
                const int R = Clamp(l + gaRV[v]);
                const int G = Clamp(l + gaGU[u] + gaGV[v]);
                const int B = Clamp(l + gaBU[u]);
                for (int s = 0; s < b->nScaleX; ++s)
                {
                    switch (nType)
                    {
                    case 1: pRow[0] = (uint8_t)B; pRow[1] = (uint8_t)G; pRow[2] = (uint8_t)R; pRow += 3; break;
                    case 2: pRow[0] = (uint8_t)B; pRow[1] = (uint8_t)G; pRow[2] = (uint8_t)R; pRow[3] = 0; pRow += 4; break;
                    case 3: *(uint16_t*)pRow = (uint16_t)(((R >> 3) << 10) | ((G >> 3) << 5) | (B >> 3)); pRow += 2; break;
                    case 4: *(uint16_t*)pRow = (uint16_t)(((R >> 3) << 11) | ((G >> 2) << 5) | (B >> 3)); pRow += 2; break;
                    }
                }
            }
        }
    }
    return 0;
}

// The copy type for a DirectDraw surface (any IDirectDrawSurface version: GetPixelFormat has the same slot).
extern "C" unsigned int __stdcall iblis_BinkDDSurfaceType(void* pSurface)
{
    if (!pSurface)
        return (unsigned int)-1;
    DDPIXELFORMAT tFormat = {};
    tFormat.dwSize = sizeof(tFormat);
    if (((IDirectDrawSurface*)pSurface)->GetPixelFormat(&tFormat) != DD_OK || !(tFormat.dwFlags & DDPF_RGB))
        return (unsigned int)-1;
    switch (tFormat.dwRGBBitCount)
    {
    case 8: return 0;
    case 24: return 1;
    case 32: return 2;
    case 16: return tFormat.dwRBitMask == 0xF800 ? 4 : tFormat.dwRBitMask == 0x7C00 ? 3 : (unsigned int)-1;
    }
    return (unsigned int)-1;
}

// The sound system hooks: waveOut is opened by BinkOpen, so these only answer as binkw32 does.
extern "C" void* __stdcall iblis_BinkOpenDirectSound(unsigned long) { return (void*)&iblis_BinkOpenDirectSound; }
extern "C" int __stdcall iblis_BinkSetSoundSystem(void*, unsigned long) { return 1; }

// The import slots the game's dllimport declarations call through.
extern "C" void* __imp_BinkOpen = (void*)&iblis_BinkOpen;
extern "C" void* __imp_BinkClose = (void*)&iblis_BinkClose;
extern "C" void* __imp_BinkWait = (void*)&iblis_BinkWait;
extern "C" void* __imp_BinkDoFrame = (void*)&iblis_BinkDoFrame;
extern "C" void* __imp_BinkNextFrame = (void*)&iblis_BinkNextFrame;
extern "C" void* __imp_BinkCopyToBuffer = (void*)&iblis_BinkCopyToBuffer;
extern "C" void* __imp_BinkDDSurfaceType = (void*)&iblis_BinkDDSurfaceType;
extern "C" void* __imp_BinkOpenDirectSound = (void*)&iblis_BinkOpenDirectSound;
extern "C" void* __imp_BinkSetSoundSystem = (void*)&iblis_BinkSetSoundSystem;
