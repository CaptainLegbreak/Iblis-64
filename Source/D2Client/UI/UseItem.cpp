#include "D2LanguageNames.h"

#include "D2Client.h"
#include "D2Structs.h"
#include "D2Txt.h"
#include "D2ClientTypes.h"
#include "D2StormTypes.h"
#include "D2Path.h"
#include "D2CommonApi.h"
#include "StormApi.h"
#include "D2LangApi.h"
#include "FogApi.h"
#include "D2WinApi.h"
#include "D2CommonApi2.h"
#include "D2GfxApi.h"
#include "D2WinApi2.h"
#include "D2ClientDecls.h"
#include "D2ClientApi.h"

struct Unicode;

struct D2HotspotStrc;

struct D2MsgHandlerEntryStrc;

int gnUseItemDialogState;                                                                                      // 0x007C5474


#pragma pack(push, 2)

struct D2HotspotStrc
{
    unsigned short textIndex;
    int tooltipX, tooltipY;
    int x, y, left, right, top, bottom, frame;
    char hovered, pressed;
};

#pragma pack(pop)

int gnUseItemNpcValue; // 0x007C5478

static int gnAnvilObjectId; // 0x007C547C

unsigned long gdwUseItemClickTick; // 0x007C5488

int gnAnvilItemId;                                                                                      // 0x007C5480

static int gnUseItemPanelMode; // 0x007C5470

struct D2ClientDialogStrc* gpUseItemConfirmDialog;                                                                                  // 0x007C5484

extern D2MsgHandlerEntryStrc gaUseItemHandlers[]; // 0x00727950

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(); // 0x006CC260

void __fastcall USEITEM_HitTestHotspots(int nX, int nY); // 0x004BFBC0

int __stdcall ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int nLine, const char* szFile); // 0x006280A0

// USEITEM_DrawUseItemPanel (0x004BFDD0) matches only with this declaration here (docs/declaration-order.md):
// it needs 18 to 59 more names ahead of gaUseItemHotspots than the top of the declarations gives; this place
// gives 35.
extern D2HotspotStrc gaUseItemHotspots[]; // 0x00727900

int __fastcall UI_SetUIVar(unsigned int nUIVar, unsigned int nState, int nArg); // 0x00455F20

void __cdecl USEITEM_OpenPanel(); // 0x004C0380

struct D2CelFileStrc;

static void USEITEM_ToggleUseMode(D2UnitStrc* pItem);

#include "D2WinSplitText.h"
#include "D2CelContext.h"

extern const char gszUseItemCpp[]; // 0x006DAB50

extern "C" void* __cdecl memset(void*,int,unsigned int);

void __stdcall TEXTURE_CelDraw(D2GfxDataStrc* pData, int nXPos, int nYPos, unsigned int dwGamma, int eDrawMode, unsigned char* pPalette); // 0x004F6480

void* gpUpgradeCel; // 0x007C5494

void* gpHoradricBackCel; // 0x007C5498

void __stdcall USEITEM_ClickMsg(SMSGHANDLER_PARAMS* pMsg);

struct D2RectStrc;

void __cdecl USEITEM_CloseUseItemPanel(); // 0x004C0090

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }
// 0x004BF9D0
void __cdecl USEITEM_InitUseItemPanel()
{
    gnUseItemDialogState = 0;
    gnAnvilObjectId = 0;
    gnUseItemNpcValue = 0;
    gdwUseItemClickTick = 0;
    gpUpgradeCel = GAME_LoadUiCelFile("menu\\upgrade");
    gpHoradricBackCel = GAME_LoadUiCelFile("menu\\horadricback");
    for (int i = 0; i < gnHotspotCount; i++)
    {
        gaUseItemHotspots[i].pressed = 0;
        gaUseItemHotspots[i].hovered = 0;
    }
}

struct D2ClientDialogStrc;

D2ClientDialogStrc* __fastcall DIALOG_CreateDialog(int, int, int (__cdecl*)(), int (__cdecl*)(), int, int, int, int, int, int, int); // 0x004B7EB0

