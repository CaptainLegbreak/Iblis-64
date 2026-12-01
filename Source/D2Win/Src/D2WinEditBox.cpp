#include "D2Win.h"

#include "D2Win32Types.h"

#include "D2StormTypes.h"

#include "D2WinControls.h"

#include "D2CelContext.h"

#include "D2WinTypes.h"
#include "FogApi.h"
#include "D2LangApi.h"
#include "D2CMPApi.h"


#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

struct Unicode;

struct D2WinEditBoxStrc;

struct UnicodeChar;

struct SMSGHANDLER_PARAMS;

struct Unicode
{
    unsigned short wChar;
    static Unicode* __fastcall strcat(Unicode* pDest, const Unicode* pSource);                             // 0x00526700
    static Unicode* __fastcall strncpy(Unicode* pDest, const Unicode* pSource, int nCount);                // 0x00526790
    static Unicode* __fastcall win2Unicode(Unicode* pDest, const char* szSource, int nCount);              // 0x00526F20
};

typedef void (__stdcall* D2WinEditBoxEnterFn)(Unicode* pText);

typedef int (__stdcall* D2WinMsgHandler)(SMSGHANDLER_PARAMS* pMsg);


extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

int __fastcall UNICODE_StrLen(const Unicode* pString); // 0x00526800

Unicode* __fastcall sub_005267E0(Unicode* pDst, const Unicode* pSrc); // 0x005267E0




struct UnicodeChar : Unicode
{
    UnicodeChar();                                                                                          // 0x0042F530
};

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize); // 0x00681EF0

int __stdcall CONTROL_SetFocusedEditBox(D2WinEditBoxStrc* pEditBox); // 0x004F91C0

int __fastcall FONT_GetPartialTextWidth(const Unicode* wszText, int nTextLength); // 0x005017D0

int __fastcall D2Win_10121_GetTextWidth(const Unicode* wszText); // 0x00501820


int __fastcall D2Win_10127_SetFont(int nArg); // 0x00502EF0

void __fastcall sub_00526F20_ToUnicode(Unicode* pDst, const char* szSrc, int nMaxLength); // 0x00526F20


extern "C" D2_SIZE_T __cdecl strlen(const char* szString);

extern "C" char* __cdecl strcpy(char* szDest, const char* szSource);

extern "C" int __fastcall sub_004FDA80_IsColorCodePrefix(const Unicode* pChar); // 0x004FDA80

extern "C" unsigned short* __fastcall sub_005267E0_2(unsigned short* pDst, const unsigned short* pSrc); // 0x005267E0

extern "C" int __fastcall UNICODE_StrLen(const unsigned short* pText); // 0x00526800

const char* __cdecl EDITBOX_GetClipboardText(); // 0x004FDB40

int __fastcall EDITBOX_SetClipboardText(const char* szText); // 0x004FDBB0

int __fastcall EDITBOX_SelectAll(D2WinEditBoxStrc* pEditBox); // 0x004FDD00

unsigned int __fastcall FONT_IsCharValid(char nChar); // 0x00502550

static void EDITBOX_DeleteSelection(D2WinEditBoxStrc* pEditBox); // 0x004FE9F0

struct D2WinControlStrc;



#define D2WIN_MAX(a, b) (((a) > (b)) ? (a) : (b))

#define D2WIN_MIN(a, b) (((a) < (b)) ? (a) : (b))


extern "C" void* __cdecl memmove(void* pDst, const void* pSrc, D2_SIZE_T nSize);                         // 0x00683840

extern const unsigned int gdwBitMasks[];                                                                          // 0x006CE268



static int EDITBOX_HasSelection(D2WinEditBoxStrc* pEditBox); // 0x004FDC70

static void EDITBOX_DeleteSelection(D2WinEditBoxStrc* pEditBox); // 0x004FE9F0

static void EDITBOX_UpdateVisibleChars(D2WinEditBoxStrc* pEditBox); // 0x004FE7C0

enum { FIRST_DIGIT = 48, LAST_DIGIT = 57 };

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void); // 0x006CC260

extern tagPOINT gtMousePosition; // 0x007D55A4

void __cdecl EDITBOX_UpdateVisibleChars(); // 0x004FE7C0

#define EDITBOX_MIN(a, b) ((a) < (b) ? (a) : (b))

#define EDITBOX_MAX(a, b) ((a) > (b) ? (a) : (b))

struct D2GfxDataStrc;

void __fastcall D2Win_10131_GetTextDimensions(const Unicode* pText, int* pWidth, int* pHeight); // 0x00502520

void __fastcall D2Win_10117_DrawText(const Unicode* wszText, int nX, int nY, int nColor, int bCentered); // 0x00502320

void __stdcall D2GFX_DrawBox(int nXStart, int nYStart, int nXEnd, int nYEnd, unsigned char nColor, int eDrawMode); // 0x004F6300

int __stdcall EDITBOX_HandleSingleLineMouseDown(SMSGHANDLER_PARAMS* pMsg); // 0x004FFBF0

void __stdcall TEXTURE_CelDraw(D2GfxDataStrc* pData, int nXPos, int nYPos, unsigned int dwGamma, int eDrawMode, unsigned char* pPalette); // 0x004F6480

void __fastcall FONT_DrawHighlightedText(const Unicode* wszText, int nX, int nY, int nColor, int nDrawMode, int nTextColor); // 0x00502480

D2WinEditBoxStrc* gpLastClickedEditBox; // 0x00841B78

static unsigned long gdwEditBoxLastClickTick; // 0x00841B7C

typedef int (__fastcall* D2WinControlFn)(D2WinControlStrc* pControl);

struct D2WinFontAndColorStrc
{
    int eFont;
    int nColor;
};

int __stdcall CONTROL_AppendToList(D2WinControlStrc* pControl); // 0x004F9210

int __stdcall EDITBOX_HandleMouseUp(SMSGHANDLER_PARAMS* pMsg);                                              // 0x004FE350

int __fastcall EDITBOX_DrawMultiLine(D2WinEditBoxStrc* pEditBox);                                     // 0x004FF620

int __fastcall EDITBOX_DrawSingleLine(D2WinEditBoxStrc* pEditBox);                                        // 0x004FFE50

int __stdcall CONTROL_RemoveFromList(D2WinControlStrc* pControl); // 0x004F9310

extern "C" __declspec(dllimport) int __stdcall CloseClipboard();                                            // 0x006CC51C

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

extern "C" __declspec(dllimport) int __stdcall EmptyClipboard();                                            // 0x006CC530

extern "C" __declspec(dllimport) void* __stdcall GetClipboardData(unsigned int uFormat);                    // 0x006CC454

extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int uFlags, unsigned int dwBytes);    // 0x006CC36C

extern "C" __declspec(dllimport) void* __stdcall GlobalLock(void* hMem);                                    // 0x006CC368

extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* hMem);                                    // 0x006CC364

extern "C" __declspec(dllimport) int __stdcall IsClipboardFormatAvailable(unsigned int uFormat);            // 0x006CC528

static void* ghClipboardData;                                                                      // 0x00841D80

char gszClipboardText[0x200];                                                                      // 0x00841B80

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, D2_SIZE_T nSize);                          // 0x006829C0

void* __cdecl WINDOW_GetWindow();                                                                              // 0x004F59A0

extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* hMem);                                    // 0x006CC370

extern "C" __declspec(dllimport) int __stdcall OpenClipboard(void* hWnd);                                   // 0x006CC524

extern "C" __declspec(dllimport) void* __stdcall SetClipboardData(unsigned int uFormat, void* hMem);        // 0x006CC52C

// 0x004FDC70
static inline int EDITBOX_HasSelection(D2WinEditBoxStrc* pEditBox)
{
    D2_ASSERT(pEditBox, 0x198);
    D2_ASSERT(pEditBox->eType == 1, 0x19A);
    if (pEditBox->nSelectionStart != -1 && pEditBox->nSelectionStart != pEditBox->nSelectionEnd)
        return 1;
    return 0;
}

