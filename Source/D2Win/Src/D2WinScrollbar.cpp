#include "D2Win.h"
#include "D2GfxTypes.h"

#include "D2MultiTypes.h"

#include "D2CelContext.h"

#include "D2WinTypes.h"

#include "D2Unicode.h"

#include "D2WinControls.h"

#include "D2Win32Types.h"

#include "D2StormTypes.h"
#include "D2WinPopup.h"
#include "FogApi.h"
#include "D2GfxApi.h"

#define WM_LBUTTONDOWN 0x201

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

struct D2WinControlStrc;

struct D2WinTextBoxStrc;

struct D2GfxDataStrc;

struct SMSGHANDLER_PARAMS;

struct D2WinScrollBarStrc;

struct Unicode;

struct D2WinPopUpLineStrc;

typedef int (__stdcall* D2WinMsgHandler)(SMSGHANDLER_PARAMS* pMsg);

typedef int (__fastcall* D2WinControlFn)(D2WinControlStrc* pControl);


extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern const unsigned int gdwBitMasks[]; // 0x006CE268

extern tagPOINT gtMousePosition; // 0x007D55A4


#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* destination, int value, D2_SIZE_T size); // 0x00681EF0

int __stdcall SCROLLBAR_HandleMouseDown(SMSGHANDLER_PARAMS* pMsg); // 0x00508120

enum D2C_WinControlTypes
{
    D2WIN_SCROLLBAR = 5,
    D2WIN_POPUP = 11,
};



int __stdcall CONTROL_AppendToList(D2WinControlStrc* pControl); // 0x004F9210

int __stdcall CONTROL_RemoveFromList(D2WinControlStrc* pControl); // 0x004F9310


extern D2WinPopUpStrc* gpPopUp; // 0x0087E974

// 0x00507EE0
void __fastcall SCROLLBAR_Destroy(D2WinScrollBarStrc* pScrollBar)
{
    CONTROL_RemoveFromList(pScrollBar);
}

// 0x00507EF0
extern "C" int __fastcall SCROLLBAR_GetScrollBarField48(D2WinScrollBarStrc* ptScrollbarData)
{
    D2_ASSERT(ptScrollbarData->eType == D2WIN_SCROLLBAR, 0x4B);
    return ptScrollbarData->nMaxSteps;
}

// 0x00507FA0
extern "C" int __fastcall SCROLLBAR_GetScrollBarField4C(D2WinScrollBarStrc* ptScrollbarData)
{
    D2_ASSERT(ptScrollbarData->eType == D2WIN_SCROLLBAR, 0x74);
    return ptScrollbarData->nCurrentStep;
}

// 0x00508000
extern "C" int __fastcall SCROLLBAR_SetScrollCallback(D2WinScrollBarStrc* pScrollBar, D2WinMsgHandler pfHandler)
{
    D2_ASSERT(pScrollBar->eType == D2WIN_SCROLLBAR, 0x8B);
    pScrollBar->field_5C = pfHandler;
    return 1;
}

int __fastcall SCROLLBAR_HandleMouseWheel(SMSGHANDLER_PARAMS* pMsg, D2WinScrollBarStrc* pScrollBar, int nWheelDelta); // 0x00508030

// 0x00508030
int __fastcall SCROLLBAR_HandleMouseWheel(SMSGHANDLER_PARAMS* pMsg, D2WinScrollBarStrc* ptScrollbarData, int nWheelDelta)
{
    D2_ASSERT(ptScrollbarData->eType == D2WIN_SCROLLBAR, 0x99);

    if (!ptScrollbarData->bIsStepIndicatorDragged)
    {
        if (nWheelDelta > 0)
        {
            --ptScrollbarData->nCurrentStep;
            ptScrollbarData->bIsUpperArrowPressed = 1;
        }
        else if (nWheelDelta < 0)
        {
            ++ptScrollbarData->nCurrentStep;
            ptScrollbarData->bIsLowerArrowPressed = 1;
        }

        if (ptScrollbarData->nCurrentStep < 0)
        {
            ptScrollbarData->nCurrentStep = 0;
        }
        else if (ptScrollbarData->nCurrentStep > ptScrollbarData->nMaxSteps)
        {
            ptScrollbarData->nCurrentStep = ptScrollbarData->nMaxSteps;
        }

        if (ptScrollbarData->pTextBox)
        {
            TEXTBOX_SetCurrentLine(ptScrollbarData->pTextBox, ptScrollbarData->nCurrentStep);
        }

        if (ptScrollbarData->field_5C)
        {
            ptScrollbarData->field_5C(pMsg);
        }
    }

    return 0;
}