void __fastcall DIALOG_AddTextLine(D2ClientDialogStrc* pDialog, const Unicode* wszText, int nHeight, int nArg4, int nType, int nFont, int (__cdecl* pfnCallback)(), int bEnabled); // 0x004B85F0

// 0x004BFAF0
int __cdecl USEITEM_ShowConfirmation()
{
    if (gnUseItemDialogState == 2)
    {
    SOUNDINST_PlaySound(2, 0, 0, 0, 0);
    gpUseItemConfirmDialog = DIALOG_CreateDialog(0x96, 0x82, sub_004BF9B0_Return0, 0, 1, 0, 1, 0, 0, 0, 1);
    ROSTER_SetCtrlState(gpUseItemConfirmDialog, 0);
    DIALOG_AddTextLine(gpUseItemConfirmDialog, D2LANG_GetStringFromTblIndex(0xD19), 15, 0, 0, 1, 0, 0);
    gnUseItemDialogState = 3;
    if (!gnUseItemPanelMode)
    {
        D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
        int nUnitId = !pPlayer ? -1 : pPlayer->dwUnitId;
        MSG_SendFourDwords(0x44, nUnitId, gnAnvilObjectId, gnAnvilItemId, 3);
    }
    else
    {
        NPCMENU_SendNpcAction(gnAnvilItemId);
    }
    return 1;
    }
    return 0;
}

// 0x004BFBC0
void __fastcall USEITEM_HitTestHotspots(int nX, int nY)
{
    for (int i = 0; i < gnHotspotCount; i++)
    {
        gaUseItemHotspots[i].pressed = 0;
        gaUseItemHotspots[i].hovered = 0;
    }

    for (int i = 0; i < gnHotspotCount; i++)
    {
        if (nX >= gaUseItemHotspots[i].left && nX <= gaUseItemHotspots[i].right && nY >= gaUseItemHotspots[i].top && nY <= gaUseItemHotspots[i].bottom)
        {
            SOUNDINST_PlaySound(1, 0, 0, 0, 0);
            gaUseItemHotspots[i].pressed = 1;
            gaUseItemHotspots[i].hovered = 1;
        }
    }
}

// 0x004C0100
void __cdecl USEITEM_FreeUseItemPanel()
{
    if (gnUseItemDialogState)
    {
        USEITEM_CloseUseItemPanel();
    }

    if (gpUpgradeCel)
    {
        ARCHIVE_FreeClientCellFile(gpUpgradeCel);
        gpUpgradeCel = 0;
    }

    if (gpHoradricBackCel)
    {
        ARCHIVE_FreeClientCellFile(gpHoradricBackCel);
        gpHoradricBackCel = 0;
    }
}

// 0x004BFA30
void __stdcall USEITEM_MouseMoveMsg(SMSGHANDLER_PARAMS* pMsg)
{
    D2Win_10129_DrawFramedText(0, -1, -1, 0, 0);
    AUTOMAP_IsCursorOverMiniPanelButton(pMsg);
    if (gnUseItemDialogState == 1)
    {
        INV_InvRectClickMsg(pMsg);
    }
}

static inline D2UnitStrc* GetCursorItem_Inline()
{
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    if (!pPlayer)
        return 0;
    D2InventoryStrc* pInventory = pPlayer->pInventory;
    return INVENTORY_GetCursorItem(pInventory);
}

// 0x004BFA70
static void USEITEM_ToggleUseMode(D2UnitStrc* pItem)
{
    if (gnUseItemDialogState == 1)
    {
        gnUseItemDialogState = 2;
        CURSOR_SetCursorItemState(0);
        if (!pItem)
            return;
        gnAnvilItemId = pItem->dwUnitId;
        SOUNDINST_PlaySound(ITEM_GetDropSound(pItem), 0, 0, 0, 0);
        return;
    }
    if (gnUseItemDialogState == 2)
    {
        gnUseItemDialogState = 1;
        gnAnvilItemId = 0;
        if (pItem)
            CURSOR_SetCursorItemState(pItem);
        SOUNDINST_PlaySound(1, 0, 0, 0, 0);
    }
}

