#include "D2LanguageNames.h"

#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2ClientTypes.h"
#include "D2StormTypes.h"
#include "D2CelContext.h"
#include "D2LangApi.h"
#include "StormApi.h"
#include "D2GfxApi.h"
#include "D2ClientDecls.h"

struct D2CelFileStrc;


void __cdecl SCMD_DrawLoadingTexts();                                                               // 0x0045FC60
void __stdcall VIEW_DrawPanelCel(int nFrame);                                                       // 0x0045FD20
void __cdecl UI_DrawCenteredString();                                                             // 0x0045FD80
void __fastcall UI_DrawFrame(int nUnused);                                                        // 0x00460190
void __cdecl UI_FreeCels();                                                                       // 0x00460430

extern D2MsgHandlerEntryStrc gaPopupHandlers[];                                                      // 0x00711D40
extern D2MsgHandlerEntryStrc gaOkCancelHandlers[];                                                      // 0x00711D70
static D2CelFileStrc* gpPopupOkCelA;                                                                          // 0x007A523C
static D2CelFileStrc* gpOkCancelButtonCel;                                                                          // 0x007A5240
static D2CelFileStrc* gpPopupOkCelB;                                                                          // 0x007A5244
static int gbPopupOkPressed;                                                                               // 0x007A524C
static int gbPopupDismissed;                                                                                      // 0x007A5254
static int gbOkCancelAccepted;                                                                                      // 0x007A5258
static int gbOkCancelCancelled;                                                                                      // 0x007A525C

// 0x0045FB40
void __cdecl UI_LoadPopupCels()
{
    gpPopupOkCelA = ARCHIVE_LoadClientCellFile("Data\\Global\\UI\\Bigmenu\\popupok", 0);
    gpPopupOkCelB = ARCHIVE_LoadClientCellFile("Data\\Global\\UI\\Bigmenu\\popupok", 0);
    gpOkCancelButtonCel = ARCHIVE_LoadClientCellFile("Data\\Global\\UI\\Menu\\okcancelbtn", 0);
    sub_004FB480_SetActA(0);
}



struct Unicode;

struct D2GfxDataStrc;

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize); // 0x00681EF0

void __stdcall TEXTURE_CelDraw(D2GfxDataStrc* pData, int nXPos, int nYPos, unsigned int dwGamma, int eDrawMode, unsigned char* pPalette); // 0x004F6480


void __fastcall TEXT_DrawCenteredText(int nLeft, int nY, int nRight, const Unicode* wszText, int nColor); // 0x004A7080









// 0x0045FBC0
void __stdcall UI_DrawCelPair(int bFirst)
{
    D2GfxDataStrc tContext;
    memset(&tContext, 0, sizeof(tContext));
    if (bFirst)
        tContext.pCelFile = gpPopupOkCelA;
    else
        tContext.pCelFile = gpPopupOkCelB;
    tContext.nDirection = 0;
    tContext.nFrame = 0;
    TEXTURE_CelDraw(&tContext, gnPanelOffsetX + 0xBC, 0x148 - gnPanelOffsetY, -1, 5, 0);
    tContext.nFrame = 1;
    TEXTURE_CelDraw(&tContext, gnPanelOffsetX + 0x1BC, 0x148 - gnPanelOffsetY, -1, 5, 0);
}






// 0x0045FC60
void __cdecl SCMD_DrawLoadingTexts()
{
    const int nOldFont = D2Win_10127_SetFont(1);
    TEXT_DrawCenteredText(gnScreenWidth / 2 - 0x84, 0xBE - gnPanelOffsetY, gnPanelOffsetX + 0x1C4, D2LANG_GetStringFromTblIndex(0x1430), 0);
    if (FOG_IsExpansion())
        TEXT_DrawCenteredText(gnScreenWidth / 2 - 0x84, 0xCD - gnPanelOffsetY, gnPanelOffsetX + 0x1C4, D2LANG_GetStringFromTblIndex(0x5578), 0);
    else
        TEXT_DrawCenteredText(gnScreenWidth / 2 - 0x84, 0xCD - gnPanelOffsetY, gnPanelOffsetX + 0x1C4, D2LANG_GetStringFromTblIndex(0x1431), 0);
    D2Win_10127_SetFont(nOldFont);
}

