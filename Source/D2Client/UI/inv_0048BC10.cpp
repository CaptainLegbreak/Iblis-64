struct D2StaticPathStrc;
struct Unicode;
struct D2SetItemsTxt;
struct D2InvRectStrc;
struct D2InventoryGridInfoStrc;
struct D2InvCompGridStrc;
extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09
#include "D2ClientDecls.h"
// Pinned above the includes (docs/declaration-order.md): with 16 names declared ahead of this one (0 to 33 work), the
// function at 0x0048BC10 flips at 3 of the 63 possible header shifts instead of 36. It cannot be made immune: it also
// depends on the count ahead of its own string literals. Add or remove nothing above it.
extern unsigned short gwszRecipeScrollText[]; // 0x007BCEA8

#include "D2Client.h"
#include "D2Primitives.h"
#include "D2Structs.h"
#include "D2Path.h"
#include "D2DataTbls.h"
#include "D2Txt.h"
#include "D2Records.h"
#include "D2ClientTypes.h"
#include "D2ClientUi.h"
#include "D2Unicode.h"
#include "D2StormTypes.h"
#include "D2ItemsWorld.h"
#include "D2CelContext.h"
#include "D2ClientUiRecords.h"
#include "D2CommonApi.h"
#include "D2LangApi.h"
#include "FogApi.h"
#include "D2GfxApi.h"
#include "D2WinApi.h"
#include "D2CommonApi2.h"
#include "D2ClientApi.h"

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }









extern "C" const char gszEmptyAssertText; // 0x006CC837




int __stdcall SMsgBreakHandlerChain(SMSGHANDLER_PARAMS* pMsg); // 0x00420290







int __fastcall UI_SetUIVar(unsigned int nUIVar, unsigned int nState, int nArg); // 0x00455F20

D2UnitStrc* __fastcall CUNIT_FindClientUnit(unsigned int nUnitId, int nUnitType); // 0x00463990

void __fastcall sub_004B9070(int nArg); // 0x004B9070

void __fastcall D2Win_10129_DrawFramedText(const Unicode* wszText, int nX, int nY, int nTextColor, int nAlign); // 0x00502280

int __stdcall UNITS_GetInventoryRecordId(D2UnitStrc* hUnit, unsigned char nInvPage, int bLoD); // 0x00621050

Unicode* __fastcall sub_00526700(Unicode* pDest, const Unicode* pSource); // 0x00526700

int __stdcall ITEMS_GetItemQuality(D2UnitStrc* pItem); // 0x00627E70

unsigned char __stdcall ITEMS_GetInvPage(D2UnitStrc* pItem); // 0x00628250

int __stdcall ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int nLine, const char* szFile); // 0x006280A0

int __stdcall INVENTORY_CanItemBePlaced(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nX, int nY, int nRecord, int* pOutX, int* pOutY, unsigned char nPage); // 0x0063B9D0


extern int gnScreenWidth; // 0x0071146C

extern int gnDialogState; // 0x00721E34

extern int gbHoverPlayerItem; // 0x00721E38

extern int gnHoverTopX; // 0x00721E3C

extern int gnHoverTopY; // 0x00721E40

extern int gnHoverBottomX; // 0x00721E44

extern int gnHoverBottomY; // 0x00721E48

extern int gnHoverCellX; // 0x00721E4C

extern int gnHoverCellY; // 0x00721E50

extern int gnButtonCount; // 0x00722160

extern D2DataTablesStrc* sgptDataTables; // 0x00744304

extern D2NpcButtonStrc gaNpcButtons[4]; // 0x007BC9E0

extern D2InventoryGridInfoStrc gtTradePage2Grid; // 0x007BCA30

extern D2InventoryGridInfoStrc gtBigBankGrid; // 0x007BCA78

extern D2InvRectStrc gtPlayerInvRect; // 0x007BCAA0

extern D2InventoryGridInfoStrc gtTradePage1Grid; // 0x007BCB18

