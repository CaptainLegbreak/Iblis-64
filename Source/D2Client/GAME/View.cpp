#include "D2LanguageNames.h"

#include "D2MissileIds.h"
#include "D2LevelIds.h"
#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2Constants.h"
#include "D2DataTbls.h"
#include "D2GameTypes.h"
#include "D2Win32Types.h"
#include "D2Structs.h"
#include "D2UnitData.h"
#include "D2ClientTypes.h"
#include "D2Drlg.h"
#include "D2ItemsWorld.h"
#include "D2ClientGame.h"
#include "D2CelContext.h"
#include "D2ClientUi.h"
#include "D2StormTypes.h"
#include "D2ClientSound.h"
#include "D2Path.h"
#include "D2Txt.h"
#include "D2QuestLookupEntry.h"
#include "FogApi.h"
#include "D2CommonApi.h"
#include "D2CommonApi2.h"
#include "FogApi2.h"
#include "D2GfxApi.h"
#include "D2WinApi.h"
#include "D2CMPApi.h"
#include "D2CommonApi3.h"
#include "D2ClientApi.h"
#include "D2WinApi2.h"
#include "D2ClientView.h"
#include "D2ClientDecls.h"

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

struct D2StaticPathStrc;

struct D2MapAIStrc;

struct D2PlayerDataStrc;


struct D2ClientEntryStrc;

struct D2ClientTimedBoxStrc;

struct D2DrlgCoordsStrc;

struct D2MissileStrc;

struct D2RosterPetStrc;


struct D2PalShiftNodeStrc;

union D2SeedStrc;

struct D2GfxDataStrc;

struct D2DataTablesStrc;

struct D2UnitStrc;

struct D2ActiveRoomStrc;

struct D2PresetUnitStrc;


extern "C" const char gszEmptyAssertText; // 0x006CC837



extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize); // 0x00681EF0

void __stdcall TEXTURE_CelDraw(D2GfxDataStrc* pData, int nXPos, int nYPos, unsigned int dwGamma, int eDrawMode, unsigned char* pPalette); // 0x004F6480











extern void* gpOkCancelButtonCel; // 0x007A5240



extern int gbRunButtonDown; // 0x007BEFD8



extern int gnGlobal_007B957C; // 0x007B957C


enum D2C_W10Constants
{
    STAT_HITPOINTS = 6,
    PET_TYPE_LIFE = 7,
    DRAW_MODE_5 = 5,
};

extern "C" __declspec(dllimport) int __stdcall SetRect(tagRECT* lprc, int xLeft, int yTop, int xRight, int yBottom); // 0x006CC498






void __cdecl VIEW_FreeCels(); // 0x00475EB0



extern "C" int gnLightmapRenderMode; // 0x00712CCC

int ghShakeSound; // 0x007B8D2C

unsigned char** gppLerpRows;        // 0x007B953C

extern int gnBeltHover; // 0x007BEF94

static int gnPetIconPopupState; // 0x007BEECC

extern int gnHoverTopX; // 0x00721E3C

extern int gnHoverTopY; // 0x00721E40

extern int gnHoverBottomX; // 0x00721E44

extern int gnHoverBottomY; // 0x00721E48

extern int gnHoverCellX; // 0x00721E4C

extern int gnHoverCellY; // 0x00721E50

extern int gbHoverInBodyLoc; // 0x007BCBE8


extern int gpLastHoverItem; // 0x007BCBF8

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(); // 0x006CC260


int gdwViewEffectStartTick; // 0x007B8D10

static int gnViewEffectFadeIn;                                                                               // 0x007B8D14

static int gnViewEffectHold;                                                                               // 0x007B8D18

static int gnViewEffectFadeOut;                                                                               // 0x007B8D1C

static int gnViewShiftY; // 0x007B8D20

static int gnViewShiftX; // 0x007B9538

extern D2SeedStrc* gpClientSeed; // 0x00712C4C

extern int gnStarFieldHeight_007A521C; // 0x007A521C


unsigned char gaStarShades[8]; // 0x007B8D24

int gaStarX[256]; // 0x007B8D30

int gaStarY[256]; // 0x007B57E8

unsigned char gaStarColor[256]; // 0x007B5688

int gaStarSpeed[256]; // 0x007B9130

static void VIEW_UpdateShakeSound(int nIntensity); // 0x004769D0