// 0x0045FD20
void __stdcall VIEW_DrawPanelCel(int nFrame)
{
    D2GfxDataStrc tContext;
    memset(&tContext, 0, sizeof(tContext));
    tContext.pCelFile = gpOkCancelButtonCel;
    tContext.nFrame = nFrame;
    tContext.nDirection = 0;
    TEXTURE_CelDraw(&tContext, gnPanelOffsetX + 0x110, 0x13E - gnPanelOffsetY, -1, 5, 0);
}

// 0x0045FD80
void __cdecl UI_DrawCenteredString()
{
    const int nOldFont = D2Win_10127_SetFont(1);
    TEXT_DrawCenteredText(gnPanelOffsetX + 0x110, 0x136 - gnPanelOffsetY, gnPanelOffsetX + 0x170, D2LANG_GetStringFromTblIndex(0x13EE), 0);
    D2Win_10127_SetFont(nOldFont);
}

// 0x0045FDD0
int __cdecl INV_IsPopupDismissed()
{
    return gbPopupDismissed != 0;
}

// 0x0045FDE0
void __cdecl UI_DrawLoadingScreen2()
{
    if (WINDOW_GetState())
        return;
    if (!D2GFX_StartDraw(1, 0, 0, 0))
        return;
    D2GFX_ClearScreen(0);
    D2Win_10179_UpdatePaletteFlash();
    UI_DrawCelPair(1);
    SCMD_DrawLoadingTexts();
    VIEW_DrawPanelCel(gbPopupOkPressed);
    UI_DrawCenteredString();
    CURSOR_DrawCursor();
    D2GFX_EndScene();
}

static int gbCinematicExpansion; // 0x007A5238

struct SMSGHANDLER_PARAMS;






int __fastcall SOUNDINST_PlaySound(int nSoundId, D2UnitStrc* pUnit, int nDelay, int nArg3, int nArg4); // 0x004B9A00

static int gbPopupMouseDown; // 0x007A5248

static int gbPopupCancelPressed; // 0x007A5250

// 0x0045FE30
void __stdcall AUTOMAP_PopupButtonDownMsg(SMSGHANDLER_PARAMS* pMsg)
{
    int nLeft = gnPanelOffsetX + 0x110;
    int nBottom = 0x136 - gnPanelOffsetY;
    int nX = sub_00468730();
    int nY = sub_00468740();
    if (nX >= nLeft && nX <= nLeft + 0x60 && nY >= nBottom - 0x20 && nY <= nBottom)
    {
        gbPopupOkPressed = 1;
        gbPopupMouseDown = 1;
        SOUNDINST_PlaySound(4, 0, 0, 0, 0);
        pMsg->bReturn = 1;
        pMsg->lResult = 0;
        SMsgBreakHandlerChain(pMsg);
        return;
    }
    GAME_ResetMouseButtons();
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
}

// 0x0045FED0
void __stdcall ROSTERPETS_HandlePopupButtonUp(SMSGHANDLER_PARAMS* pMsg)
{
    gbPopupOkPressed = 0;
    if (gbPopupMouseDown)
    {
        int nLeft = gnPanelOffsetX + 0x110;
        int nBottom = 0x136 - gnPanelOffsetY;
        int nX = sub_00468730();
        int nY = sub_00468740();
        if (nX >= nLeft && nX <= nLeft + 0x60 && nY >= nBottom - 0x20 && nY <= nBottom)
        {
            gbPopupDismissed = 1;
            gbPopupMouseDown = 0;
            pMsg->bReturn = 1;
            pMsg->lResult = 0;
            SMsgBreakHandlerChain(pMsg);
            return;
        }
    }
    GAME_ResetMouseButtons();
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
}

// 0x0045FF70
void __stdcall SCMD_ConfirmPopup(SMSGHANDLER_PARAMS* pMsg)
{
    gbPopupDismissed = 1;
    gbPopupMouseDown = 0;
    GAME_ResetMouseButtons();
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
}