extern D2InventoryGridInfoStrc gtBankGrid; // 0x007BCB40

extern D2InventoryGridInfoStrc gtCubeGrid; // 0x007BCB70

extern D2InventoryGridInfoStrc gtPlayerInvGrid; // 0x007BCB88

extern D2InvCompGridStrc gaCompGrids[11]; // 0x007BCC58

void __stdcall sub_Z12_EmitUse(int nValue);

void __stdcall INV_UpdateGridHover(D2UnitStrc* pPlayer, D2InventoryStrc* pInventory, D2UnitStrc* pCursorItem, unsigned int nX, unsigned int nY, int nPage, D2InventoryGridInfoStrc* pGrid); // 0x00487000

extern D2InventoryGridInfoStrc gtNpcInvGrid; // 0x007BCB58

extern D2InvRectStrc gtNpcInvRect; // 0x007BCBB0

static int gbHoverInBodyLoc; // 0x007BCBE8

static D2UnitStrc* gpLastHoverItem; // 0x007BCBF8

static int gnHoverBodyLoc; // 0x007BCC20

static int gnSelectedShopButtonKey; // 0x007BCC44

static int gbCubeItemClicked; // 0x007BCC50

static int gbTradeAccepted; // 0x007BCE18

static int gbTradeCancelClicked; // 0x007BCE1C

static int gbTradeAcceptButtonDown; // 0x007BCE20

static int gbTradeCancelButtonDown; // 0x007BCE24

static int gbInvGoldButtonDown; // 0x007BCE30

static int gbStashGoldButtonDown; // 0x007BCE34

static int gbStashButtonDown; // 0x007BCE38

static int gbStashButtonClicked; // 0x007BCE3C

static int gnGlobal_007BCE94; // 0x007BCE94

static int gbPanelButtonClicked; // 0x007BCE9C

void __stdcall INV_DrawGridCells(D2InventoryGridInfoStrc* pGrid, int nX, int nColor, unsigned char nWidth, unsigned char nHeight, int nY); // 0x004839D0

void INV_DrawSlotFrame(D2InvCompGridStrc* pCompGrid, int nColor); // 0x00483A70

extern "C" unsigned short* __fastcall sub_005267E0(unsigned short* pDst, const unsigned short* pSrc);   // 0x005267E0

int __stdcall ENVIRONMENT_GetPeriodOfDayFromAct(D2DrlgActStrc* pAct, int* pBaseTime);   // 0x0061C100

int __stdcall STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, int nLayer);   // 0x006253B0

int __stdcall STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, int nLayer);   // 0x00625480

D2UnitStrc* __stdcall STATLIST_GetOwner(D2UnitStrc* pUnit, int* pStatNotDynamic);   // 0x00625820


void __stdcall STATLIST_MergeStatLists(D2UnitStrc* pTarget, D2UnitStrc* pUnit, int bType);   // 0x00627910




extern "C" const char gszCmnItemsH[];                                                               // 0x006D9B90

extern "C" const char gszInvCpp[];                                                                  // 0x006D9BC0

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize);                                // 0x00681EF0

enum D2C_UIvars
{
    UI_GAME = 0x00,
    UI_INVENTORY = 0x01,
    UI_STATSCREEN = 0x02,
    UI_MINISKILL = 0x03,
    UI_SKILLTREE = 0x04,
    UI_CHATBOX = 0x05,
    UI_NEWSTATS = 0x06,
    UI_NEWSKILLS = 0x07,
    UI_NPCMENU = 0x08,
    UI_ESCMENU = 0x09,
    UI_AUTOMAP = 0x0A,
    UI_CONFIG = 0x0B,
    UI_NPCSHOP = 0x0C,
    UI_HOLDALT = 0x0D,
    UI_ANVIL = 0x0E,
    UI_QUESTSCREEN = 0x0F,
    UI_INISCROLL = 0x10,
    UI_QUESTLOG = 0x11,
    UI_UNKNOWN18 = 0x12,
    UI_HIRICONS = 0x13,
    UI_WAYPOINT = 0x14,
    UI_MINIPANEL = 0x15,
    UI_PARTYSCREEN = 0x16,
    UI_MPTRADE = 0x17,
    UI_MSGLOG = 0x18,
    UI_STASH = 0x19,
    UI_CUBE = 0x1A,
    UI_STEEGSTONE = 0x1B,
    UI_GUILDVAULT = 0x1C,
    UI_UNKNOWN29 = 0x1D,
    UI_UNKNOWN30 = 0x1E,
    UI_BELTROWS = 0x1F,
    UI_UNKNOWN32 = 0x20,
    UI_HELPSCREEN = 0x21,
    UI_HELPBUTTON = 0x22,
    UI_HIREICONS = 0x23,
    UI_MERCINV = 0x24,
    UI_RECIPESCROLL = 0x25
};