int gnGlobal_007BEF04; // 0x007BEF04

int gbHelpButtonVisible; // 0x007BEF08

#define STARS_ROLL(pSeed, lSeed) ((lSeed) = (pSeed)->nHighSeed + 0x6AC690C5i64 * (pSeed)->nLowSeed, \
    (pSeed)->nHighSeed = (unsigned int)((lSeed) >> 32), (pSeed)->nLowSeed = (unsigned int)(lSeed), (unsigned int)(lSeed))

struct D2QuestLookupEntryStrc;

void __stdcall VIEW_ResetStar(int nStar, int bRespawn); // 0x00476190


int gbStarsInit; // 0x007B955C

unsigned long gdwStarTick; // 0x007B57E0

extern "C" char* __cdecl strcpy(char* szDst, const char* szSrc);

extern D2SeedStrc* gpSkySeed;                                                                       // 0x00712C50

static int gnSummitScroll;                                                                          // 0x007B9568

static D2CelFileStrc* gpSummitCel;                                                                  // 0x007B9554

static D2CelFileStrc* gpCloudCel;                                                                   // 0x007B9558

static bool gbCloudsInit;                                                                           // 0x007B9560

static int gaCloudY[10];                                                                            // 0x007B5790

static int gaCloudSpeed[10];                                                                        // 0x007B57B8

static int gaCloudX[10];                                                                            // 0x007B5BE8

static int snBaseX; // 0x007B9570

static bool sbBaseSet; // 0x007B956C

static int gnBaseGuard; // 0x007B9574

static void VIEW_DrawSummitBackdrop(D2UnitStrc* pPlayer); // 0x00476460

#define SYN_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

int gdwLightTick;        // 0x007B9530

struct D2TileLightCtxStrc;





void __cdecl VIEW_DrawStarfield();                                                                   // 0x00476290



extern const unsigned int gdwBitMasks[32];                                                                   // 0x006CE268

void __cdecl GFX_StepWeather();

static D2RosterPetStrc* gpRosterPets; // 0x007BB5BC

void* gpLerpTable16; // 0x007B9540

void* gpLerpTable32; // 0x007B9544

void* gppRampTable; // 0x007B954C

void* gpLerpTable40; // 0x007B9550

D2PalShiftNodeStrc* gpPalShiftList; // 0x007B957C

int gbCacheStats; // 0x007BB3A4

int gpBeltItemB; // 0x007BEFAC

unsigned char gnLifeColorHigh; // 0x007BEED0

unsigned char gnLifeColorMid; // 0x007BEED1

unsigned char gnLifeColorLow; // 0x007BEED2

unsigned char gbLifeColorsInit; // 0x007BEED3

int gbDebugDrawLights; // 0x007B9564


static int gnPopupX; // 0x007BEED4

void __fastcall VIEW_AdjustViewPos(int* pX, int* pY); // 0x00476D40


// 0x00467410
void __fastcall VIEW_SetPetEntryValue(D2UnitStrc* pOwner, D2UnitStrc* pPet, int nValue)
{
    if (pOwner && pPet)
    {
        ROSTERPETS_FindEntry(pPet->dwUnitId)->nValue = nValue;
    }
}

unsigned int gdwLevelEventBits;                                                                    // 0x007A7458




void __fastcall D2Win_10178_CopyGammaTable(unsigned char (*pRows)[0x100]); // 0x004FB1C0




extern void* gppRampTable; // 0x007B954C

// 0x00475C30
void __fastcall VIEW_FreeIfSet(void* pMemory)
{
    if (pMemory)
    {
        HELL_FreeVirtualMemory(pMemory);
    }
}

// 0x00475DF0
void __cdecl DLIGHTMAP_BuildLerpTables()
{
    D2_ASSERT(!gppLerpRows, 0xCA);
    D2_ASSERT(!gpLerpTable16, 0xCB);
    D2_ASSERT(!gpLerpTable32, 0xCC);
    D2_ASSERT(!gppRampTable, 0xCD);
    D2_ASSERT(!gpLerpTable40, 0xCE);
    D2Win_10178_CopyGammaTable(gabRowTable);
    gppLerpRows = GFX_BuildLerpRowTable(0x20, 8);
    gpLerpTable16 = GFX_BuildLerpTable(0x20, 0x10);
    gpLerpTable32 = GFX_BuildLerpTable(0x20, 0x20);
    gppRampTable = SCMD_BuildRampTable(0x20, 0x20);
    gpLerpTable40 = GFX_BuildLerpTable(0x20, 0x28);
}

