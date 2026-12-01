#include "D2SkillIds.h"
#include "D2GameTypes.h"

#include "D2GfxTypes.h"

#include "D2MultiTypes.h"

#include "D2Structs.h"

#include "D2Txt.h"

#include "D2StatIds.h"

#include "D2Win.h"

#include "D2StormTypes.h"

#include "D2Win32Types.h"

#include "D2CelContext.h"

#include "D2CmpTypes.h"

#include "D2WinTypes.h"

#include "D2WinControls.h"

#include "D2Unicode.h"

#include "D2ClientTypes.h"
#include "D2WinPopup.h"
#include "D2WinListData.h"
#include "FogApi.h"
#include "D2CommonApi.h"
#include "D2GfxApi.h"
#include "D2CMPApi.h"

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

struct D2CelFileStrc;

struct D2WinControlStrc;

struct D2WinImageClickRectStrc;

struct D2UnitStrc;

struct D2CofDataStrc;

struct Unicode;

struct tagRECT;

struct D2WinImage2Strc;

struct D2WinTimerStrc;


struct D2WinListDataStrc;

struct D2WinListStrc;

struct D2WinAccountListDataStrc;

struct D2WinAccountListStrc;

struct D2WinPopUpLineStrc;

struct D2GfxDataStrc;

struct D2CofNodeStrc;

extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09


enum D2ControlTypes
{
    D2WIN_EDITBOX = 1,
    D2WIN_IMAGE = 2,
    D2WIN_ANIMIMAGE = 3,
    D2WIN_TEXTBOX = 4,
    D2WIN_SCROLLBAR = 5,
    D2WIN_BUTTON = 6,
    D2WIN_LIST = 7,
    D2WIN_TIMER = 8,
    D2WIN_SMACK = 9,
    D2WIN_PROGRESSBAR = 10,
    D2WIN_POPUP = 11,
    D2WIN_ACCOUNTLIST = 12,
    D2WIN_IMAGE2 = 13,
};

typedef int (__stdcall* D2WinMsgHandler)(SMSGHANDLER_PARAMS* pMsg);

typedef int (__fastcall* D2WinControlFn)(D2WinControlStrc* pControl);




extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(); // 0x006CC260

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize); // 0x00681EF0

extern "C" int __cdecl strcmp(const char* szString1, const char* szString2);


void __stdcall TEXTURE_CelDraw(D2GfxDataStrc* pData, int nXPos, int nYPos, unsigned int dwGamma, int eDrawMode, unsigned char* pPalette); // 0x004F6480

void __fastcall D2Win_10117_DrawText(const Unicode* wszText, int nX, int nY, int nColor, int bCentered); // 0x00502320

int __fastcall D2Win_10127_SetFont(int nArg); // 0x00502EF0

extern void* sghPentagram; // 0x0087E96C

struct D2WinImageClickRectStrc
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;
    int (__stdcall* pCallback)(SMSGHANDLER_PARAMS* pMsg);
};

extern D2CofNodeStrc* gpCofNodeList; // 0x0087E83C

enum DrawMode
{
    DRAWMODE_NORMAL = 5,
};

int __fastcall D2Win_10058_0(D2WinControlStrc* pControl, const Unicode* pText, int nLineNum, int nColumn);         // 0x004FB790

int __stdcall CONTROL_AppendToList(D2WinControlStrc* pControl); // 0x004F9210

int __stdcall IMAGE2_HandleMouseDown(SMSGHANDLER_PARAMS* pMsg);                                             // 0x004FD5D0

extern const unsigned int gdwBitMasks[];                                                                          // 0x006CE268

void __stdcall CONTROL_RemoveFromList(void* pArg); // 0x004F9310

// 0x004FD0F0
void __fastcall IMAGE_Destroy(void* pArg)
{
    CONTROL_RemoveFromList(pArg);
}

// 0x004FD100
void __fastcall IMAGE2_Destroy(void* pArg)
{
    CONTROL_RemoveFromList(pArg);
}