// 0x004FDCC0
void __fastcall EDITBOX_ClearSelection(D2WinEditBoxStrc* ptEditData)
{
    D2_ASSERT(ptEditData, 0x1A4);
    D2_ASSERT(ptEditData->eType == D2WIN_EDITBOX, 0x1A6);
    ptEditData->nSelectionStart = -1;
    ptEditData->nSelectionEnd = 0;
}

// 0x004FDE30
static int __stdcall EDITBOX_GetTextHeight(const Unicode* wszText, D2WinEditBoxStrc* ptEditData)
{
    D2_ASSERT(ptEditData, 0x5EA);
    D2_ASSERT(ptEditData->eType == 1, 0x5EC);
    Unicode wszDash[2];
    D2Win_10127_SetFont(ptEditData->eFont);
    const int nStartY = FONT_GetFontHeight() + (ptEditData->nTextInsetY - ptEditData->nHeight) + ptEditData->nImageY;
    char szDash[] = "_";
    wszDash[0].wChar = 0;
    wszDash[1].wChar = 0;
    Unicode::win2Unicode(wszDash, szDash, 2);
    const int nDashWidth = FONT_GetPartialTextWidth(wszDash, 2);
    Unicode wszLine[256];
    for (int i = 0; i < 256; ++i)
    {
        wszLine[i].wChar = 0;
    }
    char szText[256];
    UNICODE_ToAscii(szText, wszText, 256);
    const char* pLine = szText;
    const char* pChar = szText;
    int nY = nStartY;
    const int nLineHeight = FONT_GetFontHeight();
    const int nMaxWidth = ptEditData->nWidth - 2 * ptEditData->nTextInsetX;
    while (*pChar)
    {
        int nPos = pChar - pLine;
        int bWrapped = 0;
        char szLine[256];
        memset(szLine, 0, sizeof(szLine));
        while (*pChar && *pChar != '\r' && *pChar != '\n')
        {
            szLine[nPos] = *pChar;
            Unicode::win2Unicode(wszLine, szLine, 256);
            if (FONT_GetPartialTextWidth(wszLine, nPos) + nDashWidth > nMaxWidth)
            {
                bWrapped = 1;
                break;
            }
            ++pChar;
            ++nPos;
        }
        Unicode::win2Unicode(wszLine, szLine, 256);
        if (bWrapped)
        {
            nY += nLineHeight;
        }
        if (*pChar == '\r')
        {
            if (pChar[1] == '\n')
            {
                do
                {
                    if (pChar[1] != '\n')
                    {
                        break;
                    }
                    pChar += 2;
                    nY += nLineHeight;
                }
                while (*pChar == '\r');
            }
            else
            {
                do
                {
                    ++pChar;
                    nY += nLineHeight;
                }
                while (*pChar == '\r');
            }
        }
        pLine = pChar;
    }
    return nY - nStartY;
}

// 0x004FDFF0
static void __stdcall EDITBOX_GetCaretPosition(int* pX, int* pY, D2WinEditBoxStrc* ptEditData)
{
    D2_ASSERT(ptEditData, 0x648);
    D2_ASSERT(ptEditData->eType == 1, 0x64A);
    Unicode wszCopy[300];
    for (int i = 0; i < 300; ++i)
    {
        wszCopy[i].wChar = 0;
    }
    Unicode wszDash[2];
    D2Win_10127_SetFont(ptEditData->eFont);
    const int nStartX = ptEditData->nImageX + ptEditData->nTextInsetX;
    const int nStartY = FONT_GetFontHeight() + (ptEditData->nTextInsetY - ptEditData->nHeight) + ptEditData->nImageY;
    sub_005267E0(wszCopy, (Unicode*)ptEditData->wszText);
    char szDash[] = "_";
    wszDash[0].wChar = 0;
    wszDash[1].wChar = 0;
    sub_00526F20_ToUnicode(wszDash, szDash, 2);
    const int nDashWidth = FONT_GetPartialTextWidth(wszDash, 2);
    Unicode wszLine[256];
    for (int i = 0; i < 256; ++i)
    {
        wszLine[i].wChar = 0;
    }
    char szText[256];
    UNICODE_ToAscii(szText, (Unicode*)ptEditData->wszText, 256);
    const char* pLine = szText;
    const char* pChar = szText;
    int nY = nStartY;
    const int nLineHeight = FONT_GetFontHeight();
    const int nMaxWidth = ptEditData->nWidth - 2 * ptEditData->nTextInsetX;
    const int nMaxHeight = ptEditData->nHeight - 2 * ptEditData->nTextInsetY;
    *pX = -1;
    *pY = -1;
    while (*pChar)
    {
        if (nY - nStartY >= nMaxHeight)
        {
            break;
        }
        int nPos = pChar - pLine;
        int bWrapped = 0;
        char szLine[256];
        memset(szLine, 0, sizeof(szLine));
        while (*pChar && *pChar != '\r' && *pChar != '\n')
        {
            szLine[nPos] = *pChar;
            sub_00526F20_ToUnicode(wszLine, szLine, 256);
            if (FONT_GetPartialTextWidth(wszLine, nPos) + nDashWidth > nMaxWidth)
            {
                bWrapped = 1;
                break;
            }
            ++pChar;
            ++nPos;
        }
        const int nCaret = ptEditData->nCaretPosition - (pLine - szText);
        if (*pX == -1 && nCaret >= 0 && nCaret <= nPos)
        {
            int nX = nStartX;
            if (nCaret)
            {
                sub_00526F20_ToUnicode(wszLine, szLine, 256);
                nX += FONT_GetPartialTextWidth(wszLine, nCaret);
            }
            *pX = nX;
            *pY = nY;
        }
        if (bWrapped)
        {
            nY += nLineHeight;
        }
        if (*pChar == '\r')
        {
            if (pChar[1] == '\n')
            {
                do
                {
                    if (pChar[1] != '\n')
                    {
                        break;
                    }
                    pChar += 2;
                    nY += nLineHeight;
                    if (*pX == -1 && ptEditData->nCaretPosition == pChar - szText && nY - nStartY < nMaxHeight)
                    {
                        *pX = nStartX;
                        *pY = nY;
                    }
                }
                while (*pChar == '\r');
            }
            else
            {
                do
                {
                    ++pChar;
                    nY += nLineHeight;
                    if (*pX == -1 && ptEditData->nCaretPosition == pChar - szText && nY - nStartY < nMaxHeight)
                    {
                        *pX = nStartX;
                        *pY = nY;
                    }
                }
                while (*pChar == '\r');
            }
        }
        pLine = pChar;
    }
    if (*pX != -1)
    {
        *pX = *pX - ptEditData->nImageX - 1;
        *pY += ptEditData->nHeight - ptEditData->nImageY - 1;
        *pX = D2WIN_MIN(D2WIN_MAX(*pX, ptEditData->nTextInsetX), ptEditData->nWidth - ptEditData->nTextInsetX - 1);
        *pY = D2WIN_MIN(D2WIN_MAX(*pY, ptEditData->nTextInsetY), ptEditData->nHeight - ptEditData->nTextInsetY - 1);
    }
}

extern tagPOINT gtMousePosition; // 0x007D55A4


// 0x004FE710
int __stdcall EDITBOX_HandleMultiLineMouseDown(SMSGHANDLER_PARAMS* pMsg)
{
    D2WinEditBoxStrc* pEditBox = (D2WinEditBoxStrc*)pMsg->hWnd;

    D2_ASSERT(pEditBox, 0x7E5);
    D2_ASSERT(pEditBox->eType == D2WIN_EDITBOX, 0x7E6);

    const int nX = gtMousePosition.x - pEditBox->nTextInsetX - pEditBox->nImageX;
    const int nY = gtMousePosition.y + pEditBox->nHeight - pEditBox->nTextInsetY - pEditBox->nImageY;
    return EDITBOX_PlaceMultiLineCaret(pMsg, nX, nY);
}