extern "C" const char gszEmptyAssertText; // 0x006CC837

extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

D2UnitStrc* __fastcall CUNIT_FindClientUnit(unsigned int nUnitId, int nUnitType); // 0x00463990

int __stdcall D2CMPSpriteValidate(D2GfxDataStrc* pContext, int nArg2, int nArg3); // 0x006001F0

// 0x004BFDD0
void __cdecl USEITEM_DrawUseItemPanel()
{
 int oldFont=D2Win_10127_SetFont(1);
 int mode=gnUseItemPanelMode;
 if(mode==1 || mode==0){
  D2GfxDataStrc context;
  memset(&context,0,sizeof(context));
  context.nDirection=0;
  if(mode==0)context.pCelFile=gpHoradricBackCel;
  else context.pCelFile=gpUpgradeCel;
  context.nFrame=0;
  TEXTURE_CelDraw(&context,105,270,-1,5,0);
  context.pCelFile=GAME_GetBuySellButtonCells();
  for(int i=0;i<gnHotspotCount;++i){
   const int drawY=gaUseItemHotspots[i].y;
   const int drawX=gaUseItemHotspots[i].x;
   context.nFrame=gaUseItemHotspots[i].frame+(gaUseItemHotspots[i].hovered!=0);
   TEXTURE_CelDraw(&context,drawX,drawY,-1,5,0);
  }
  int mouseX=sub_00468730_GetMouseX();
  int mouseY=sub_00468740_GetMouseY();
  if(mouseX<320 && mouseY<gnScreenHeight-48){
   for(int i=0;i<gnHotspotCount;++i){
    D2HotspotStrc* spot=&gaUseItemHotspots[i];
    if(mouseX>=spot->left && mouseX<=spot->right && mouseY>=spot->top && mouseY<=spot->bottom){
     unsigned short textIndex=spot->textIndex;
     if(textIndex==4017){
      if(gnUseItemPanelMode==0)textIndex=3401;
      if(NPCMENU_GetUseItemMode()==511)textIndex=22748;
      else if(NPCMENU_GetUseItemMode()==512)textIndex=22749;
     }
     const Unicode* text=D2LANG_GetStringFromTblIndex(textIndex);
     int width=D2Win_10121_GetTextWidth(text);
     AUTOMAP_DrawFramedBox(spot->tooltipX-(width/2)+10,spot->tooltipY-FONT_GetFontHeight()-42,width+12,FONT_GetFontHeight()+6,0,2);
     D2Win_10117_DrawText(text,spot->tooltipX-(width/2)+16,spot->tooltipY-38,0,0);
    }
   }
  }
  if(gnUseItemPanelMode==1){
   unsigned short textIndex=10076;
   if(NPCMENU_GetUseItemMode()==511)textIndex=22750;
   else if(NPCMENU_GetUseItemMode()==512)textIndex=22747;
   const Unicode* panelText=D2LANG_GetStringFromTblIndex(textIndex);
   int lineCount;
   D2SplittedTextStrc* line=D2WINFONT_SplitText(panelText,&lineCount,300);
   if(line){
    int y=30;
    do {
    int lineWidth=D2Win_10121_GetTextWidth(line->wszLine);
    D2Win_10117_DrawText(line->wszLine,160-lineWidth/2,y,4,0);
    D2SplittedTextStrc* next=line->pNextLine;
    FOG_Free(line->wszLine,gszUseItemCpp,707,0);
    FOG_Free(line,gszUseItemCpp,708,0);
    y+=20;line=next;
    } while(line);
   }
  }
 }
 if(gpUseItemConfirmDialog)DIALOG_DrawDialog(gpUseItemConfirmDialog);
 D2Win_10127_SetFont(oldFont);
}