// 0x00475EB0
void __cdecl VIEW_FreeCels()
{
    if (gpSummitCel)
    {
        ARCHIVE_FreeClientCellFile(gpSummitCel);
        gpSummitCel = 0;
    }
    if (gpCloudCel)
    {
        ARCHIVE_FreeClientCellFile(gpCloudCel);
        gpCloudCel = 0;
    }
}

// 0x00475EF0
void __cdecl VIEW_FreeLerpTables()
{
    if (!gppLerpRows)
        return;

    D2_ASSERT(gpLerpTable16, 0xFB);
    D2_ASSERT(gpLerpTable32, 0xFC);
    D2_ASSERT(gppRampTable, 0xFD);
    D2_ASSERT(gpLerpTable40, 0xFE);
    HELL_FreeVirtualMemory(gppLerpRows);
    if (gpLerpTable16)
        HELL_FreeVirtualMemory(gpLerpTable16);
    if (gpLerpTable32)
        HELL_FreeVirtualMemory(gpLerpTable32);
    if (gppRampTable)
        HELL_FreeVirtualMemory(gppRampTable);
    if (gpLerpTable40)
        HELL_FreeVirtualMemory(gpLerpTable40);
    gppLerpRows = 0;
    gpLerpTable16 = 0;
    gpLerpTable32 = 0;
    gppRampTable = 0;
    gpLerpTable40 = 0;
    ghShakeSound = 0;
    VIEW_FreeCels();
}


// 0x00476A80
void __fastcall SCMD_StartTimedEffect(int nArg0, int nArg1, int nArg2, int nArg3)
{
    if (nArg2)
    {
        gdwViewEffectStartTick = GetTickCount();
        gnViewEffectFadeIn = nArg1;
        gnViewEffectHold = nArg2;
        gnViewEffectFadeOut = nArg3;
        gnViewEffectMagnitude = nArg0;
    }
}

// 0x00476B10
D2ViewStrc* __cdecl VIEW_CreateView()
{
    SYN_ASSERT(gppLerpRows, 0x119);
    SYN_ASSERT(gpLerpTable16, 0x11A);
    SYN_ASSERT(gpLerpTable32, 0x11B);

    D2ViewStrc* view = static_cast<D2ViewStrc*>(FOG_Alloc(sizeof(D2ViewStrc), ".\\GAME\\View.cpp", 0x11D, 0));
    SetRect(&view->tViewRect, 0, 0, 0, 0);

    void* const rows = gppLerpRows;
    void* const data = gpLerpTable16;
    void* const table = gpLerpTable32;

    view->dwFlags = 0;
    view->pLerpRows = rows;
    view->pLerpTable16 = data;
    view->pLerpTable32 = table;
    sub_004DDDF0_Nop(rows, data);
    WALL2_ResetViewCells(view);
    view->dwFlags |= 1;
    gdwLightTick = 0;
    return view;
}