// 0x004FF050
int __fastcall EDITBOX_HandleKeyDown(D2WinEditBoxStrc* ptEditData, char nKey)
{
    Unicode* pChar;
    D2_ASSERT(ptEditData, 0x300);
    D2_ASSERT(ptEditData->eType == 1, 0x302);
    if (!(ptEditData->dwFlags & gdwBitMasks[2]) || !(ptEditData->dwFlags & gdwBitMasks[0]))
    {
        return 0;
    }
    pChar = (Unicode*)&ptEditData->wszText[ptEditData->nCaretPosition];
    int bChanged = 0;
    int bDeleted = 0;
    const int bShift = ((unsigned int)GetKeyState(0x10) >> 15) & 1;
    switch (nKey)
    {
    case 8:
    case 46:
        if (EDITBOX_HasSelection(ptEditData))
        {
            EDITBOX_DeleteSelection(ptEditData);
            bChanged = 1;
            bDeleted = 1;
            pChar = (Unicode*)&ptEditData->wszText[ptEditData->nCaretPosition];
        }
        break;
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
        if (bShift)
        {
            if (ptEditData->nSelectionStart == -1)
            {
                ptEditData->nSelectionStart = ptEditData->nCaretPosition;
                ptEditData->nSelectionEnd = ptEditData->nCaretPosition;
            }
        }
        else
        {
            EDITBOX_ClearSelection(ptEditData);
        }
        break;
    }
    switch (nKey)
    {
    case 36:
        pChar = (Unicode*)ptEditData->wszText;
        if (bShift)
        {
            ptEditData->nSelectionEnd = 0;
        }
        break;
    case 35:
        while (pChar->wChar)
        {
            ++pChar;
        }
        if (bShift)
        {
            ptEditData->nSelectionEnd = pChar - (Unicode*)ptEditData->wszText;
        }
        break;
    case 38:
        if (ptEditData->dwEditBoxFlags & 8)
        {
            int nX;
            int nY;
            EDITBOX_GetCaretPosition(&nX, &nY, ptEditData);
            const int nLineHeight = FONT_GetFontHeight();
            SMSGHANDLER_PARAMS msg;
            msg.hWnd = ptEditData;
            msg.uMessage = 0;
            EDITBOX_PlaceMultiLineCaret(&msg, nX, nY - nLineHeight);
            pChar = (Unicode*)&ptEditData->wszText[ptEditData->nCaretPosition];
        }
        else
        {
            pChar = (Unicode*)ptEditData->wszText;
            if (bShift)
            {
                ptEditData->nSelectionEnd = 0;
            }
        }
        break;
    case 40:
        if (ptEditData->dwEditBoxFlags & 8)
        {
            int nX;
            int nY;
            EDITBOX_GetCaretPosition(&nX, &nY, ptEditData);
            const int nLineHeight = FONT_GetFontHeight();
            SMSGHANDLER_PARAMS msg;
            msg.hWnd = ptEditData;
            msg.uMessage = 0;
            EDITBOX_PlaceMultiLineCaret(&msg, nX, nY + nLineHeight);
            pChar = (Unicode*)&ptEditData->wszText[ptEditData->nCaretPosition];
        }
        else
        {
            while (pChar->wChar)
            {
                ++pChar;
            }
            if (bShift)
            {
                ptEditData->nSelectionEnd = pChar - (Unicode*)ptEditData->wszText;
            }
        }
        break;
    case 37:
        --pChar;
        if (pChar->wChar == '\n')
        {
            --pChar;
        }
        if (pChar < (Unicode*)ptEditData->wszText)
        {
            pChar = (Unicode*)ptEditData->wszText;
        }
        else if (bShift && ptEditData->nSelectionStart != -1)
        {
            ptEditData->nSelectionEnd = pChar - (Unicode*)ptEditData->wszText;
        }
        break;
    case 39:
        if (pChar->wChar)
        {
            ++pChar;
            if (pChar->wChar && pChar->wChar == '\n')
            {
                ++pChar;
            }
            if (bShift && ptEditData->nSelectionStart != -1)
            {
                ptEditData->nSelectionEnd = pChar - (Unicode*)ptEditData->wszText;
            }
        }
        break;
    case 8:
        if (pChar > (Unicode*)ptEditData->wszText && !bDeleted)
        {
            --pChar;
            const int nLength = UNICODE_StrLen(pChar + 1) + 1;
            memmove(pChar, pChar + 1, 2 * nLength);
            if (pChar > (Unicode*)ptEditData->wszText && pChar[-1].wChar == '\r')
            {
                --pChar;
                memmove(pChar, pChar + 1, 2 * nLength);
            }
            bChanged = 1;
        }
        break;
    case 46:
        if (pChar->wChar && !bDeleted)
        {
            const int nLength = UNICODE_StrLen(pChar + 1) + 1;
            memmove(pChar, pChar + 1, 2 * nLength);
            if (pChar->wChar && pChar->wChar == '\n')
            {
                memmove(pChar, pChar + 1, 2 * (nLength - 1));
            }
            bChanged = 1;
        }
        break;
    case 13:
        if (ptEditData->pfOnEnter)
        {
            const unsigned int bKeepFocus = ptEditData->dwEditBoxFlags & 2;
            ++gnWinCallbackDepth;
            ((D2WinEditBoxEnterFn)ptEditData->pfOnEnter)((Unicode*)ptEditData->wszText);
            --gnWinCallbackDepth;
            if (bKeepFocus)
            {
                pChar = (Unicode*)&ptEditData->wszText[ptEditData->nCaretPosition];
            }
            else
            {
                goto done;
            }
        }
        break;
    case 27:
        if (ptEditData->pfOnEnter)
        {
            ++gnWinCallbackDepth;
            ((D2WinEditBoxEnterFn)ptEditData->pfOnEnter)(0);
            --gnWinCallbackDepth;
        }
    done:
        return 1;
    case 9:
    {
        D2WinEditBoxStrc* pFocus;
        if (GetKeyState(0x10) >= 0)
        {
            pFocus = ptEditData->pNext;
            if (!pFocus)
            {
                return 1;
            }
            do
            {
                if (pFocus == ptEditData)
                {
                    break;
                }
                if ((pFocus->dwFlags & gdwBitMasks[2]) && (pFocus->dwFlags & gdwBitMasks[0]))
                {
                    break;
                }
                pFocus = pFocus->pNext;
            }
            while (pFocus);
        }
        else
        {
            pFocus = ptEditData->pPrevious;
            if (!pFocus)
            {
                return 1;
            }
            do
            {
                if (pFocus == ptEditData)
                {
                    break;
                }
                if ((pFocus->dwFlags & gdwBitMasks[2]) && (pFocus->dwFlags & gdwBitMasks[0]))
                {
                    break;
                }
                pFocus = pFocus->pPrevious;
            }
            while (pFocus);
        }
        CONTROL_SetFocusedEditBox(pFocus);
        EDITBOX_SelectAll(pFocus);
        return 1;
    }
    case 112:
        return 0;
    }
    ptEditData->nCaretPosition = pChar - (Unicode*)ptEditData->wszText;
    EDITBOX_UpdateVisibleChars(ptEditData);
    if (bChanged && ptEditData->pfFilter && !ptEditData->pfFilter(ptEditData, ptEditData->nCaretPosition, &nKey) && nKey != 8 && nKey != 46)
    {
        return 0;
    }
    if (ptEditData->pfOnChange)
    {
        ptEditData->pfOnChange(0);
    }
    return 1;
}