enum DrawMode
{
    DRAWMODE_TRANS25,
    DRAWMODE_TRANS50,
    DRAWMODE_TRANS75,
    DRAWMODE_MODULATE,
    DRAWMODE_BURN,
    DRAWMODE_NORMAL,
    DRAWMODE_TRANSHIGHLIGHT,
    DRAWMODE_HIGHLIGHT
};

void __fastcall D2Win_10117_DrawText(const unsigned short* wszText, int nX, int nY, int nColor, int bCentered);   // 0x00502320

extern struct D2CelFileStrc* gpRecipeScrollCel;                                                  // 0x007BCE8C

extern int gnRecipeScrollColor;                                                                    // 0x007BCEA4

extern unsigned short gwszRecipeScrollText[];                                                      // 0x007BCEA8

static int INV_IsOverGoldButton(int nX, int nY); // 0x00486DA0

static void __stdcall INV_UpdateBodyLocHover(int nBodyLoc, D2UnitStrc* pPlayer, D2InventoryStrc* pInventory);

static void INV_SelectButtonByKey(int nKey);

static int gbCubeButtonDown; // 0x007BCE40

static int gbCubeButtonClicked; // 0x007BCE44

static int gbCubeCloseButtonDown; // 0x007BCE48

static int gbCubeCloseClicked; // 0x007BCE4C

static int INV_IsOverTradeButtonLeft(int nX, int nY);

static int INV_IsOverTradeButtonRight(int nX, int nY);

static int INV_IsOverCloseButton(int nX, int nY); // 0x00489920

static int INV_IsOverTransmuteButton(int nX, int nY); // 0x00489980

static void INV_AppendBookCharges(Unicode* pText);

static int sub_00483AE0_IsInGrid7BCB18(int nX, int nY)
{
    if (nX > gtTradePage1Grid.nGridLeft && nX < gtTradePage1Grid.nGridRight && nY >= gtTradePage1Grid.nGridTop && nY <= gtTradePage1Grid.nGridBottom)
    {
        return 1;
    }
    return 0;
}

static int sub_00483B10_IsInGrid7BCA30(int nX, int nY)
{
    if (nX > gtTradePage2Grid.nGridLeft && nX < gtTradePage2Grid.nGridRight && nY >= gtTradePage2Grid.nGridTop && nY <= gtTradePage2Grid.nGridBottom)
    {
        return 1;
    }
    return 0;
}

static int sub_00483B40_IsInCubeGrid(int nX, int nY)
{
    if (GAME_IsExpansion())
    {
        if (nX > gtBigBankGrid.nGridLeft && nX <= gtBigBankGrid.nGridRight && nY >= gtBigBankGrid.nGridTop && nY <= gtBigBankGrid.nGridBottom)
        {
            return 1;
        }
        return 0;
    }
    if (nX > gtBankGrid.nGridLeft && nX <= gtBankGrid.nGridRight && nY >= gtBankGrid.nGridTop && nY <= gtBankGrid.nGridBottom)
    {
        return 1;
    }
    return 0;
}

