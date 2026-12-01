#include "D2Glide.h"
#include "D2GfxTypes.h"
#include "D2GlideTypes.h"
#include "D2Win32Types.h"
#include "FogApi.h"
#include "D2SoundApi.h"
#include "StormApi2.h"
#include "D2DDrawApi.h"
#include "D2DrlgMaps.h"
#include "D2GdiApi.h"
#include "D2GdiDecls.h"

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject); // 0x006CC134
extern "C" __declspec(dllimport) long __stdcall DispatchMessageA(const tagMSG* pMsg); // 0x006CC478
extern "C" __declspec(dllimport) int __stdcall PeekMessageA(tagMSG* pMsg, void* hWnd, unsigned int uMsgFilterMin, unsigned int uMsgFilterMax, unsigned int wRemoveMsg); // 0x006CC480
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds); // 0x006CC258
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(const tagMSG* pMsg); // 0x006CC47C

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize); // 0x00681EF0

extern D2GrTexInfoStrc gtGlideTileTexInfo; // 0x0072F6A8

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(); // 0x006CC260

extern "C" __declspec(dllimport) D2BinkStrc* __stdcall BinkOpen(void* hFile, unsigned int nFlags); // 0x006CC5B8

extern "C" __declspec(dllimport) int __stdcall BinkWait(D2BinkStrc* pBink); // 0x006CC5C8

extern "C" __declspec(dllimport) void __stdcall BinkClose(D2BinkStrc* pBink); // 0x006CC5CC

extern "C" __declspec(dllimport) int __stdcall BinkSetSoundSystem(void* pfOpen, unsigned long nParam); // 0x006CC5D4

extern "C" __declspec(dllimport) void* __stdcall BinkOpenDirectSound(unsigned long nParam); // 0x006CC5D8

void __cdecl GLIDE_DrawVideoFrame(); struct D2CriticalSectionStrc;
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(D2CriticalSectionStrc* pCriticalSection); // 0x006CC214
extern "C" __declspec(dllimport) void __stdcall BinkNextFrame(D2BinkStrc* pBink); // 0x006CC5BC
extern "C" __declspec(dllimport) int __stdcall BinkCopyToBuffer(D2BinkStrc* pBink, void* pDest, int nDestPitch, unsigned int nDestHeight, unsigned int nDestX, unsigned int nDestY, unsigned int nFlags); // 0x006CC5C0
extern "C" __declspec(dllimport) int __stdcall BinkDoFrame(D2BinkStrc* pBink); // 0x006CC5C4
// Kept noinline: a static whose callers here pass its arguments in registers (the #368 case).

extern "C" __declspec(noreturn) void __cdecl exit(int nCode);
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize);


unsigned int gnGlideBinkX; // 0x00880C08

D2BinkStrc* gpGlideBink; // 0x00880C0C

int gbGlideBinkDone; // 0x00880C18

unsigned long gdwGlideBinkAbortTick; // 0x00880C1C

// 0x0050FD10
void __cdecl GLIDE_DrawVideoFrame()
{
    if (!ghRenderWindow)
        return;
    BinkDoFrame(gpGlideBink);
    D2_ASSERT(gpRenderCriticalSection, 0x39);
    EnterCriticalSection(gpRenderCriticalSection);
    D2GrLfbInfoStrc info = { sizeof(D2GrLfbInfoStrc) };
    if (gpfnGrLfbLock(1, 0, 5, 0, 0, &info))
    {
        BinkCopyToBuffer(gpGlideBink, info.lfbPtr, info.strideInBytes, gpGlideBink->nHeight, gnGlideBinkX, gnGlideBinkY, gnGlideBinkFlags);
        gpfnGrLfbUnlock(1, 0);
    }
    LeaveCriticalSection(gpRenderCriticalSection);
    if (gpGlideBink->nFrameNum == gpGlideBink->nFrames)
    {
        gbGlideBinkDone = 1;
        return;
    }
    BinkNextFrame(gpGlideBink);
}

// 0x0050FDF0
void __fastcall GLIDE_PlayVideoFile(const char* szFile, int nMode, void (__cdecl* pfCallback)())
{
    int bAbort = 0;
    gbGlideBinkDone = 0;
    if (gpGlideBink)
    {
        return;
    }
    if (gbRenderPaused)
    {
        return;
    }

    gnGlideBinkFlags = 2;
    BinkSetSoundSystem(BinkOpenDirectSound, 0);
    int nScope = 4;
    if (FOG_UseDirect())
    {
        nScope = 5;
    }

    void* hFile;
    SFileOpenFileEx(0, szFile, nScope, &hFile);
    if (!hFile)
    {
        goto OpenFailed;
    }

    unsigned int nFlags;
    nFlags = 0x800000;
    switch (nMode)
    {
    case 1:
        nFlags = 0x30800000;
        break;
    case 2:
        nFlags = 0x10800000;
        break;
    case 3:
        nFlags = 0x40800000;
        break;
    }
    gpGlideBink = BinkOpen(hFile, nFlags);
    if (!gpGlideBink)
    {
        CloseHandle(hFile);
OpenFailed:
        if (gpGlideBink)
        {
            BinkClose(gpGlideBink);
            gpGlideBink = 0;
        }
        return;
    }

    gnGlideBinkX = (gnRenderWidth - gpGlideBink->nWidth) >> 1;
    if (gnGlideBinkX & 3)
    {
        gnGlideBinkX = (gnGlideBinkX | 3) + 1;
    }
    gnGlideBinkY = (gnRenderHeight - gpGlideBink->nHeight) >> 1;
    {
        const unsigned long dwEnd = GetTickCount() + 500;
        for (;;)
        {
            if (gbGlideBinkDone && GetTickCount() >= dwEnd)
            {
                break;
            }
            if (gbRenderPaused)
            {
                break;
            }
            if (pfCallback)
            {
                pfCallback();
            }
            if (bAbort)
            {
                break;
            }

            tagMSG tMsg;
            if (PeekMessageA(&tMsg, 0, 0, 0, 1))
            {
                switch (tMsg.message)
                {
                case 0x12:
                    gbGlideBinkDone = 1;
                    break;
                case 0x102:
                case 0x201:
                case 0x204:
                case 0x207:
                    bAbort = 1;
                    gdwGlideBinkAbortTick = GetTickCount();
                    break;
                }
                TranslateMessage(&tMsg);
                DispatchMessageA(&tMsg);
            }
            else if (!BinkWait(gpGlideBink))
            {
                GLIDE_DrawVideoFrame();
            }
            else
            {
                Sleep(1);
            }
        }
    }

    if (gpGlideBink)
    {
        D2SOUNDSMP_SetMasterVolume(0);
        BinkClose(gpGlideBink);
        CloseHandle(hFile);
        D2SOUNDSMP_SetMasterVolume(0xFF);
        gpGlideBink = 0;
    }
}