// 0x004FE3B0
int __stdcall EDITBOX_PlaceMultiLineCaret(SMSGHANDLER_PARAMS* pMsg, int nX, int nY)
{
    D2WinEditBoxStrc* ptEditData = (D2WinEditBoxStrc*)pMsg->hWnd;

    D2_ASSERT(ptEditData, 0x74E);
    D2_ASSERT(ptEditData->eType == 1, 0x74F);

    if (!(ptEditData->dwFlags & gdwBitMasks[2]) || !(ptEditData->dwFlags & gdwBitMasks[0]))
    {
        return 0;
    }

    CONTROL_SetFocusedEditBox(ptEditData);
    if (ptEditData->bMouseSelecting)
    {
        nX = D2WIN_MIN(D2WIN_MAX(nX, ptEditData->nTextInsetX), ptEditData->nWidth - ptEditData->nTextInsetX - 1);
        nY = D2WIN_MIN(D2WIN_MAX(nY, ptEditData->nTextInsetY), ptEditData->nHeight - ptEditData->nTextInsetY - 1);
    }

    if (nX >= -ptEditData->nTextInsetX && nX < ptEditData->nWidth - ptEditData->nTextInsetX
        && nY >= -ptEditData->nTextInsetY && nY < ptEditData->nHeight - ptEditData->nTextInsetY)
    {
        D2Win_10127_SetFont(ptEditData->eFont);
        char szDash[] = "_";
        UnicodeChar wszDash[2];
        sub_00526F20_ToUnicode(wszDash, szDash, 2);
        const int nDashWidth = D2Win_10121_GetTextWidth(wszDash);
        char szText[256];
        UNICODE_ToAscii(szText, (Unicode*)ptEditData->wszText, 256);
        const char* pLine = szText;
        const char* pChar = szText;
        int nLineY = 0;
        int nLineHeight = FONT_GetFontHeight();
        const int nMaxWidth = ptEditData->nWidth - 2 * ptEditData->nTextInsetX;
        int bFound = 0;
        int nOldCaret = -1;
        while (*pChar)
        {
            UnicodeChar wszLine[256];
            int nPos = pChar - pLine;
            int bWrapped = 0;
            char szLine[256];
            memset(szLine, 0, sizeof(szLine));
            while (*pChar && *pChar != '\r' && *pChar != '\n')
            {
                szLine[nPos] = *pChar;
                sub_00526F20_ToUnicode(wszLine, szLine, 256);
                if (FONT_GetPartialTextWidth(wszLine, nPos) + nDashWidth > nMaxWidth)
                {
                    bWrapped = 1;
                    break;
                }
                ++pChar;
                ++nPos;
            }

            const int nNextLineY = nLineY + nLineHeight;
            if (nY >= nLineY && nY < nNextLineY)
            {
                int nChars = 1;
                sub_00526F20_ToUnicode(wszLine, szLine, 256);
                while (nX > FONT_GetPartialTextWidth(wszLine, nChars))
                {
                    if (nChars > nPos)
                    {
                        break;
                    }
                    ++nChars;
                }
                nOldCaret = ptEditData->nCaretPosition;
                ptEditData->nCaretPosition = pLine - szText + nChars - 1;
                bFound = 1;
            }

            if (!bWrapped)
            {
                if (*pChar == '\r')
                {
                    if (pChar[1] != '\n')
                    {
                        ++pChar;
                        nLineY += nLineHeight;
                    }
                    else
                    {
                        pChar += 2;
                        nLineY += nLineHeight;
                    }
                }
            }
            else
            {
                nLineY += nLineHeight;
            }
            pLine = pChar;
        }

        if (!bFound)
        {
            nOldCaret = ptEditData->nCaretPosition;
            ptEditData->nCaretPosition = UNICODE_StrLen((Unicode*)ptEditData->wszText);
        }

        if ((((unsigned int)GetKeyState(0x10) & 0x8000) || ptEditData->bMouseSelecting) && nOldCaret != -1)
        {
            if (ptEditData->nSelectionStart == -1)
            {
                ptEditData->nSelectionStart = nOldCaret;
            }
            ptEditData->nSelectionEnd = ptEditData->nCaretPosition;
        }
        else
        {
            EDITBOX_ClearSelection(ptEditData);
        }
    }

    if (pMsg->uMessage == 0x201)
    {
        ptEditData->bMouseSelecting = 1;
    }

    if (ptEditData->field_34)
    {
        return ptEditData->field_34(pMsg);
    }

    return 0;
}

// 0x004FE770
int __stdcall D2Win_10078_IsNumber(D2WinControlStrc* pControl, int nUnused, const char* pChar)
{
    return *pChar>=FIRST_DIGIT && *pChar<=LAST_DIGIT;
}

// 0x004FE7C0
static void EDITBOX_UpdateVisibleChars(D2WinEditBoxStrc* pEditBox)
{
    D2Win_10127_SetFont(pEditBox->eFont);
    int nAvail = pEditBox->nWidth - 2 * pEditBox->nTextInsetX;
    const int nLength = UNICODE_StrLen((Unicode*)pEditBox->wszText);
    Unicode wszText[300];
    for (int i = 0; i < 300; ++i)
    {
        wszText[i].wChar = 0;
    }
    if (pEditBox->dwEditBoxFlags & 1)
    {
        char szStar[] = "*";
        Unicode wszStar[2];
        wszStar[0].wChar = 0;
        wszStar[1].wChar = 0;
        sub_00526F20_ToUnicode(wszStar, szStar, 2);
        if (nLength > 0)
        {
            for (int i = 0; i < nLength; ++i)
            {
                wszText[i] = wszStar[0];
            }
        }
    }
    else
    {
        sub_005267E0(wszText, (Unicode*)pEditBox->wszText);
    }
    const int nTextWidth = D2Win_10121_GetTextWidth(wszText);
    char szDash[] = "_";
    Unicode wszDash[2];
    wszDash[0].wChar = 0;
    wszDash[1].wChar = 0;
    sub_00526F20_ToUnicode(wszDash, szDash, 2);
    const int nDashWidth = D2Win_10121_GetTextWidth(wszDash);
    const int nWidth = pEditBox->nCaretPosition == nLength ? nTextWidth + nDashWidth : nTextWidth;
    if (nWidth > nAvail)
    {
        if (pEditBox->nCaretPosition == nLength)
        {
            nAvail -= nDashWidth;
        }
        if (pEditBox->nCaretPosition > pEditBox->nLastVisibleChar)
        {
            pEditBox->nLastVisibleChar = pEditBox->nCaretPosition;
            pEditBox->nFirstVisibleChar = pEditBox->nCaretPosition - 1;
            while (pEditBox->nFirstVisibleChar)
            {
                if (FONT_GetPartialTextWidth(&wszText[pEditBox->nFirstVisibleChar], pEditBox->nLastVisibleChar - pEditBox->nFirstVisibleChar + 1) >= nAvail)
                {
                    break;
                }
                --pEditBox->nFirstVisibleChar;
            }
            ++pEditBox->nFirstVisibleChar;
        }
        else if (pEditBox->nCaretPosition <= pEditBox->nFirstVisibleChar + 1)
        {
            const int nFirst = pEditBox->nCaretPosition - 1;
            pEditBox->nFirstVisibleChar = nFirst < 0 ? 0 : nFirst;
            pEditBox->nLastVisibleChar = pEditBox->nFirstVisibleChar + 1;
            while (pEditBox->nLastVisibleChar < nLength)
            {
                if (FONT_GetPartialTextWidth(&wszText[pEditBox->nFirstVisibleChar], pEditBox->nLastVisibleChar - pEditBox->nFirstVisibleChar + 1) >= nAvail)
                {
                    break;
                }
                ++pEditBox->nLastVisibleChar;
            }
            --pEditBox->nLastVisibleChar;
        }
        else if (D2Win_10121_GetTextWidth(&wszText[pEditBox->nFirstVisibleChar]) < nAvail)
        {
            pEditBox->nLastVisibleChar = nLength - 1;
            pEditBox->nFirstVisibleChar = pEditBox->nLastVisibleChar - 1;
            while (pEditBox->nFirstVisibleChar)
            {
                if (D2Win_10121_GetTextWidth(&wszText[pEditBox->nFirstVisibleChar]) >= nAvail)
                {
                    break;
                }
                --pEditBox->nFirstVisibleChar;
            }
            ++pEditBox->nFirstVisibleChar;
        }
        else
        {
            pEditBox->nLastVisibleChar = pEditBox->nFirstVisibleChar + 1;
            while (pEditBox->nLastVisibleChar < nLength)
            {
                if (FONT_GetPartialTextWidth(&wszText[pEditBox->nFirstVisibleChar], pEditBox->nLastVisibleChar - pEditBox->nFirstVisibleChar + 1) >= nAvail)
                {
                    break;
                }
                ++pEditBox->nLastVisibleChar;
            }
            --pEditBox->nLastVisibleChar;
        }
    }
    else
    {
        pEditBox->nLastVisibleChar = nLength - 1;
        pEditBox->nFirstVisibleChar = 0;
    }
}