// 0x004FD110
int __stdcall IMAGE_SetFrame(D2WinImageStrc* pImage, int nFrame)
{
    D2_ASSERT(pImage->eType == 2, 0x8B);
    const int nFrames = CelFileGetCelsPerDirection(pImage->pCellFile);
    if (nFrame > nFrames - 1)
    {
        nFrame = nFrames - 1;
    }
    if (nFrame < 0)
    {
        nFrame = 0;
    }
    pImage->nFrame = nFrame;
    return 1;
}

unsigned int gdwTimeoutTickCount; // 0x00841B74

// 0x004FD1F0
int __fastcall IMAGE2_Draw(D2WinControlStrc* pControl)
{
    D2WinImage2Strc* pImage = (D2WinImage2Strc*)pControl;

    D2_ASSERT(pImage->eType == D2WIN_IMAGE, 0xB6);

    if (!(pImage->dwFlags & gdwBitMasks[2]) || !(pImage->dwFlags & gdwBitMasks[0]))
    {
        return 0;
    }

    if (pImage->pCellFile)
    {
        const int nX = pImage->nImageX;
        const int nBaseY = pImage->nImageY - pImage->nHeight + 1;
        const int nColumns = (pImage->nWidth + 255) >> 8;
        const int nRows = ((pImage->nHeight + 255) >> 8) - 1;

        D2GfxDataStrc tContext;
        memset(&tContext, 0, sizeof(tContext));
        tContext.pCelFile = pImage->pCellFile;
        tContext.nDirection = 0;
        tContext.nFrame = pImage->nFrame;

        for (int i = 0; i < nRows; ++i)
        {
            for (int j = 0; j < nColumns; ++j)
            {
                TEXTURE_CelDraw(&tContext, nX + 256 * j, nBaseY + 256 * (i + 1), -1, pImage->eDrawMode, 0);
                ++tContext.nFrame;
            }
        }

        if (nRows >= 0)
        {
            for (int i = 0; i < nColumns; ++i)
            {
                TEXTURE_CelDraw(&tContext, nX + 256 * i, pImage->nImageY, -1, pImage->eDrawMode, 0);
                ++tContext.nFrame;
            }
        }
    }

    return 1;
}

// 0x004FD340
static void __stdcall IMAGE_DrawTiled(const D2BoundsStrc* pDst, const D2BoundsStrc* pSrc, D2GfxDataStrc* pGfxData)
{
    const int nSrcWidth = pSrc->nRight - pSrc->nLeft;
    const int nDstWidth = pDst->nRight - pDst->nLeft;
    const int nSrcHeight = pSrc->nBottom - pSrc->nTop;
    const int nDstHeight = pDst->nBottom - pDst->nTop;
    if (nSrcWidth == nDstWidth && nSrcHeight == nDstHeight)
    {
        TEXTURE_CelDrawClipped(pGfxData, pDst->nLeft - pSrc->nLeft, pDst->nBottom - pSrc->nBottom + 256, pDst, DRAWMODE_NORMAL);
        return;
    }

    const int nColumns = (nDstWidth + nSrcWidth - 1) / nSrcWidth;
    const int nRows = (nDstHeight + nSrcHeight - 1) / nSrcHeight;
    int nY = pDst->nTop - pSrc->nTop + 256;
    D2BoundsStrc tRect;
    for (int j = 0; j < nRows; ++j)
    {
        int nX = pDst->nLeft - pSrc->nLeft;
        for (int i = 0; i < nColumns; ++i)
        {
            tRect.nLeft = D2_MAX(pDst->nLeft, pSrc->nLeft + nX);
            tRect.nRight = D2_MIN(pDst->nRight, tRect.nLeft + nSrcWidth);
            tRect.nTop = D2_MAX(pDst->nTop, pSrc->nTop + nY - 256);
            tRect.nBottom = D2_MIN(pDst->nBottom, tRect.nTop + nSrcHeight);
            TEXTURE_CelDrawClipped(pGfxData, nX, nY, &tRect, DRAWMODE_NORMAL);
            nX += nSrcWidth;
        }
        nY += nSrcHeight;
    }
}