// 0x005080C0
extern "C" void __fastcall SCROLLBAR_SetPageStep(D2WinScrollBarStrc* ptScrollbarData, int nValue)
{
    D2_ASSERT(ptScrollbarData->eType == D2WIN_SCROLLBAR, 0xCA);
    ptScrollbarData->nPageStep = nValue;
}

// 0x005080F0
extern "C" int __fastcall SCROLLBAR_GetPageStep(D2WinScrollBarStrc* pScrollBar)
{
    D2_ASSERT(pScrollBar->eType == D2WIN_SCROLLBAR, 0xD2);
    return pScrollBar->nPageStep;
}

// 0x00508370
int __fastcall SCROLLBAR_Draw(D2WinControlStrc* pControl)
{
    D2WinScrollBarStrc* pScrollBar = (D2WinScrollBarStrc*)pControl;
    D2_ASSERT(pScrollBar, 0xE7);
    D2_ASSERT(pScrollBar->eType == 5, 0xE8);
    if (!(pScrollBar->dwFlags & gdwBitMasks[2]) ||
        !(pScrollBar->dwFlags & gdwBitMasks[0]))
        return 0;

    D2CelFileStrc* pCellFile = pScrollBar->pCellFile;
    int nX = pScrollBar->nImageX;
    int nY = pScrollBar->nImageY - 1;
    if (pScrollBar->nMaxSteps)
    {
        if (!D2Win_IsMouseButtonPressed())
            pScrollBar->bIsStepIndicatorDragged = 0;
        if (pScrollBar->bIsStepIndicatorDragged)
        {
            SMSGHANDLER_PARAMS msg;
            msg.hWnd = pScrollBar;
            msg.uMessage = 0x201;
            SCROLLBAR_HandleMouseDown(&msg);
        }

        D2GfxDataStrc context;
        memset(&context, 0, sizeof(context));
        context.pCelFile = pCellFile;
        context.nDirection = 0;
        context.nFrame = pScrollBar->bIsLowerArrowPressed ? 3 : 1;
        TEXTURE_CelDraw(&context, nX, nY, -1, 5, 0);
        context.nFrame = 5;
        if (pScrollBar->nHeight - 10 > 10)
        {
            int nOffset = 10;
            do
            {
                nOffset += 10;
                nY -= 10;
                TEXTURE_CelDraw(&context, nX, nY, -1, 5, 0);
            } while (nOffset < pScrollBar->nHeight - 10);
        }
        context.nFrame = pScrollBar->bIsUpperArrowPressed != 0 ? 2 : 0;
        TEXTURE_CelDraw(&context, nX,
            pScrollBar->nImageY - pScrollBar->nHeight + 9,
            -1, 5, 0);
        context.nFrame = 4;
        TEXTURE_CelDraw(&context, nX,
            (pScrollBar->nHeight - 30) * pScrollBar->nCurrentStep / pScrollBar->nMaxSteps
                - pScrollBar->nHeight + pScrollBar->nImageY + 19,
            -1, 5, 0);
    }
    return 1;
}