// 0x004FE9F0
static void EDITBOX_DeleteSelection(D2WinEditBoxStrc* pEditBox)
{
    D2_ASSERT(pEditBox, 0x1C2);
    D2_ASSERT(pEditBox->eType == 1, 0x1C4);
    Unicode wszHead[256];
    Unicode wszTail[256];
    for (int i = 0; i < 256; ++i)
    {
        wszHead[i].wChar = 0;
    }
    for (int i = 0; i < 256; ++i)
    {
        wszTail[i].wChar = 0;
    }
    const int nStart = pEditBox->nSelectionStart < pEditBox->nSelectionEnd ? pEditBox->nSelectionStart : pEditBox->nSelectionEnd;
    const int nEnd = pEditBox->nSelectionStart > pEditBox->nSelectionEnd ? pEditBox->nSelectionStart : pEditBox->nSelectionEnd;
    if (nStart)
    {
        Unicode::strncpy(wszHead, (Unicode*)pEditBox->wszText, nStart);
    }
    else
    {
        wszHead[0].wChar = 0;
    }
    sub_005267E0(wszTail, (Unicode*)&pEditBox->wszText[nEnd]);
    sub_005267E0((Unicode*)pEditBox->wszText, wszHead);
    Unicode::strcat((Unicode*)pEditBox->wszText, wszTail);
    const int nLength = UNICODE_StrLen((Unicode*)pEditBox->wszText);
    if (nStart <= nLength)
    {
        pEditBox->nCaretPosition = nStart;
    }
    else
    {
        pEditBox->nCaretPosition = nLength;
    }
    EDITBOX_ClearSelection(pEditBox);
}

// 0x005001D0
D2WinEditBoxStrc* __fastcall D2Win_10070_EDITBOX_Create(int nX, int nY, int nWidth, int nHeight, int nTextInsetX, int nTextInsetY, D2CelFileStrc* pCellFile, int pfnOnEnter, D2WinMsgHandler pfnOnClick, int nEditBoxFlags, D2WinFontAndColorStrc* pFontAndColor)
{
    D2WinEditBoxStrc* pEditBox = (D2WinEditBoxStrc*)FOG_Alloc(sizeof(D2WinEditBoxStrc), ".\\Src\\D2WinEditBox.cpp", 0x39, 0);
    memset(pEditBox, 0, sizeof(D2WinEditBoxStrc));
    pEditBox->eType = 1;
    pEditBox->dwFlags |= gdwBitMasks[0];
    pEditBox->dwFlags |= gdwBitMasks[2];
    pEditBox->pCellFile = pCellFile;
    pEditBox->nImageX = nX;
    pEditBox->nWidth = nWidth;
    pEditBox->nHeight = nHeight;
    pEditBox->nTextInsetX = nTextInsetX;
    pEditBox->nTextInsetY = nTextInsetY;
    pEditBox->nMaxLength = 256;
    pEditBox->nImageY = nY;
    pEditBox->nFirstVisibleChar = 0;
    pEditBox->nLastVisibleChar = 0;
    pEditBox->nSelectionStart = -1;
    pEditBox->pfDraw = (D2WinControlFn)((nEditBoxFlags & 8) ? EDITBOX_DrawMultiLine : EDITBOX_DrawSingleLine);
    pEditBox->pfHandleMouseDown = (nEditBoxFlags & 8) ? EDITBOX_HandleMultiLineMouseDown : EDITBOX_HandleSingleLineMouseDown;
    pEditBox->pfHandleMouseUp = EDITBOX_HandleMouseUp;
    pEditBox->pfHandleCharInput = 0;
    pEditBox->pfHandleVirtualKeyInput = 0;
    pEditBox->pfFilter = 0;
    pEditBox->field_34 = pfnOnClick;
    pEditBox->pfOnEnter = (void*)pfnOnEnter;
    pEditBox->D2WinControlStrc::pNext = 0; // the base control's list link; D2WinEditBoxStrc has its own pNext
    pEditBox->wszText[0] = 0;
    pEditBox->nCaretPosition = 0;
    pEditBox->dwEditBoxFlags = nEditBoxFlags;
    if (pFontAndColor)
    {
        pEditBox->eFont = pFontAndColor->eFont;
        pEditBox->nTextColor = pFontAndColor->nColor;
    }
    else
    {
        pEditBox->eFont = 1;
        pEditBox->nTextColor = 0;
    }
    pEditBox->pNext = 0;
    pEditBox->pPrevious = 0;
    CONTROL_AppendToList(pEditBox);
    return pEditBox;
}

// 0x004FDAA0
int __fastcall D2Win_10071_EDITBOX_Destroy(D2WinEditBoxStrc* ptEditData)
{
    D2_ASSERT(ptEditData, 0x6E);
    D2_ASSERT(ptEditData->eType == D2WIN_EDITBOX, 0x70);
    return CONTROL_RemoveFromList(ptEditData);
}

// 0x004FDAD0
void __fastcall EDITBOX_SetKeyFilter(D2WinEditBoxStrc* ptEditData, D2WinEditBoxFilterFn pfKeyFilter)
{
    D2_ASSERT(ptEditData, 0x79);
    D2_ASSERT(ptEditData->eType == D2WIN_EDITBOX, 0x7B);
    ptEditData->pfFilter = pfKeyFilter;
}

// 0x004FDB00
void __fastcall EDITBOX_SetChangeCallback(D2WinEditBoxStrc* ptEditData, D2WinEditBoxChangeFn pfOnChange)
{
    D2_ASSERT(ptEditData, 0x86);
    D2_ASSERT(ptEditData->eType == D2WIN_EDITBOX, 0x88);
    ptEditData->pfOnChange = pfOnChange;
}

// 0x004FDB40
const char* __cdecl EDITBOX_GetClipboardText()
{
    if (!IsClipboardFormatAvailable(1))
        return "";
    if (!OpenClipboard(WINDOW_GetWindow()))
        return "";
    void* hData = GetClipboardData(1);
    if (hData)
    {
        const char* szData = (const char*)GlobalLock(hData);
        if (szData)
        {
            strncpy(gszClipboardText, szData, 0x200);
            GlobalUnlock(hData);
        }
    }
    CloseClipboard();
    return gszClipboardText;
}

// 0x004FDBB0
int __fastcall EDITBOX_SetClipboardText(const char* szText)
{
    if (ghClipboardData)
    {
        GlobalFree(ghClipboardData);
        ghClipboardData = 0;
    }
    if (!OpenClipboard(WINDOW_GetWindow()))
        return 0;
    EmptyClipboard();
    const int nLength = strlen(szText);
    ghClipboardData = GlobalAlloc(0x2000, nLength + 1);
    if (!ghClipboardData)
    {
        CloseClipboard();
        return 0;
    }
    char* pData = (char*)GlobalLock(ghClipboardData);
    memcpy(pData, szText, nLength);
    pData[nLength] = 0;
    GlobalUnlock(ghClipboardData);
    SetClipboardData(1, ghClipboardData);
    CloseClipboard();
    return 1;
}