// 0x004FD470
int __fastcall IMAGE_Draw(D2WinControlStrc* pControl)
{
    D2WinImageStrc* pImage = (D2WinImageStrc*)pControl;

    D2_ASSERT(pImage->eType == D2WIN_IMAGE, 0x10F);

    const int nBorderX = pImage->field_4C;
    const int nBorderY = pImage->field_50;
    D2GfxDataStrc tGfxData;
    memset(&tGfxData, 0, sizeof(tGfxData));
    tGfxData.pCelFile = pImage->pCellFile;
    tGfxData.nDirection = 0;
    tGfxData.nFrame = 0;

    int nX[4];
    int nY[4];
    int nSrcY[4];
    int nSrcX[4];
    nSrcX[0] = 0;
    nSrcX[1] = nBorderX;
    nSrcX[2] = 256 - nBorderX;
    nSrcX[3] = 256;
    nSrcY[0] = 0;
    nSrcY[1] = nBorderY;
    nSrcY[2] = 256 - nBorderY;
    nSrcY[3] = 256;
    nX[0] = pImage->nImageX;
    nX[1] = pImage->nImageX + nBorderX;
    nX[2] = pImage->nImageX + pImage->nWidth - nBorderX;
    nX[3] = pImage->nImageX + pImage->nWidth;
    nY[0] = pImage->nImageY - pImage->nHeight;
    nY[1] = pImage->nImageY - pImage->nHeight + nBorderY;
    nY[2] = pImage->nImageY - nBorderY;
    nY[3] = pImage->nImageY;
    D2BoundsStrc tDst;
    D2BoundsStrc tSrc;
    for (int j = 0; j < 3; ++j)
    {
        tSrc.nTop = nSrcY[j];
        tSrc.nBottom = nSrcY[j + 1];
        for (int i = 0; i < 3; ++i)
        {
            tDst.nLeft = nX[i];
            tDst.nRight = nX[i + 1];
            tDst.nTop = nY[j];
            tDst.nBottom = nY[j + 1];
            tSrc.nLeft = nSrcX[i];
            tSrc.nRight = nSrcX[i + 1];
            IMAGE_DrawTiled(&tDst, &tSrc, &tGfxData);
        }
    }

    return 1;
}

// 0x004FD5A0
static inline int IMAGE_IsInClickRect(const D2WinImageClickRectStrc* pClickRect, int nX, int nY)
{
    const int nRectX = pClickRect->nX;
    const int nRectY = pClickRect->nY;
    if (nX >= nRectX && nY >= nRectY - pClickRect->nHeight && nX < nRectX + pClickRect->nWidth && nY < nRectY)
    {
        return 1;
    }
    return 0;
}

extern tagPOINT gtMousePosition; // 0x007D55A4

// 0x004FD5D0
int __stdcall IMAGE2_HandleMouseDown(SMSGHANDLER_PARAMS* pMsg)
{
    D2WinImage2Strc* pImage = (D2WinImage2Strc*)pMsg->hWnd;

    D2_ASSERT(pImage->eType == D2WIN_IMAGE, 0x159);

    if (!(pImage->dwFlags & gdwBitMasks[2]) || !(pImage->dwFlags & gdwBitMasks[0]))
    {
        return 0;
    }

    const int nX = gtMousePosition.x - pImage->nImageX;
    const int nY = gtMousePosition.y + pImage->nHeight - pImage->nImageY;

    D2WinImageClickRectStrc* pClickRect = pImage->pClickRect;
    if (pClickRect)
    {
        for (int i = 0; pClickRect[i].pCallback; ++i)
        {
            if (IMAGE_IsInClickRect(&pClickRect[i], nX, nY))
            {
                return pClickRect[i].pCallback(pMsg);
            }
        }
    }

    if (((D2WinImage2Strc*)pMsg->hWnd)->field_34)
    {
        return ((D2WinImage2Strc*)pMsg->hWnd)->field_34(pMsg);
    }

    return 0;
}

// 0x004FD070
int __stdcall IMAGE_SetCellFile(D2WinImageStrc* pImage, D2CelFileStrc* pCellFile, D2WinImageClickRectStrc* pClickRect)
{
    D2_ASSERT(pImage->eType == 2, 0x5F);
    pImage->pCellFile = pCellFile;
    pImage->pClickRect = pClickRect;
    return 1;
}