// 0x00508120
int __stdcall SCROLLBAR_HandleMouseDown(SMSGHANDLER_PARAMS* pMsg)
{
    D2WinScrollBarStrc* ptScrollbarData = (D2WinScrollBarStrc*)pMsg->hWnd;
    D2_ASSERT(ptScrollbarData->eType == D2WIN_SCROLLBAR, 0x12F);

    if (pMsg->uMessage != WM_LBUTTONDOWN)
    {
        return 1;
    }

    if (!(ptScrollbarData->dwFlags & gdwBitMasks[2]) || !(ptScrollbarData->dwFlags & gdwBitMasks[0]))
    {
        return 1;
    }

    const int nMaxSteps = ptScrollbarData->nMaxSteps;
    if (!nMaxSteps)
    {
        return 1;
    }

    const int nX = gtMousePosition.x - ptScrollbarData->nImageX;
    const int nY = ptScrollbarData->nHeight - ptScrollbarData->nImageY + gtMousePosition.y;
    if (nX < 0 || nX > ptScrollbarData->nWidth)
    {
        return 0;
    }

    int nValue = ptScrollbarData->nHeight - 10;
    const int nRange = ptScrollbarData->nHeight - 30;

    const int nCurrentStep = ptScrollbarData->nCurrentStep;
    const int nIndicatorY = nCurrentStep * nRange / nMaxSteps + 10;
    if (nY >= nIndicatorY && nY <= nIndicatorY + 10)
    {
        ptScrollbarData->bIsStepIndicatorDragged = 1;
    }

    if (nY < 11 && !ptScrollbarData->bIsLowerArrowPressed && !ptScrollbarData->bIsStepIndicatorDragged)
    {
        ptScrollbarData->bIsUpperArrowPressed = 1;
        ptScrollbarData->nCurrentStep = nCurrentStep - 1;
    }
    else if (nY > nValue && !ptScrollbarData->bIsUpperArrowPressed && !ptScrollbarData->bIsStepIndicatorDragged)
    {
        ptScrollbarData->bIsLowerArrowPressed = 1;
        ptScrollbarData->nCurrentStep = nCurrentStep + 1;
    }
    else if (!ptScrollbarData->bIsLowerArrowPressed && !ptScrollbarData->bIsUpperArrowPressed)
    {
        if (ptScrollbarData->bIsStepIndicatorDragged)
        {
            ptScrollbarData->nCurrentStep = (nY - 11) * nMaxSteps / nRange;
        }
        else
        {
            nValue = ptScrollbarData->nPageStep;
            if (!nValue)
            {
                int nPages = nRange / 10;
                if (!nPages)
                {
                    nPages = 1;
                }

                nValue = ptScrollbarData->nMaxSteps / nPages;
                if (!nValue)
                {
                    nValue = 1;
                }
            }

            const int nStepY = ptScrollbarData->nCurrentStep * nRange / ptScrollbarData->nMaxSteps + 10;
            if (nY < nStepY)
            {
                ptScrollbarData->nCurrentStep = nCurrentStep - nValue;
            }
            else if (nY > nStepY + 10)
            {
                ptScrollbarData->nCurrentStep = nCurrentStep + nValue;
            }
        }
    }

    if (ptScrollbarData->nCurrentStep < 0)
    {
        ptScrollbarData->nCurrentStep = 0;
    }
    else if (ptScrollbarData->nCurrentStep > ptScrollbarData->nMaxSteps)
    {
        ptScrollbarData->nCurrentStep = ptScrollbarData->nMaxSteps;
    }

    if (ptScrollbarData->pTextBox && pMsg->uMessage == WM_LBUTTONDOWN)
    {
        TEXTBOX_SetCurrentLine(ptScrollbarData->pTextBox, ptScrollbarData->nCurrentStep);
    }

    if (ptScrollbarData->field_5C)
    {
        ptScrollbarData->field_5C(pMsg);
    }

    if (ptScrollbarData->field_34)
    {
        return ptScrollbarData->field_34(pMsg);
    }

    return 0;
}