// 0x00476BC0
void __fastcall ViewDraw2(D2ViewStrc* pView)
{
    if (!pView->tViewRect.right && !pView->tViewRect.bottom)
    {
        return;
    }

    SCALE_UpdateFactor();
    gnSceneScaleFactor = SCALE_GetFactor();
    if (D2GFX_CheckPerspective())
    {
        D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
        int nX = UNITS_GetPrecisionX(pPlayer);
        int nY = UNITS_GetPrecisionY(pPlayer);
        int nOffsetX = 0;
        int nOffsetY = 0;
        if (gnViewEffectMagnitude)
        {
            nOffsetX = gnViewShiftX << 16;
            nOffsetY = gnViewShiftY << 16;
            DUNGEON_ClientToGameSubtileCoords(&nOffsetX, &nOffsetY);
            nX += nOffsetX;
            nY += nOffsetY;
        }
        SCALE_SetPerspectiveScale(nX, nY);
    }

    const int nTick = GAME_GetTickCounter2();
    if (nTick > gdwLightTick_007B9530)
    {
        gdwLightTick_007B9530 = nTick;
        DLIGHTMAP_RunLightPass();
    }

    WALL2_UpdateRoomColor();
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (DUNGEON_GetLevelIdFromRoom(pRoom) == LEVEL_ARCANESANCTUARY)
    {
        VIEW_DrawStarfield();
    }

    if (DUNGEON_GetLevelIdFromRoom(pRoom) == LEVEL_ROCKYSUMMIT)
    {
        VIEW_DrawSummitBackdrop(pPlayer);
    }
    else
    {
        if (gpSummitCel)
        {
            ARCHIVE_FreeClientCellFile(gpSummitCel);
            gpSummitCel = 0;
        }
        if (gpCloudCel)
        {
            ARCHIVE_FreeClientCellFile(gpCloudCel);
            gpCloudCel = 0;
        }
    }

    if (pView->tGrid.dwFlags & gdwBitMasks[0])
    {
        WALL2_UpdateAllTileLights(pView);
    }
    WALL2_UpdateView(pView);
    GFX_DrawWeatherLayers();
    if (pView->tGrid.dwFlags & gdwBitMasks[3])
    {
        pView->SKILLS_DrawCellNodes();
    }
    WALL2_UpdateFadingTileLights(pView);
    if (pView->tGrid.dwFlags & gdwBitMasks[1])
    {
        DFLOOR_UpdateFloorView(pView);
    }
    if (gbDebugDrawLights)
    {
        DLIGHTMAP_DebugDrawLights();
    }
    SCALE_SetDefaultFactor();
    GFX_StepWeather();
    GFXUTIL_DrawFadeBox();
}

// 0x00475FD0
void __fastcall VIEW_FreeView(D2ViewStrc* pView)
{
    WALL2_FreeViewCells(pView);
    FOG_Free(pView, ".\\GAME\\View.cpp", 0x141, 0);
}

// 0x00475FF0
void __fastcall VIEW_SetViewDirty(D2ViewStrc* pView)
{
    pView->dwFlags |= 1;
}

// 0x00476000
void __fastcall VIEW_SetViewRects(D2ViewStrc* pView, int nLeft, int nTop, int nRight, int nBottom)
{
    if (!pView)
        return;

    SetRect(&pView->tViewRect, nLeft, nTop, nRight, nBottom);
    nBottom = sub_004F51D0_IsPerspective();
    SetRect(&pView->tClipRect, -0x50, -0x50, gnScreenWidth + 0x50, gnScreenHeight - 0x2F);
    if (nBottom)
    {
        pView->tClipRect.top -= 30;
        pView->tClipRect.left -= 45;
        pView->tClipRect.right += 30;
    }
    pView->dwFlags |= 1;
}

// 0x00476070
void __fastcall VIEW_GetViewRect(D2ViewStrc* pView, int* pValue04, int* pValue08, int* pValue0C, int* pValue10)
{
    *pValue04 = pView->tViewRect.left;
    *pValue08 = pView->tViewRect.top;
    *pValue0C = pView->tViewRect.right;
    *pValue10 = pView->tViewRect.bottom;
}

// 0x004760A0
void __fastcall VIEW_SetViewPos(D2ViewStrc* pView, int nX, int nY)
{
    if (pView->nPosX != nX || pView->nPosY != nY)
    {
        pView->dwFlags |= 1;
        pView->nPosX = nX;
        pView->nPosY = nY;
    }
}

// 0x004760C0
void __fastcall VIEW_GetViewOffset(D2ViewStrc* pView, int* pX, int* pY)
{
    *pX = pView->nPosX;
    *pY = pView->nPosY;
}

// 0x004760E0
void __fastcall VIEW_ViewToGameCoords(D2ViewStrc* pView, int nX, int nY, int* pX, int* pY)
{
    D2_ASSERT(pView, 0x1CD);
    D2_ASSERT(pX, 0x1CE);
    D2_ASSERT(pY, 0x1CF);
    DUNGEON_ClientSubileDrawPositionToGameCoords(pView->nPosX + nX, pView->nPosY + nY, pX, pY);
}

// 0x00476140
void __fastcall VIEW_PrepareView(D2ViewStrc* pView, int nArg)
{
    D2_ASSERT(pView, 0x1DD);
    if (pView->tViewRect.right || pView->tViewRect.bottom)
    {
        if (UI_GetPanelSlideMode() != 3)
            WALL2_PrepareWallCells(pView, nArg);
        pView->dwFlags &= ~1;
    }
}

// 0x004769B0
void __cdecl VIEW_ToggleDebugDrawLights()
{
    gbDebugDrawLights = gbDebugDrawLights == 0;
}