static int sub_00483BF0_IsInGrid7BCB70(int nX, int nY)
{
    if (nX >= gtCubeGrid.nGridLeft && nX < gtCubeGrid.nGridRight && nY >= gtCubeGrid.nGridTop && nY <= gtCubeGrid.nGridBottom)
    {
        return 1;
    }
    return 0;
}


static void __stdcall INV_DrawCursorPlacement(D2InventoryStrc* pInventory, D2InventoryGridInfoStrc* pGrid, int nRecord, unsigned char nPage, D2UnitStrc* pCursorItem); // 0x00483C50

static void INV_DrawBodyLocPlacement(D2InventoryStrc* pInventory);

static void INV_AppendBookCharges(Unicode* pText); // 0x004865D0


struct D2InventoryStrc;

struct D2UnitStrc;

int __cdecl INV_GetPanelX(); // 0x00486AE0

int __cdecl INV_GetPanelY(); // 0x00486B00

static int INV_IsOverGoldButton(int nX, int nY); // 0x00486DA0

static void __stdcall INV_UpdateBodyLocHover(int nBodyLoc, D2UnitStrc* pPlayer, D2InventoryStrc* pInventory); // 0x00487230

static void INV_SelectButtonByKey(int nKey); // 0x00488E10

static void __stdcall INV_DrawGridCells(D2InventoryGridInfoStrc* pGrid, int nX, int nColor, unsigned char nWidth, unsigned char nHeight, int nY)
{
    for (int y = nY; y < nY + nHeight; ++y)
    {
        for (int x = nX; x < nX + nWidth; ++x)
        {
            const int nBoxWidth = pGrid->nGridBoxWidth;
            const int nPixelX = nBoxWidth * x + pGrid->nGridLeft;
            const int nBoxHeight = pGrid->nGridBoxHeight;
            const int nPixelY = nBoxHeight * y + pGrid->nGridTop;
            if (nPixelX >= 0 && nPixelX < gnAutomapWidth && nPixelY >= 0 && nPixelY < gnAutomapHeight)
            {
                AUTOMAP_DrawFramedBox(nPixelX, nPixelY, nBoxWidth, nBoxHeight, gabInvHighlightColors[nColor], 0);
            }
        }
    }
}

static void INV_DrawSlotFrame(D2InvCompGridStrc* pCompGrid, int nColor)
{
    if (nColor == 2)
    {
        return;
    }
    const int nLeft = pCompGrid->rect.nLeft;
    const int nTop = pCompGrid->rect.nTop;
    if (nLeft >= 0 && nLeft < gnAutomapWidth && nTop >= 0 && nTop < gnAutomapHeight)
    {
        AUTOMAP_DrawFramedBox(nLeft, nTop, pCompGrid->nWidth, pCompGrid->nHeight, gabInvHighlightColors[nColor], 0);
    }
}