// 0x0045FFB0
void __stdcall SCMD_HandlePopupEscape(SMSGHANDLER_PARAMS* pMsg)
{
    gbPopupDismissed = 0;
}

// 0x0045FFC0
void __cdecl UI_DrawCenteredStrings()
{
    const int nOldFont = D2Win_10127_SetFont(1);
    TEXT_DrawCenteredText(gnScreenWidth / 2 - 0x84, 0xBE - gnPanelOffsetY, gnPanelOffsetX + 0x1C4, D2LANG_GetStringFromTblIndex(0x1430), 0);
    unsigned short nString = 0x1432;
    if (gbCinematicExpansion)
        nString = 0x5578;
    TEXT_DrawCenteredText(gnScreenWidth / 2 - 0x84, 0xCD - gnPanelOffsetY, gnPanelOffsetX + 0x1C4, D2LANG_GetStringFromTblIndex(nString), 0);
    D2Win_10127_SetFont(nOldFont);
}

// 0x00460060
void __stdcall VIEW_DrawPanelCels(int nFrame1, int nFrame2)
{
    D2GfxDataStrc tContext;
    memset(&tContext, 0, sizeof(tContext));
    tContext.pCelFile = gpOkCancelButtonCel;
    tContext.nFrame = nFrame1;
    tContext.nDirection = 0;
    TEXTURE_CelDraw(&tContext, gnPanelOffsetX + 0xCE, 0x13E - gnPanelOffsetY, -1, 5, 0);
    tContext.nFrame = nFrame2;
    TEXTURE_CelDraw(&tContext, gnPanelOffsetX + 0x152, 0x13E - gnPanelOffsetY, -1, 5, 0);
}

// 0x004600F0
void __cdecl UI_DrawCenteredStringPair()
{
    const int nOldFont = D2Win_10127_SetFont(1);
    TEXT_DrawCenteredText(gnPanelOffsetX + 0xCE, 0x136 - gnPanelOffsetY, gnPanelOffsetX + 0x12E, D2LANG_GetStringFromTblIndex(0x13EE), 0);
    TEXT_DrawCenteredText(gnPanelOffsetX + 0x152, 0x136 - gnPanelOffsetY, gnPanelOffsetX + 0x1B2, D2LANG_GetStringFromTblIndex(0x13EF), 0);
    D2Win_10127_SetFont(nOldFont);
}

// 0x00460170
int __cdecl PLAYER_IsOkCancelDone()
{
    if (gbOkCancelAccepted || gbOkCancelCancelled)
        return 1;
    return 0;
}

// 0x00460190
void __cdecl UI_DrawFrame()
{
    if (WINDOW_GetState())
        return;
    if (!D2GFX_StartDraw(1, 0, 0, 0))
        return;
    D2GFX_ClearScreen(0);
    D2Win_10179_UpdatePaletteFlash();
    UI_DrawCelPair(0);
    UI_DrawCenteredStrings();
    VIEW_DrawPanelCels(gbPopupOkPressed, gbPopupCancelPressed);
    UI_DrawCenteredStringPair();
    CURSOR_DrawCursor();
    D2GFX_EndScene();
}

// 0x004601F0
void __stdcall AUTOMAP_PopupTwoButtonDownMsg(SMSGHANDLER_PARAMS* pMsg)
{
    int nLeft = gnPanelOffsetX + 0xCE;
    int nBottom = 0x136 - gnPanelOffsetY;
    int nX = sub_00468730();
    int nY = sub_00468740();
    if (nX >= nLeft && nX <= nLeft + 0x60 && nY >= nBottom - 0x20 && nY <= nBottom)
    {
        gbPopupOkPressed = 1;
        gbPopupMouseDown = 1;
        SOUNDINST_PlaySound(4, 0, 0, 0, 0);
        pMsg->bReturn = 1;
        pMsg->lResult = 0;
        SMsgBreakHandlerChain(pMsg);
        return;
    }
    nLeft = gnPanelOffsetX + 0x152;
    nBottom = 0x136 - gnPanelOffsetY;
    nX = sub_00468730();
    nY = sub_00468740();
    if (nX >= nLeft && nX <= nLeft + 0x60 && nY >= nBottom - 0x20 && nY <= nBottom)
    {
        gbPopupCancelPressed = 1;
        gbPopupMouseDown = 1;
        SOUNDINST_PlaySound(4, 0, 0, 0, 0);
        pMsg->bReturn = 1;
        pMsg->lResult = 0;
        SMsgBreakHandlerChain(pMsg);
        return;
    }
    GAME_ResetMouseButtons();
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
}