// 0x004C01E0
void __cdecl USEITEM_DrawPanelUnit()
{
    if (gnUseItemDialogState)
    {
        if (CUNIT_IsPlayerDeadOrMissing())
        {
            USEITEM_CloseUseItemPanel();
            return;
        }

        USEITEM_DrawUseItemPanel();
        if (gnUseItemDialogState == 2)
        {
            D2UnitStrc* pUnit = CUNIT_FindClientUnit(gnAnvilItemId, 4);
            if (pUnit)
            {
                D2GfxDataStrc tGfx;
                int nOut;
                memset(&tGfx, 0, sizeof(tGfx));
                if (GFXUTIL_InitUnitCelContext(&tGfx, pUnit, 0, 0, 0, &nOut, 1, -1) && D2CMPSpriteValidate(&tGfx, 0, 1) && tGfx.pCel)
                {
                    unsigned int nWidth;
                    unsigned int nHeight;
                    GFXUTIL_GetUnitCelSize(pUnit, 0, 0, &nWidth, &nHeight);
                    UNITS_ChangeAnimMode(pUnit, 0);
                    int nOffsetY = 0;
                    if (nHeight < 0x70)
                    {
                        nOffsetY = (0x72 - nHeight) >> 1;
                    }
                    GFX_DrawItemCel(pUnit, 0xA7 - (nWidth >> 1), nOffsetY + 0x6A);
                    UNITS_ChangeAnimMode(pUnit, 4);
                }
            }
        }
    }
    else
    {
        FOG_DisplayHalt("", FOG_GetReturnAddress(), 0x31D);
        exit(-1);
    }
}

// 0x004C02F0
int __cdecl USEITEM_ClosePanel()
{
    int mode = gnUseItemDialogState;
    if (mode == 3) return 0;
    if (mode == 2) {
        D2UnitStrc* player = CUNIT_GetPlayerUnit();
        D2InventoryStrc* inventory = player ? player->pInventory : 0;
        CURSOR_SetCursorItemState(player ? INVENTORY_GetCursorItem(inventory) : 0);
    }
    SOUNDINST_PlaySound(1, 0, 0, 0, 0);
    if (!gnUseItemPanelMode) {
        D2UnitStrc* player = CUNIT_GetPlayerUnit();
        int id = !player ? -1 : player->dwUnitId;
        int value = gnAnvilObjectId;
        MSG_SendFourDwords(0x44, id, value, 0, 2);
        USEITEM_CloseUseItemPanel();
    } else {
        NPCMENU_CloseNpcMenu();
        USEITEM_CloseUseItemPanel();
    }
    return 1;
}

// 0x004BFC50
void __stdcall USEITEM_ClickMsg(SMSGHANDLER_PARAMS* pMsg)
{
    const int nY = pMsg->nYpos;
    const int nX = pMsg->nXpos;
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
    if (GetTickCount() - gdwUseItemClickTick < 0x190)
        return;
    gdwUseItemClickTick = GetTickCount();
    int bHandled;
    if (gnUseItemDialogState == 1)
    {
        bHandled = WARDENCLIENT_HandlePanelAreaClick(pMsg);
    }
    else if (gnUseItemDialogState == 2)
    {
        bHandled = INV_ClickNpcPanel(pMsg);
    }
    else
    {
        goto check_item;
    }
    if (bHandled)
        return;
    USEITEM_HitTestHotspots(nX, nY);
check_item:
    D2UnitStrc* pItem = GetCursorItem_Inline();
    if (!pItem)
        return;
    if (nX < 0x7B || nX > 0x7B + 0x58 || nY < 0x6A || nY > 0x6A + 0x72)
        return;
    const int nClassId = pItem->dwClassId;
    D2ItemsTxt* pTxt = DATATBLS_GetItemsTxtRecord(nClassId);
    if (!pTxt)
        return;
    if (ITEMS_CheckItemFlag(pItem, 0x10, 0x210, ".\\UI\\UseItem.cpp"))
    {
        if (gnUseItemPanelMode == 1)
        {
            if (NPCMENU_GetUseItemMode() == 0x9A && ITEMS_CanBeImbued(pItem))
                goto use_item;
            if (NPCMENU_GetUseItemMode() == 0x1FF && ITEMS_IsSocketable(pItem))
                goto use_item;
            if (NPCMENU_GetUseItemMode() == 0x200 && ITEMS_IsPersonalizable(pItem))
                goto use_item;
        }
        else if (!gnUseItemPanelMode && pTxt->dwCode == 0x20747368)
        {
            goto use_item;
        }
    }
    SOUNDINST_PlaySound(3, 0, 0, 0, 0);
    return;
use_item:
    USEITEM_ToggleUseMode(pItem);
}