static void __stdcall INV_DrawCursorPlacement(D2InventoryStrc* pInventory, D2InventoryGridInfoStrc* pGrid, int nRecord, unsigned char nPage, D2UnitStrc* pCursorItem)
{
    if (nPage == 0xFF)
    {
        return;
    }
    D2UnitStrc* pOther = 0;
    if (!pCursorItem || !gbHoverInGrid)
    {
        return;
    }
    unsigned char nWidth;
    unsigned char nHeight;
    ITEMS_GetDimensions(pCursorItem, &nWidth, &nHeight, "d:\\diablo2\\Diablo2\\Source\\D2Common/CmnItems.h", 0x6DC);
    if (gnHoverCellX < 0 || gnHoverCellY < 0)
    {
        return;
    }
    if (gnInvPanelMode == 1 && sub_00468730() < gnScreenWidth / 2)
    {
        return;
    }
    if (sub_00468740() >= gnScreenHeight - 0x27)
    {
        return;
    }
    if (gnInvPanelMode == 0x13 && sub_00468730() < gnScreenWidth / 2)
    {
        return;
    }
    if (sub_00468740() >= gnScreenHeight - 0x27)
    {
        return;
    }
    int nOutX;
    int nOutY;
    if (INVENTORY_CanItemBePlaced(pInventory, pCursorItem, gnHoverCellX, gnHoverCellY, nRecord, &nOutX, &nOutY, nPage))
    {
        INV_DrawGridCells(pGrid, gnHoverCellX, 1, nWidth, nHeight, gnHoverCellY);
        return;
    }
    if (!INVENTORY_CanItemsBeExchanged(pInventory, pCursorItem, gnHoverCellX, gnHoverCellY, nRecord, &pOther, nPage, 1)
        && (!pOther || DATATBLS_GetItemsTxtRecord(pOther->dwClassId)->dwCode != 0x20786F62))
    {
        INV_DrawGridCells(pGrid, gnHoverCellX, 0, nWidth, nHeight, gnHoverCellY);
        return;
    }
    unsigned char nOtherWidth;
    unsigned char nOtherHeight;
    ITEMS_GetDimensions(pOther, &nOtherWidth, &nOtherHeight, "d:\\diablo2\\Diablo2\\Source\\D2Common/CmnItems.h", 0x6DC);
    INV_DrawGridCells(pGrid, CLIENTS_GetUnitX(pOther), 3, nOtherWidth, nOtherHeight, CLIENTS_GetUnitY(pOther));
}

int __cdecl INV_ResetNpcButtons(); // 0x00487BE0

int __cdecl INV_CanUseCursor(); // 0x004888C0

static int INV_IsOverTradeButtonLeft(int nX, int nY); // 0x00489430

static int INV_IsOverTradeButtonRight(int nX, int nY); // 0x00489480

static int INV_IsOverCloseButton(int nX, int nY); // 0x00489920

static int INV_IsOverTransmuteButton(int nX, int nY); // 0x00489980

static int INV_IsOverCubeButton(int nX, int nY); // 0x0048A000

static inline int IsCursorInRectInline(int nLeft, int nTop, int nRight, int nBottom)
{
    int nX = sub_00468730();
    int nY = sub_00468740();
    if (nX >= nLeft && nX <= nRight && nY >= nTop && nY <= nBottom)
        return 1;
    return 0;
}

// 0x0048BC10
void __stdcall INV_DrawRecipeScroll()
{
    D2GfxDataStrc tContext;

    if (!GAME_IsExpansion() || !GAME_GetUIVarState(UI_RECIPESCROLL))
    {
        return;
    }

    if (!gpRecipeScrollCel)
    {
        gpRecipeScrollCel = GAME_LoadUiCelFile("menu\\recipescroll");
        if (!gpRecipeScrollCel)
        {
            return;
        }
    }

    memset(&tContext, 0, sizeof(tContext));
    tContext.pCelFile = gpRecipeScrollCel;
    tContext.nDirection = 0;
    tContext.nFrame = 0;
    TEXTURE_CelDraw(&tContext, gnPanelOffsetX, gnScreenHeight + gnPanelOffsetY - 224, -1, DRAWMODE_NORMAL, 0);
    tContext.nFrame = 1;
    TEXTURE_CelDraw(&tContext, gnPanelOffsetX + 256, gnScreenHeight + gnPanelOffsetY - 224, -1, DRAWMODE_NORMAL, 0);
    tContext.nFrame = 2;
    TEXTURE_CelDraw(&tContext, gnPanelOffsetX, gnScreenHeight + gnPanelOffsetY - 48, -1, DRAWMODE_NORMAL, 0);
    tContext.nFrame = 3;
    TEXTURE_CelDraw(&tContext, gnPanelOffsetX + 256, gnScreenHeight + gnPanelOffsetY - 48, -1, DRAWMODE_NORMAL, 0);

    const int nOldSize = D2Win_10127_SetFont(4);
    D2Win_10117_DrawText(gwszRecipeScrollText, gnPanelOffsetX + 80, 130 - gnPanelOffsetY, gnRecipeScrollColor, 0);
    D2Win_10127_SetFont(nOldSize);
}