// 0x004602E0
void __stdcall AUTOMAP_PopupTwoButtonUpMsg(SMSGHANDLER_PARAMS* pMsg)
{
    gbPopupOkPressed = 0;
    gbPopupCancelPressed = 0;
    if (gbPopupMouseDown)
    {
        int nLeft = gnPanelOffsetX + 0xCE;
        int nBottom = 0x136 - gnPanelOffsetY;
        int nX = sub_00468730();
        int nY = sub_00468740();
        if (nX >= nLeft && nX <= nLeft + 0x60 && nY >= nBottom - 0x20 && nY <= nBottom)
        {
            gbOkCancelAccepted = 1;
            gbPopupMouseDown = 0;
        }
        nLeft = gnPanelOffsetX + 0x152;
        nBottom = 0x136 - gnPanelOffsetY;
        nX = sub_00468730();
        nY = sub_00468740();
        if (nX >= nLeft && nX <= nLeft + 0x60 && nY >= nBottom - 0x20 && nY <= nBottom)
        {
            gbOkCancelCancelled = 1;
            gbPopupMouseDown = 0;
        }
        pMsg->bReturn = 1;
        pMsg->lResult = 0;
        SMsgBreakHandlerChain(pMsg);
        return;
    }
    GAME_ResetMouseButtons();
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
}

// 0x004603E0
void __stdcall SCMD_ConfirmOkCancelPopup(SMSGHANDLER_PARAMS* pMsg)
{
    gbOkCancelAccepted = 1;
    gbPopupMouseDown = 0;
    GAME_ResetMouseButtons();
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
}

// 0x00460420
void __stdcall UI_SetCancelFlag(int nArg)
{
    gbOkCancelCancelled = 1;
}

// 0x00460430
void __cdecl UI_FreeCels()
{
    if (gpPopupOkCelA)
    {
        ARCHIVE_FreeClientCellFile(gpPopupOkCelA);
        gpPopupOkCelA = 0;
    }
    if (gpPopupOkCelB)
    {
        ARCHIVE_FreeClientCellFile(gpPopupOkCelB);
        gpPopupOkCelB = 0;
    }
    if (gpOkCancelButtonCel)
    {
        ARCHIVE_FreeClientCellFile(gpOkCancelButtonCel);
        gpOkCancelButtonCel = 0;
    }
    GAME_LoadLoadingPalette();
}

// 0x00460480
void __fastcall PLAYER_SetCinematicExpansion(int bExpansion)
{
    gbCinematicExpansion = bExpansion;
}

// 0x00460490
int __stdcall UI_DrawPopup(int nArg)
{
    sub_00477DD0();
    if (!WINDOW_GetState() && D2GFX_StartDraw(1, 0, 0, 0))
    {
        D2GFX_ClearScreen(0);
        D2Win_10179_UpdatePaletteFlash();
        UI_DrawCelPair(1);
        SCMD_DrawLoadingTexts();
        VIEW_DrawPanelCel(gbPopupOkPressed);
        UI_DrawCenteredString();
        CURSOR_DrawCursor();
        D2GFX_EndScene();
    }
    SOUNDHDR_TickSound();
    return gbPopupDismissed != 0;
}

// 0x00460500
int __cdecl UI_RunPopup()
{
    gbPopupDismissed = 0;
    D2Win_10176_StartPaletteFlash(0);
    gpPopupOkCelA = ARCHIVE_LoadClientCellFile("Data\\Global\\UI\\Bigmenu\\popupok", 0);
    gpPopupOkCelB = ARCHIVE_LoadClientCellFile("Data\\Global\\UI\\Bigmenu\\popupok", 0);
    gpOkCancelButtonCel = ARCHIVE_LoadClientCellFile("Data\\Global\\UI\\Menu\\okcancelbtn", 0);
    sub_004FB480_SetActA(0);
    GAME_SetClientState(1);
    SCMD_RegisterMsgHandlers(WINDOW_GetWindow(), gaPopupHandlers, 4);
    SCMD_RunMessageLoop(UI_DrawPopup);
    AUTOMAP_UnregisterHandlerTable(WINDOW_GetWindow(), gaPopupHandlers, 4);
    GAME_SetClientState(0);
    UI_FreeCels();
    return 1;
}

