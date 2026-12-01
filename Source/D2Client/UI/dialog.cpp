#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2CelContext.h"
#include "D2ClientTypes.h"
#include "D2ClientUi.h"
#include "D2StormTypes.h"
#include "D2ClientDialogWidget.h"
#include "FogApi.h"
#include "StormApi.h"
#include "D2GfxApi.h"
#include "D2CMPApi.h"
#include "D2WinApi2.h"

#pragma function(memset)

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

class D2DialogWidget;

struct D2DialogWidgetNodeStrc;

struct SMSGHANDLER_PARAMS;

struct D2ClientDialogStrc;

struct D2MsgHandlerEntryStrc;

class D2DialogWidget
{
public:
    virtual void V0();
    virtual void Draw();
    virtual int OnMouseWheel(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnLButtonDown(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnLButtonUp(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnMouseMove(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnKeyDown(SMSGHANDLER_PARAMS* pMsg);
    virtual int MsgSlot07(SMSGHANDLER_PARAMS* pMsg);
    virtual int MsgSlot08(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnKeyRight(SMSGHANDLER_PARAMS* pMsg);
    virtual int OnKeyLeft(SMSGHANDLER_PARAMS* pMsg);
};


extern "C" const char gszEmptyAssertText; // 0x006CC837



extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(); // 0x006CC260





int __fastcall SOUNDINST_PlaySound(int nSoundId, D2UnitStrc* pUnit, int nDelay, int nArg3, int nArg4); // 0x004B9A00

static void __cdecl DIALOG_Select(D2ClientDialogStrc* pDialog, int step); // 0x004B7100

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned int nSize); // 0x00681EF0



void __cdecl GAME_ResetMouseState(); // 0x0044DA40

void __fastcall SCMD_RegisterMsgHandlers(void* hWnd, D2MsgHandlerEntryStrc* pTable, unsigned int nCount); // 0x00451DB0



extern D2MsgHandlerEntryStrc gaDialogWheelHandlers[]; // 0x007273E4

extern D2MsgHandlerEntryStrc gaDialogHandlers[]; // 0x007273F0

static inline void DIALOG_InitDialog(D2ClientDialogStrc* pDialog);





void __stdcall ROSTERPETS_HandleDialogEscape(SMSGHANDLER_PARAMS* pMsg);                                     // 0x004B76D0

struct D2RectStrc;


void __fastcall AUTOMAP_UnregisterHandlerTable(void* hWnd, D2MsgHandlerEntryStrc* pTable, unsigned int nCount); // 0x00451E10

void __fastcall SELECT_SetSelectionRect(D2RectStrc* pRect); // 0x00467430

extern int gnGlobal_007273F4; // 0x007273F4

extern int gnGlobal_00727400; // 0x00727400

static D2ClientDialogStrc* gpDialogList; // 0x007C0E54

extern "C" void __stdcall DIALOG_SelectPreviousMsg(SMSGHANDLER_PARAMS* pMsg);

extern "C" void __stdcall DIALOG_SelectNextMsg(SMSGHANDLER_PARAMS* pMsg);

extern "C" void __stdcall DIALOG_SelectPreviousAltMsg(SMSGHANDLER_PARAMS* pMsg);

extern "C" void __stdcall DIALOG_SelectNextAltMsg(SMSGHANDLER_PARAMS* pMsg);

static void __stdcall DIALOG_LButtonDownMsg(SMSGHANDLER_PARAMS* pMsg);


extern "C" void __stdcall DIALOG_WheelMsg(SMSGHANDLER_PARAMS* pMsg);

static int gnDialogHandlerRegCount; // 0x007C0E4C

static int gbDialogHandlersRegistered; // 0x007C0E58

extern int gnDialogCount; // 0x007C0E5C

extern const char* gaszDialogCels[]; // 0x007274AC

extern "C" int __cdecl sprintf(char* szDest, const char* szFormat, ...); // 0x006823FD

D2CelStrc* __stdcall CelGetHandle(D2GfxDataStrc* pContext); // 0x00601840


static int DIALOG_FindDialogItem(D2ClientDialogStrc* pDialog, SMSGHANDLER_PARAMS* pMsg);

static int __stdcall DIALOG_UpdateHoverItem(SMSGHANDLER_PARAMS* pMsg, D2ClientDialogStrc* pDialog);

void __stdcall DIALOG_LButtonUpMsg(SMSGHANDLER_PARAMS* pMsg);

void __stdcall DIALOG_LButtonDownMsg(SMSGHANDLER_PARAMS* pMsg);

void __fastcall AUTOMAP_DrawFramedBox(int nX, int nY, int nWidth, int nHeight, int nArg5, int nArg6); // 0x0046EFD0


void* __cdecl UI_GetFocusCel(); // 0x00453AB0

int gnSelectionFrame; // 0x007C0E50

int __fastcall UNICODE_StrLen(const Unicode* pString); // 0x00526800



extern int gdwGlobal_007C0E54; // 0x007C0E54


// 0x004B7150
static inline void DIALOG_HoverFirstEnabledLine(D2ClientDialogStrc* pDialog)
{
    for (int i = 0; i < pDialog->nLines; ++i)
    {
        if (pDialog->pLines[i].bEnabled)
        {
            pDialog->nHover = i;
            return;
        }
    }
}

// 0x004B7180
static int DIALOG_FindDialogItem(D2ClientDialogStrc* pDialog, SMSGHANDLER_PARAMS* pMsg)
{
    if (pDialog)
    {
        const int nX = pMsg->nXpos;
        const int nY = pMsg->nYpos;
        int nOffset = 0;
        for (int i = 0; i < pDialog->nLines; ++i)
        {
            if (pDialog->pLines[i].bEnabled == 1 && nX > pDialog->nX + 0xF && nX < pDialog->nX + pDialog->nWidth - 0xF
                && nY > pDialog->nY + pDialog->pLines[i].nHeight + nOffset - 0xB
                && nY < pDialog->nY + pDialog->pLines[i].nHeight + nOffset + 4)
                return i;
            nOffset += pDialog->pLines[i].nHeight;
        }
    }
    return -1;
}

// 0x004B7200
static int __stdcall DIALOG_UpdateHoverItem(SMSGHANDLER_PARAMS* pMsg, D2ClientDialogStrc* pDialog)
{
    D2_ASSERT(pDialog, 0xE1);
    const int nOld = pDialog->nHover;
    const int nItem = DIALOG_FindDialogItem(pDialog, pMsg);
    pDialog->nHover = nItem;
    pDialog->nPressedItem = nItem;
    if (nItem == nOld || nItem == -1)
        return 0;
    SOUNDINST_PlaySound(1, 0, 0, 0, 0);
    return 1;
}

// 0x004B7270
void __stdcall DIALOG_MouseMoveMsg(SMSGHANDLER_PARAMS* pMsg)
{
    D2ClientDialogStrc* pDialog = gpDialogList;
    if (pDialog->dwTick + 0x50 > GetTickCount())
        return;
    for (D2DialogWidgetNodeStrc* pNode = pDialog->pWidgets; pNode; pNode = pNode->pNext)
    {
        if (pNode->pWidget && pNode->pWidget->OnMouseMove(pMsg) == 1)
        {
            pMsg->bReturn = 1;
            pMsg->lResult = 0;
            SMsgBreakHandlerChain(pMsg);
            return;
        }
    }
    DIALOG_UpdateHoverItem(pMsg, pDialog);
}

// 0x004B72E0
void __stdcall DIALOG_LButtonUpMsg(SMSGHANDLER_PARAMS* pMsg)
{
    const int nX = pMsg->nXpos;
    const int nY = pMsg->nYpos;
    D2ClientDialogStrc* pDialog = gpDialogList;
    if (GAME_GetUIVarState(0x15) && MINIPANEL_IsInMiniPanelRect(nX, nY))
    {
        if (!pDialog)
            return;
        if (pDialog->bActive != 1)
            return;
        pDialog->bActive = 0;
        return;
    }

    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
    D2_ASSERT(pDialog, 0x123);
    if (pDialog->bActive != 1)
    {
        for (D2DialogWidgetNodeStrc* pNode = pDialog->pWidgets; pNode; pNode = pNode->pNext)
        {
            if (pNode->pWidget && pNode->pWidget->OnLButtonUp(pMsg) == 1)
                return;
        }
        return;
    }

    if (pDialog->dwTick + 0x50 > GetTickCount())
        return;
    const int nItem = DIALOG_FindDialogItem(pDialog, pMsg);
    if (pDialog->nPressedItem == nItem && nItem >= 0 && nItem < pDialog->nLines)
    {
        int (__cdecl* pfnCallback)() = pDialog->pLines[pDialog->nHover].pfnCallback;
        if (pfnCallback && pfnCallback())
            return;
    }
    pDialog->bActive = 0;
}

// 0x004B73E0
static void __stdcall DIALOG_LButtonDownMsg(SMSGHANDLER_PARAMS* pMsg)
{
    D2ClientDialogStrc* pDialog = gpDialogList;
    D2_ASSERT(pDialog, 0x15B);
    if (pDialog->dwTick + 0x50 > GetTickCount())
    {
        pMsg->bReturn = 1;
        pMsg->lResult = 0;
        SMsgBreakHandlerChain(pMsg);
        return;
    }

    for (D2DialogWidgetNodeStrc* pNode = pDialog->pWidgets; pNode; pNode = pNode->pNext)
    {
        if (pNode->pWidget && pNode->pWidget->OnLButtonDown(pMsg) == 1)
            {
                pMsg->bReturn = 1;
                pMsg->lResult = 0;
                SMsgBreakHandlerChain(pMsg);
                return;
            }
    }

    pDialog->bActive = 1;
    if (DIALOG_UpdateHoverItem(pMsg, pDialog))
        goto handled;

    {
        const int nX = pMsg->nXpos;
        const int nY = pMsg->nYpos;
        if (nX >= pDialog->nX - 4 && nX <= pDialog->nX + pDialog->nWidth + 4 && nY >= pDialog->nY - 4 && nY <= pDialog->nY + pDialog->nHeight + 4)
            goto handled;
        if (GAME_GetUIVarState(0x15) && MINIPANEL_IsInMiniPanelRect(nX, nY))
            return;
        if (pDialog->pfnOutside)
        {
            if (!pDialog->pfnOutside())
                return;
            if (GAME_GetUIVarState(6) && TEXT_IsInPanelButton(UI_GetPanelSlideMode(), nX, nY))
            {
                pMsg->bReturn = 1;
                pMsg->lResult = 0;
                SMsgBreakHandlerChain(pMsg);
            }
            if (GAME_GetUIVarState(7) && TEXT_IsInRightPanelButton(UI_GetPanelSlideMode(), nX, nY))
                goto handled;
            return;
        }
        else
        {
            if (pDialog->pfnDefault)
            {
                pDialog->pfnDefault();
                pMsg->bReturn = 1;
                pMsg->lResult = 0;
                SMsgBreakHandlerChain(pMsg);
                return;
            }
            FOG_DisplayHalt("", FOG_GetReturnAddress(), 0x1AA);
            exit(-1);
        }
    }

handled:
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
}

void __fastcall sub_M304_Emit_004B7150(D2ClientDialogStrc* pDialog)
{
    DIALOG_HoverFirstEnabledLine(pDialog);
}

void __fastcall sub_M304_Emit_004B7BC0(D2ClientDialogStrc* pDialog)
{
    DIALOG_InitDialog(pDialog);
}

// 0x004B7570
static void __stdcall DIALOG_HandleDialogKey(int bClose, SMSGHANDLER_PARAMS* pMsg)
{
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
    if (!bClose)
        return;

    D2ClientDialogStrc* pDialog = gpDialogList;
    D2_ASSERT(pDialog, 0x1C2);
    if (pDialog->nState >= 5 && pDialog->pfnDefault)
    {
        pDialog->pfnDefault();
        UI_StartUIVarDelay();
    }
}

// 0x004B75D0
void __stdcall DIALOG_KeyMsg(SMSGHANDLER_PARAMS* pMsg)
{
    D2ClientDialogStrc* pDialog = gpDialogList;
    if (pDialog->bKeepKeys || !GAME_GetUIVarState(5))
        DIALOG_HandleDialogKey(pDialog->bModal == 0, pMsg);
}

static inline bool DispatchWheelHandlers(D2DialogWidgetNodeStrc* pNode, SMSGHANDLER_PARAMS* pMsg)
{
    for (; pNode; pNode = pNode->pNext)
    {
        if (pNode->pWidget && pNode->pWidget->OnMouseWheel(pMsg) == 1)
        {
            return true;
        }
    }
    return false;
}

// 0x004B7610
extern "C" void __stdcall DIALOG_WheelMsg(SMSGHANDLER_PARAMS* pMsg)
{
    if ((short)pMsg->wParamHigh)
    {
        int turns = (short)pMsg->wParamHigh / 120;
        if (turns)
        {
            D2ClientDialogStrc* pDialog = gpDialogList;
            D2_ASSERT(gpDialogList, 505);
            if (DispatchWheelHandlers(gpDialogList->pWidgets, pMsg))
            {
                return;
            }
            if (turns > 0)
                DIALOG_Select(pDialog, -1);
            else
                DIALOG_Select(pDialog, 1);
        }
    }
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
}

// 0x004B76D0
void __stdcall ROSTERPETS_HandleDialogEscape(SMSGHANDLER_PARAMS* pMsg)
{
    D2ClientDialogStrc* pDialog = gpDialogList;
    if (pDialog && pDialog->dwTick + 0x50 > GetTickCount())
    {
        pMsg->bReturn = 1;
        pMsg->lResult = 0;
        SMsgBreakHandlerChain(pMsg);
        return;
    }
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
    pDialog = gpDialogList;
    D2_ASSERT(pDialog, 0x1C2);
    if (pDialog->nState >= 5)
    {
        void (__cdecl* pfnCallback)() = pDialog->pfnDefault;
        if (pfnCallback)
        {
            pfnCallback();
            UI_StartUIVarDelay();
        }
    }
}



// 0x004B7770
extern "C" void __stdcall DIALOG_SelectPreviousMsg(SMSGHANDLER_PARAMS* pMsg)
{
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
    D2ClientDialogStrc* pDialog = gpDialogList;
    D2_ASSERT(gpDialogList, 565);
    for (D2DialogWidgetNodeStrc* pNode = gpDialogList->pWidgets; pNode; pNode = pNode->pNext)
        if (pNode->pWidget && pNode->pWidget->OnKeyRight(pMsg) == 1)
            return;
    DIALOG_Select(pDialog, -1);
}

// 0x004B7100
static void __cdecl DIALOG_Select(D2ClientDialogStrc* pDialog, int step)
{
    if (pDialog->nEnabled > 1)
    {
        int selection = pDialog->nHover;
        do
        {
            selection += step;
            if (selection >= pDialog->nLines)
                selection = 0;
            else if (selection < 0)
                selection = pDialog->nLines - 1;
        } while (!pDialog->pLines[selection].bEnabled);
        SOUNDINST_PlaySound(1, 0, 0, 0, 0);
        pDialog->nHover = selection;
    }
}

// 0x004B77F0
extern "C" void __stdcall DIALOG_SelectNextMsg(SMSGHANDLER_PARAMS* pMsg)
{
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
    D2ClientDialogStrc* pDialog = gpDialogList;
    D2_ASSERT(gpDialogList, 597);
    for (D2DialogWidgetNodeStrc* pNode = gpDialogList->pWidgets; pNode; pNode = pNode->pNext)
        if (pNode->pWidget && pNode->pWidget->OnKeyLeft(pMsg) == 1)
            return;
    DIALOG_Select(pDialog, 1);
}

// 0x004B7870
extern "C" void __stdcall DIALOG_SelectPreviousAltMsg(SMSGHANDLER_PARAMS* pMsg)
{
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
    D2ClientDialogStrc* pDialog = gpDialogList;
    D2_ASSERT(gpDialogList, 626);
    for (D2DialogWidgetNodeStrc* pNode = gpDialogList->pWidgets; pNode; pNode = pNode->pNext)
        if (pNode->pWidget && pNode->pWidget->MsgSlot07(pMsg) == 1)
            return;
    DIALOG_Select(pDialog, -1);
}

// 0x004B78F0
extern "C" void __stdcall DIALOG_SelectNextAltMsg(SMSGHANDLER_PARAMS* pMsg)
{
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
    D2ClientDialogStrc* pDialog = gpDialogList;
    D2_ASSERT(gpDialogList, 656);
    for (D2DialogWidgetNodeStrc* pNode = gpDialogList->pWidgets; pNode; pNode = pNode->pNext)
        if (pNode->pWidget && pNode->pWidget->MsgSlot08(pMsg) == 1)
            return;
    DIALOG_Select(pDialog, 1);
}

// 0x004B7970
static int DIALOG_IsChatKey(D2ClientDialogStrc* pDialog, int nKey)
{
    if (pDialog->bKeepKeys)
        return 0;
    if (CUNIT_HasHotkeyBinding(5, 1) && CUNIT_GetHotkeyBinding(5, 1) == nKey)
        return 1;
    if (CUNIT_HasHotkeyBinding(5, 0) && CUNIT_GetHotkeyBinding(5, 0) == nKey)
        return 1;
    return 0;
}

// 0x004B79D0
void __stdcall DIALOG_EnterMsg(SMSGHANDLER_PARAMS* pMsg)
{
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
    D2ClientDialogStrc* pDialog = gpDialogList;
    D2_ASSERT(pDialog, 0x2C8);
    if (pDialog->nState < 5)
        return;
    if (DIALOG_IsChatKey(pDialog, 0xD))
        return;
    int nSelected = pDialog->nHover;
    if (nSelected >= 0 && nSelected < pDialog->nLines)
    {
        int (__cdecl* pfnCallback)() = pDialog->pLines[nSelected].pfnCallback;
        if (pfnCallback && pfnCallback() == 1)
            UI_StartUIVarDelay();
        return;
    }
    for (int i = 0; i < pDialog->nLines; ++i)
    {
        if (pDialog->pLines[i].bEnabled)
        {
            pDialog->nHover = i;
            return;
        }
    }
}

// 0x004B7A90
void __stdcall DIALOG_KeyDownMsg(SMSGHANDLER_PARAMS* pMsg)
{
    D2ClientDialogStrc* pDialog = gpDialogList;
    D2_ASSERT(pDialog, 0x2EE);
    for (D2DialogWidgetNodeStrc* pNode = pDialog->pWidgets; pNode; pNode = pNode->pNext)
    {
        if (pNode->pWidget && pNode->pWidget->OnKeyDown(pMsg))
            return;
    }
    if (DIALOG_IsChatKey(pDialog, pMsg->wParam))
        return;
    if (pMsg->wParam == 0xD)
    {
        DIALOG_EnterMsg(pMsg);
        return;
    }
    if (pMsg->wParam == 0x1B)
    {
        ROSTERPETS_HandleDialogEscape(pMsg);
        return;
    }
    if (pDialog->bConsumeKeys == 1)
    {
        pMsg->bReturn = 1;
        pMsg->lResult = 0;
        SMsgBreakHandlerChain(pMsg);
    }
}

// 0x004B7B40
void __cdecl DIALOG_InitDialogs()
{
    gbDialogHandlersRegistered = 0;
}

// 0x004B7B50
void __cdecl DIALOG_FreeDialogs()
{
    if (gbDialogHandlersRegistered)
    {
        AUTOMAP_UnregisterHandlerTable(WINDOW_GetWindow(), gaDialogHandlers, 0xE);
        AUTOMAP_UnregisterHandlerTable(WINDOW_GetWindow(), gaDialogWheelHandlers, 1);
        gnDialogHandlerRegCount -= 1;
    }

    D2ClientDialogStrc* pDialog = gpDialogList;
    while (pDialog)
    {
        D2ClientDialogStrc* pNext = pDialog->pNext;
        FOG_Free(pDialog, ".\\UI\\dialog.cpp", 0x333, 0);
        pDialog = pNext;
    }

    gpDialogList = 0;
}

// 0x004B7BC0
static inline void DIALOG_InitDialog(D2ClientDialogStrc* pDialog)
{
    memset(pDialog, 0, sizeof(D2ClientDialogStrc));
    pDialog->nWidth = 0;
    pDialog->nHeight = 0;
    pDialog->nLines = 0;
    pDialog->nEnabled = 0;
    pDialog->nX = 0;
    pDialog->nY = 0;
    pDialog->pWidgets = 0;
    pDialog->nHover = -1;
    pDialog->nMode = 2;
}

// 0x004B7C00
void __fastcall DIALOG_AddWidget(D2ClientDialogStrc* pDialog, void* pWidget, int nArg8, int nArgC)
{
    D2_ASSERT(pDialog, 0x355);
    D2DialogWidgetNodeStrc* pOld = pDialog->pWidgets;
    pDialog->pWidgets = (D2DialogWidgetNodeStrc*)FOG_Alloc(sizeof(D2DialogWidgetNodeStrc), ".\\UI\\dialog.cpp", 0x359, 0);
    pDialog->pWidgets->pNext = pOld;
    pDialog->pWidgets->pWidget = (D2DialogWidget*)pWidget;
}

// 0x004B7CD0
D2ClientDialogStrc* __fastcall DIALOG_CreateDialogFromFile(int nArg1, int nArg2, int nArg8, int nArgC, int nType, int nArg14)
{
    char szPath[0x104];
    D2GfxDataStrc tContext;

    UI_TogglePanelHandlers(0);
    CUNIT_SetDialogState(0);
    GAME_ResetMouseState();
    if (!nArg8)
    {
        return 0;
    }
    if (nType >= 1)
    {
        return 0;
    }

    gnDialogCount += 1;
    D2ClientDialogStrc* pDialog = (D2ClientDialogStrc*)FOG_Alloc(sizeof(D2ClientDialogStrc), ".\\UI\\dialog.cpp", 0x396, 0);
    memset(pDialog, 0, sizeof(D2ClientDialogStrc));
    pDialog->pNext = gpDialogList;
    gpDialogList = pDialog;
    memset(pDialog, 0, sizeof(D2ClientDialogStrc));
    pDialog->nWidth = 0;
    pDialog->nHeight = 0;
    pDialog->nLines = 0;
    pDialog->nEnabled = 0;
    pDialog->nHover = -1;
    pDialog->nMode = 2;
    pDialog->nX = 0;
    pDialog->nY = 0;
    pDialog->pWidgets = 0;
    pDialog->pfnDefault = (void (__cdecl*)())nArg8;
    pDialog->pfnOutside = (int (__cdecl*)())nArgC;
    pDialog->bAutoSize = 0;
    pDialog->bCountEnabled = 0;
    pDialog->dwTick = GetTickCount();
    pDialog->bConsumeKeys = nArg14;
    pDialog->nPressedItem = -1;
    pDialog->bActive = 0;
    pDialog->nState = 0;
    pDialog->bDrawCel = 1;
    sprintf(szPath, "%s\\ui\\menu\\%s", gszDataGlobal, gaszDialogCels[nType]);
    pDialog->pCelFile = ARCHIVE_LoadClientCellFile(szPath, 0);

    memset(&tContext, 0, sizeof(tContext));
    tContext.pCelFile = pDialog->pCelFile;
    tContext.nDirection = 0;
    tContext.nFrame = 0;
    D2CelStrc* hCel = CelGetHandle(&tContext);
    D2_ASSERT(hCel, 0x3B3);
    pDialog->nWidth = CelGetWidth(hCel);
    pDialog->nHeight = CelGetHeight(hCel);
    pDialog->nCenterX = nArg1;
    pDialog->nCenterY = nArg2;
    pDialog->nX = nArg1;
    pDialog->nY = nArg2;
    gbDialogHandlersRegistered = 1;
    DIALOG_LoadDialogHotkeys();
    SCMD_RegisterMsgHandlers(WINDOW_GetWindow(), gaDialogHandlers, 0xE);
    SCMD_RegisterMsgHandlers(WINDOW_GetWindow(), gaDialogWheelHandlers, 1);
    gnDialogHandlerRegCount += 1;
    D2_ASSERT(gnDialogCount == 1, 0x3C8);
    return pDialog;
}

// 0x004B7C60
void __cdecl DIALOG_LoadDialogHotkeys()
{
    if (CUNIT_HasHotkeyBinding(0x26, 1))
    {
        unsigned short nValue = CUNIT_GetHotkeyBinding(0x26, 1);
        if (nValue != 0xFFFF && nValue <= 0xDF)
        {
            gnGlobal_007273F4 = nValue;
        }
    }
    if (CUNIT_HasHotkeyBinding(0x26, 0))
    {
        unsigned short nValue = CUNIT_GetHotkeyBinding(0x26, 0);
        if (nValue != 0xFFFF && nValue <= 0xDF)
        {
            gnGlobal_00727400 = nValue;
        }
    }
}

// 0x004B7EB0
D2ClientDialogStrc* __fastcall DIALOG_CreateDialog(int nArg1, int nArg2, int nArg8, int nArgC, int nArg10, int nArg14,
    int nArg18, int nArg1C, int nArg20, int nArg24, int nArg28)
{
    UI_TogglePanelHandlers(0);
    CUNIT_SetDialogState(0);
    GAME_ResetMouseState();
    if (!nArg8)
    {
        return 0;
    }

    gnDialogCount += 1;
    D2ClientDialogStrc* pDialog = (D2ClientDialogStrc*)FOG_Alloc(sizeof(D2ClientDialogStrc), ".\\UI\\dialog.cpp", 0x3E7, 0);
    memset(pDialog, 0, sizeof(D2ClientDialogStrc));
    pDialog->pNext = gpDialogList;
    gpDialogList = pDialog;
    memset(pDialog, 0, sizeof(D2ClientDialogStrc));
    pDialog->nCenterX = nArg1;
    pDialog->nX = nArg1;
    pDialog->pfnDefault = (void (__cdecl*)())nArg8;
    pDialog->pfnOutside = (int (__cdecl*)())nArgC;
    pDialog->bAutoSize = nArg18;
    pDialog->nHeight = 0;
    pDialog->nLines = 0;
    pDialog->nEnabled = 0;
    pDialog->nHover = -1;
    pDialog->nMode = 2;
    pDialog->pWidgets = 0;
    pDialog->nCenterY = nArg2;
    pDialog->nY = nArg2;
    pDialog->bCountEnabled = nArg14;
    pDialog->bModal = nArg24;
    pDialog->nWidth = nArg1C;
    pDialog->dwTick = GetTickCount();
    pDialog->bActive = 0;
    pDialog->nState = 0;
    pDialog->bDrawCel = 0;
    pDialog->pCelFile = 0;
    pDialog->nHeight = nArg20;
    pDialog->nPressedItem = -1;
    pDialog->bConsumeKeys = nArg10;
    pDialog->bKeepKeys = nArg28;
    gbDialogHandlersRegistered = 1;
    DIALOG_LoadDialogHotkeys();
    SCMD_RegisterMsgHandlers(WINDOW_GetWindow(), gaDialogHandlers, 0xE);
    SCMD_RegisterMsgHandlers(WINDOW_GetWindow(), gaDialogWheelHandlers, 1);
    gnDialogHandlerRegCount += 1;
    D2_ASSERT(gnDialogCount == 1, 0x408);
    return pDialog;
}

// 0x004B8020
void __fastcall DIALOG_DestroyDialog(void* pRes)
{
    gnDialogCount -= 1;
    if (gnDialogCount == 0)
    {
        UI_TogglePanelHandlers(1);
        AUTOMAP_UnregisterHandlerTable(WINDOW_GetWindow(), gaDialogHandlers, 0xE);
        AUTOMAP_UnregisterHandlerTable(WINDOW_GetWindow(), gaDialogWheelHandlers, 1);
        CUNIT_SetDialogState(1);
        SELECT_SetSelectionRect(0);
        gbDialogHandlersRegistered = 0;
        D2ClientDialogStrc* pDialog = gpDialogList;
        D2DialogWidgetNodeStrc* pNode = pDialog->pWidgets;
        while (pNode)
        {
            D2DialogWidgetNodeStrc* pNext = pNode->pNext;
            FOG_Free(pNode, ".\\UI\\dialog.cpp", 0x425, 0);
            pNode = pNext;
        }

        if (pDialog->bDrawCel && pDialog->pCelFile)
        {
            ARCHIVE_FreeClientCellFile(pDialog->pCelFile);
        }

        D2ClientDialogStrc* pNext = pDialog->pNext;
        FOG_Free(pDialog, ".\\UI\\dialog.cpp", 0x430, 0);
        gpDialogList = pNext;
    }
    else
    {
        FOG_DisplayHalt("", FOG_GetReturnAddress(), 0x436);
        exit(-1);
    }
}

// 0x004B8100
void __fastcall DIALOG_DrawDialog(D2ClientDialogStrc* pDialog)
{
    D2_ASSERT(pDialog, 0x48E);

    D2GfxDataStrc tContext;
    memset(&tContext, 0, sizeof(tContext));

    ++pDialog->nState;

    tContext.nDirection = 0;
    D2RectStrc tRect;
    tRect.nTop = pDialog->nY;
    tRect.nLeft = pDialog->nX;
    tRect.nRight = pDialog->nX + pDialog->nWidth - 1;
    tRect.nBottom = pDialog->nY + pDialog->nHeight - 1;

    if (pDialog->bDrawCel)
    {
        if (pDialog->pCelFile)
        {
            tContext.pCelFile = pDialog->pCelFile;
            tContext.nFrame = 0;
            TEXTURE_CelDraw(&tContext, pDialog->nX, pDialog->nY + pDialog->nHeight, -1, 5, 0);
        }
    }
    else
    {
        AUTOMAP_DrawFramedBox(tRect.nLeft, tRect.nTop, tRect.nRight - tRect.nLeft + 1, tRect.nBottom - tRect.nTop + 1, 0, 1);
        UI_DrawRectangleBorder(&tRect);
    }

    for (D2DialogWidgetNodeStrc* pNode = pDialog->pWidgets; pNode; pNode = pNode->pNext)
    {
        if (pNode->pWidget)
        {
            pNode->pWidget->Draw();
        }
    }

    const int nOldFont = D2Win_10127_SetFont(1);
    int nOffsetY = 0;
    for (int i = 0; i < pDialog->nLines; ++i)
    {
        D2DialogLineStrc* pLine = &pDialog->pLines[i];
        int nColor = pLine->nType;
        D2Win_10127_SetFont(pLine->nFont);
        int nLineY = pDialog->nY;
        // volatile: what it changes is which of nLineY and nLineX gets ebx. Read through the cast,
        // nOffsetY is not a register candidate, so this block references six candidates and not
        // seven; a variable's priority here is its uses times that number, nLineY has more uses in
        // this block and nLineX more after it, and with six nLineX comes out ahead by 4 and takes
        // ebx with nLineY kept in its stack slot, as in the original (with seven it is the reverse).
        // 18 plain forms of the two sums and their declarations leave the count at seven.
        nLineY += *(volatile int*)&nOffsetY;
        nLineY += pLine->nHeight;
        const int nLineX = pLine->nX + pDialog->nX;
        if (pDialog->nHover == i)
        {
            if (pDialog->nMode == 1)
            {
                nColor = 3;
            }

            if (pDialog->nMode == 2)
            {
                tContext.pCelFile = UI_GetFocusCel();
                tContext.nFrame = gnSelectionFrame % 7;
                TEXTURE_CelDraw(&tContext, nLineX - 24, nLineY + 4, -1, 5, 0);
                TEXTURE_CelDraw(&tContext, pLine->nWidth + nLineX + 2, nLineY + 4, -1, 5, 0);
                ++gnSelectionFrame;
            }
        }

        D2Win_10117_DrawText(pLine->wszText, nLineX, nLineY, nColor, 0);
        nOffsetY += pLine->nHeight;
    }

    D2Win_10127_SetFont(nOldFont);
}

// 0x004B82F0
void __fastcall DIALOG_SelectLine(D2ClientDialogStrc* pDialog, int nIndex)
{
    D2_ASSERT(pDialog, 0x4E7);
    D2_ASSERT(nIndex < pDialog->nLines, 0x4ED);
    if (nIndex == -1)
    {
        pDialog->nHover = nIndex;
        return;
    }

    for (int i = 0; i < pDialog->nLines; ++i)
    {
        const int* pbEnabled = &pDialog->pLines[i].bEnabled;
        if (nIndex == i)
        {
            if (*pbEnabled)
            {
                pDialog->nHover = nIndex;
                return;
            }

            D2_ASSERT(0, 0x50F);
        }
    }

    D2_ASSERT(0, 0x513);
}

// 0x004B8370
void __fastcall ROSTER_SetCtrlState(D2ClientDialogStrc* pCtrl, int nState)
{
    D2_ASSERT(pCtrl, 1310);
    pCtrl->nMode = nState;
}


// 0x004B83A0
static void DIALOG_PlaceLine(D2ClientDialogStrc* pDialog, int nIndex)
{
    int nOldFont = D2Win_10127_SetFont(1);
    D2Win_10127_SetFont(pDialog->pLines[nIndex].nFont);
    int nWidth = D2Win_10121_GetTextWidth(pDialog->pLines[nIndex].wszText);
    if (nWidth >= pDialog->nWidth)
        pDialog->pLines[nIndex].nX = 0;
    else
        pDialog->pLines[nIndex].nX = (pDialog->nWidth - nWidth + 1) / 2 + 1;
    pDialog->pLines[nIndex].nWidth = nWidth;
    D2Win_10127_SetFont(nOldFont);
}

// 0x004B8410
void __fastcall DIALOG_LayoutDialog(D2ClientDialogStrc* pDialog)
{
    int nMaxWidth = 0;
    int nHeight = 0;
    D2_ASSERT(pDialog->bAutoSize, 0x59F);
    int nOldFont = D2Win_10127_SetFont(1);
    int nDisabled = 0;
    for (int i = 0; i < pDialog->nLines; ++i)
    {
        int nWidth = D2Win_10121_GetTextWidth(pDialog->pLines[i].wszText);
        if (nWidth > nMaxWidth)
            nMaxWidth = nWidth;
        if (!pDialog->pLines[i].bEnabled)
            ++nDisabled;
        nHeight += pDialog->pLines[i].nHeight;
    }
    nMaxWidth += 0x14;
    nHeight += 0xF;
    D2Win_10127_SetFont(nOldFont);
    pDialog->nX = pDialog->nCenterX - nMaxWidth / 2;
    if (pDialog->bCountEnabled)
        pDialog->nY = pDialog->nCenterY - nDisabled * 0x15;
    else
        pDialog->nY = pDialog->nCenterY - nHeight / 3;
    D2_ASSERT(nMaxWidth <= gnScreenWidth - 0x50, 0x5D2);
    D2_ASSERT(nHeight <= gnScreenHeight - 0x62, 0x5D7);
    if (pDialog->nX + nMaxWidth > gnScreenWidth - 0xA)
        pDialog->nX = gnScreenWidth - nMaxWidth;
    if (pDialog->nY + nHeight > gnScreenHeight - 0x3A)
        pDialog->nY = gnScreenHeight - nHeight - 0x30;
    if (pDialog->nX <= 0xA)
        pDialog->nX = 0xA;
    if (pDialog->nY <= 0xA)
        pDialog->nY = 0xA;
    pDialog->nWidth = nMaxWidth;
    pDialog->nHeight = nHeight;
    for (int j = 0; j < pDialog->nLines; ++j)
        DIALOG_PlaceLine(pDialog, j);
}

// 0x004B8580
int __fastcall sub_004B8580(D2ClientDialogStrc* pDialog) {
    if (pDialog) {
        return pDialog->nHover;
    }
    return -1;
}

// 0x004B8590
D2DialogLineStrc* __fastcall DIALOG_GetLine(D2ClientDialogStrc* pDialog, int nIndex)
{
    if (pDialog && nIndex >= 0 && nIndex < pDialog->nLines)
        return &pDialog->pLines[nIndex];
    return 0;
}

// 0x004B85B0
void __fastcall DIALOG_GetRect(D2ClientDialogStrc* pDialog, D2RectStrc* pRect)
{
    if (pDialog && pRect)
    {
        pRect->nTop = pDialog->nY;
        pRect->nLeft = pDialog->nX;
        pRect->nBottom = pDialog->nHeight + pDialog->nY;
        pRect->nRight = pDialog->nWidth + pDialog->nX;
    }
}

// 0x004B85E0
int __cdecl DIALOG_GetDialogCount()
{
    return gnDialogCount;
}


// 0x004B85F0
void __fastcall DIALOG_AddTextLine(D2ClientDialogStrc* pDialog, const Unicode* wszText, int nHeight, int nArg4,
    int nType, int nFont, int (__cdecl* pfnCallback)(), int bEnabled)
{
    int nIndex = pDialog->nLines;
    D2_ASSERT(nIndex < 10, 0x552);
    pDialog->nLines = nIndex + 1;
    pDialog->pLines[nIndex].nHeight = nHeight;
    pDialog->pLines[nIndex].nX = 0;
    pDialog->pLines[nIndex].nArg4 = nArg4;
    pDialog->pLines[nIndex].nFont = nFont;
    if (nType == 3)
    {
        D2_ASSERT(pDialog->nMode != 1, 0x55E);
    }
    pDialog->pLines[nIndex].nType = nType;
    pDialog->pLines[nIndex].pfnCallback = pfnCallback;
    pDialog->pLines[nIndex].bEnabled = bEnabled;
    int nLen = UNICODE_StrLen(wszText) + 1;
    if (nLen > 0x77)
        nLen = 0x77;
    Unicode::strncpy(pDialog->pLines[nIndex].wszText, wszText, nLen);
    pDialog->pLines[nIndex].wszText[nLen].wChar = 0;
    if (bEnabled)
        pDialog->nEnabled += 1;
    if (pDialog->bAutoSize)
        DIALOG_LayoutDialog(pDialog);
    else
        DIALOG_PlaceLine(pDialog, nIndex);
    D2RectStrc tRect;
    tRect.nTop = pDialog->nY;
    tRect.nLeft = pDialog->nX;
    tRect.nBottom = pDialog->nY + pDialog->nHeight;
    tRect.nRight = pDialog->nX + pDialog->nWidth;
    SELECT_SetSelectionRect(&tRect);
    if (pDialog->nHover == -1 && bEnabled)
        DIALOG_SelectLine(pDialog, nIndex);
}

// 0x004B70F0
int __cdecl DIALOG_GetDialogList()
{
    return gdwGlobal_007C0E54;
}

#pragma pack(push, 1)
struct d2data_007273F0_t
{
    unsigned char b0[4];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct d2data_007273F8_t
{
    const void* p0;
    unsigned char b1[4];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct d2data_00727404_t
{
    const void* p0;
    unsigned char b1[8];
    const void* p2;
    unsigned char b3[8];
    const void* p4;
    unsigned char b5[8];
    const void* p6;
    unsigned char b7[8];
    const void* p8;
    unsigned char b9[8];
    const void* p10;
    unsigned char b11[8];
    const void* p12;
    unsigned char b13[8];
    const void* p14;
    unsigned char b15[8];
    const void* p16;
    unsigned char b17[8];
    const void* p18;
    unsigned char b19[8];
    const void* p20;
    unsigned char b21[8];
    const void* p22;
    unsigned char b23[8];
    const void* p24;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct d2data_007273A8_t
{
    const void* p0;
    const void* p1;
    const void* p2;
    const void* p3;
    const void* p4;
    const void* p5;
    const void* p6;
    const void* p7;
    const void* p8;
    const void* p9;
    const void* p10;
    const void* p11;
    const void* p12;
    const void* p13;
    const void* p14;
};
#pragma pack(pop)

extern "C" char gszData_00727498[20]; // 0x00727498
extern "C" struct d2data_007273F0_t gData_007273F0; // 0x007273F0
extern "C" struct d2data_007273F8_t gData_007273F8; // 0x007273F8
extern "C" struct d2data_00727404_t gData_00727404; // 0x00727404
extern "C" struct d2data_007273A8_t gData_007273A8; // 0x007273A8

extern "C" char gszData_00727498[20] = "dialogbackground"; // 0x00727498

extern const char* gaszDialogCels[1] = { (const char*)&gszData_00727498 }; // 0x007274AC

extern D2MsgHandlerEntryStrc gaDialogWheelHandlers[1] = { { 0, 522, (void*)(unsigned int)&DIALOG_WheelMsg } }; // 0x007273E4

extern "C" struct d2data_007273F0_t gData_007273F0 = {
    { 0x03 }
}; // 0x007273F0
#pragma comment(linker, "/alternatename:?gaDialogHandlers@@3PAUD2MsgHandlerEntryStrc@@A=_gData_007273F0")

extern int gnGlobal_007273F4 = 27; // 0x007273F4

extern "C" struct d2data_007273F8_t gData_007273F8 = {
    (const void*)(unsigned int)&DIALOG_KeyMsg,
    { 0x03 }
}; // 0x007273F8

extern int gnGlobal_00727400 = 27; // 0x00727400

extern "C" struct d2data_00727404_t gData_00727404 = {
    (const void*)(unsigned int)&DIALOG_KeyMsg,
    { 0x00, 0x00, 0x00, 0x00, 0x02, 0x02 },
    (const void*)(unsigned int)&DIALOG_LButtonUpMsg,
    { 0x00, 0x00, 0x00, 0x00, 0x01, 0x02 },
    (const void*)(unsigned int)&DIALOG_LButtonDownMsg,
    { 0x00, 0x00, 0x00, 0x00, 0x05, 0x02 },
    (const void*)(unsigned int)&DIALOG_LButtonUpMsg,
    { 0x00, 0x00, 0x00, 0x00, 0x04, 0x02 },
    (const void*)(unsigned int)&DIALOG_LButtonDownMsg,
    { 0x03, 0x00, 0x00, 0x00, 0x26 },
    (const void*)(unsigned int)&DIALOG_SelectPreviousAltMsg,
    { 0x03, 0x00, 0x00, 0x00, 0x28 },
    (const void*)(unsigned int)&DIALOG_SelectNextAltMsg,
    { 0x03, 0x00, 0x00, 0x00, 0x27 },
    (const void*)(unsigned int)&DIALOG_SelectPreviousMsg,
    { 0x03, 0x00, 0x00, 0x00, 0x25 },
    (const void*)(unsigned int)&DIALOG_SelectNextMsg,
    { 0x03, 0x00, 0x00, 0x00, 0x0D },
    (const void*)(unsigned int)&DIALOG_EnterMsg,
    { 0x03, 0x00, 0x00, 0x00, 0x1B },
    (const void*)(unsigned int)&ROSTERPETS_HandleDialogEscape,
    { 0x00, 0x00, 0x00, 0x00, 0x02, 0x01 },
    (const void*)(unsigned int)&DIALOG_KeyDownMsg,
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x02 },
    (const void*)(unsigned int)&DIALOG_MouseMoveMsg
}; // 0x00727404

extern "C" struct d2data_007273A8_t gData_007273A8 = {
    (const void*)"English",
    (const void*)"Spanish",
    (const void*)"German",
    (const void*)"French",
    (const void*)"Portuguese",
    (const void*)"Italian",
    (const void*)"Japanese",
    (const void*)"Korean",
    (const void*)"Simplified Chinese",
    (const void*)"Traditional Chinese",
    (const void*)"Polish",
    (const void*)"Russian",
    (const void*)"English with Korean Chat",
    (const void*)"Unknown",
    (const void*)"14"
}; // 0x007273A8
