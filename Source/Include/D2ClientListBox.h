#pragma once

#include "D2ClientUiWidget.h"
#include "D2ListBoxLine.h"

// Client: the list box widget (0x4BF8C0's class) and its scroll bar. Include after D2Client.h and StormApi.h,
// as for D2ClientUiWidget.h.

struct D2ListScrollStrc
{
    int nX;
    int nY;
    int nRows;

    int DrawRows(D2GfxDataStrc* pContext);
};

class ListBoxImplementation : public UIWidget
{
public:
    ListBoxImplementation(int nX, int nY, int nWidth, int nHeight, int nArg10, int nArg14, int nArg18,
        int nCallback, bool bLargeFont);

    virtual ~ListBoxImplementation();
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
    virtual void UpdateScrollBar();
    virtual int GetLineCount();
    virtual void Clear();
    virtual void AddLine(const Unicode* wszText0, const Unicode* wszText1, const Unicode* wszText2,
        const Unicode* wszText3, const Unicode* wszText4, const Unicode* wszText5, int nEntryData, int nColor,
        int bUseDefault, int nFont);

    void DrawClippedText(const Unicode* wszSource, int nX, int nY, int nColor);
    int HitTestScrollDown(SMSGHANDLER_PARAMS* pMsg); // 0x004BE770
    int HitTestScrollTrack(SMSGHANDLER_PARAMS* pMsg); // 0x004BE7C0
    int HitTestScrollUp(SMSGHANDLER_PARAMS* pMsg);
    int HitTestRect(SMSGHANDLER_PARAMS* pMsg);
    void ClampTopToSelection();
    int ClickScrollTrack(SMSGHANDLER_PARAMS* pMsg); // 0x004BF2F0
    int HitTestEntry(SMSGHANDLER_PARAMS* pMsg);
    int GetListEntryData(int nIndex);

    D2ListBoxLineStrc aLines[0x80];
    int nRectX;
    int nRectY;
    int nRectWidth;
    int nRectHeight;
    int nLineHeight;
    int bMouseDown;
    int bTopPressed;
    int bBottomPressed;
    int bRowsPressed;
    int nPressY;
    int nTopIndex;
    int nCallbackRow;
    int nSelectedIndex;
    int nTextCount;
    int nArg14;
    int nArg18;
    unsigned short nEntryCount;
    void (__cdecl* pfnCallback)();
    int nVisibleRows;
    int nThumbStart;
    int nThumbEnd;
    D2ListScrollStrc tBar;
    int nScrollStep;
    int nArg10;
    unsigned int nRepeatTicks;
    int nState;
};