// 0x00507F20
int __fastcall SCROLLBAR_SetMaxSteps(D2WinScrollBarStrc* ptScrollbarData, int nMaxSteps)
{
    D2_ASSERT(ptScrollbarData->eType == D2WIN_SCROLLBAR, 0x56);
    ptScrollbarData->nMaxSteps = nMaxSteps > 0 ? nMaxSteps : 0;
    return 1;
}

// 0x00507F60
int __fastcall SCROLLBAR_SetCurrentStep(D2WinScrollBarStrc* ptScrollbarData, int nCurrentStep)
{
    D2_ASSERT(ptScrollbarData->eType == D2WIN_SCROLLBAR, 0x65);
    if (nCurrentStep > ptScrollbarData->nMaxSteps)
        nCurrentStep = ptScrollbarData->nMaxSteps;
    ptScrollbarData->nCurrentStep = nCurrentStep;
    return 1;
}

// 0x00507FD0
int __fastcall SCROLLBAR_SetTextBox(D2WinScrollBarStrc* pScrollBar, D2WinTextBoxStrc* pTextBox)
{
    D2_ASSERT(pScrollBar->eType == D2WIN_SCROLLBAR, 0x7F);
    pScrollBar->pTextBox = pTextBox;
    return 1;
}

// 0x00508310
int __stdcall SCROLLBAR_HandleMouseUp(SMSGHANDLER_PARAMS* pMsg)
{
    D2WinScrollBarStrc* pScrollBar = (D2WinScrollBarStrc*)pMsg->hWnd;
    D2_ASSERT(pScrollBar->eType == D2WIN_SCROLLBAR, 0x1B0);
    if (pScrollBar->bIsUpperArrowPressed || pScrollBar->bIsLowerArrowPressed || pScrollBar->bIsStepIndicatorDragged)
    {
        pScrollBar->bIsUpperArrowPressed = 0;
        pScrollBar->bIsLowerArrowPressed = 0;
        pScrollBar->bIsStepIndicatorDragged = 0;
        return 1;
    }
    return 0;
}

// 0x005084F0
D2WinScrollBarStrc* __fastcall SCROLLBAR_Create(int nX, int nY, int nWidth, int nHeight, D2CelFileStrc* pCellFile, D2WinMsgHandler pfnHandler)
{
    D2WinScrollBarStrc* pScrollBar = (D2WinScrollBarStrc*)FOG_Alloc(sizeof(D2WinScrollBarStrc), ".\\Src\\D2WinScrollbar.cpp", 0x1C, 0);
    memset(pScrollBar, 0, sizeof(D2WinScrollBarStrc));
    pScrollBar->eType = D2WIN_SCROLLBAR;
    pScrollBar->dwFlags |= gdwBitMasks[0];
    pScrollBar->dwFlags |= gdwBitMasks[2];
    pScrollBar->pCellFile = pCellFile;
    pScrollBar->nImageX = nX;
    pScrollBar->nImageY = nY;
    pScrollBar->nWidth = nWidth;
    pScrollBar->nHeight = nHeight;
    pScrollBar->pfDraw = SCROLLBAR_Draw;
    pScrollBar->pNext = 0;
    pScrollBar->pfHandleMouseDown = SCROLLBAR_HandleMouseDown;
    pScrollBar->pfHandleMouseUp = SCROLLBAR_HandleMouseUp;
    pScrollBar->pfHandleCharInput = 0;
    pScrollBar->pfHandleVirtualKeyInput = 0;
    pScrollBar->field_34 = pfnHandler;
    pScrollBar->bIsUpperArrowPressed = 0;
    pScrollBar->bIsLowerArrowPressed = 0;
    pScrollBar->nMaxSteps = 0;
    pScrollBar->nCurrentStep = 0;
    pScrollBar->pTextBox = 0;
    pScrollBar->field_5C = 0;
    pScrollBar->nPageStep = 0;
    CONTROL_AppendToList(pScrollBar);
    return pScrollBar;
}

extern "C" const char* gData_0072F0C4[15] = { // 0x0072F0C4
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