// 0x004FFBF0
int __stdcall EDITBOX_HandleSingleLineMouseDown(SMSGHANDLER_PARAMS* pMsg)
{
    D2WinEditBoxStrc* ptEditData = (D2WinEditBoxStrc*)pMsg->hWnd;

    D2_ASSERT(ptEditData, 0x6D0);
    D2_ASSERT(ptEditData->eType == 1, 0x6D1);

    if (!(ptEditData->dwFlags & gdwBitMasks[2]) || !(ptEditData->dwFlags & gdwBitMasks[0]))
    {
        return 0;
    }

    int nX = gtMousePosition.x;
    int nY = gtMousePosition.y;
    CONTROL_SetFocusedEditBox(ptEditData);
    nX -= ptEditData->nImageX + ptEditData->nTextInsetX;
    nY += ptEditData->nHeight - ptEditData->nTextInsetY - ptEditData->nImageY;
    const int nRight = ptEditData->nWidth - ptEditData->nTextInsetX;
    const int bInside = nX >= -ptEditData->nTextInsetX && nX < nRight && nY > -ptEditData->nTextInsetY && nY < ptEditData->nHeight - ptEditData->nTextInsetY;

    const unsigned long dwTick = GetTickCount();
    if (bInside && !ptEditData->bMouseSelecting && ptEditData == gpLastClickedEditBox && dwTick - gdwEditBoxLastClickTick < 300)
    {
        EDITBOX_SelectAll(ptEditData);
    }
    else
    {
        if (ptEditData->bMouseSelecting || bInside)
        {
            int nChars = 1;
            D2Win_10127_SetFont(ptEditData->eFont);
            if (ptEditData->bMouseSelecting)
            {
                if (nX < -ptEditData->nTextInsetX)
                {
                    ptEditData->nCaretPosition = D2WIN_MAX(ptEditData->nCaretPosition - 1, 0);
                    EDITBOX_UpdateVisibleChars(ptEditData);
                }
                else if (nX >= nRight)
                {
                    const int nLength = UNICODE_StrLen((Unicode*)ptEditData->wszText);
                    ptEditData->nCaretPosition = D2WIN_MIN(ptEditData->nCaretPosition + 1, nLength - 1);
                    EDITBOX_UpdateVisibleChars(ptEditData);
                }
            }

            while (nX > FONT_GetPartialTextWidth((Unicode*)&ptEditData->wszText[ptEditData->nFirstVisibleChar], nChars))
            {
                if (nChars > UNICODE_StrLen((Unicode*)&ptEditData->wszText[ptEditData->nFirstVisibleChar]))
                {
                    break;
                }
                ++nChars;
            }

            const int nOldCaret = ptEditData->nCaretPosition;
            ptEditData->nCaretPosition = ptEditData->nFirstVisibleChar + nChars - 1;
            if (!((unsigned int)GetKeyState(0x10) & 0x8000) && !ptEditData->bMouseSelecting)
            {
                EDITBOX_ClearSelection(ptEditData);
            }
            else
            {
                if (ptEditData->nSelectionStart == -1)
                {
                    ptEditData->nSelectionStart = nOldCaret;
                }
                ptEditData->nSelectionEnd = ptEditData->nCaretPosition;
            }
        }

        if (pMsg->uMessage == 0x201)
        {
            ptEditData->bMouseSelecting = 1;
        }
    }

    gpLastClickedEditBox = ptEditData;
    gdwEditBoxLastClickTick = dwTick;
    if (ptEditData->field_34)
    {
        return ptEditData->field_34(pMsg);
    }

    return 0;
}

// 0x004FDD00
int __fastcall EDITBOX_SelectAll(D2WinEditBoxStrc* pEditBox)
{
    D2_ASSERT(pEditBox, 0x1B3);
    D2_ASSERT(pEditBox->eType == D2WIN_EDITBOX, 0x1B5);
    pEditBox->nSelectionStart = 0;
    pEditBox->nSelectionEnd = UNICODE_StrLen((Unicode*)pEditBox->wszText);
    return pEditBox->nSelectionEnd;
}

// 0x004FEAE0
int __fastcall EDITBOX_HandleChar(D2WinEditBoxStrc* pEditBox, char nChar)
{
    D2_ASSERT(pEditBox, 0x1F6);
    D2_ASSERT(pEditBox->eType == 1, 0x1F8);
    if (!(pEditBox->dwFlags & gdwBitMasks[2]) || !(pEditBox->dwFlags & gdwBitMasks[0]))
    {
        return 0;
    }
    if (nChar == 9 && (pEditBox->dwEditBoxFlags & 4))
    {
        if (pEditBox->pfFilter)
        {
            ++gnWinCallbackDepth;
            pEditBox->pfFilter(pEditBox, pEditBox->nCaretPosition, &nChar);
            --gnWinCallbackDepth;
        }
        return 0;
    }
    {
        Unicode wKey;
        wKey.wChar = (unsigned char)nChar;
        if (!FONT_IsCharValid(nChar))
        {
            const unsigned int dwEditBoxFlags = pEditBox->dwEditBoxFlags;
            if (!((dwEditBoxFlags & 0x20) && sub_004FDA80_IsColorCodePrefix((Unicode*)&wKey))
                && !((dwEditBoxFlags & 8) && nChar == '\r')
                && !((dwEditBoxFlags & 0x10) && nChar == 0x0E)
                && nChar != 0x16 && nChar != 3 && nChar != 0x18 && nChar != 1)
            {
                return 0;
            }
        }
    }
    if (pEditBox->pfFilter && !pEditBox->pfFilter(pEditBox, pEditBox->nCaretPosition, &nChar)
        && nChar != 0x16 && nChar != 3 && nChar != 0x18 && nChar != 1)
    {
        return 0;
    }
    if (EDITBOX_HasSelection(pEditBox) && nChar != 3 && nChar != 0x18 && nChar != 1)
    {
        EDITBOX_DeleteSelection(pEditBox);
    }
    int nLength = UNICODE_StrLen(&pEditBox->wszText[0]);
    UnicodeChar wszText[512];
    sub_005267E0_2(&wszText[0].wChar, &pEditBox->wszText[0]);
    UnicodeChar* pCaret = &wszText[pEditBox->nCaretPosition];
    switch (nChar)
    {
    case 0x16:
    {
        const char* szClip = EDITBOX_GetClipboardText();
        if ((int)strlen(szClip) + nLength > pEditBox->nMaxLength - 1)
        {
            return 0;
        }
        if (pEditBox->pfFilter)
        {
            const int nClipLength = strlen(szClip);
            const int nCaret = pEditBox->nCaretPosition;
            for (int i = 0; i < nClipLength; ++i)
            {
                if (!FONT_IsCharValid(szClip[i]))
                {
                    return 0;
                }
                if (!pEditBox->pfFilter(pEditBox, nCaret + i, &szClip[i]))
                {
                    return 0;
                }
            }
        }
        UnicodeChar wszHead[256];
        UnicodeChar wszClip[256];
        UnicodeChar wszTail[256];
        int nStart;
        int nEnd;
        if (pEditBox->nSelectionStart == -1)
        {
            nStart = pEditBox->nCaretPosition;
            nEnd = nStart;
        }
        else
        {
            nStart = D2WIN_MIN(pEditBox->nSelectionStart, pEditBox->nSelectionEnd);
            nEnd = D2WIN_MAX(pEditBox->nSelectionStart, pEditBox->nSelectionEnd);
        }
        char szPaste[400];
        if (pEditBox->dwEditBoxFlags & 8)
        {
            strcpy(szPaste, szClip);
        }
        else
        {
            char* pDst = szPaste;
            for (const char* pSrc = szClip; *pSrc; ++pSrc)
            {
                if (*pSrc != '\r' && *pSrc != '\n')
                {
                    *pDst++ = *pSrc;
                }
            }
            *pDst = 0;
        }
        Unicode::strncpy(wszHead, wszText, nStart);
        sub_005267E0_2(&wszTail[0].wChar, &wszText[nEnd].wChar);
        Unicode::win2Unicode(wszClip, szPaste, strlen(szPaste) + 1);
        sub_005267E0_2(&wszText[0].wChar, &wszHead[0].wChar);
        Unicode::strcat(wszText, wszClip);
        Unicode::strcat(wszText, wszTail);
        EDITBOX_ClearSelection(pEditBox);
        pCaret = &wszText[nStart + strlen(szPaste)];
        break;
    }
    case 3:
        if (EDITBOX_HasSelection(pEditBox))
        {
            const int nStart = D2WIN_MIN(pEditBox->nSelectionStart, pEditBox->nSelectionEnd);
            const int nEnd = D2WIN_MAX(pEditBox->nSelectionStart, pEditBox->nSelectionEnd);
            char szCopy[256];
            UNICODE_ToAscii(szCopy, &wszText[nStart], D2WIN_MAX(nEnd - nStart + 1, 2));
            EDITBOX_SetClipboardText(szCopy);
        }
        break;
    case 0x18:
        if (EDITBOX_HasSelection(pEditBox))
        {
            const int nStart = D2WIN_MIN(pEditBox->nSelectionStart, pEditBox->nSelectionEnd);
            const int nEnd = D2WIN_MAX(pEditBox->nSelectionStart, pEditBox->nSelectionEnd);
            char szCut[256];
            UNICODE_ToAscii(szCut, &wszText[nStart], D2WIN_MAX(nEnd - nStart + 1, 2));
            pCaret = &wszText[nStart];
            EDITBOX_SetClipboardText(szCut);
            EDITBOX_DeleteSelection(pEditBox);
            nLength = UNICODE_StrLen(&pEditBox->wszText[0]);
            sub_005267E0_2(&wszText[0].wChar, &pEditBox->wszText[0]);
        }
        break;
    case 1:
        EDITBOX_SelectAll(pEditBox);
        break;
    default:
        if (nLength >= pEditBox->nMaxLength - 1)
        {
            return 0;
        }
        if (nLength < 0xFF)
        {
            char szKey[256];
            if (nChar == '\r')
            {
                UNICODE_ToAscii(&szKey[2], pCaret, 256);
                szKey[0] = '\r';
                szKey[1] = '\n';
                Unicode::win2Unicode(pCaret, szKey, 256);
                pCaret += 2;
            }
            else
            {
                UNICODE_ToAscii(&szKey[1], pCaret, 256);
                szKey[0] = nChar;
                Unicode::win2Unicode(pCaret, szKey, 256);
                ++pCaret;
            }
            EDITBOX_ClearSelection(pEditBox);
        }
        break;
    }
    const int nMaxHeight = pEditBox->nHeight - 2 * pEditBox->nTextInsetY;
    if ((pEditBox->dwEditBoxFlags & 8) && EDITBOX_GetTextHeight(wszText, pEditBox) >= nMaxHeight)
    {
        return 1;
    }
    sub_005267E0_2(&pEditBox->wszText[0], &wszText[0].wChar);
    pEditBox->nCaretPosition = pCaret - wszText;
    EDITBOX_UpdateVisibleChars(pEditBox);
    if (pEditBox->pfOnChange)
    {
        pEditBox->pfOnChange(0);
    }
    return 1;
}