// 0x004769D0
static void VIEW_UpdateShakeSound(int nIntensity)
{
    int nVolume = nIntensity * 0xFF / 20;
    nVolume = nVolume > 0 ? nVolume : 0;
    if (nVolume >= 0xFF)
    {
        nVolume = 0xFF;
    }

    if (nVolume && !ghShakeSound)
    {
        ghShakeSound = SOUNDINST_PlaySound(0x1C4, 0, 0, 0, 0);
        if (!ghShakeSound)
        {
            return;
        }
        SOUNDINST_SetValue(ghShakeSound, 0);
    }

    if (!ghShakeSound)
    {
        return;
    }

    const int nCurrent = SOUNDINST_GetValue(ghShakeSound);
    if (nVolume == nCurrent)
    {
        return;
    }

    int nNew;
    if (nVolume > nCurrent)
    {
        nNew = nCurrent + 6;
        if (nVolume < nNew)
        {
            nNew = nVolume;
        }
    }
    else
    {
        nNew = nCurrent - 6;
        if (nVolume > nNew)
        {
            nNew = nVolume;
        }
    }

    if (nNew)
    {
        SOUNDINST_SetValue(ghShakeSound, nNew);
        return;
    }

    SOUNDINST_StopSound(ghShakeSound);
    ghShakeSound = 0;
}

// 0x00476AC0
int __fastcall VIEW_GetViewShift(int* pX, int* pY)
{
    if (!gnViewEffectMagnitude)
        return 0;

    *pX = gnViewShiftX;
    *pY = gnViewShiftY;
    return 1;
}

