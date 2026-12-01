// ListBoxImplementation::HitTestScrollDown (0x4BE770) and HitTestScrollTrack (0x4BE7C0) sit in
// Unknown_004BC1B0.cpp's run, and only its OnLButtonDown (0x4BF430) and OnLButtonUp (0x4BF530) call them, but
// they stay a piece of their own. Joined, 0x4BF430 holds its constant 1 in edx across the two calls; the
// original keeps it in ebx, which calls preserve, as a caller that can't see the callees' bodies would. A noinline
// on both changes nothing. So they were likely compiled in another object.
#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2Unicode.h"
#include "D2CelContext.h"
#include "D2StormTypes.h"
#include "D2ListBoxLine.h"
#include "FogApi.h"
#include "StormApi.h"
#include "D2GfxApi.h"
#include "StormApi2.h"
#include "D2WinApi2.h"
#include "D2ClientDecls.h"
#include "D2LangDecls.h"

class UIWidget;
class ListBoxImplementation;

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize); // 0x00681EF0

extern "C" int __cdecl sprintf(char* szDest, const char* szFormat, ...); // 0x006823FD



void __stdcall sub_004F6480(D2GfxDataStrc* pContext, int nX, int nY, int nGamma, int nDrawMode, int nPalette); // 0x004F6480

Unicode* __fastcall sub_005267E0(Unicode* pDst, const Unicode* pSrc); // 0x005267E0

extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09


extern "C" const char gszEmptyAssertText; // 0x006CC837

#pragma pack(push, 2)

#include "D2ClientUiWidget.h"




#include "D2ClientListBox.h"

// 0x004BED10

#pragma pack(pop)

// 0x004BE770
int ListBoxImplementation::HitTestScrollDown(SMSGHANDLER_PARAMS* pMsg)
{
    const int nMouseX = pMsg->nXpos;
    const int nMouseY = pMsg->nYpos;
    if (nMouseX > tBar.nX && nMouseX < tBar.nX + 0x10)
    {
        const int nBottom = tBar.nY + tBar.nRows * 12;
        if (nMouseY > nBottom - 12 && nMouseY < nBottom)
        {
            return 1;
        }
    }
    return 0;
}

// 0x004BE7C0
int ListBoxImplementation::HitTestScrollTrack(SMSGHANDLER_PARAMS* pMsg)
{
    const int nMouseX = pMsg->nXpos;
    const int nMouseY = pMsg->nYpos;
    if (nMouseX > tBar.nX && nMouseX < tBar.nX + 0x10 && nMouseY < tBar.nY + tBar.nRows * 12 - 12 && nMouseY > tBar.nY)
    {
        return 1;
    }
    return 0;
}