// 0x004FD6C0
D2WinImage2Strc* __fastcall IMAGE2_Create(int nX, int nY, int nWidth, int nHeight, D2CelFileStrc* pCellFile, D2WinMsgHandler pfnOnClick, D2WinImageClickRectStrc* pClickRect, D2WinMsgHandler pfHandleVirtualKeyInput)
{
    D2WinImage2Strc* pImage = (D2WinImage2Strc*)FOG_Alloc(sizeof(D2WinImage2Strc), ".\\Src\\D2WinImage.cpp", 0x1D, 0);
    memset(pImage, 0, sizeof(D2WinImage2Strc));
    pImage->eType = 2;
    pImage->dwFlags |= gdwBitMasks[0];
    pImage->dwFlags |= gdwBitMasks[2];
    pImage->pCellFile = pCellFile;
    pImage->nImageX = nX;
    pImage->nImageY = nY;
    pImage->nWidth = nWidth;
    pImage->nHeight = nHeight;
    pImage->pfDraw = IMAGE2_Draw;
    pImage->pNext = 0;
    pImage->pfHandleMouseDown = IMAGE2_HandleMouseDown;
    pImage->pfHandleMouseUp = 0;
    pImage->pfHandleCharInput = 0;
    pImage->pfHandleVirtualKeyInput = pfHandleVirtualKeyInput;
    pImage->field_34 = pfnOnClick;
    pImage->pClickRect = pClickRect;
    pImage->nFrame = 0;
    pImage->eDrawMode = 5;
    CONTROL_AppendToList(pImage);
    return pImage;
}

// 0x004FD770
D2WinImageStrc* __fastcall IMAGE_Create(int nX, int nY, int nWidth, int nHeight, D2CelFileStrc* pCellFile, int nField4C, int nField50)
{
    D2WinImageStrc* pImage = (D2WinImageStrc*)FOG_Alloc(sizeof(D2WinImageStrc), ".\\Src\\D2WinImage.cpp", 0x3B, 0);
    memset(pImage, 0, sizeof(D2WinImageStrc));
    pImage->eType = 2;
    pImage->dwFlags |= gdwBitMasks[0];
    pImage->dwFlags |= gdwBitMasks[2];
    pImage->pCellFile = pCellFile;
    pImage->nImageX = nX;
    pImage->nImageY = nY;
    pImage->nWidth = nWidth;
    pImage->nHeight = nHeight;
    pImage->pfDraw = IMAGE_Draw;
    pImage->pNext = 0;
    pImage->pfHandleMouseDown = IMAGE2_HandleMouseDown;
    pImage->pfHandleMouseUp = 0;
    pImage->pfHandleCharInput = 0;
    pImage->pfHandleVirtualKeyInput = 0;
    pImage->field_34 = 0;
    pImage->pClickRect = 0;
    pImage->nFrame = 0;
    pImage->eDrawMode = 5;
    pImage->field_4C = nField4C;
    pImage->field_50 = nField50;
    CONTROL_AppendToList(pImage);
    return pImage;
}

// 0x004FD0B0
int __stdcall IMAGE_SetCoordinates(D2WinImageStrc* ptImageData, int nX, int nY)
{
    D2_ASSERT(ptImageData->eType == 2, 0x6C);
    ptImageData->nImageX = nX;
    ptImageData->nImageY = nY;
    return 1;
}

// 0x004FD170
int __stdcall IMAGE_ForceNormalDrawMode(D2WinImageStrc* ptImageData, int nUnused)
{
    D2_ASSERT(ptImageData->eType == 2, 0x9D);
    ptImageData->eDrawMode = 5;
    return 1;
}

// 0x004FD1B0
int __stdcall IMAGE_GetFrameCount(D2WinImageStrc* ptImageData)
{
    D2_ASSERT(ptImageData->eType == 2, 0xA9);
    return CelFileGetCelsPerDirection(ptImageData->pCellFile);
}

extern "C" const char* gData_0072DE94[15] = { // 0x0072DE94
    "English",
    "Spanish",
    "German",
    "French",
    "Portuguese",
    "Italian",
    "Japanese",
    "Korean",
    "Simplified Chinese",
    "Traditional Chinese",
    "Polish",
    "Russian",
    "English with Korean Chat",
    "Unknown",
    "14"
};