static inline unsigned int STARS_Roll(D2SeedStrc* pSeed)
{
    const unsigned __int64 lSeed = pSeed->nHighSeed + 0x6AC690C5i64 * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

static inline unsigned int STARS_RollLH(D2SeedStrc* pSeed, unsigned int nLow, unsigned int nHigh)
{
    const unsigned __int64 lSeed = nHigh + 0x6AC690C5i64 * nLow;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

static inline unsigned int STARS_RollUpTo(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
    {
        return 0;
    }

    const unsigned int nLow = pSeed->nLowSeed;
    const unsigned int nHigh = pSeed->nHighSeed;
    if ((nMax - 1) & nMax)
    {
        return STARS_RollLH(pSeed, nLow, nHigh) % nMax;
    }

    return STARS_RollLH(pSeed, nLow, nHigh) & (nMax - 1);
}

// 0x00476190
void __stdcall VIEW_ResetStar(int nStar, int bRespawn)
{
    int* const pX = &gaStarX[nStar];
    D2SeedStrc* pSeed = gpClientSeed;
    const int nX = bRespawn ? (STARS_Roll(pSeed) & 7) + gnAutomapWidth - 1 : SEED_RollLimitedRandomNumber(pSeed, gnAutomapWidth);
    const int nHeight = gnStarFieldHeight_007A521C;
    *pX = nX;
    gaStarY[nStar] = STARS_RollUpTo(pSeed, nHeight);
    gaStarSpeed[nStar] = -(int)(STARS_Roll(pSeed) % 5) - 1;
    gaStarColor[nStar] = gaStarShades[STARS_Roll(pSeed) & 7];
}

// 0x00476290
void __cdecl VIEW_DrawStarfield()
{
    if (!gbStarsInit)
    {
        SEED_InitSeed(gpClientSeed);
        SEED_InitLowSeed(gpClientSeed, SEED_GetRandomValue(gdwViewEffectStartTick));

        for (int nShade = 0; nShade < 8; ++nShade)
        {
            const int nBase = nShade * 0x80 / 7 + 0x80;
            D2SeedStrc* pSeed = gpClientSeed;
            unsigned __int64 lSeed;
            int nRed = (STARS_ROLL(pSeed, lSeed) & 0x3F) + nBase - 0x20;
            if (nRed > 0xFF)
                nRed = 0xFF;
            int nGreen = (STARS_ROLL(pSeed, lSeed) & 0x3F) + nBase - 0x20;
            if (nGreen > 0xFF)
                nGreen = 0xFF;
            int nBlue = (STARS_ROLL(pSeed, lSeed) & 0x3F) + nBase - 0x20;
            if (nBlue > 0xFF)
                nBlue = 0xFF;
            gaStarShades[nShade] = PALETTE_FindPaletteIndex(nRed, nGreen, nBlue);
        }

        for (int i = 0; i < 256; ++i)
            VIEW_ResetStar(i, 0);

        gbStarsInit = 1;
    }

    for (int i = 0; i < 256; ++i)
        D2GFX_DrawLine(gaStarX[i], gaStarY[i], gaStarX[i], gaStarY[i], gaStarColor[i], 0xFF);

    const unsigned long dwTick = GetTickCount();
    if (dwTick - gdwStarTick > 40)
    {
        for (int i = 0; i < 256; ++i)
        {
            gaStarX[i] += gaStarSpeed[i];
            if (gaStarX[i] < 0)
                VIEW_ResetStar(i, 1);
        }
        gdwStarTick = dwTick;
    }
}

// 0x00476460
static void VIEW_DrawSummitBackdrop(D2UnitStrc* pPlayer)
{
    if (gbLeavingGame)
    {
        return;
    }

    if (!(gnBaseGuard & 1)) {
        gnBaseGuard |= 1;
        snBaseX = UNITS_GetClientCoordX(pPlayer);
    }
    if (!sbBaseSet)
    {
        sbBaseSet = true;
        snBaseX = 0x274F;
    }

    gnSummitScroll = UNITS_GetClientCoordX(pPlayer) - snBaseX;
    const int nPos = gnSummitScroll / 8;
    const int nOffset = nPos % 256;
    int nFrame = nPos / 256 % 4;
    while (nFrame < 0)
    {
        nFrame += 4;
    }
    nFrame %= 4;
    const int nX = -nOffset;

    if (!gpSummitCel)
    {
        char szPath[260];
        strcpy(szPath, "data\\global\\ui\\summit01");
        gpSummitCel = ARCHIVE_LoadClientCellFile(szPath, 0);
    }

    if (!gpCloudCel)
    {
        char szPath[260];
        strcpy(szPath, "data\\global\\ui\\cloud01");
        gpCloudCel = ARCHIVE_LoadClientCellFile(szPath, 0);
    }

    D2GfxDataStrc tGfxData = {};
    if (gpSummitCel)
    {
        tGfxData.pCelFile = gpSummitCel;
        tGfxData.nFrame = nFrame;
        TEXTURE_CelDraw(&tGfxData, nX, 0x100, -1, 5, 0);
        const int nFrame1 = (nFrame + 1) % 4;
        tGfxData.nFrame = nFrame1;
        TEXTURE_CelDraw(&tGfxData, nX + 0x100, 0x100, -1, 5, 0);
        const int nFrame2 = (nFrame + 2) % 4;
        tGfxData.nFrame = nFrame2;
        TEXTURE_CelDraw(&tGfxData, nX + 0x200, 0x100, -1, 5, 0);
        const int nFrame3 = (nFrame + 3) % 4;
        tGfxData.nFrame = nFrame3;
        TEXTURE_CelDraw(&tGfxData, nX + 0x300, 0x100, -1, 5, 0);
        if (nX > 0)
        {
            tGfxData.nFrame = nFrame3;
            TEXTURE_CelDraw(&tGfxData, nX - 0x100, 0x100, -1, 5, 0);
        }

        tGfxData.nFrame = nFrame + 4;
        TEXTURE_CelDraw(&tGfxData, nX, 0x200, -1, 5, 0);
        tGfxData.nFrame = nFrame1 + 4;
        TEXTURE_CelDraw(&tGfxData, nX + 0x100, 0x200, -1, 5, 0);
        tGfxData.nFrame = nFrame2 + 4;
        TEXTURE_CelDraw(&tGfxData, nX + 0x200, 0x200, -1, 5, 0);
        tGfxData.nFrame = nFrame3 + 4;
        TEXTURE_CelDraw(&tGfxData, nX + 0x300, 0x200, -1, 5, 0);
        if (nX > 0)
        {
            tGfxData.nFrame = nFrame3 + 4;
            TEXTURE_CelDraw(&tGfxData, nX - 0x100, 0x200, -1, 5, 0);
        }

        if (D2GFX_GetResolutionMode() == 2)
        {
            tGfxData.nFrame = nFrame + 8;
            TEXTURE_CelDraw(&tGfxData, nX, 0x300, -1, 5, 0);
            tGfxData.nFrame = nFrame1 + 8;
            TEXTURE_CelDraw(&tGfxData, nX + 0x100, 0x300, -1, 5, 0);
            tGfxData.nFrame = nFrame2 + 8;
            TEXTURE_CelDraw(&tGfxData, nX + 0x200, 0x300, -1, 5, 0);
            tGfxData.nFrame = nFrame3 + 8;
            TEXTURE_CelDraw(&tGfxData, nX + 0x300, 0x300, -1, 5, 0);
            if (nX > 0)
            {
                tGfxData.nFrame = nFrame3 + 8;
                TEXTURE_CelDraw(&tGfxData, nX - 0x100, 0x300, -1, 5, 0);
            }
        }
    }

    if (gpCloudCel)
    {
        D2SeedStrc* pSeed;
        unsigned __int64 lSeed;
        int i;
        if (!gbCloudsInit)
        {
            SEED_InitSeed(gpSkySeed);
            SEED_InitLowSeed(gpSkySeed, SEED_GetRandomValue(GetTickCount()));
            pSeed = gpSkySeed;
            for (i = 0; i < 10; ++i)
            {
                gaCloudX[i] = SEED_RollLimitedRandomNumber(pSeed, gnAutomapWidth << 4);
                gaCloudY[i] = SUMMIT_ROLL(pSeed, lSeed) % 250;
                gaCloudSpeed[i] = (SUMMIT_ROLL(pSeed, lSeed) & 0xF) + 8;
            }
            gbCloudsInit = true;
        }
        else
        {
            pSeed = gpSkySeed;
        }

        for (i = 0; i < 10; ++i)
        {
            gaCloudX[i] += gaCloudSpeed[i];
            if (gaCloudX[i] > (gnAutomapWidth + 0x170) << 4)
            {
                gaCloudX[i] = -0x1700;
                gaCloudY[i] = SUMMIT_ROLL(pSeed, lSeed) % 300;
            }
        }

        for (i = 0; i < 10; ++i)
        {
            tGfxData.pCelFile = gpCloudCel;
            tGfxData.nFrame = 0;
            nFrame = gaCloudX[i] / 16;
            TEXTURE_CelDraw(&tGfxData, nFrame, gaCloudY[i], 0xDDDDDDDD, 3, 0);
            tGfxData.nFrame = 1;
            TEXTURE_CelDraw(&tGfxData, nFrame + 0x100, gaCloudY[i], 0xDDDDDDDD, 3, 0);
        }
    }
}

// 0x00476AF0
void __cdecl VIEW_ClearGlobals()
{
    gnViewEffectMagnitude = 0;
    gnViewShiftX = 0;
    gnViewShiftY = 0;
}

// 0x00476D40
void __fastcall VIEW_AdjustViewPos(int* pX, int* pY)
{
    const unsigned int nTick = GetTickCount();
    const unsigned int nElapsed = nTick - gdwViewEffectStartTick;
    const unsigned int nFadeIn = gnViewEffectFadeIn;
    const unsigned int nHold = gnViewEffectHold;
    const unsigned int nFadeOut = gnViewEffectFadeOut;
    int nMagnitude = 0;
    if (nElapsed > nFadeOut + nHold + nFadeIn)
    {
        VIEW_UpdateShakeSound(nMagnitude);
        gnViewEffectMagnitude = 0;
        gnViewShiftX = 0;
        gnViewShiftY = 0;
        return;
    }

    if (nElapsed < nFadeIn)
    {
        if (nFadeIn)
        {
            nMagnitude = gnViewEffectMagnitude * nElapsed / nFadeIn;
        }
    }
    else if (nElapsed < nHold + nFadeIn)
    {
        nMagnitude = gnViewEffectMagnitude;
    }
    else if (nFadeOut)
    {
        nMagnitude = (nFadeOut - nElapsed + nHold + nFadeIn) * gnViewEffectMagnitude / nFadeOut;
    }

    if (nMagnitude)
    {
        D2SeedStrc* pSeed = &CUNIT_GetPlayerUnit()->pSeed;
        gnViewShiftX = SEED_RollInRange(pSeed, -nMagnitude, 2 * nMagnitude);
        const int nOffsetY = SEED_RollInRange(pSeed, -nMagnitude, 2 * nMagnitude);
        *pX += gnViewShiftX;
        *pY += nOffsetY;
        gnViewShiftY = nOffsetY;
    }
    VIEW_UpdateShakeSound(nMagnitude);
}

extern "C" int __cdecl sprintf(char* szDest, const char* szFormat, ...);                                    // 0x006823FD


extern "C" const char gszUnknownText[]; // 0x006CC780

unsigned int gnDisplayFps;        // 0x007BB390

unsigned int gdwFpsCounterTick;        // 0x007BB394

unsigned int gnFpsCounterFrames;        // 0x007BB398

unsigned int gnCacheStatsFrames;        // 0x007BB39C

unsigned int gdwCacheStatsStart;        // 0x007BB3A0

extern int gbCacheStats; // 0x007BB3A4

#define FRAME_INTERVAL 1000

#define SCREEN_X 10

#define SCREEN_RIGHT 160

#define MEMORY_SHIFT 20

// 0x00480400
int __fastcall VIEW_GetPlayerInteractState(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_PLAYER && pUnit->pPlayerData)
    {
        return pUnit->pPlayerData->nState;
    }
    return 0;
}

unsigned char gnHelpShadeColor; // 0x007BEEF8


// 0x004D1640
D2UnitStrc* __fastcall VIEW_SpawnDirectionalMissile(D2UnitStrc* pUnit, int nFrame)
{
    D2UnitStrc* pMissile = 0;
    if (pUnit->pDynamicPath)
    {
        unsigned char nDirection = PATH_GetDirection(pUnit->pDynamicPath);
        D2MissileStrc tMissileParams;
        memset(&tMissileParams, 0, sizeof(tMissileParams));
        tMissileParams.pOwner = pUnit;
        tMissileParams.pOrigin = pUnit;
        tMissileParams.nMissile = MISSILE_FOOTPRINT;
        tMissileParams.nSkillLevel = 1;
        pMissile = MISSILE_CreateClientMissile(&tMissileParams);
        if (pMissile)
        {
            pMissile->nSeqCurrentFramePrecise = nFrame << 8;
            if (pMissile->pDynamicPath)
                D2COMMON_10160_PathUpdateDirection(pMissile->pDynamicPath, nDirection);
            CUNIT_MarkUnitDead(pMissile);
        }
    }
    return pMissile;
}

// 0x004DC580
void __fastcall VIEW_DrawUnitClickCross(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit, 0x61);
    int nX = pUnit->nLastClickX;
    int nY = pUnit->nLastClickY;
    DUNGEON_GameSubtileToClientCoords(&nX, &nY);
    D2GFX_DrawLine(nX - PLAYER_GetScreenOffsetX(), nY - PLAYER_GetScreenOffsetY(), nX - PLAYER_GetScreenOffsetX() + 0x10, nY - PLAYER_GetScreenOffsetY() + 8, 0xFF, 0xFF);
    D2GFX_DrawLine(nX - PLAYER_GetScreenOffsetX(), nY - PLAYER_GetScreenOffsetY(), nX - PLAYER_GetScreenOffsetX() - 0x10, nY - PLAYER_GetScreenOffsetY() + 8, 0xFF, 0xFF);
    D2GFX_DrawLine(nX - PLAYER_GetScreenOffsetX() - 0x10, nY - PLAYER_GetScreenOffsetY() + 8, nX - PLAYER_GetScreenOffsetX(), nY - PLAYER_GetScreenOffsetY() + 0x10, 0xFF, 0xFF);
    D2GFX_DrawLine(nX - PLAYER_GetScreenOffsetX() + 0x10, nY - PLAYER_GetScreenOffsetY() + 8, nX - PLAYER_GetScreenOffsetX(), nY - PLAYER_GetScreenOffsetY() + 0x10, 0xFF, 0xFF);
    const int nBoxX = UNITS_GetClientCoordX(pUnit) - PLAYER_GetScreenOffsetX();
    const int nBoxY = UNITS_GetClientCoordY(pUnit) - PLAYER_GetScreenOffsetY();
    D2GFX_DrawBox(nBoxX, nBoxY, nBoxX + 4, nBoxY + 4, 0xFF, DRAW_MODE_5);
}


extern "C" char gData_007B5788[]; // 0x007B5788
extern "C" char gData_007B5680[]; // 0x007B5680

extern D2SeedStrc* gpClientSeed = (D2SeedStrc*)&gData_007B5788; // 0x00712C4C

extern D2SeedStrc* gpSkySeed = (D2SeedStrc*)&gData_007B5680; // 0x00712C50