// 0x004605A0
int __cdecl UI_RunPopup2()
{
    gbPopupDismissed = 0;
    D2Win_10176_StartPaletteFlash(0);
    gpPopupOkCelA = ARCHIVE_LoadClientCellFile("Data\\Global\\UI\\Bigmenu\\popupok", 0);
    gpPopupOkCelB = ARCHIVE_LoadClientCellFile("Data\\Global\\UI\\Bigmenu\\popupok", 0);
    gpOkCancelButtonCel = ARCHIVE_LoadClientCellFile("Data\\Global\\UI\\Menu\\okcancelbtn", 0);
    sub_004FB480_SetActA(0);
    GAME_SetClientState(1);
    SCMD_RegisterMsgHandlers(WINDOW_GetWindow(), gaPopupHandlers, 4);
    SCMD_RunMessageLoop(UI_DrawPopup);
    AUTOMAP_UnregisterHandlerTable(WINDOW_GetWindow(), gaPopupHandlers, 4);
    GAME_SetClientState(0);
    UI_FreeCels();
    return 1;
}

// 0x00460640
int __stdcall UI_PaintConfirmFrame(int nArg)
{
    sub_00477DD0();
    UI_DrawFrame(1);
    SOUNDHDR_TickSound();
    if (!gbOkCancelAccepted && !gbOkCancelCancelled)
        return 0;
    return 1;
}

// 0x00460680
int __cdecl UI_RunOkCancel()
{
    int nResult = 1;
    gbOkCancelCancelled = 0;
    gbOkCancelAccepted = 0;
    D2Win_10176_StartPaletteFlash(0);
    gpPopupOkCelA = ARCHIVE_LoadClientCellFile("Data\\Global\\UI\\Bigmenu\\popupok", 0);
    gpPopupOkCelB = ARCHIVE_LoadClientCellFile("Data\\Global\\UI\\Bigmenu\\popupok", 0);
    gpOkCancelButtonCel = ARCHIVE_LoadClientCellFile("Data\\Global\\UI\\Menu\\okcancelbtn", 0);
    sub_004FB480_SetActA(0);
    GAME_SetClientState(2);
    SCMD_RegisterMsgHandlers(WINDOW_GetWindow(), gaOkCancelHandlers, 4);
    SCMD_RunMessageLoop(UI_PaintConfirmFrame);
    if (gbOkCancelCancelled)
        nResult = 0;
    AUTOMAP_UnregisterHandlerTable(WINDOW_GetWindow(), gaOkCancelHandlers, 4);
    GAME_SetClientState(0);
    UI_FreeCels();
    return nResult;
}

extern D2MsgHandlerEntryStrc gaPopupHandlers[4] = {
    { 0, 513, (void*)(unsigned int)&AUTOMAP_PopupButtonDownMsg },
    { 0, 514, (void*)(unsigned int)&ROSTERPETS_HandlePopupButtonUp },
    { 3, 27, (void*)(unsigned int)&SCMD_HandlePopupEscape },
    { 3, 13, (void*)(unsigned int)&SCMD_ConfirmPopup }
}; // 0x00711D40

extern D2MsgHandlerEntryStrc gaOkCancelHandlers[4] = {
    { 0, 513, (void*)(unsigned int)&AUTOMAP_PopupTwoButtonDownMsg },
    { 0, 514, (void*)(unsigned int)&AUTOMAP_PopupTwoButtonUpMsg },
    { 3, 27, (void*)(unsigned int)&UI_SetCancelFlag },
    { 3, 13, (void*)(unsigned int)&SCMD_ConfirmOkCancelPopup }
}; // 0x00711D70