// 0x004FDD50
void __fastcall EDITBOX_SetMaxLength(D2WinEditBoxStrc* pEditBox, int nMaxLength)
{
    D2_ASSERT(pEditBox, 0x445);
    D2_ASSERT(pEditBox->eType == D2WIN_EDITBOX, 0x448);
    pEditBox->nMaxLength = nMaxLength;
}

// 0x004FF5A0
int __fastcall EDITBOX_SetText(D2WinEditBoxStrc* pEditBox, const Unicode* pText)
{
    D2_ASSERT(pEditBox, 0x45E);
    D2_ASSERT(pEditBox->eType == 1, 0x460);
    const int nLength = UNICODE_StrLen(pText);
    if (nLength)
    {
        sub_005267E0((Unicode*)pEditBox->wszText, pText);
    }
    else
    {
        pEditBox->wszText[0] = 0;
    }
    pEditBox->nCaretPosition = nLength;
    EDITBOX_UpdateVisibleChars(pEditBox);
    if (pEditBox->pfOnChange)
    {
        pEditBox->pfOnChange(0);
    }
    return 1;
}

// 0x004FF620
int __fastcall EDITBOX_DrawMultiLine(D2WinEditBoxStrc* pEditBox)
{
    D2_ASSERT(pEditBox, 0x510);
    D2_ASSERT(pEditBox->eType == 1, 0x512);

    if (pEditBox->dwFlags & gdwBitMasks[2] && pEditBox->dwFlags & gdwBitMasks[0])
    {
        if (!D2Win_IsMouseButtonPressed())
        {
            pEditBox->bMouseSelecting = 0;
        }

        if (pEditBox->bMouseSelecting)
        {
            SMSGHANDLER_PARAMS tMsg;
            tMsg.hWnd = pEditBox;
            tMsg.uMessage = 0x201;
            EDITBOX_HandleMultiLineMouseDown(&tMsg);
        }

        UnicodeChar wszText[300];
        D2Win_10127_SetFont(pEditBox->eFont);
        const int nX = pEditBox->nImageX + pEditBox->nTextInsetX;
        const int nYStart = FONT_GetFontHeight() + pEditBox->nImageY - pEditBox->nHeight + pEditBox->nTextInsetY;
        sub_005267E0(wszText, (Unicode*)pEditBox->wszText);
        int nY = nYStart;
        const unsigned char nShade = PALETTE_FindPaletteIndex(0x40, 0x40, 0x40);

        char szCaret[] = "_";
        UnicodeChar wszCaret[2];
        sub_00526F20_ToUnicode(wszCaret, szCaret, 2);
        const int nCaretWidth = FONT_GetPartialTextWidth(wszCaret, 2);

        int bBlink;
        if (CONTROL_GetFocusedEditBox() == (int)pEditBox && GetTickCount() / 250 & 1)
            bBlink = 1;
        else
            bBlink = 0;

        int bCaretDrawn = 0;
        UnicodeChar wszLine[256];
        char szText[256];
        UNICODE_ToAscii(szText, (Unicode*)pEditBox->wszText, 256);
        char* pLineStart = szText;
        char* pCur = szText;
        const int nLineHeight = FONT_GetFontHeight();
        const int nMaxWidth = pEditBox->nWidth - 2 * pEditBox->nTextInsetX;
        const int nMaxHeight = pEditBox->nHeight - 2 * pEditBox->nTextInsetY;

        if (!szText[0] && bBlink)
        {
            D2Win_10117_DrawText(wszCaret, nX, nYStart, pEditBox->nTextColor, 0);
            bCaretDrawn = 1;
        }

        while (*pCur)
        {
            if (nY - nYStart >= nMaxHeight)
                break;

            int nLen = pCur - pLineStart;
            char szLine[256];
            int bWrap = 0;
            memset(szLine, 0, sizeof(szLine));
            while (*pCur && *pCur != '\r' && *pCur != '\n')
            {
                szLine[nLen] = *pCur;
                sub_00526F20_ToUnicode(wszLine, szLine, 256);
                if (FONT_GetPartialTextWidth(wszLine, nLen) + nCaretWidth > nMaxWidth)
                {
                    bWrap = 1;
                    break;
                }
                ++nLen;
                ++pCur;
            }

            if (EDITBOX_HasSelection(pEditBox))
            {
                int nSelMin = pEditBox->nSelectionStart < pEditBox->nSelectionEnd ? pEditBox->nSelectionStart : pEditBox->nSelectionEnd;
                int nSelMax = pEditBox->nSelectionStart > pEditBox->nSelectionEnd ? pEditBox->nSelectionStart : pEditBox->nSelectionEnd;
                const int nLineBegin = pLineStart - szText;
                const int nLineEnd = pCur - szText;
                int nDrawX = nX;
                int nWidth;
                int nHeight;
                if (nSelMin < nLineBegin && nSelMax >= nLineEnd)
                {
                    strncpy(szLine, pLineStart, nLen);
                    szLine[pCur - pLineStart] = 0;
                    sub_00526F20_ToUnicode(wszLine, szLine, 256);
                    D2Win_10131_GetTextDimensions(wszLine, &nWidth, &nHeight);
                    D2GFX_DrawBox(nDrawX, nY - nLineHeight, nDrawX + nWidth, nY, nShade, 5);
                }
                else if (nSelMin >= nLineBegin && nSelMin < nLineEnd || nSelMax >= nLineBegin && nSelMax < nLineEnd)
                {
                    const int nFrom = nSelMin > nLineBegin ? nSelMin : nLineBegin;
                    const int nTo = nSelMax < nLineEnd ? nSelMax : nLineEnd;
                    const int nSkip = nFrom - nLineBegin;
                    if (nSkip)
                    {
                        strncpy(szLine, pLineStart, nSkip);
                        szLine[nSkip] = 0;
                        sub_00526F20_ToUnicode(wszLine, szLine, 256);
                        D2Win_10131_GetTextDimensions(wszLine, &nWidth, &nHeight);
                        nDrawX = nWidth + nX;
                    }
                    const int nCount = nTo - nFrom;
                    strncpy(szLine, pLineStart + nSkip, nCount);
                    szLine[nCount] = 0;
                    sub_00526F20_ToUnicode(wszLine, szLine, 256);
                    D2Win_10131_GetTextDimensions(wszLine, &nWidth, &nHeight);
                    D2GFX_DrawBox(nDrawX, nY - nLineHeight, nDrawX + nWidth, nY, nShade, 5);
                }
            }

            strncpy(szLine, pLineStart, nLen);
            szLine[pCur - pLineStart] = 0;
            sub_00526F20_ToUnicode(wszLine, szLine, 256);
            D2Win_10117_DrawText(wszLine, nX, nY, pEditBox->nTextColor, 0);

            if (bBlink && !bCaretDrawn)
            {
                const int nCaretOffset = pEditBox->nCaretPosition - (pLineStart - szText);
                if (nCaretOffset >= 0 && nCaretOffset <= nLen)
                {
                    int nCaretX = nX;
                    if (nCaretOffset)
                        nCaretX = FONT_GetPartialTextWidth(wszLine, nCaretOffset) + nX;
                    D2Win_10117_DrawText(wszCaret, nCaretX, nY, pEditBox->nTextColor, 0);
                    bCaretDrawn = 1;
                }
            }

            if (bWrap)
                nY += nLineHeight;

            if (*pCur == '\r')
            {
                if (pCur[1] == '\n')
                {
                    while (*pCur == '\r' && pCur[1] == '\n')
                    {
                        pCur += 2;
                        nY += nLineHeight;
                        if (bBlink && !bCaretDrawn && pEditBox->nCaretPosition == pCur - szText && nY - nYStart < nMaxHeight)
                            D2Win_10117_DrawText(wszCaret, nX, nY, pEditBox->nTextColor, 0);
                    }
                }
                else
                {
                    while (*pCur == '\r')
                    {
                        ++pCur;
                        nY += nLineHeight;
                        if (bBlink && !bCaretDrawn && pEditBox->nCaretPosition == pCur - szText && nY - nYStart < nMaxHeight)
                            D2Win_10117_DrawText(wszCaret, nX, nY, pEditBox->nTextColor, 0);
                    }
                }
            }

            pLineStart = pCur;
        }
    }

    return 1;
}

