#include "D2LanguageNames.h"

#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2Unicode.h"
#include "D2CelContext.h"
#include "D2StormTypes.h"
#include "D2ListBoxLine.h"
#include "D2ClientTextPanel.h"
#include "FogApi.h"
#include "StormApi.h"
#include "D2GfxApi.h"
#include "StormApi2.h"
#include "D2WinApi2.h"
#include "D2ClientDecls.h"
#include "D2LangDecls.h"

class UIWidget;
class ListBoxImplementation;
class ListBoxWrapper;

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize); // 0x00681EF0

extern "C" int __cdecl sprintf(char* szDest, const char* szFormat, ...); // 0x006823FD



int __fastcall PANEL_CountLinesInView(ListBoxImplementation* pListBox); // 0x004BE340

void __stdcall TEXTURE_CelDraw(D2GfxDataStrc* pData, int nXPos, int nYPos, unsigned int dwGamma, int eDrawMode, unsigned char* pPalette); // 0x004F6480

Unicode* __fastcall sub_005267E0(Unicode* pDst, const Unicode* pSrc); // 0x005267E0

extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09


extern "C" const char gszEmptyAssertText; // 0x006CC837

extern void* gpListBoxSliderCel; // 0x007C546C

#pragma pack(push, 2)

#include "D2ClientUiWidget.h"

#define D2_MAX(a, b) (((a) > (b)) ? (a) : (b))

// 0x004BE080
inline UIWidget::~UIWidget()
{
}

#include "D2ClientListBox.h"

// 0x004BED10
class ListBoxWrapper : public UIWidget
{
public:
    ListBoxWrapper(int nX, int nY, int nWidth, int nHeight, int nArg10, int nArg14, int nArg18, int nCallback,
        bool bLargeFont);
    virtual ~ListBoxWrapper();