// 0x004BFDB0
void __stdcall USEITEM_EatMsg(SMSGHANDLER_PARAMS* pMsg)
{
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
}

// 0x004C0080
void __cdecl sub_004C0080_Return()
{
}

// 0x004C0090
void __cdecl USEITEM_CloseUseItemPanel()
{
    gnUseItemDialogState = 0;
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    USEITEM_ToggleUseMode(pPlayer ? INVENTORY_GetCursorItem(pPlayer->pInventory) : 0);
    AUTOMAP_UnregisterHandlerTable(WINDOW_GetWindow(), gaUseItemHandlers, 8);
    if (gpUseItemConfirmDialog)
    {
        DIALOG_DestroyDialog(gpUseItemConfirmDialog);
        gpUseItemConfirmDialog = 0;
    }
    UI_SetUIVar(0xE, 1, 0);
    SELECT_SetSelectionRect(0);
}

// 0x004C0150
void __stdcall USEITEM_OnPanelCloseMsg(SMSGHANDLER_PARAMS* pMsg)
{
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
    const int nMode = gnUseItemDialogState;
    if (nMode != 1)
    {
        if (nMode != 2)
        {
            return;
        }

        D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
        D2InventoryStrc* pInventory = pPlayer ? pPlayer->pInventory : 0;
        CURSOR_SetCursorItemState(pPlayer ? INVENTORY_GetCursorItem(pInventory) : 0);
    }

    if (!gnUseItemPanelMode)
    {
        D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
        const int nUnitId = !pPlayer ? -1 : pPlayer->dwUnitId;
        const int nValue = gnAnvilObjectId;
        MSG_SendFourDwords(0x44, nUnitId, nValue, 0, 2);
        USEITEM_CloseUseItemPanel();
    }
    else
    {
        NPCMENU_CloseNpcMenu();
        USEITEM_CloseUseItemPanel();
    }
}

// 0x004C0380
void __cdecl USEITEM_OpenPanel()
{
    UI_CloseUIVars(0, 0);
    gnUseItemDialogState = 1;
    gdwUseItemClickTick = GetTickCount();
    SCMD_RegisterMsgHandlers(WINDOW_GetWindow(), gaUseItemHandlers, 8);
    INV_SetNpcStateTrade();
    if (!UI_SetUIVar(14, 0, 0))
    {
        if (!gnUseItemPanelMode)
        {
            D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
            MSG_SendFourDwords(0x44, !pPlayer ? -1 : pPlayer->dwUnitId, gnAnvilObjectId, 0, 2);
            USEITEM_CloseUseItemPanel();
        }
        else
        {
            NPCMENU_CloseNpcMenu();
            USEITEM_CloseUseItemPanel();
        }
        return;
    }

    GAME_ResetMouseState();
    D2RectStrc tRect;
    tRect.nTop = 0x5B;
    tRect.nLeft = 0x6B;
    tRect.nBottom = 0x116;
    tRect.nRight = 0xDE;
    SELECT_SetSelectionRect(&tRect);
}

static int USEITEM_ClickHotspots(int nX, int nY); // 0x004C0450

// 0x004C0440
int __cdecl sub_004C0440_Thunk()
{
    return USEITEM_ClosePanel();
}