// 0x004FFE50
int __fastcall EDITBOX_DrawSingleLine(D2WinEditBoxStrc* pEditBox)
{
    D2_ASSERT(pEditBox, 0x49C);
    D2_ASSERT(pEditBox->eType == 1, 0x49E);

    if (pEditBox->dwFlags & gdwBitMasks[2] && pEditBox->dwFlags & gdwBitMasks[0])
    {
        if (!D2Win_IsMouseButtonPressed())
        {
            pEditBox->bMouseSelecting = 0;
        }

        if (pEditBox->bMouseSelecting)
        {
            SMSGHANDLER_PARAMS tMsg;
            tMsg.hWnd = pEditBox;
            tMsg.uMessage = 0x201;
            EDITBOX_HandleSingleLineMouseDown(&tMsg);
        }

        UnicodeChar wszText[300];
        if (pEditBox->pCellFile)
        {
            D2GfxDataStrc tContext;
            memset(&tContext, 0, sizeof(tContext));
            tContext.pCelFile = pEditBox->pCellFile;
            tContext.nDirection = 0;
            tContext.nFrame = 0;
            TEXTURE_CelDraw(&tContext, pEditBox->nImageX, pEditBox->nImageY - 1, -1, 5, 0);
        }

        D2Win_10127_SetFont(pEditBox->eFont);
        int nX = pEditBox->nTextInsetX + pEditBox->nImageX;
        const int nY = pEditBox->nTextInsetY - pEditBox->nHeight + pEditBox->nImageY + 16;
        Unicode::strncpy(wszText, (Unicode*)&pEditBox->wszText[pEditBox->nFirstVisibleChar], pEditBox->nLastVisibleChar - pEditBox->nFirstVisibleChar + 1);
        const int nLength = UNICODE_StrLen(wszText);
        if (pEditBox->dwEditBoxFlags & 1)
        {
            char szStar[] = "*";
            UnicodeChar wszStar[2];
            sub_00526F20_ToUnicode(wszStar, szStar, 2);
            if (nLength > 0)
            {
                for (int i = 0; i < nLength; ++i)
                {
                    wszText[i] = wszStar[0];
                }
            }
        }

        if (EDITBOX_HasSelection(pEditBox))
        {
            const unsigned char nShade = PALETTE_FindPaletteIndex(0x40, 0x40, 0x40);
            UnicodeChar wszHead[256];
            UnicodeChar wszSelected[256];
            UnicodeChar wszTail[256];
            const int nStart = EDITBOX_MAX(0, EDITBOX_MIN(pEditBox->nSelectionStart, pEditBox->nSelectionEnd) - pEditBox->nFirstVisibleChar);
            const int nCount = EDITBOX_MAX(0, EDITBOX_MAX(pEditBox->nSelectionStart, pEditBox->nSelectionEnd) - pEditBox->nFirstVisibleChar - nStart);
            Unicode::strncpy(wszHead, wszText, nStart);
            Unicode::strncpy(wszSelected, &wszText[nStart], nCount);
            sub_005267E0(wszTail, &wszText[nStart + nCount]);
            int nWidth1;
            int nWidth2;
            int nHeight;
            D2Win_10131_GetTextDimensions(wszHead, &nWidth1, &nHeight);
            D2Win_10131_GetTextDimensions(wszSelected, &nWidth2, &nHeight);
            nWidth1 += nX;
            const int nTailX = nWidth1 + nWidth2;
            D2Win_10117_DrawText(wszHead, nX, nY, pEditBox->nTextColor, 0);
            FONT_DrawHighlightedText(wszSelected, nWidth1, nY, nShade, 5, pEditBox->nTextColor);
            D2Win_10117_DrawText(wszTail, nTailX, nY, pEditBox->nTextColor, 0);
        }
        else
        {
            D2Win_10117_DrawText(wszText, nX, nY, pEditBox->nTextColor, 0);
        }

        if (CONTROL_GetFocusedEditBox() == (int)pEditBox && GetTickCount() / 250 & 1)
        {
            char szCaret[] = "_";
            UnicodeChar wszCaret[2];
            sub_00526F20_ToUnicode(wszCaret, szCaret, 2);
            const int nCaretOffset = pEditBox->nCaretPosition - pEditBox->nFirstVisibleChar;
            if (nCaretOffset)
            {
                nX += FONT_GetPartialTextWidth(wszText, nCaretOffset);
            }
            D2Win_10117_DrawText(wszCaret, nX, nY, pEditBox->nTextColor, 0);
        }
    }

    return 1;
}

// 0x004FDD90
const Unicode* __fastcall D2Win_10077_EDITBOX_GetText(D2WinEditBoxStrc* pEditBox)
{
    D2_ASSERT(pEditBox, 0x47E);
    D2_ASSERT(pEditBox->eType == D2WIN_EDITBOX, 0x480);
    return (Unicode*)pEditBox->wszText;
}

// 0x004FDDD0
void __fastcall D2Win_10080_EDITBOX_SetNextEditBox(D2WinEditBoxStrc* pEditBox, D2WinEditBoxStrc* hNext)
{
    D2_ASSERT(pEditBox, 0x48A);
    D2_ASSERT(pEditBox->eType == D2WIN_EDITBOX, 0x48C);
    D2_ASSERT(hNext, 0x48E);
    D2_ASSERT(hNext->eType == D2WIN_EDITBOX, 0x490);
    pEditBox->pNext = hNext;
    hNext->pPrevious = pEditBox;
}

// 0x004FE350
int __stdcall EDITBOX_HandleMouseUp(SMSGHANDLER_PARAMS* pMsg)
{
    D2WinEditBoxStrc* pEditBox = (D2WinEditBoxStrc*)pMsg->hWnd;
    D2_ASSERT(pEditBox, 0x739);
    D2_ASSERT(pEditBox->eType == 1, 0x73A);
    if (pEditBox->bMouseSelecting)
    {
        pEditBox->bMouseSelecting = 0;
        return 1;
    }
    return 0;
}

// 0x004FE790
int __stdcall D2Win_10079_IsLetter(int nUnused1, int nUnused2, const char* szChar)
{
    return *szChar >= 'a' && *szChar <= 'z' || *szChar >= 'A' && *szChar <= 'Z';
}

extern "C" const char* gData_0072DF48[15] = { // 0x0072DF48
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