    virtual void Draw();
    virtual int OnMouseWheel(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnLButtonDown(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnLButtonUp(SMSGHANDLER_PARAMS* pMsg);
    virtual int MsgSlot05(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnKeyDown(SMSGHANDLER_PARAMS* pMsg);
    virtual int MsgSlot07(SMSGHANDLER_PARAMS* pMsg);
    virtual int MsgSlot08(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnKeyRight(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnKeyLeft(SMSGHANDLER_PARAMS* pMsg);
    virtual int GetValue();
    virtual void AddLine(const Unicode* wszText0, const Unicode* wszText1,
        const Unicode* wszText2, const Unicode* wszText3, const Unicode* wszText4, const Unicode* wszText5,
        int nEntryData, int nColor, int bUseDefault, int nFont);
    virtual int GetListEntryData(int nIndex);
    virtual int GetLineCount();
    virtual void Clear();

    ListBoxImplementation* pImpl;
};

#pragma pack(pop)

typedef char check_line_size[(sizeof(D2ListBoxLineStrc) == 0x300E) ? 1 : -1];

typedef char check_listbox_size[(sizeof(ListBoxImplementation) == 0x180776) ? 1 : -1];

// 0x004BE020
void __cdecl TEXT_LoadTextSliderCel()
{
    char szPath[0x104];
    sprintf(szPath, "%s\\ui\\menu\\textslid", gszDataGlobal);
    gpListBoxSliderCel = ARCHIVE_LoadClientCellFile(szPath, 0);
}

// 0x004BE060
void __cdecl LISTBOX_FreeSliderCel()
{
    if (gpListBoxSliderCel)
    {
        ARCHIVE_FreeClientCellFile(gpListBoxSliderCel);
        gpListBoxSliderCel = 0;
    }
}


// 0x004BE090
inline ListBoxImplementation::~ListBoxImplementation()
{
}

// 0x004BE0A0
int ListBoxImplementation::GetLineCount()
{
    return nEntryCount;
}

// 0x004BE0B0
void ListBoxImplementation::Clear()
{
    for (int i = 0; i < nEntryCount; ++i)
    {
        aLines[i].wszText0[0].wChar = 0;
        aLines[i].wszText1[0].wChar = 0;
        aLines[i].wszText2[0].wChar = 0;
        aLines[i].wszText3[0].wChar = 0;
        aLines[i].wszText4[0].wChar = 0;
        aLines[i].wszText5[0].wChar = 0;
    }
    nEntryCount = 0;
}

// 0x004BE110
void ListBoxImplementation::UpdateScrollBar()
{
    const int nEntries = nEntryCount;
    int nHeight = 0;
    nThumbStart = 0;
    nThumbEnd = 0;
    nVisibleRows = 0;
    for (int i = nTopIndex; i < nEntryCount; ++i)
    {
        if (aLines[i].wszText0[0].wChar)
        {
            nHeight += nScrollStep;
        }
        if (aLines[i].wszText1[0].wChar)
        {
            nHeight += nScrollStep;
        }
        if (aLines[i].wszText2[0].wChar)
        {
            nHeight += nScrollStep;
        }
        if (aLines[i].wszText3[0].wChar)
        {
            nHeight += nScrollStep;
        }
        if (aLines[i].wszText4[0].wChar)
        {
            nHeight += nScrollStep;
        }
        if (aLines[i].wszText5[0].wChar)
        {
            nHeight += nScrollStep;
        }
        nHeight += nArg10;
        if (nHeight < nRectHeight - 20)
        {
            ++nVisibleRows;
        }
    }

    if (nEntries <= nVisibleRows)
    {
        return;
    }

    const int nRatio = (nVisibleRows << 7) / nEntries;
    int nStart;
    int nEnd;
    if (!nTopIndex)
    {
        nStart = 0;
        nEnd = (unsigned int)(nLineHeight * nRatio) >> 7;
    }
    else if (nTopIndex >= nEntries - nVisibleRows)
    {
        nStart = nLineHeight - ((unsigned int)(nLineHeight * nRatio) >> 7);
        nStart = nLineHeight < nStart ? nLineHeight : nStart;
        nEnd = nLineHeight;
    }
    else
    {
        const int nThumb = (unsigned int)(nLineHeight * nRatio) >> 7;
        nStart = nLineHeight * nTopIndex / nEntries;
        nStart = nStart < 0 ? 0 : nStart;
        nEnd = nLineHeight < nThumb + nStart ? nLineHeight : nThumb + nStart;
    }

    const int nTop = tBar.nY + 13;
    const int nLeft = tBar.nX - 1;
    D2GfxDataStrc tContext;
    memset(&tContext, 0, sizeof(tContext));
    tContext.pCelFile = gpListBoxSliderCel;
    tContext.nDirection = 0;
    tContext.nFrame = 16;
    TEXTURE_CelDraw(&tContext, nLeft, nTop + 12 * nStart, -1, 5, 0);
    tContext.nFrame = 14;
    int nRow = nStart;
    for (; nRow < nEnd; ++nRow)
    {
        TEXTURE_CelDraw(&tContext, nLeft, nTop + 12 * (nRow + 1), -1, 5, 0);
    }
    tContext.nFrame = 15;
    TEXTURE_CelDraw(&tContext, nLeft, nTop + 12 * (nRow + 1), -1, 5, 0);
    nThumbStart = nStart;
    nThumbEnd = nEnd;
}

// 0x004BE340
int __fastcall PANEL_CountLinesInView(D2TextPanelStrc* pPanel)
{
    const int nLineCount = pPanel->nLineCount;
    int nTotal = 0;
    for (int i = 0; i < nLineCount; ++i)
    {
        if (i >= pPanel->nFirstLine && i < nLineCount)
        {
            for (int k = 0; k < 6; ++k)
            {
                if (pPanel->pLines[i].wszText[k][0].wChar)
                {
                    nTotal += *(int*)pPanel->nLineStep;
                }
            }
            nTotal += *(int*)pPanel->nLineGap;
        }

        if (nTotal > pPanel->nHeight - 20)
        {
            i -= pPanel->nFirstLine;
            if (i < 1)
            {
                i = 1;
            }
            return i;
        }
    }

    return nLineCount;
}


// 0x004BE410
void ListBoxImplementation::DrawClippedText(const Unicode* wszSource, int nX, int nY, int nColor)
{
    Unicode wszText[1024];
    sub_005267E0(wszText, wszSource);
    if (FONT_GetPartialTextWidthNoColor(wszText, UNICODE_StrLen(wszText)) < nRectWidth - 0x32)
    {
        D2Win_10117_DrawText(wszText, nX, nY, nColor, 0);
        return;
    }

    while (FONT_GetPartialTextWidthNoColor(wszText, UNICODE_StrLen(wszText)) > nRectWidth - 0x32)
    {
        wszText[UNICODE_StrLen(wszText) - 1].wChar = 0;
    }
    D2Win_10117_DrawText(wszText, nX, nY, nColor, 0);
}

// 0x004BE500
void ListBoxImplementation::AddLine(const Unicode* wszText0, const Unicode* wszText1, const Unicode* wszText2,
    const Unicode* wszText3, const Unicode* wszText4, const Unicode* wszText5, int nEntryData, int nColor, int bUseDefault,
    int nFont)
{
    if (nEntryCount >= 0x80)
    {
        return;
    }

    aLines[nEntryCount].nData = nEntryData;
    if (nSelectedIndex == -1)
    {
        nSelectedIndex = 0;
    }
    if (wszText0)
    {
        Unicode::strncpy(aLines[nEntryCount].wszText0, wszText0, 0x3FF);
        aLines[nEntryCount].wszText0[0x3FF].wChar = 0;
        ++nTextCount;
    }
    if (wszText1)
    {
        Unicode::strncpy(aLines[nEntryCount].wszText1, wszText1, 0x3FF);
        aLines[nEntryCount].wszText1[0x3FF].wChar = 0;
        ++nTextCount;
    }
    if (wszText2)
    {
        Unicode::strncpy(aLines[nEntryCount].wszText2, wszText2, 0x3FF);
        aLines[nEntryCount].wszText2[0x3FF].wChar = 0;
        ++nTextCount;
    }
    if (wszText3)
    {
        Unicode::strncpy(aLines[nEntryCount].wszText3, wszText3, 0x3FF);
        aLines[nEntryCount].wszText3[0x3FF].wChar = 0;
        ++nTextCount;
    }
    if (wszText4)
    {
        Unicode::strncpy(aLines[nEntryCount].wszText4, wszText4, 0x3FF);
        aLines[nEntryCount].wszText4[0x3FF].wChar = 0;
        ++nTextCount;
    }
    if (wszText5)
    {
        Unicode::strncpy(aLines[nEntryCount].wszText5, wszText5, 0x3FF);
        aLines[nEntryCount].wszText5[0x3FF].wChar = 0;
        ++nTextCount;
    }
    if (bUseDefault)
    {
        aLines[nEntryCount].nColor = nArg14;
    }
    else
    {
        aLines[nEntryCount].nColor = nColor;
    }
    aLines[nEntryCount].nFont = nFont;
    ++nEntryCount;
}

// 0x004BE720
inline int ListBoxImplementation::HitTestScrollUp(SMSGHANDLER_PARAMS* pMsg)
{
    const int nMouseX = pMsg->nXpos;
    const int nMouseY = pMsg->nYpos;
    if (nMouseX > tBar.nX && nMouseX < tBar.nX + 0x10 && nMouseY > tBar.nY - 12 && nMouseY < tBar.nY)
    {
        return 1;
    }
    return 0;
}

// 0x004BE810
inline int ListBoxImplementation::HitTestRect(SMSGHANDLER_PARAMS* pMsg)
{
    const int nMouseX = pMsg->nXpos;
    const int nMouseY = pMsg->nYpos;
    if (nMouseX > nRectX && nMouseX < nRectX + nRectWidth && nMouseY > nRectY && nMouseY < nRectY + nRectHeight)
    {
        return 1;
    }
    return 0;
}

// 0x004BE860
int ListBoxImplementation::OnMouseWheel(SMSGHANDLER_PARAMS* pMsg)
{
    if ((short)pMsg->wParamHigh > 0)
    {
        nSelectedIndex = nTopIndex;
        MsgSlot07(pMsg);
    }
    else if ((short)pMsg->wParamHigh < 0)
    {
        nSelectedIndex = nTopIndex + nVisibleRows - 1;
        MsgSlot08(pMsg);
    }
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
    return 1;
}

// 0x004BE8D0
void ListBoxImplementation::ClampTopToSelection()
{
    if (nSelectedIndex < nTopIndex)
    {
        nTopIndex = nSelectedIndex;
    }
    if (nSelectedIndex >= nTopIndex + nVisibleRows)
    {
        nTopIndex = nTopIndex + 1;
    }
}

// 0x004BE910
int ListBoxImplementation::MsgSlot07(SMSGHANDLER_PARAMS* pMsg)
{
    if (!pfnCallback)
        nSelectedIndex = nTopIndex;
    if (nSelectedIndex > 0)
    {
        --nSelectedIndex;
        SOUNDINST_PlaySound(1, 0, 0, 0, 0);
        if (nSelectedIndex < nTopIndex)
            nTopIndex = nSelectedIndex;
        if (nSelectedIndex >= nTopIndex + nVisibleRows)
            ++nTopIndex;
    }
    return 1;
}

// 0x004BE990
int ListBoxImplementation::MsgSlot08(SMSGHANDLER_PARAMS* pMsg)
{
    if (!pfnCallback)
    {
        nSelectedIndex = nTopIndex + nVisibleRows - 1;
        if (nSelectedIndex >= nEntryCount)
            nSelectedIndex = nEntryCount - 1;
    }
    if (nSelectedIndex < nEntryCount - 1)
    {
        ++nSelectedIndex;
        SOUNDINST_PlaySound(1, 0, 0, 0, 0);
        if (nSelectedIndex < nTopIndex)
            nTopIndex = nSelectedIndex;
        if (nSelectedIndex >= nTopIndex + nVisibleRows)
            ++nTopIndex;
    }
    return 1;
}

// 0x004BEA30
int ListBoxImplementation::OnKeyLeft(SMSGHANDLER_PARAMS* pMsg)
{
    return 0;
}

// 0x004BEA40
int ListBoxImplementation::OnKeyRight(SMSGHANDLER_PARAMS* pMsg)
{
    return 0;
}

// 0x004BEA50
int ListBoxImplementation::HitTestEntry(SMSGHANDLER_PARAMS* pMsg)
{
    if (pMsg->nXpos <= tBar.nX - 0xF && pfnCallback)
    {
        const int nMouseY = pMsg->nYpos;
        int nOffset = 0;
        for (int i = nTopIndex; i < nEntryCount; i++)
        {
            const int nStart = nOffset;
            if (aLines[i].wszText0[0].wChar)
            {
                nOffset += nScrollStep;
            }
            if (aLines[i].wszText1[0].wChar)
            {
                nOffset += nScrollStep;
            }
            if (aLines[i].wszText2[0].wChar)
            {
                nOffset += nScrollStep;
            }
            if (aLines[i].wszText3[0].wChar)
            {
                nOffset += nScrollStep;
            }
            if (aLines[i].wszText4[0].wChar)
            {
                nOffset += nScrollStep;
            }
            if (aLines[i].wszText5[0].wChar)
            {
                nOffset += nScrollStep;
            }
            if (nMouseY > nRectY + nStart + 0xC && nMouseY < nRectY + nOffset + 0xC)
            {
                nSelectedIndex = i;
                return i;
            }
            nOffset += nArg10;
        }
        nSelectedIndex = -1;
        return -1;
    }
    return -1;
}

// 0x004BEB70
int ListBoxImplementation::MsgSlot05(SMSGHANDLER_PARAMS* pMsg)
{
    if (HitTestRect(pMsg))
    {
        HitTestEntry(pMsg);
    }
    return 0;
}

// 0x004BEBC0
int ListBoxImplementation::OnKeyDown(SMSGHANDLER_PARAMS* pMsg)
{
    if (pfnCallback)
    {
        pMsg->bReturn = 1;
        pMsg->lResult = 0;
        SMsgBreakHandlerChain(pMsg);
        if ((unsigned int)nState < 2)
        {
            return 0;
        }
        if (nSelectedIndex != -1 && pMsg->wParam == 0xD)
        {
            pfnCallback();
        }
        return 1;
    }
    return 0;
}

// 0x004BEC30
int ListBoxImplementation::GetValue()
{
    return nSelectedIndex;
}

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

// 0x004BEC40
int ListBoxImplementation::GetListEntryData(int nIndex)
{
    if (nIndex >= 0 && nIndex < nEntryCount && nIndex < 0x80)
    {
        return aLines[nIndex].nData;
    }
    D2_ASSERT(nEntryCount < 0x80, 0x46C);
    D2_ASSERT(nEntryCount < nIndex, 0x46D);
    D2_ASSERT(nIndex >= 0, 0x46E);
    return 0;
}

// 0x004BECC0
ListBoxWrapper::~ListBoxWrapper()
{
    delete pImpl;
}

// 0x004BED40
int ListBoxWrapper::MsgSlot08(SMSGHANDLER_PARAMS* pMsg)
{
    return pImpl->MsgSlot08(pMsg);
}

// 0x004BED50
int ListBoxWrapper::MsgSlot07(SMSGHANDLER_PARAMS* pMsg)
{
    return pImpl->MsgSlot07(pMsg);
}

// 0x004BED60
int ListBoxWrapper::OnKeyRight(SMSGHANDLER_PARAMS* pMsg)
{
    return pImpl->OnKeyRight(pMsg);
}

// 0x004BED70
int ListBoxWrapper::OnKeyLeft(SMSGHANDLER_PARAMS* pMsg)
{
    return pImpl->OnKeyLeft(pMsg);
}

// 0x004BED80
int ListBoxWrapper::OnLButtonDown(SMSGHANDLER_PARAMS* pMsg)
{
    return pImpl->OnLButtonDown(pMsg);
}

// 0x004BED90
int ListBoxWrapper::OnLButtonUp(SMSGHANDLER_PARAMS* pMsg)
{
    return pImpl->OnLButtonUp(pMsg);
}

// 0x004BEDA0
int ListBoxWrapper::MsgSlot05(SMSGHANDLER_PARAMS* pMsg)
{
    return pImpl->MsgSlot05(pMsg);
}

// 0x004BEDB0
int ListBoxWrapper::OnKeyDown(SMSGHANDLER_PARAMS* pMsg)
{
    return pImpl->OnKeyDown(pMsg);
}

// 0x004BEDC0
int ListBoxWrapper::GetValue()
{
    return pImpl->GetValue();
}

// 0x004BEDD0
void ListBoxWrapper::Draw()
{
    pImpl->Draw();
}

// 0x004BEDE0
void ListBoxWrapper::AddLine(const Unicode* wszText0, const Unicode* wszText1,
    const Unicode* wszText2, const Unicode* wszText3, const Unicode* wszText4, const Unicode* wszText5,
    int nEntryData, int nColor, int bUseDefault, int nFont)
{
    pImpl->AddLine(wszText0, wszText1, wszText2, wszText3, wszText4, wszText5, nEntryData, nColor,
        bUseDefault, nFont);
}

// 0x004BEDF0
int ListBoxWrapper::GetListEntryData(int nIndex)
{
    return pImpl->GetListEntryData(nIndex);
}

__forceinline int D2ListScrollStrc::DrawRows(D2GfxDataStrc* pContext)
{
    int i;
    for (i = 0; i < nRows; ++i)
    {
        pContext->nFrame = 13;
        TEXTURE_CelDraw(pContext, nX, nY + 12 * (i + 1), -1, 5, 0);
    }
    return i;
}

// 0x004BEE00
int ListBoxWrapper::GetLineCount()
{
    return pImpl->GetLineCount();
}

// 0x004BEE10
void ListBoxWrapper::Clear()
{
    pImpl->Clear();
}

// 0x004BEE20
int ListBoxWrapper::OnMouseWheel(SMSGHANDLER_PARAMS* pMsg)
{
    return pImpl->OnMouseWheel(pMsg);
}

// 0x004BEE90
void ListBoxImplementation::Draw()
{
    D2RectStrc tRect;
    tRect.nTop = nRectY;
    tRect.nLeft = nRectX;
    tRect.nRight = nRectX + nRectWidth - 1;
    tRect.nBottom = nRectY + nRectHeight - 1;
    UI_DrawRectangleBorder(&tRect);

    const int nOldFont = D2Win_10127_SetFont(nArg18);

    D2GfxDataStrc tContext;
    memset(&tContext, 0, sizeof(tContext));
    tContext.pCelFile = gpListBoxSliderCel;
    tContext.nFrame = bTopPressed ? 11 : 9;
    tContext.nDirection = 0;
    TEXTURE_CelDraw(&tContext, tBar.nX, tBar.nY, -1, 5, 0);

    const int i = tBar.DrawRows(&tContext);

    tContext.nFrame = bBottomPressed ? 10 : 8;
    TEXTURE_CelDraw(&tContext, tBar.nX, tBar.nY + 12 * i, -1, 5, 0);

    int nDrawn = 0;
    const int nLines = PANEL_CountLinesInView(this);
    int nRow = 0;
    for (int nLine = nTopIndex; nLine < nTopIndex + nLines && nLine < 0x80; ++nLine)
    {
        int nColor;
        if (nSelectedIndex == nLine && pfnCallback)
        {
            nColor = 3;
        }
        else
        {
            nColor = aLines[nLine].nColor;
        }

        D2Win_10127_SetFont(aLines[nLine].nFont != 14 ? aLines[nLine].nFont : nArg18);

        if (aLines[nLine].wszText0[0].wChar)
        {
            DrawClippedText(aLines[nLine].wszText0, nRectX + 0x20, nRectY + 0x19 + nArg10 * nRow + nScrollStep * nDrawn, nColor);
            ++nDrawn;
        }
        if (aLines[nLine].wszText1[0].wChar)
        {
            DrawClippedText(aLines[nLine].wszText1, nRectX + 0x20, nRectY + 0x19 + nArg10 * nRow + nScrollStep * nDrawn, nColor);
            ++nDrawn;
        }
        if (aLines[nLine].wszText2[0].wChar)
        {
            DrawClippedText(aLines[nLine].wszText2, nRectX + 0x20, nRectY + 0x19 + nArg10 * nRow + nScrollStep * nDrawn, nColor);
            ++nDrawn;
        }
        if (aLines[nLine].wszText3[0].wChar)
        {
            DrawClippedText(aLines[nLine].wszText3, nRectX + 0x20, nRectY + 0x19 + nArg10 * nRow + nScrollStep * nDrawn, nColor);
            ++nDrawn;
        }
        if (aLines[nLine].wszText4[0].wChar)
        {
            DrawClippedText(aLines[nLine].wszText4, nRectX + 0x20, nRectY + 0x19 + nArg10 * nRow + nScrollStep * nDrawn, nColor);
            ++nDrawn;
        }
        if (aLines[nLine].wszText5[0].wChar)
        {
            DrawClippedText(aLines[nLine].wszText5, nRectX + 0x20, nRectY + 0x19 + nArg10 * nRow + nScrollStep * nDrawn, nColor);
            ++nDrawn;
        }
        ++nRow;
    }

    UpdateScrollBar();
    ++nState;

    SMSGHANDLER_PARAMS tMsg;
    tMsg.lParam = (unsigned short)sub_00468730() | ((unsigned int)(unsigned short)sub_00468740() << 16);
    const int nMouseX = (unsigned short)tMsg.lParam;
    const int nMouseY = tMsg.lParam >> 16;

    if (nMouseX > tBar.nX && nMouseX < tBar.nX + 16 && nMouseY > tBar.nY - 12 && nMouseY < tBar.nY && bTopPressed == 1)
    {
        if (++nRepeatTicks && nRepeatTicks % 10)
        {
            MsgSlot07(&tMsg);
        }
    }
    else if (nMouseX > tBar.nX && nMouseX < tBar.nX + 16 && nMouseY > tBar.nY + 12 * tBar.nRows - 12 && nMouseY < tBar.nY + 12 * tBar.nRows
        && bBottomPressed == 1)
    {
        if (++nRepeatTicks && nRepeatTicks % 10)
        {
            MsgSlot08(&tMsg);
        }
    }

    D2Win_10127_SetFont(nOldFont);
}

// 0x004BF2F0
int ListBoxImplementation::ClickScrollTrack(SMSGHANDLER_PARAMS* pMsg)
{
    const int nMouseY = pMsg->nYpos;
    const unsigned short nCount = nEntryCount;
    const int nTop = tBar.nY;

    if (nCount && nVisibleRows <= nCount && nMouseY - nTop > 0)
    {
        if (nThumbStart != nThumbEnd)
        {
            if (nMouseY < nTop + 12 * nThumbStart + 13)
            {
                if (nSelectedIndex - nVisibleRows > 0)
                    nSelectedIndex = nSelectedIndex - nVisibleRows;
                else
                    nSelectedIndex = 0;
            }
            else
            {
                if (nMouseY <= tBar.nY + 12 * nThumbEnd + 13)
                {
                    return 0;
                }

                if (nSelectedIndex + nVisibleRows >= nCount)
                    nSelectedIndex = nCount - 1;
                else
                    nSelectedIndex = nSelectedIndex + nVisibleRows;
                if (nCount - nSelectedIndex < nVisibleRows)
                {
                    if (nCount >= nVisibleRows)
                    {
                        nSelectedIndex = nCount - nVisibleRows;
                    }
                    else
                    {
                        nSelectedIndex = 0;
                    }
                }
            }

            if (nSelectedIndex >= 0x80)
            {
                nSelectedIndex = D2_MAX(0, nCount - 1);
            }

            nTopIndex = nSelectedIndex;
            SOUNDINST_PlaySound(1, 0, 0, 0, 0);
            ClampTopToSelection();
            return 1;
        }

        return 0;
    }

    return 0;
}


// 0x004BF430
int ListBoxImplementation::OnLButtonDown(SMSGHANDLER_PARAMS* pMsg)
{
    if (!HitTestRect(pMsg))
    {
        return 0;
    }

    bMouseDown = 1;
    if (HitTestScrollUp(pMsg) == 1)
    {
        bTopPressed = 1;
        nRepeatTicks = 0;
        return 1;
    }

    if (HitTestScrollDown(pMsg) == 1)
    {
        bBottomPressed = 1;
        nRepeatTicks = 0;
        return 1;
    }

    if (HitTestScrollTrack(pMsg) == 1)
    {
        nPressY = pMsg->nYpos;
        bRowsPressed = 1;
        return 1;
    }

    if (pfnCallback)
    {
        nCallbackRow = HitTestEntry(pMsg);
    }
    return 1;
}

// 0x004BF530
int ListBoxImplementation::OnLButtonUp(SMSGHANDLER_PARAMS* pMsg)
{
    if (!bMouseDown)
    {
        nCallbackRow = -1;
        return 1;
    }
    bMouseDown = 0;
    if (bTopPressed == 1)
    {
        bTopPressed = 0;
        if (HitTestScrollUp(pMsg) == 1)
            MsgSlot07(pMsg);
        nCallbackRow = -1;
        return 0;
    }
    if (bBottomPressed == 1)
    {
        bBottomPressed = 0;
        if (HitTestScrollDown(pMsg) == 1)
            MsgSlot08(pMsg);
        nCallbackRow = -1;
        return 0;
    }
    if (bRowsPressed == 1)
    {
        bRowsPressed = 0;
        if (HitTestScrollTrack(pMsg) == 1)
            ClickScrollTrack(pMsg);
        nCallbackRow = -1;
        return 0;
    }
    if (pfnCallback)
    {
        const int nHit = HitTestEntry(pMsg);
        if (nCallbackRow == nHit && nCallbackRow != -1)
        {
            nCallbackRow = -1;
            pfnCallback();
            return 1;
        }
    }
    return 0;
}

// 0x004BF650
ListBoxImplementation::ListBoxImplementation(int nX, int nY, int nWidth, int nHeight, int nArg10, int nArg14,
    int nArg18, int nCallback, bool bLargeFont)
{
    nRectX = nX;
    nRectY = nY;
    nRectWidth = nWidth;
    nRectHeight = nHeight;
    nCallbackRow = -1;
    nSelectedIndex = -1;
    this->nArg14 = nArg14;
    this->nArg18 = nArg18;
    bMouseDown = 0;
    bRowsPressed = 0;
    bTopPressed = 0;
    bBottomPressed = 0;
    nState = 0;
    nTopIndex = 0;
    nEntryCount = 0;
    for (int n = 0; n < 0x80; n++)
    {
        aLines[n].wszText0[0].wChar = 0;
        aLines[n].wszText1[0].wChar = 0;
        aLines[n].wszText2[0].wChar = 0;
        aLines[n].wszText3[0].wChar = 0;
        aLines[n].wszText4[0].wChar = 0;
        aLines[n].wszText5[0].wChar = 0;
        aLines[n].nFlags = 0;
        aLines[n].nColor = 0;
        aLines[n].nFont = 1;
        aLines[n].nData = 0;
    }
    pfnCallback = (void (__cdecl*)())nCallback;
    this->nArg10 = nArg10;
    tBar.nX = nRectX + nRectWidth - 0x12;
    tBar.nY = nRectY + 0x10;
    nScrollStep = 0xE;
    if (nRectHeight < 0x20)
    {
        tBar.nRows = 1;
    }
    else
    {
        tBar.nRows = (nRectHeight - 0x10) / 12 - 1;
    }
    nVisibleRows = 1;
    if (D2GFX_GetResolutionMode() == 2)
    {
        nLineHeight = bLargeFont ? 0x1C : 0x12;
    }
    else
    {
        nLineHeight = 0x12;
    }
}

// 0x004BF8F0
ListBoxWrapper::ListBoxWrapper(int nX, int nY, int nWidth, int nHeight, int nArg10, int nArg14, int nArg18,
    int nCallback, bool bLargeFont)
{
    pImpl = new ListBoxImplementation(nX, nY, nWidth, nHeight, nArg10, nArg14, nArg18, nCallback, bLargeFont);
}



void* gpListBoxSliderCel; // 0x007C546C