// 0x004C0450
static int USEITEM_ClickHotspots(int nX, int nY)
{
    int bHit = 0;
    for (int i = 0; i < gnHotspotCount; i++)
    {
        if (gaUseItemHotspots[i].pressed && nX >= gaUseItemHotspots[i].left && nX <= gaUseItemHotspots[i].right && nY >= gaUseItemHotspots[i].top && nY <= gaUseItemHotspots[i].bottom)
        {
            SOUNDINST_PlaySound(1, 0, 0, 0, 0);
            if (i == 0)
            {
                USEITEM_ShowConfirmation();
                bHit = 1;
            }
            else
            {
                USEITEM_ClosePanel();
                bHit = 1;
            }
        }
    }
    for (int i = 0; i < gnHotspotCount; i++)
    {
        gaUseItemHotspots[i].pressed = 0;
        gaUseItemHotspots[i].hovered = 0;
    }
    return bHit;
}

// 0x004C04E0
void __stdcall USEITEM_OnHotspotClick(SMSGHANDLER_PARAMS* pMsg)
{
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
    const int nX = pMsg->nXpos;
    const int nY = pMsg->nYpos;
    if (gnUseItemDialogState == 2)
    {
        if (USEITEM_ClickHotspots(nX, nY))
            return;
        if (INV_ClickNpcPanel(pMsg))
            USEITEM_ClosePanel();
        return;
    }
    if (ROSTERPETS_HandleRectClick(pMsg))
        return;
    USEITEM_ClickHotspots(nX, nY);
}

#include "D2Packets.h"

// 0x004C0550
void __fastcall USEITEM_HandleUseItemPacket(D2GSPacketSrv58* pPacket)
{
    switch (pPacket->nAction)
    {
    case 0:
        gnUseItemPanelMode = 0;
        gnAnvilObjectId = pPacket->nUnitId;
        USEITEM_OpenPanel();
        return;

    case 1:
        USEITEM_CloseUseItemPanel();
        return;

    case 4:
        gnUseItemDialogState = 2;
        if (gpUseItemConfirmDialog)
        {
            DIALOG_DestroyDialog(gpUseItemConfirmDialog);
            gpUseItemConfirmDialog = 0;
        }
        return;

    case 5:
    {
        D2InventoryStrc* pInventory = CUNIT_GetPlayerUnit()->pInventory;
        INVENTORY_SetCursorItem(pInventory, 0);
    }
        if (pPacket->nResult)
        {
            SOUNDINST_PlaySound(5, 0, 0, 0, 0);
        }
        else
        {
            SOUNDINST_PlaySound(3, 0, 0, 0, 0);
        }
        USEITEM_CloseUseItemPanel();
        return;

    case 6:
    case 7:
        USEITEM_CloseUseItemPanel();
        NPCMENU_CloseNpc2();
        return;

    default:
        D2_ASSERT(0, 0x354);
    }
}

// 0x004C0620
void __fastcall USEITEM_OpenNpcItemPanel(int nValue)
{
    gnUseItemPanelMode = 1;
    gnUseItemNpcValue = nValue;
    USEITEM_OpenPanel();
}

extern const char gszUseItemCpp[17] = ".\\UI\\UseItem.cpp"; // 0x006DAB50

extern int gnHotspotCount = 2; // 0x007278FC

extern D2HotspotStrc gaUseItemHotspots[2] = {
    { 0xFB1, 122, 256, 122, 256, 122, 154, 224, 256, 16 },
    { 0x102F, 177, 256, 177, 256, 177, 209, 224, 256, 10 }
}; // 0x00727900

extern D2MsgHandlerEntryStrc gaUseItemHandlers[8] = {
    { 0, 514, (void*)(unsigned int)&USEITEM_OnHotspotClick },
    { 0, 513, (void*)(unsigned int)&USEITEM_ClickMsg },
    { 0, 516, (void*)(unsigned int)&USEITEM_ClickMsg },
    { 0, 517, (void*)(unsigned int)&USEITEM_OnHotspotClick },
    { 0, 512, (void*)(unsigned int)&USEITEM_MouseMoveMsg },
    { 3, 27, (void*)(unsigned int)&USEITEM_OnPanelCloseMsg },
    { 3, 32, (void*)(unsigned int)&USEITEM_OnPanelCloseMsg },
    { 0, 258, (void*)(unsigned int)&USEITEM_EatMsg }
}; // 0x00727950
