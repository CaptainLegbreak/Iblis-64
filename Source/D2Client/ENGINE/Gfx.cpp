#include "D2LanguageNames.h"
#include "D2ItemTypes.h"
#include "D2StateIds.h"
#include "D2StatIds.h"
#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2Structs.h"
#include "D2DataTbls.h"
#include "D2Txt.h"
#include "D2UnitData.h"
#include "D2CelContext.h"
#include "D2ClientGfx.h"
#include "D2ClientTypes.h"
#include "D2ClientGame.h"
#include "D2Path.h"
#include "D2LevelIds.h"
#include "D2ClientGfxState.h"
#include "D2PlayerModes.h"
#include "D2MonModes.h"
#include "D2TxtTables.h"
#include "FogApi.h"
#include "D2CommonApi.h"
#include "D2CommonApi2.h"
#include "FogApi2.h"
#include "D2Constants.h"
#include "StormApi.h"
#include "D2GfxApi.h"
#include "D2WinApi.h"
#include "D2CMPApi.h"
#include "StormApi2.h"
#include "D2CommonApi3.h"
#include "D2ClientApi.h"
#include "D2ClientOverlay.h"
#include "D2HellApi.h"
#include "D2Drlg.h"

struct D2PoolSystemStrc;
struct D2UnitStrc;

struct D2UnitTargetStrc;

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

#define UNIT_PLAYER 0

#define UNIT_MONSTER 1

#define UNIT_OBJECT 2

#define UNIT_INVALID 6

#define STAT_HITPOINTS 6

#define MONSTATSFLAGINDEX_INTERACT 9

struct D2R01LightStrc;

union D2SeedStrc;

struct D2StateNodeStrc;

struct D2StateOwnerStrc;

struct D2GfxListNodeStrc;

struct D2MonStatsTxt;

struct D2PlayerDataStrc;

struct D2GfxNodeTargetStrc;

struct D2HashedFileEntryStrc;

struct D2HashedFileStrc;

extern "C" const char gszEmptyAssertText; // 0x006CC837



extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize); // 0x00681EF0


D2R01LightStrc* __fastcall DLIGHTMAP_MakeLightEntry(D2UnitStrc* pUnit, int nArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6); // 0x00474160

void __fastcall DLIGHTMAP_SetLightSize(D2R01LightStrc* pLight, int nRadius); // 0x00474290

int __fastcall GFXUTIL_GetOverlayFrameCount(D2UnitStrc* pUnit, D2UnitOverlayStrc* pOverlay); // 0x004DBE20




void __fastcall DLIGHTMAP_ReleaseLight(void* pResource); // 0x004743D0

extern const unsigned int gdwBitMasks[]; // 0x006CE268









void* __fastcall sub_0046E570_GetGfxEntry(D2UnitStrc* pUnit, int nMode); // 0x0046E570

D2GfxLayerHeaderStrc* __fastcall sub_004DB040_GetLayerHeader(void* pGfx); // 0x004DB040

void __fastcall GFXUTIL_GetLayerInfo(D2UnitStrc* pUnit, int nType, int nClass, int nMode, int* pDirection, int* pA, int* pB, int nArg, int nFlag); // 0x004DB2E0



int __stdcall D2CMPSpriteValidate(D2GfxDataStrc* pContext, int nArg2, int nArg3); // 0x006001F0

int __stdcall ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int nLine, const char* szFile); // 0x006280A0

int __stdcall sub_004F6480(D2GfxDataStrc* pContext, int nX, int nY, int nGamma, int nDrawMode, int nPalette); // 0x004F6480



int __fastcall FOG_FreePool(D2PoolSystemStrc* pMemPool, void* pFree, const char* szFile, int nLine, int n0); // 0x0040B480



#define GFX_MODE_KEEP 0x11

struct D2MsgHandlerEntryStrc;

struct D2GfxLayerStrc;

struct D2MonGfxCacheStrc;

struct D2RosterPetStrc;

struct D2MonStats2Txt;


static void __stdcall GFX_RemoveStateOverlay(D2UnitStrc* pUnit, D2UnitOverlayStrc* pOverlay); // 0x0046E040



extern "C" int __cdecl strcmp(const char* szA, const char* szB);

extern "C" HIMC__* __stdcall ImmGetContext(int hWnd); // 0x006B00C6

extern "C" int __stdcall ImmReleaseContext(int hWnd, HIMC__* hImc); // 0x006B00B4

extern "C" int __stdcall ImmGetConversionStatus(HIMC__* hImc, unsigned long* pConversion, unsigned long* pSentence); // 0x006B00DE

int __fastcall SEED_RollInRange(D2SeedStrc* pSeed, int nOffset, int nRange); // 0x00472280


void __fastcall AUTOMAP_UnregisterHandlerTable(void* hWnd, D2MsgHandlerEntryStrc* pTable, unsigned int nCount); // 0x00451E10

extern "C" void __stdcall PATH_SetPathTarget(D2DynamicPathStrc* pDynamicPath, D2UnitStrc* pUnit); // 0x00648B90

extern D2RosterPetStrc* gpRosterPets; // 0x007BB5BC

extern D2MsgHandlerEntryStrc gaChatHandlers[]; // 0x00712F4C

extern D2MsgHandlerEntryStrc gaChatInputHandlers[]; // 0x00712FA8

extern unsigned short gwszImeResult; // 0x007BB5F8

extern unsigned short gwszImeComposition; // 0x007BC850

extern unsigned short gwChatCount_007BB5E4; // 0x007BB5E4

extern "C" int __cdecl sprintf(char* szDest, const char* szFormat, ...); // 0x006823FD

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(); // 0x006CC260



extern D2MonGfxCacheStrc gaPlayerGfxCache[7]; // 0x007A7490

extern const unsigned int gdwBitMasks[]; // 0x006CE268

int gbCharArchiveLoaded; // 0x007A8928

static void GFX_PreloadPlayerModes(int bAsync, D2UnitStrc* pUnit); // 0x00470040



int gbHealthBarColorsInit; // 0x007A8924

unsigned char gabHealthBarColors[4]; // 0x007A890C

D2HashedFileStrc gtUnitGfxHashedFile; // 0x007A8100

D2HashedFileStrc gtGlobalHashedFile; // 0x007A78F0

int gnCofMemoryUsed; // 0x007A8918

static D2MonGfxCacheStrc* gpPoolBlock; // 0x007A80FC


int gnPhase; // 0x007A8A24

unsigned int gnPhaseTotal; // 0x007A8A38

unsigned int gnPhaseLeft; // 0x007A8A3C

unsigned int gnPhaseMax; // 0x007A89C0

unsigned char gabRowTable[49][0x100]; // 0x007B5C10

int gnChatHistoryCursor; // 0x007BB5D8

#define UNIT_TYPES_COUNT 6

#define UNITFLAGEX_ISSHAPESHIFTED 0x00000008

#define LINE_ENGINE_TYPE 242

#define LINE_ENGINE_CLASS 278

#define LINE_ENGINE_MODE 260

struct D2InventoryStrc;
extern const char gszGfxFile[];                                                                    // 0x006D6C1C
extern int gnScreenWidth;                                                                               // 0x0071146C
int __cdecl GAME_GetColorFlag();                                                                                 // 0x0044DC60
D2UnitStrc* __cdecl CUNIT_GetPlayerUnit(); // 0x00463DD0
void __stdcall GFX_DrawUnitOverlays(D2UnitStrc* pUnit, unsigned int dwColor, int bFront, int nX, int nY, int bLift); // 0x0046E300
unsigned char* __cdecl DLIGHTMAP_GetLocalBloodPalette();                                                                      // 0x00477680
extern "C" int __stdcall PARTICLE_GetGfxOffsetX(D2UnitStrc* pUnit);                                     // 0x004DA0B0
int __fastcall GFXUTIL_InitUnitCelContext(D2GfxDataStrc* pToken, D2UnitStrc* pUnit, int nArg34, int nArg40, int nArg0, int* pItemId, unsigned char nComponent, int nMode); // 0x004DBB50
static int __stdcall GFX_DrawGfxUnit(unsigned int dwColor, int nArg, int bOverlay, D2UnitStrc* pUnit, int nX, int nY); // 0x00470EC0
#define D2_MIN(a,b) ((a) < (b) ? (a) : (b))
#define D2_MAX(a,b) ((a) > (b) ? (a) : (b))
int __fastcall GFXUTIL_GetCofLayerOverrideTransLvl(void*, int); // 0x004DB050
struct D2CellBlockStrc;
unsigned char* __fastcall GFXUTIL_GetLayerOrder(D2CellBlockStrc* pBlock, int nX, int nY); // 0x004DB110
int __fastcall GFXUTIL_GetCofLayerNewTransLvl(void*, int); // 0x004DB140
unsigned char* __fastcall GFXUTIL_GetBodyLocItemShift(D2UnitStrc*, int, unsigned char*); // 0x004DB570
void __fastcall sub_004DC7B0_DrawUnitByType(D2UnitStrc* pUnit, int nColor, int bForce); // 0x004DC7B0

extern "C" size_t __cdecl strlen(const char* szString);
extern "C" char* __cdecl strcpy(char* szDest, const char* szSource);
extern "C" char* __cdecl strncpy(char* szDest, const char* szSource, unsigned int nCount);
extern "C" char* __cdecl _strlwr(char* szString);
void* __fastcall sub_00517079_LoadFile(void* hArchive, const char* szFileName, unsigned int* pnSize, const char* szFile, int nLine);
void __stdcall sub_M274_EmitBuildPath(char* szPath, int nMode);

static unsigned int GFX_HashName(const char* szName);


static D2HashedFileEntryStrc* __stdcall GFX_LoadHashedEntry(D2HashedFileStrc* pTable, const char* szPath); // 0x0046DCC0

int __stdcall sub_M274_Emit_0046DCC0(int nMode, int nUnused)
{
    char szPath[0x110];
    sub_M274_EmitBuildPath(szPath, nMode);
    D2HashedFileStrc* const pTable = &gtGlobalHashedFile;
    if (!GFX_FindHashedEntry(pTable, szPath))
    {
        if (!GFX_LoadHashedEntry(pTable, szPath))
            return 0;
    }
    return 3;
}

static inline int UNITS_IsShapeshifted_Inline(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        return (pUnit->dwFlagEx & UNITFLAGEX_ISSHAPESHIFTED) != 0;
    }

    return 0;
}


unsigned int __fastcall SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax); // 0x0045C390

static inline int UNIT_HasFlagEx(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
    {
        return (pUnit->dwFlagEx & nFlag) != 0;
    }

    return 0;
}

inline int STATES_IsUnitShapeShiftedInline(D2UnitStrc* pUnit)
{
    int bResult = 0;
    if (pUnit)
        bResult = (pUnit->dwFlagEx >> 3) & 1;
    return bResult;
}

void __fastcall MONSTER_HandleMonsterCommand(int nCommand, D2UnitStrc* pUnit, D2MonCommandStrc* pTarget); // 0x004AFF60




static inline int CLIENTS_GetUnitXInline(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nXPos;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

static inline int CLIENTS_GetUnitYInline(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

static inline unsigned int SEED_RollUnitHL_0046CE40(D2UnitStrc* pUnit)
{
    const unsigned __int64 lSeed = pUnit->pSeed.nHighSeed + 0x6AC690C5i64 * pUnit->pSeed.nLowSeed;
    pUnit->pSeed.nHighSeed = (unsigned int)(lSeed >> 32);
    pUnit->pSeed.nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

static inline int UNITS_GetUnitIdInline(D2UnitStrc* pUnit)
{
    return !pUnit ? -1 : pUnit->dwUnitId;
}

static inline int AI_GetUnitMode_Inline(D2UnitStrc* pUnit)
{
    return !pUnit ? 0 : pUnit->dwAnimMode;
}

static void __stdcall GFX_CommandToXY(int nCommand, D2UnitStrc* pUnit, int nX, int nArg, int nY); // 0x0046CA60



static void GFX_AiType3(D2UnitStrc* pUnit); // 0x0046CE40




D2UnitStrc* __fastcall MISSILE_SubmitMissileRequest(D2UnitStrc* pUnit, int nRequest, int nX, int nY, int nA, int nB); // 0x004CDB40







static inline unsigned int SEED_RollRandomNumber_Inline(D2SeedStrc* pSeed)
{
    const unsigned __int64 lSeed = pSeed->nHighSeed + 0x6AC690C5i64 * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

static inline unsigned __int64 SEED_RollFrom_Inline(D2SeedStrc* pSeed, unsigned int nLow, unsigned int nHigh)
{
    const unsigned __int64 lSeed = nHigh + 0x6AC690C5i64 * nLow;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return lSeed;
}

static inline unsigned __int64 SEED_RollFromHL_Inline(D2SeedStrc* pSeed, unsigned int nLow, unsigned int nHigh)
{
    const unsigned __int64 lSeed = nHigh + 0x6AC690C5i64 * nLow;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return lSeed;
}

static inline unsigned int SEED_RollRandomNumberHL_Inline(D2SeedStrc* pSeed)
{
    const unsigned __int64 lSeed = pSeed->nHighSeed + 0x6AC690C5i64 * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

static inline int SEED_RollPercentage_Inline(D2SeedStrc* pSeed)
{
    return SEED_RollRandomNumber_Inline(pSeed) % 100;
}

static inline void AI_SetTimer_Inline(D2UnitStrc* pUnit, int nTicks)
{
    int* pTimer = sub_004AE110_GetAiTimer(pUnit);
    if (pTimer)
    {
        *pTimer = nTicks;
    }
}


static inline unsigned int SEED_RollUnitHL_0046C960(D2UnitStrc* pUnit)
{
    const unsigned __int64 lSeed = pUnit->pSeed.nHighSeed + 0x6AC690C5i64 * pUnit->pSeed.nLowSeed;
    pUnit->pSeed.nHighSeed = (unsigned int)(lSeed >> 32);
    pUnit->pSeed.nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

static inline unsigned int SEED_RollUnitLH_0046C960(D2UnitStrc* pUnit)
{
    const unsigned __int64 lSeed = pUnit->pSeed.nHighSeed + 0x6AC690C5i64 * pUnit->pSeed.nLowSeed;
    pUnit->pSeed.nLowSeed = (unsigned int)lSeed;
    pUnit->pSeed.nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}



static void GFX_SetAiTimerClamped(D2UnitStrc* pUnit, int nTicks); // 0x0046CBD0


static int __stdcall GFX_StepAwayFromUnit(D2UnitStrc* pUnit, unsigned char nScale, int nCommand, int nArg, D2UnitStrc* pTarget); // 0x0046C7D0

static void __stdcall GFX_StepRandom(unsigned char nScale, int nCommand, int nArg, D2UnitStrc* pUnit); // 0x0046C960



static void sub_0046CAB0_CommandMode8(D2UnitStrc* pUnit);

static void sub_0046CB40_CommandMode7(D2UnitStrc* pUnit);

static int GFX_IsSamePosition(D2UnitStrc* pTarget, D2UnitStrc* pUnit); // 0x0046CBF0




static void __stdcall GFX_CommandOnUnit(int nCommand, int nArg, D2UnitStrc* pUnit, D2UnitStrc* pTarget); // 0x0046C770


static void __stdcall GFX_RecalcStateOverlays(D2UnitGfxDataStrc* pOwner, D2UnitStrc* pUnit, D2UnitOverlayStrc* pNode);

static inline void GFX_ResetGfxBytes20(D2UnitStrc* pUnit); // 0x0046EA80

static inline void GFX_ResetGfxBytes16(D2UnitStrc* pUnit); // 0x0046EAA0

static inline void GFX_ResetGfxBytes8(D2UnitStrc* pUnit); // 0x0046EB50

inline int STATES_IsUnitShapeShiftedInl(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }

    return (pUnit->dwFlagEx >> 3) & 1;
}

inline D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecordInl(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        return &sgptDataTables->pMonStatsTxt[nMonsterId];
    }

    return 0;
}

inline int sub_M449_IsUnitTypeInl(D2UnitStrc* pUnit, int nType)
{
    if (!pUnit)
    {
        return 0;
    }
    if (pUnit->dwUnitType != nType)
    {
        return 0;
    }
    return 1;
}

static int GFX_IsNotMonsterOrNoFlag2(D2UnitStrc* pUnit); // 0x0046F090

int __cdecl sub_M449_Emit_0046F090(D2UnitStrc* pUnit)
{
    return GFX_IsNotMonsterOrNoFlag2(pUnit) + 0x55;
}

static inline int IsShapeShifted(D2UnitStrc* pUnit)
{
    int bResult = 0;
    if (pUnit)
        bResult = (pUnit->dwFlagEx >> 3) & 1;
    return bResult;
}

static inline D2GfxLayerStrc* GetNodeLayer(D2UnitStrc* pUnit, int nMode)
{
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    if (pGfxData)
    {
        for (D2GfxListNodeStrc* pNode = pGfxData->pList; pNode; pNode = pNode->pNext)
        {
            if (pNode->nMode == nMode)
            {
                return pNode->pTarget->pLayer;
            }
        }
    }
    return 0;
}

static int __stdcall GFX_LoadUnitLayers(int bAsync, int nMode, D2UnitStrc* pUnit);


static void __stdcall GFX_PreloadPlayerMode(int bAsync, D2UnitStrc* pUnit, int nMode);



static void GFX_PreloadPlayerModes(int bAsync, D2UnitStrc* pUnit);

void __stdcall sub_Emit_00470040(int bAsync, D2UnitStrc* pUnit)
{
    GFX_PreloadPlayerModes(bAsync, pUnit);
}

inline int UNITS_IsFlag5SetInl(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }

    return (pUnit->dwFlags >> 5) & 1;
}

static D2WeatherStrc* gpWeatherParticles;                                                                   // 0x007A8A04

struct D2WeatherSplashStrc;



extern int gbWeatherSplash; // 0x007A8A14



static int gbLightningEnabled; // 0x007A8A08

static inline void GFX_SetPhaseActive(int bValue); // 0x00472530

void __fastcall sub_M110_Emit_00472530(int bValue)
{
    GFX_SetPhaseActive(bValue - 1);
}

extern "C" double __cdecl fabs(double x);

extern D2DrlgActStrc* gpAct; // 0x007A0634

extern const D2PeriodLightStrc gaPeriodLights[];                                                    // 0x006D6E40

static int gbSnowWeather;                                                                               // 0x007A8A18

void __fastcall MONSTER_HandleMonsterCommand(int nCommand, D2UnitStrc* pUnit, D2MonCommandStrc* pTarget);    // 0x004AFF60
D2UnitStrc* __fastcall MISSILE_SubmitMissileRequest(D2UnitStrc* pUnit, int nRequest, int nX, int nY, int nA, int nB); // 0x004CDB40
unsigned int __fastcall SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax); // 0x0045C390
static D2UnitStrc* __stdcall GFX_FindNearestTarget(D2UnitStrc* pUnit, int* pDistance); // 0x0046C720





static void __stdcall GFX_AiType5(unsigned int nDistance, D2UnitStrc* pUnit, D2UnitStrc* pTarget); // 0x0046D110



static void sub_0046CCD0_AiType1(D2UnitStrc* pUnit);

static void __stdcall sub_0046CDC0_AiType2(D2UnitStrc* pTarget, unsigned int nDistance, D2UnitStrc* pUnit);

static void __stdcall sub_0046D070_AiType4(D2UnitStrc* pTarget, D2UnitStrc* pUnit);

static void __stdcall sub_0046D280_AiType6(unsigned int nDistance, D2UnitStrc* pUnit, D2UnitStrc* pTarget);

static void sub_0046D310_AiType7(D2UnitStrc* pUnit);

static void GFX_AiType8(D2UnitStrc* pUnit); // 0x0046D450

static void sub_0046D660_AiFlagged(D2UnitStrc* pTarget, D2UnitStrc* pUnit);


// 0x0045C470
void __fastcall GFX_ClearPendingAction(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_PLAYER && pUnit->pPlayerData)
    {
        pUnit->pPlayerData->nState = 0;
        pUnit->pPlayerData->nMode = 0;
        pUnit->pPlayerData->nArg1 = 0;
        pUnit->pPlayerData->nArg2 = 0;
    }
}

// 0x0046C660
int __fastcall GFX_FindCorpseCallback(D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2UnitStrc** ppTarget, int* pDistance)
{
    if (!pTarget)
        return 0;

    const int nType = pTarget->dwUnitType;
    if (nType != UNIT_PLAYER && nType != UNIT_MONSTER)
        return 0;

    const int nMode = pTarget->dwAnimMode;
    if (nType == UNIT_PLAYER)
    {
        if (nMode != PLRMODE_DEATH && nMode != PLRMODE_DEAD)
            return 0;
    }
    else
    {
        if (nMode != MONMODE_DEATH && nMode != MONMODE_DEAD)
            return 0;
    }

    const int nDistance = DRLG_UnitEdgeDistance(pUnit, pTarget);
    if (nDistance >= 3 && nDistance <= 25 && DRLG_UnitEdgeDistance(pTarget, CUNIT_GetPlayerUnit()) > 7 && SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2))
    {
        *pDistance = nDistance;
        *ppTarget = pTarget;
    }

    return 0;
}

// 0x0046C6E0
void __fastcall GFX_AddAiTargetUnit(D2UnitStrc* pUnit)
{
    D2UnitStrc** ppSlot = gapAiTargets;
    for (int i = 0; i < 8; ++i, ++ppSlot)
    {
        if (!*ppSlot)
        {
            *ppSlot = pUnit;
            return;
        }
    }
}

// 0x0046C700
void __fastcall GFX_RemoveAiTargetUnit(D2UnitStrc* pUnit)
{
    D2UnitStrc** ppSlot = gapAiTargets;
    for (int i = 0; i < 8; ++i, ++ppSlot)
    {
        if (*ppSlot == pUnit)
        {
            *ppSlot = 0;
            return;
        }
    }
}

// 0x0046C720
static D2UnitStrc* __stdcall GFX_FindNearestTarget(D2UnitStrc* pUnit, int* pDistance)
{
    D2UnitStrc* pNearest = 0;
    D2UnitStrc** ppSlot = gapAiTargets;
    for (int i = 0; i < 8; ++i, ++ppSlot)
    {
        D2UnitStrc* pTarget = *ppSlot;
        if (pTarget && pTarget->dwAnimMode && pTarget->dwAnimMode != 12)
        {
            const int nDistance = DRLG_UnitEdgeDistance(pUnit, pTarget);
            if (nDistance < *pDistance)
            {
                pNearest = *ppSlot;
                *pDistance = nDistance;
            }
        }
    }

    return pNearest;
}

// 0x0046C770
static void __stdcall GFX_CommandOnUnit(int nCommand, int nArg, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    int nTargetType = 6;
    if (pTarget)
    {
        nTargetType = pTarget->dwUnitType;
    }

    D2MonCommandStrc tCommand;
    tCommand.nX = nTargetType;
    const int nTargetId = !pTarget ? -1 : pTarget->dwUnitId;
    tCommand.nY = nTargetId;
    tCommand.nZero = 0;
    tCommand.nPathValue = PATH_GetType(pPath);
    tCommand.nArg = nArg;
    tCommand.nPathByte = PATH_GetMaxDistance(pPath);
    MONSTER_HandleMonsterCommand(nCommand, pUnit, &tCommand);
}

// 0x0046C7D0
static int __stdcall GFX_StepAwayFromUnit(D2UnitStrc* pUnit, unsigned char nScale, int nCommand, int nArg, D2UnitStrc* pTarget)
{
    const int nUnitX = CLIENTS_GetUnitXInline(pUnit);
    const int nUnitY = CLIENTS_GetUnitYInline(pUnit);
    const int nTargetX = CLIENTS_GetUnitXInline(pTarget);
    const int nTargetY = CLIENTS_GetUnitYInline(pTarget);

    int nDirY = 0;
    int nDirX = 0;
    if ((unsigned int)nTargetX > (unsigned int)nUnitX)
    {
        nDirX = -1;
    }
    if ((unsigned int)nTargetX < (unsigned int)nUnitX)
    {
        nDirX = 1;
    }
    if ((unsigned int)nTargetY > (unsigned int)nUnitY)
    {
        nDirY = -1;
    }
    if ((unsigned int)nTargetY < (unsigned int)nUnitY)
    {
        nDirY = 1;
    }

    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (COLLISION_CheckMaskWithSize(UNITS_GetRoom(pUnit), nDirX + nUnitX, nDirY + nUnitY, 1, PATH_GetFootprintCollisionMaskExported(pPath)))
    {
        return 0;
    }

    D2MonCommandStrc tCommand;
    tCommand.nX = nUnitX + nScale * nDirX;
    tCommand.nY = nUnitY + nScale * nDirY;
    tCommand.nZero = 0;
    tCommand.nPathValue = PATH_GetType(pPath);
    tCommand.nArg = nArg;
    tCommand.nPathByte = PATH_GetMaxDistance(pPath);
    MONSTER_HandleMonsterCommand(nCommand, pUnit, &tCommand);
    return 1;
}

// 0x0046C960
static void __stdcall GFX_StepRandom(unsigned char nScale, int nCommand, int nArg, D2UnitStrc* pUnit)
{
    const int nUnitX = CLIENTS_GetUnitXInline(pUnit);
    const int nUnitY = CLIENTS_GetUnitYInline(pUnit);

    int nOffsetX = nScale;
    int nOffsetY = nScale;
    if (SEED_RollUnitHL_0046C960(pUnit) & 1)
    {
        nOffsetX = -nOffsetX;
    }

    if (SEED_RollUnitLH_0046C960(pUnit) & 1)
    {
        nOffsetY = -nOffsetY;
    }

    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2MonCommandStrc tCommand;
    tCommand.nX = nUnitX + nOffsetX;
    tCommand.nY = nUnitY + nOffsetY;
    tCommand.nZero = 0;
    tCommand.nPathValue = PATH_GetType(pPath);
    tCommand.nArg = nArg;
    tCommand.nPathByte = PATH_GetMaxDistance(pPath);
    MONSTER_HandleMonsterCommand(nCommand, pUnit, &tCommand);
}

// 0x0046CA60
static void __stdcall GFX_CommandToXY(int nCommand, D2UnitStrc* pUnit, int nX, int nArg, int nY)
{
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2MonCommandStrc tCommand;
    tCommand.nX = nX;
    tCommand.nY = nY;
    tCommand.nZero = 0;
    tCommand.nPathValue = PATH_GetType(pPath);
    tCommand.nArg = nArg;
    tCommand.nPathByte = PATH_GetMaxDistance(pPath);
    MONSTER_HandleMonsterCommand(nCommand, pUnit, &tCommand);
}

// 0x0046CAB0
static void sub_0046CAB0_CommandMode8(D2UnitStrc* pUnit)
{
    D2MonCommandStrc tCommand = {};
    tCommand.nX = CLIENTS_GetUnitXInline(pUnit);
    tCommand.nY = CLIENTS_GetUnitYInline(pUnit);
    MONSTER_HandleMonsterCommand(8, pUnit, &tCommand);
}

// 0x0046CB40
static void sub_0046CB40_CommandMode7(D2UnitStrc* pUnit)
{
    D2MonCommandStrc tCommand = {};
    tCommand.nX = CLIENTS_GetUnitXInline(pUnit);
    tCommand.nY = CLIENTS_GetUnitYInline(pUnit);
    MONSTER_HandleMonsterCommand(7, pUnit, &tCommand);
}

// 0x0046CBD0
static void GFX_SetAiTimerClamped(D2UnitStrc* pUnit, int nTicks)
{
    if (nTicks >= 200)
    {
        nTicks = 200;
    }

    int* pTimer = sub_004AE110_GetAiTimer(pUnit);
    if (pTimer)
    {
        *pTimer = nTicks;
    }
}

// 0x0046CBF0
static int GFX_IsSamePosition(D2UnitStrc* pTarget, D2UnitStrc* pUnit)
{
    const int nUnitX = CLIENTS_GetUnitXInline(pUnit);
    const int nUnitY = CLIENTS_GetUnitYInline(pUnit);
    const int nTargetX = CLIENTS_GetUnitXInline(pTarget);
    const int nTargetY = CLIENTS_GetUnitYInline(pTarget);
    if (nUnitX == nTargetX && nUnitY == nTargetY)
    {
        return 1;
    }

    return 0;
}

// 0x0046CCD0
static void sub_0046CCD0_AiType1(D2UnitStrc* pUnit)
{
    if (AI_GetUnitMode_Inline(pUnit) == 1)
    {
        D2UnitStrc* pFound = 0;
        int nDistance = 0x7FFFFFFF;
        GFXUTIL_ForEachUnitInAdjacentRooms(pUnit, &pFound, &nDistance, GFXUTIL_FindNearestUnitCallback);
        if (pFound)
        {
            D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
            PATH_SetFootprintCollisionMask(pPath, 0x3C01);
            if (nDistance < 4)
            {
                PATH_SetFootprintCollisionMask(pPath, 0xC01);
                if (!GFX_StepAwayFromUnit(pUnit, 4, 0xC, 0x78, pFound))
                {
                    GFX_StepRandom(4, 0xC, 0x78, pUnit);
                }
                return;
            }

            if (SEED_RollPercentage_Inline(&pUnit->pSeed) < 30)
            {
                GFX_StepRandom(2, 1, 0, pUnit);
                return;
            }

            AI_SetTimer_Inline(pUnit, 5);
        }
    }
}

// 0x0046CDC0
static void __stdcall sub_0046CDC0_AiType2(D2UnitStrc* pTarget, unsigned int nDistance, D2UnitStrc* pUnit)
{
    if (AI_GetUnitMode_Inline(pUnit) == 1)
    {
        if (nDistance < 5)
        {
            if (SEED_RollPercentage_Inline(&pUnit->pSeed) < 66)
            {
                GFX_StepAwayFromUnit(pUnit, 8, 1, 30, pTarget);
            }
            else
            {
                GFX_StepRandom(12, 1, 30, pUnit);
            }
        }
        else
        {
            GFX_StepRandom(9, 1, 0, pUnit);
        }
    }
}

// 0x0046CE40
static void GFX_AiType3(D2UnitStrc* pUnit)
{
    if (AI_GetUnitMode_Inline(pUnit) == 1)
    {
        int* pState = MONSTER_GetAiValuePtr(pUnit);
        if (pState)
        {
            D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
            const int nDistance = DRLG_UnitEdgeDistance(pUnit, pPlayer);
            if (*pState && nDistance > 25)
            {
                CUNIT_RemoveServerSideUnit(UNITS_GetUnitIdInline(pUnit), 1);
                return;
            }

            *pState = 1;

            int nOffsetY;
            int nOffsetX;
            if (SEED_RollUnitHL_0046CE40(pUnit) & 1)
            {
                nOffsetX = 40;
                nOffsetY = SEED_RollUnitHL_0046CE40(pUnit) % 40;
            }
            else
            {
                nOffsetX = SEED_RollUnitHL_0046CE40(pUnit) % 40;
                nOffsetY = 40;
            }

            if (SEED_RollUnitHL_0046CE40(pUnit) & 1)
            {
                nOffsetX = -nOffsetX;
            }

            if (SEED_RollUnitHL_0046CE40(pUnit) & 1)
            {
                nOffsetY = -nOffsetY;
            }

            int nTargetX = CLIENTS_GetUnitXInline(pPlayer);
            int nTargetY = CLIENTS_GetUnitYInline(pPlayer);
            nTargetX += nOffsetX;
            nTargetY += nOffsetY;
            const int nUnitX = CLIENTS_GetUnitXInline(pUnit);
            const int nUnitY = CLIENTS_GetUnitYInline(pUnit);
            PATH_SetNewDistance(pUnit->pDynamicPath, 90);
            GFX_CommandToXY(1, pUnit, 3 * nTargetX - 2 * nUnitX, 0, 3 * nTargetY - 2 * nUnitY);
        }
    }
}

// 0x0046D070
static void __stdcall sub_0046D070_AiType4(D2UnitStrc* pTarget, D2UnitStrc* pUnit)
{
    const int nMode = AI_GetUnitMode_Inline(pUnit);
    if (MONSTERS_IsDead(pUnit))
    {
        return;
    }

    if (GFX_IsSamePosition(pTarget, pUnit))
    {
        sub_0046CAB0_CommandMode8(pUnit);
        return;
    }

    if (nMode == 1)
    {
        if (SEED_RollPercentage_Inline(&pUnit->pSeed) < 40)
        {
            AI_SetTimer_Inline(pUnit, 20);
            sub_0046CB40_CommandMode7(pUnit);
            return;
        }

        GFX_StepRandom(4, 1, 0, pUnit);
    }
}

// 0x0046D110
static void __stdcall GFX_AiType5(unsigned int nDistance, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    if (!pUnit)
    {
        return;
    }

    const int nMode = pUnit->dwAnimMode;
    if (nMode == 12 || nMode == 0)
    {
        return;
    }

    if (nDistance < 2 && GFX_IsSamePosition(pTarget, pUnit))
    {
        sub_0046CAB0_CommandMode8(pUnit);
        return;
    }

    if (nMode != 1)
    {
        return;
    }

    if (nDistance < 4)
    {
        GFX_StepAwayFromUnit(pUnit, 6, 1, 0, pTarget);
        return;
    }

    D2UnitStrc* pFound = 0;
    int nFoundDistance = 0;
    if (nDistance > 7)
    {
        GFXUTIL_ForEachUnitInAdjacentRooms(pUnit, &pFound, &nFoundDistance, GFX_FindCorpseCallback);
    }

    D2SeedStrc* pSeed = &pUnit->pSeed;
    int* pState = MONSTER_GetAiValuePtr(pUnit);
    if (!pState)
    {
        AI_SetTimer_Inline(pUnit, 32);
        sub_0046CB40_CommandMode7(pUnit);
        return;
    }

    int bDone = 0;
    if (!pFound || nDistance <= 7)
    {
        if (*pState)
        {
        Busy:
            const int nRoll = SEED_RollLimitedRandomNumber(pSeed, 100);
            if (nRoll < 20)
            {
                *pState = 0;
            }

            AI_SetTimer_Inline(pUnit, 32);
            sub_0046CB40_CommandMode7(pUnit);
            bDone = 1;
        }
        else
        {
            const int nRoll = SEED_RollLimitedRandomNumber(pSeed, 100);
            if (nRoll < 75)
            {
                AI_SetTimer_Inline(pUnit, 30);
                sub_0046CB40_CommandMode7(pUnit);
                return;
            }

            GFX_StepRandom(5, 1, 0, pUnit);
            return;
        }
    }

    if (!bDone)
    {
        if (*pState)
            goto Busy;
        GFX_CommandOnUnit(0, 6, pUnit, pFound);
        *pState = 1;
    }
}

// 0x0046D280
static void __stdcall sub_0046D280_AiType6(unsigned int nDistance, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    if (MONSTERS_IsDead(pUnit))
    {
        return;
    }

    if (GFX_IsSamePosition(pTarget, pUnit))
    {
        sub_0046CAB0_CommandMode8(pUnit);
        return;
    }

    if (AI_GetUnitMode_Inline(pUnit) == 1)
    {
        if (nDistance <= 1)
        {
            GFX_StepAwayFromUnit(pUnit, 4, 1, 0, pTarget);
            return;
        }

        const int nRoll = SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100);
        if (nRoll < 75)
        {
            AI_SetTimer_Inline(pUnit, 32);
            sub_0046CB40_CommandMode7(pUnit);
            return;
        }

        GFX_StepRandom(4, 1, 0, pUnit);
    }
}

// 0x0046D310
static void sub_0046D310_AiType7(D2UnitStrc* pUnit)
{
    if (AI_GetUnitMode_Inline(pUnit) == 1)
    {
        if (COLLISION_CheckMask(UNITS_GetRoom(pUnit), CLIENTS_GetUnitXInline(pUnit), CLIENTS_GetUnitYInline(pUnit), 0x1C0))
        {
            sub_0046CAB0_CommandMode8(pUnit);
            return;
        }

        D2UnitStrc* pFound = 0;
        int nDistance = 0x7FFFFFFF;
        GFXUTIL_ForEachUnitInAdjacentRooms(pUnit, &pFound, &nDistance, GFXUTIL_FindNearestUnitCallback);
        if (pFound)
        {
            D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
            PATH_SetFootprintCollisionMask(pPath, 0x3C01);
            if (nDistance < 6)
            {
                PATH_SetFootprintCollisionMask(pPath, 0xC01);
                if (!GFX_StepAwayFromUnit(pUnit, 6, 1, 0x78, pFound))
                {
                    GFX_StepRandom(6, 1, 0x78, pUnit);
                }
                return;
            }

            const int nRoll = SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100);
            if (nRoll < 30)
            {
                GFX_StepRandom(2, 1, 0, pUnit);
                return;
            }

            AI_SetTimer_Inline(pUnit, 5);
        }
    }
}

// 0x0046D450
static void GFX_AiType8(D2UnitStrc* pUnit)
{
    if (!CUNIT_GetPlayerUnit2())
    {
        AI_SetTimer_Inline(pUnit, 5);
        return;
    }

    D2SeedStrc* pSeed = &pUnit->pSeed;
    unsigned __int64 lSeed = SEED_RollFromHL_Inline(pSeed, pSeed->nLowSeed, pSeed->nHighSeed);
    if ((int)((unsigned int)lSeed % 100) < 5)
    {
        lSeed = SEED_RollFrom_Inline(pSeed, (unsigned int)lSeed, (unsigned int)(lSeed >> 32));
        const int nMissileId = ((unsigned int)lSeed & 3) + 0x23A;
        const int nX = CLIENTS_GetUnitXInline(pUnit) + SEED_RollRandomNumber_Inline(&pUnit->pSeed) % 60 - 30;
        const int nY = CLIENTS_GetUnitYInline(pUnit) + SEED_RollRandomNumber_Inline(&pUnit->pSeed) % 60 - 30;
        D2UnitStrc* pMissile = MISSILE_SubmitMissileRequest(pUnit, nMissileId, nX, nY, 0, 1);
        if (pMissile)
        {
            int bFlag;
            if (SEED_RollRandomNumberHL_Inline(&pUnit->pSeed) & 1)
            {
                GFXUTIL_SetMotionVectorA(pMissile, 0, 0, -100);
                GFXUTIL_SetMotionVectorB(pMissile, 0, 0, 6, 1);
                GFXUTIL_SetMotionVectorC(pMissile, 0, 0, 300, 1);
                bFlag = 1;
            }
            else
            {
                GFXUTIL_SetMotionVectorA(pMissile, 0, 0, 300);
                GFXUTIL_SetMotionVectorB(pMissile, 0, 0, -6, 1);
                GFXUTIL_SetMotionVectorC(pMissile, 0, 0, -100, 1);
                bFlag = 0;
            }

            GFXUTIL_SetMotionFlagMask(pMissile, bFlag);
            GFXUTIL_UpdateMotion(pMissile);
            MISSILE_SetTotalFrames(pMissile, 60);
            MISSILE_SetCurrentFrame(pMissile, 60);
            MISSILE_SetTargetX(pMissile, 100);
            MISSILE_SetTargetY(pMissile, 300);
        }
    }
}

// 0x0046D660
static void sub_0046D660_AiFlagged(D2UnitStrc* pTarget, D2UnitStrc* pUnit)
{
    const int nMode = AI_GetUnitMode_Inline(pUnit);
    if (MONSTERS_IsDead(pUnit) || nMode != 1)
    {
        return;
    }

    if (!MONSTERUNIQUE_TestMonModeFlag(!pUnit ? -1 : pUnit->dwClassId, 2))
    {
        AI_SetTimer_Inline(pUnit, 20);
        sub_0046CB40_CommandMode7(pUnit);
        return;
    }

    const int nRoll = SEED_RollPercentage_Inline(&pUnit->pSeed);
    if (nRoll < 40)
    {
        AI_SetTimer_Inline(pUnit, 20);
        sub_0046CB40_CommandMode7(pUnit);
        return;
    }

    if (nRoll < 60 && pTarget)
    {
        GFX_CommandOnUnit(0, 6, pUnit, pTarget);
        return;
    }

    if (nRoll < 80 && pTarget)
    {
        GFX_StepAwayFromUnit(pUnit, 8, 1, 4, pTarget);
        return;
    }

    GFX_StepRandom(8, 1, 4, pUnit);
}

// 0x0046D750
void __cdecl CUNIT_ClearAiTargets()
{
    for (int i = 0; i < 8; ++i)
    {
        gapAiTargets[i] = 0;
    }
}

// 0x0046D780
void __fastcall GFX_RunClientAi(D2UnitStrc* pUnit)
{
    int* pTimer = sub_004AE110_GetAiTimer(pUnit);
    if (!pTimer)
    {
        return;
    }

    if (*pTimer > 0)
    {
        *pTimer += -1;
        return;
    }

    int nDistance = 0x7FFFFFFF;
    D2UnitStrc* pTarget = GFX_FindNearestTarget(pUnit, &nDistance);
    if (!pTarget)
    {
        pTarget = CUNIT_GetPlayerUnit();
        if (!pTarget)
        {
            AI_SetTimer_Inline(pUnit, 25);
            sub_0046CB40_CommandMode7(pUnit);
            return;
        }
    }

    if (nDistance > 30)
    {
        GFX_SetAiTimerClamped(pUnit, nDistance - 15);
        sub_0046CB40_CommandMode7(pUnit);
        return;
    }

    if (MONSTERUNIQUE_CheckMonStatsFlag(pUnit->dwClassId, 22))
    {
        sub_0046D660_AiFlagged(pTarget, pUnit);
        return;
    }

    switch (pUnit->dwClassId)
    {
    case 0x95:
    case 0x10C:
        sub_0046CCD0_AiType1(pUnit);
        return;

    case 0x9F:
        sub_0046CDC0_AiType2(pTarget, nDistance, pUnit);
        return;

    case 0x9D:
    case 0x9E:
    case 0x13F:
        GFX_AiType3(pUnit);
        return;

    case 0xE3:
        sub_0046D070_AiType4(pTarget, pUnit);
        return;

    case 0x97:
    case 0x10D:
    case 0x11B:
    case 0x153:
        GFX_AiType5(nDistance, pUnit, pTarget);
        return;

    case 0x13E:
        sub_0046D280_AiType6(nDistance, pUnit, pTarget);
        return;

    case 0x22C:
        sub_0046D310_AiType7(pUnit);
        return;

    case 0x23E:
        GFX_AiType8(pUnit);
        return;

    case 0x116:
    case 0x117:
    case 0x118:
    case 0x119:
    case 0x11A:
        return;

    case 0x140:
        sub_0046CB40_CommandMode7(pUnit);
        return;
    }

    sub_0046CB40_CommandMode7(pUnit);
}

// 0x0046D9C0
D2OverlayTxt* __fastcall GFX_GetTxtRecord(int nIndex)
{
    if (nIndex >= 0 && nIndex < sgptDataTables->nOverlayTxtRecordCount)
    {
        return &sgptDataTables->pOverlayTxt[nIndex];
    }
    return 0;
}

// 0x0046D9F0
int __fastcall GFX_GetConvertedUnitType(D2UnitStrc* pUnit)
{
    if (pUnit && !UNITS_IsShapeshifted_Inline(pUnit))
    {
        return pUnit->dwUnitType;
    }

    if (!pUnit)
    {
        return UNIT_TYPES_COUNT;
    }

    int nType = pUnit->dwUnitType;
    int nClass = pUnit->dwClassId;
    int nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nMode, "d:\\diablo2\\Diablo2\\Source\\D2Client/Engine.h", LINE_ENGINE_TYPE);
    return nType;
}

// 0x0046DA60
int __fastcall GFX_GetConvertedUnitMode(D2UnitStrc* pUnit)
{
    if (pUnit && !UNITS_IsShapeshifted_Inline(pUnit))
    {
    lDefault:
        return UNITS_GetAnimOrSeqMode(pUnit);
    }

    if (!pUnit)
    {
        goto lDefault;
    }

    int nType = pUnit->dwUnitType;
    int nClass = pUnit->dwClassId;
    int nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nMode, "d:\\diablo2\\Diablo2\\Source\\D2Client/Engine.h", LINE_ENGINE_MODE);
    return nMode;
}

// 0x0046DAC0
int __fastcall GFX_GetConvertedClassId(D2UnitStrc* pUnit)
{
    if (pUnit && !UNITS_IsShapeshifted_Inline(pUnit))
    {
        return pUnit->dwClassId;
    }

    if (!pUnit)
    {
        return -1;
    }

    int nType = pUnit->dwUnitType;
    int nClass = pUnit->dwClassId;
    int nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nMode, "d:\\diablo2\\Diablo2\\Source\\D2Client/Engine.h", LINE_ENGINE_CLASS);
    return nClass;
}

// 0x0046DB30
D2InventoryStrc* __fastcall GFX_GetCompInventory(D2UnitStrc* pUnit, int* pOut)
{
    if (STATES_IsUnitShapeShiftedInline(pUnit))
    {
        if (STATES_CheckStateMaskOnUnit(pUnit, 0x25))
        {
            D2UnitStrc* pOwner = CUNIT_GetOwnerUnit(pUnit);
            if (pOwner)
            {
                if (pOut)
                    *pOut = 1;
                return pOwner->pInventory;
            }

            if (pOut)
                *pOut = 0;
            return pUnit->pInventory;
        }

        if (pOut)
            *pOut = 0;
        return pUnit->pInventory;
    }

    if (pOut)
        *pOut = 0;
    return pUnit->pInventory;
}


#define UNIT_PLAYER 0

#define UNIT_MONSTER 1

#define UNIT_OBJECT 2


struct D2GfxLayerStrc;

struct D2HashedFileEntryStrc;

struct D2HashedFileStrc;

struct D2GfxListNodeStrc;

struct D2MonStatsTxt;

struct D2MonStats2Txt;

struct D2MonCofInfoStrc;

struct D2CofModeEntryStrc;

struct D2GfxNodeTargetStrc;

struct D2MonGfxCacheStrc;

extern "C" const char gszEmptyAssertText; // 0x006CC837



extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern "C" size_t __cdecl strlen(const char* szString);

extern "C" char* __cdecl strcpy(char* szDest, const char* szSource);

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize); // 0x00681EF0

extern "C" char* __cdecl strncpy(char* szDest, const char* szSource, unsigned int nCount); // 0x00687330

extern "C" char* __cdecl _strlwr(char* szString); // 0x006864E1

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char* szOut, const char* szFormat, ...); // 0x006CC468













int __fastcall GFXUTIL_InitMonsterCelContext(D2GfxDataStrc* pContext, int nA, int nB, int nLayer, int nMode, unsigned int dwCode, D2HashedFileEntryStrc* pEntry, D2MonCofInfoStrc* pInfo, D2MonStatsTxt* pMonStats, int nIndex); // 0x004DBCF0

int __stdcall D2CMPSpriteValidate(D2GfxDataStrc* pContext, int nArg2, int nArg3); // 0x006001F0




extern const unsigned int gdwBitMasks[]; // 0x006CE268

extern D2CofModeEntryStrc gaCofModeCodes[]; // 0x00712B04


extern D2HashedFileStrc gtGlobalHashedFile; // 0x007A78F0

extern D2HashedFileStrc gtUnitGfxHashedFile; // 0x007A8100

static int __stdcall GFX_LoadGfxNode(int* pValue, int nIndex, D2UnitStrc* pUnit); // 0x0046E740

static int GFX_LoadGfxNodeSetByte(D2UnitStrc* pUnit, int nIndex); // 0x0046EA50

extern "C" const char gszPathFormat[]; // 0x006D4124

extern const char* const gaszHashedFileNames[]; // 0x006D6C30

extern "C" int __cdecl sprintf(char* szDest, const char* szFormat, ...); // 0x006823FD

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(); // 0x006CC260


void __fastcall GFXUTIL_GetLayerInfo(D2UnitStrc* pUnit, int nType, int nClass, int nMode, int* pDirection, int* pA, int* pB, int nArg, int nFlag); // 0x004DB2E0





D2MonGfxCacheStrc gaPlayerGfxCache[7]; // 0x007A7490

int gbPreloadForce; // 0x007A8920


int gdwLastPreloadTick; // 0x007A8910

static void GFX_PreloadRoomUnits(int bAsync); // 0x00470070

static int __stdcall GFX_LoadUnitLayers(int bAsync, int nMode, D2UnitStrc* pUnit); // 0x0046FB60

static void __stdcall GFX_PreloadMonsterMode(int bAsync, D2UnitStrc* pUnit, int nMode); // 0x0046FDA0


void __fastcall GFX_ResetMonsterModeGfx(D2UnitStrc* pUnit); // 0x00470B70





static void __stdcall GFX_BuildMonsterCofPath(int nMode, char* szPath, unsigned int* pCode, int nMonsterId); // 0x0046F490

static unsigned int GFX_HashName(const char* szName); // 0x0046DB90

static void __fastcall GFX_GetBaseName(const char* szPath, char* szDest); // 0x0046DBF0


static int GFX_RemoveGfxNode(D2UnitStrc* pUnit, D2HashedFileEntryStrc* pEntry); // 0x0046E610

static int __stdcall GFX_FindGfxNode(int nId, D2GfxListNodeStrc** ppNode, int* pValue, D2UnitStrc* pUnit, int nMode); // 0x0046E690

static int GFX_LoadMonsterGfx(D2UnitStrc* pUnit, int nIndex); // 0x0046E8D0

static int GFX_LoadObjectGfx(D2UnitStrc* pUnit, int nIndex); // 0x0046E980


static void __stdcall GFX_LoadMonsterCof(D2MonStatsTxt* pMonStatsTxtRecord, int nMode, int bLoadNow, D2MonCofInfoStrc* pInfo); // 0x0046F650




void __cdecl GFX_PreloadForce(); // 0x00470B10

static void GFX_LoadMonsterModeGfx(D2UnitStrc* pUnit, int nIndex); // 0x0046F9E0

static void GFX_LoadMonsterModeGfx(D2UnitStrc* pUnit, int nIndex); // 0x0046F9E0

static void __stdcall GFX_PreloadMonsterModes(int bAsync, D2UnitStrc* pUnit); // 0x0046FEB0

static void __stdcall GFX_PreloadPlayerMode(int bAsync, D2UnitStrc* pUnit, int nMode); // 0x0046FF50





inline D2MonStats2Txt* DATATBLS_GetMonStats2TxtRecordInl(int nRecordId)
{
    if (nRecordId >= 0 && nRecordId < sgptDataTables->nMonStats2TxtRecordCount)
    {
        return &sgptDataTables->pMonStats2Txt[nRecordId];
    }
    return 0;
}


struct D2UnitStrc;

#define UNIT_PLAYER 0
#define UNIT_MONSTER 1
#define UNIT_OBJECT 2
struct D2HashedFileEntryStrc;
struct D2HashedFileStrc;
struct D2GfxListNodeStrc;
struct D2MonStatsTxt;
struct D2MonStats2Txt;
struct D2MonCofInfoStrc;
struct D2CofModeEntryStrc;









extern "C" const char gszEmptyAssertText; // 0x006CC837
extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09
extern "C" size_t __cdecl strlen(const char* szString);
extern "C" char* __cdecl strcpy(char* szDest, const char* szSource);
extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize); // 0x00681EF0
extern "C" char* __cdecl strncpy(char* szDest, const char* szSource, unsigned int nCount); // 0x00687330
extern "C" char* __cdecl _strlwr(char* szString); // 0x006864E1
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char* szOut, const char* szFormat, ...); // 0x006CC468
int __fastcall GFXUTIL_InitMonsterCelContext(D2GfxDataStrc* pContext, int nA, int nB, unsigned char nLayer, int nMode, unsigned int dwCode, D2HashedFileEntryStrc* pEntry, D2MonCofInfoStrc* pInfo, D2MonStatsTxt* pMonStats, int nIndex); // 0x004DBCF0
int __stdcall D2CMPSpriteValidate(D2GfxDataStrc* pContext, int nArg2, int nArg3); // 0x006001F0
extern const unsigned int gdwBitMasks[]; // 0x006CE268
extern D2CofModeEntryStrc gaCofModeCodes[]; // 0x00712B04
extern D2HashedFileStrc gtGlobalHashedFile; // 0x007A78F0
extern D2HashedFileStrc gtUnitGfxHashedFile; // 0x007A8100
static int __stdcall GFX_LoadGfxNode(int* pValue, int nIndex, D2UnitStrc* pUnit); // 0x0046E740
static int GFX_LoadGfxNodeSetByte(D2UnitStrc* pUnit, int nIndex); // 0x0046EA50









// 0x0046DB90












// 0x0046DB90
static unsigned int GFX_HashName(const char* szName)
{
    D2_ASSERT(strlen(szName) < 8, 0x79);
    const unsigned int nHash = SStrHash(szName, 1, 0);
    unsigned int nBucket = (nHash >> 8) ^ nHash;
    nBucket = (nBucket >> 8) ^ nHash;
    nBucket = (nBucket >> 8) ^ nHash;
    return nBucket & 0x1FF;
}

// 0x0046DBF0
static void __fastcall GFX_GetBaseName(const char* szPath, char* szDest)
{
    const int nPathLength = strlen(szPath);
    if (szPath[nPathLength - 4] == 0x2E)
    {
        const char* pExt = szPath + nPathLength - 4;
        int nLength = 0;
        while (*pExt != 0x5C)
        {
            --pExt;
            ++nLength;
        }
        --nLength;
        strncpy(szDest, pExt + 1, nLength);
        szDest[nLength] = 0;
    }
}

// 0x0046DC40
D2HashedFileEntryStrc* __stdcall GFX_FindHashedEntry(D2HashedFileStrc* pTable, const char* szPath)
{
    char szName[0x104] = { 0 };
    GFX_GetBaseName(szPath, szName);
    _strlwr(szName);
    for (D2HashedFileEntryStrc* pEntry = pTable->pEntries[GFX_HashName(szName)]; pEntry; pEntry = pEntry->pNext)
    {
        if (*(unsigned int*)&szName[0] == pEntry->dwName[0] && *(unsigned int*)&szName[4] == pEntry->dwName[1])
        {
            return pEntry;
        }
    }
    return 0;
}

// 0x0046DCC0
static D2HashedFileEntryStrc* __stdcall GFX_LoadHashedEntry(D2HashedFileStrc* pTable, const char* szPath)
{
    char szName[0x104] = { 0 };
    char* pName = szName;
    GFX_GetBaseName(szPath, pName);
    _strlwr(pName);
    if (!GFX_FindHashedEntry(pTable, pName))
    {
        D2HashedFileEntryStrc* pEntry = (D2HashedFileEntryStrc*)FOG_Alloc(sizeof(D2HashedFileEntryStrc), ".\\ENGINE\\Gfx.cpp", 0xDC, 0);
        memset(pEntry, 0, sizeof(D2HashedFileEntryStrc));
        pEntry->nFlags |= 1;
        strcpy(pEntry->szName, szName);
        pEntry->pData = (unsigned char*)sub_00517079_LoadFile(D2Win_GetArchive(), szPath, (unsigned int*)&pEntry->nSize, ".\\ENGINE\\Gfx.cpp", 0xE0);
        if (!pEntry->pData)
        {
            return 0;
        }

        D2_ASSERT(pEntry->pData[2] <= 0x40, 0xEC);
        const unsigned int nBucket = GFX_HashName(szName);
        pEntry->pNext = pTable->pEntries[nBucket];
        pTable->pEntries[nBucket] = pEntry;
        gnCofMemoryUsed += pEntry->nSize + sizeof(D2HashedFileEntryStrc);
        return pEntry;
    }
    return 0;
}

// 0x0046DDF0
static void __stdcall GFX_LoadHashedFile(D2HashedFileStrc* pTable, const char* szFile)
{
    if (pTable->bLoaded)
    {
        return;
    }
    pTable->pData = (unsigned char*)ARCHIVE_AllocateBufferAndReadFile(D2Win_GetArchive(), szFile, &pTable->nSize, ".\\ENGINE\\Gfx.cpp", 267);
    D2_ASSERT(pTable->pData, 268);
    unsigned char* pCursor = pTable->pData;
    int nRemaining = pTable->nSize;
    gnCofMemoryUsed += nRemaining;
    while (nRemaining)
    {
        D2HashedFileEntryStrc* pEntry = (D2HashedFileEntryStrc*)pCursor;
        if (pEntry->nFlags)
        {
            pEntry->nFlags = 0;
        }
        D2_ASSERT(pEntry->nCheck <= 0x40, 294);
        pCursor += 0x18;
        pEntry->pData = pCursor;
        D2_ASSERT(strlen(pEntry->szName) < 8, 121);
        unsigned int nHash = SStrHash(pEntry->szName, 1, 0);
        unsigned int nBucket = nHash;
        for (int i = 0; i < 3; i++)
        {
            nBucket = (nBucket >> 8) ^ nHash;
        }
        nBucket &= 0x1FF;
        pEntry->pNext = pTable->pEntries[nBucket];
        pTable->pEntries[nBucket] = pEntry;
        pCursor += pEntry->nSize;
        nRemaining -= 0x18 + pEntry->nSize;
    }
    pTable->bLoaded = 1;
}

// 0x0046DEF0
static void GFX_SyncStateOverlay(D2UnitOverlayStrc* pOverlay, D2UnitGfxDataStrc* pGfx)
{
    for (D2UnitOverlayStrc* pOther = pGfx->pOverlays; pOther; pOther = pOther->pNext)
    {
        if (pOther->nType == 8 && pOther != pOverlay)
        {
            if (pOther->nState == pOverlay->nState)
            {
                pOverlay->nActive = pOther->nActive;
                pOverlay->nCurrent = pOther->nCurrent;
                return;
            }
            if (pOther->nActive)
            {
                pOverlay->nActive = 0;
                return;
            }
        }
    }
    pOverlay->nActive = 1;
    pOverlay->nCurrent = 0;
}

// 0x0046DF40
static void __stdcall GFX_RecalcStateOverlays(D2UnitGfxDataStrc* pOwner, D2UnitStrc* pUnit, D2UnitOverlayStrc* pNode)
{
    const int nStateId = pNode->nState;
    const int bHasState = STATES_CheckState(pUnit, nStateId);
    if (bHasState)
    {
        STATES_ToggleState(pUnit, nStateId, 0);
    }
    if (!STATES_CheckStateMaskAuraOnUnit(pUnit))
    {
        pNode->nCurrent = 0;
        if (bHasState)
        {
            STATES_ToggleState(pUnit, nStateId, 1);
        }
    }
    if (bHasState)
    {
        STATES_ToggleState(pUnit, nStateId, 1);
    }

    for (D2UnitOverlayStrc* pEntry = pOwner->pOverlays; pEntry; pEntry = pEntry->pNext)
    {
        if (pEntry->nState == nStateId && pEntry->nType == 8)
        {
            pEntry->nActive = 0;
            pEntry->nCurrent = -1;
        }
    }

    int nNext = 0;
    int nLowest = 0;
    for (D2UnitOverlayStrc* pEntry = pOwner->pOverlays; pEntry; pEntry = pEntry->pNext)
    {
        if (pEntry->nType == 8)
        {
            if ((!nNext || pEntry->nState < nNext) && pEntry->nState > nStateId)
            {
                nNext = pEntry->nState;
            }
            if (!nLowest || pEntry->nState < nLowest)
            {
                nLowest = pEntry->nState;
            }
        }
    }
    if (!nNext)
    {
        nNext = nLowest;
    }

    for (D2UnitOverlayStrc* pEntry = pOwner->pOverlays; pEntry; pEntry = pEntry->pNext)
    {
        if (pEntry->nState == nNext && pEntry->nType == 8)
        {
            pEntry->nActive = 1;
            pEntry->nCurrent = 0;
        }
    }
}

// 0x0046E040
static void __stdcall GFX_RemoveStateOverlay(D2UnitStrc* pUnit, D2UnitOverlayStrc* pOverlay)
{
    D2UnitGfxDataStrc* ptGfxInfo = CUNIT_GetGfxData(pUnit);
    D2_ASSERT(ptGfxInfo, 0x1BF);

    D2UnitOverlayStrc* pPrevious = 0;
    D2UnitOverlayStrc* pNode = ptGfxInfo->pOverlays;
AdvanceToNextNode:
    if (pNode && pNode != pOverlay)
    {
        pPrevious = pNode;
        pNode = pNode->pNext;
        goto AdvanceToNextNode;
    }

    if (!pNode)
    {
        return;
    }

    if (pNode->pResource)
    {
        DLIGHTMAP_ReleaseLight(pNode->pResource);
        pNode->pResource = 0;
    }

    if (pPrevious)
    {
        pPrevious->pNext = pNode->pNext;
    }
    else
    {
        ptGfxInfo->pOverlays = pNode->pNext;
    }

    if (pNode->nType == 8)
    {
        GFX_RecalcStateOverlays(ptGfxInfo, pUnit, pNode);
    }

    FOG_Free(pNode, ".\\ENGINE\\Gfx.cpp", 0x1E1, 0);
}

// 0x0046E100
int __fastcall GFX_HasOverlay(D2UnitStrc* pUnit, int nOverlay)
{
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    D2_ASSERT(pGfxData, 0x1EA);
    for (D2UnitOverlayStrc* pOverlay = pGfxData->pOverlays; pOverlay; pOverlay = pOverlay->pNext)
    {
        if (pOverlay->nOverlay == nOverlay)
        {
            return 1;
        }
    }
    return 0;
}

// 0x0046E150
void __fastcall SCMD_SetGfxNodeValue(D2UnitStrc* pUnit, int nId, int nValue)
{
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    D2_ASSERT(pGfxData, 510);

    for (D2UnitOverlayStrc* pNode = pGfxData->pOverlays; pNode; pNode = pNode->pNext)
    {
        if (pNode->nOverlay == nId)
        {
            D2_ASSERT(pNode->nType == 1, 517);
            pNode->nCurrent = nValue;
        }
    }
}

// 0x0046E1B0
void __fastcall GFX_DrawProgressiveStateOverlays(D2UnitStrc* pUnit, int nOverlay, int nX, int nY)
{
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    if (!pGfxData)
    {
        return;
    }
    D2UnitOverlayStrc* pOverlay = pGfxData->pOverlays;
    if (!pOverlay)
    {
        return;
    }
    for (int nPass = 0; nPass < 2; ++nPass)
    {
        for (; pOverlay; pOverlay = pOverlay->pNext)
        {
            int bDraw = 1;
            if (pOverlay->bFront && !nPass)
            {
                bDraw = 0;
            }
            if (!pOverlay->bFront && nPass)
            {
                bDraw = 0;
            }
            if (pOverlay->nType == 6 && !pOverlay->nCurrent)
            {
                bDraw = 0;
            }
            if (pOverlay->nType == 8 && !pOverlay->nActive)
            {
                bDraw = 0;
            }
            if (pOverlay->nOverlay == nOverlay && bDraw)
            {
                int nFrame = pOverlay->nFrame >> 8;
                int nId = pOverlay->nOverlay;
                if (nId < 0 || nId >= sgptDataTables->nOverlayTxtRecordCount)
                {
                    return;
                }
                D2OverlayTxt* pOverlayTxt = &sgptDataTables->pOverlayTxt[nId];
                if (!pOverlayTxt)
                {
                    return;
                }
                D2GfxDataStrc tContext;
                memset(&tContext, 0, sizeof(tContext));
                tContext.nOverlay = nOverlay;
                int nOut;
                if (!GFXUTIL_InitUnitCelContext(&tContext, 0, 0, UNITS_GetDirection(pUnit), nFrame, &nOut, 1, -1))
                {
                    return;
                }
                if (nFrame < pOverlay->nFrames >> 8)
                {
                    sub_004F6480(&tContext, pOverlay->nXOffset + nX, pOverlay->nYOffset + nY, -0x80, pOverlayTxt->nTrans, 0);
                }
            }
        }
    }
}

// 0x0046E300
void __stdcall GFX_DrawUnitOverlays(D2UnitStrc* pUnit, unsigned int nColor, int bFront, int nX, int nY, int bLift)
{
    D2UnitGfxDataStrc* pGfx = CUNIT_GetGfxData(pUnit);
    D2_ASSERT(pGfx, 625);

    const int bPerspective = D2GFX_CheckPerspective();
    D2UnitOverlayStrc* pOverlay = pGfx->pOverlays;
    if (!pOverlay)
    {
        return;
    }

    int nDrawX;
    int nDrawY;
    if (bPerspective && (!pUnit || pUnit->dwUnitType != UNIT_ITEM || UNITS_GetAnimOrSeqMode(pUnit) == 3))
    {
        SCALE_AdjustPerspectivePosition(UNITS_GetPrecisionX(pUnit), UNITS_GetPrecisionY(pUnit), 0, &nX, &nY);
        switch (UI_GetPanelSlideMode())
        {
        case 1:
            nX -= gnScreenWidth / 4;
            break;
        case 2:
            nX += gnScreenWidth / 4;
            break;
        }
        nDrawX = nX;
        nDrawY = nY + 16;
    }
    else
    {
        nDrawX = UNITS_GetClientCoordX(pUnit) - PLAYER_GetScreenOffsetX();
        nDrawY = UNITS_GetClientCoordY(pUnit) - PLAYER_GetScreenOffsetY();
        if (pUnit && pUnit->dwUnitType == UNIT_ITEM && nX != -1 && nY != -1)
        {
            nDrawX = nX;
            nDrawY = nY;
        }
    }

    nDrawX += PARTICLE_GetGfxOffsetX(pUnit);
    nDrawY += PARTICLE_GetGfxClientY(pUnit);
    nDrawY += PARTICLE_GetGfxClientZ(pUnit);
    if (bLift)
    {
        nDrawY -= 8;
    }

    do
    {
        int bDraw = 1;
        if (pOverlay->bFront && !bFront)
        {
            bDraw = 0;
        }
        if (!pOverlay->bFront && bFront)
        {
            bDraw = 0;
        }
        if (pOverlay->nType == 6 && !pOverlay->nCurrent)
        {
            bDraw = 0;
        }
        if (pOverlay->nType == 8 && !pOverlay->nActive)
        {
            bDraw = 0;
        }

        if (bDraw)
        {
            const int nFrame = pOverlay->nFrame >> 8;
            const int nOverlayId = pOverlay->nOverlay;
            D2OverlayTxt* pOverlayTxtRecord = 0;
            if (nOverlayId >= 0 && nOverlayId < sgptDataTables->nOverlayTxtRecordCount)
            {
                pOverlayTxtRecord = &sgptDataTables->pOverlayTxt[nOverlayId];
            }
            D2_ASSERT(pOverlayTxtRecord, 721);

            D2GfxDataStrc tCel;
            memset(&tCel, 0, sizeof(tCel));
            tCel.nOverlay = nOverlayId;
            if (!GFXUTIL_InitUnitCelContext(&tCel, 0, 0, UNITS_GetDirection(pUnit), nFrame, &nX, 1, -1))
            {
                return;
            }

            if (nFrame < pOverlay->nFrames >> 8)
            {
                if (pOverlayTxtRecord->nLocalBlood && GAME_GetColorFlag())
                {
                    DLIGHTMAP_GetLocalBloodPalette();
                }
                TEXTURE_CelDraw(&tCel, pOverlay->nXOffset + nDrawX, pOverlay->nYOffset + nDrawY, nColor, pOverlayTxtRecord->nTrans, 0);
            }
        }

        pOverlay = pOverlay->pNext;
    }
    while (pOverlay);
}

// 0x0046E570
int __fastcall GFX_GetNodeValue(D2UnitStrc* pUnit, int nMode)
{
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    if (pGfxData)
    {
        for (D2GfxListNodeStrc* pNode = pGfxData->pList; pNode; pNode = pNode->pNext)
        {
            if (pNode->nMode == nMode)
            {
                return pNode->pTarget->nValue;
            }
        }
    }
    return 0;
}

// 0x0046E610
static int GFX_RemoveGfxNode(D2UnitStrc* pUnit, D2HashedFileEntryStrc* pEntry)
{
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    D2_ASSERT(pGfxData, 0x3C8);

    D2GfxListNodeStrc* pPrev = 0;
    for (D2GfxListNodeStrc* pNode = pGfxData->pList; pNode; pNode = pNode->pNext)
    {
        if (pNode->pFileEntry == pEntry)
        {
            D2GfxListNodeStrc* pNext = pNode->pNext;
            FOG_Free(pNode, ".\\ENGINE\\Gfx.cpp", 0x3D0, 0);
            if (!pPrev)
            {
                pGfxData->pList = pNext;
            }
            else
            {
                pPrev->pNext = pNext;
            }
            return 1;
        }
        pPrev = pNode;
    }
    return 0;
}

// 0x0046E690
static int __stdcall GFX_FindGfxNode(int nId, D2GfxListNodeStrc** ppNode, int* pValue, D2UnitStrc* pUnit, int nMode)
{
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    D2_ASSERT(pGfxData, 0x3F0);

    if (nMode == -1)
    {
        nMode = GFX_GetConvertedUnitMode(pUnit);
    }

    for (D2GfxListNodeStrc* pNode = pGfxData->pList; pNode; pNode = pNode->pNext)
    {
        if (pNode->nMode == nMode)
        {
            if (pNode->nId == nId)
            {
                *ppNode = pNode;
                return 0;
            }

            *ppNode = 0;
            *pValue = GFX_GetNodeValue(pUnit, nMode);
            D2_ASSERT(GFX_RemoveGfxNode(pUnit, pNode->pFileEntry), 0x406);
            return 1;
        }
    }
    return 1;
}

// 0x0046E740
static int __stdcall GFX_LoadGfxNode(int* pValue, int nIndex, D2UnitStrc* pUnit)
{
    int nId = 0;
    char szPath[0x104] = { 0 };
    if (!GFXUTIL_IsPlayerMonsterOrObject(pUnit))
    {
        return 0;
    }

    D2UnitStrc* pOwner;
    D2InventoryStrc* pInventory;
    if (STATES_IsUnitShapeShiftedInl(pUnit) && STATES_CheckStateMaskOnUnit(pUnit, 0x25) && (pOwner = CUNIT_GetOwnerUnit(pUnit)) != 0)
    {
        pInventory = pOwner->pInventory;
    }
    else
    {
        pInventory = pUnit->pInventory;
    }

    D2Common_10885_COMPOSIT_unk(pUnit, szPath, &nId, 1, 1, pInventory, nIndex);
    if (!szPath[0])
    {
        return 0;
    }

    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    if (!pGfxData)
    {
        return 0;
    }

    if (GFX_FindGfxNode(nId, (D2GfxListNodeStrc**)&pValue, pValue, pUnit, nIndex))
    {
        D2GfxListNodeStrc* pNewNode = (D2GfxListNodeStrc*)FOG_Alloc(sizeof(D2GfxListNodeStrc), ".\\ENGINE\\Gfx.cpp", 0x434, 0);
        D2_ASSERT(pNewNode, 0x435);
        memset(pNewNode, 0, sizeof(D2GfxListNodeStrc));

        D2HashedFileStrc* pTable = !GFX_GetConvertedUnitType(pUnit) ? &gtUnitGfxHashedFile : &gtGlobalHashedFile;
        D2HashedFileEntryStrc* pEntry = GFX_FindHashedEntry(pTable, szPath);
        if (!pEntry)
        {
            pEntry = GFX_LoadHashedEntry(pTable, szPath);
            if (!pEntry)
            {
                return 0;
            }
        }

        pNewNode->nMode = nIndex;
        int& nNodeId = pNewNode->nId;
        nNodeId = nId;
        pNewNode->pFileEntry = pEntry;
        pNewNode->pNext = pGfxData->pList;
        pGfxData->pList = pNewNode;
    }

    return GFX_GetNodeValue(pUnit, nIndex);
}

// 0x0046E8D0
static int GFX_LoadMonsterGfx(D2UnitStrc* pUnit, int nIndex)
{
    int nUnitType;
    int nMode;
    int nClassId;

    int nTypeValue = 6;
    if (pUnit)
    {
        nTypeValue = pUnit->dwUnitType;
    }

    nUnitType = nTypeValue;
    const int nClassValue = !pUnit ? -1 : pUnit->dwClassId;
    nClassId = nClassValue;
    nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nUnitType, &nClassId, &nMode, ".\\ENGINE\\Gfx.cpp", 0x464);
    if (MONSTERUNIQUE_TestMonModeFlag(nClassId, nIndex))
    {
        if (GFXUTIL_GetGfxEntryByte(pUnit, nIndex))
        {
            return 0;
        }
        return GFX_LoadGfxNodeSetByte(pUnit, nIndex);
    }
    D2_ASSERT(0, 0x486);
    return 0;
}

// 0x0046E980
static int GFX_LoadObjectGfx(D2UnitStrc* pUnit, int nIndex)
{
    int nValue;
    int nUnitType;
    int nMode;
    int nClassId;

    int nTypeValue = 6;
    if (pUnit)
    {
        nTypeValue = pUnit->dwUnitType;
    }

    nUnitType = nTypeValue;
    const int nClassValue = !pUnit ? -1 : pUnit->dwClassId;
    nClassId = nClassValue;
    nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nUnitType, &nClassId, &nMode, ".\\ENGINE\\Gfx.cpp", 0x4BE);
    D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(nClassId);
    D2_ASSERT(pObjectsTxtRecord, 0x4C2);
    if (pObjectsTxtRecord->nMode[nIndex] == 1)
    {
        if (GFXUTIL_GetGfxEntryByte(pUnit, nIndex))
        {
            return 0;
        }
        D2_ASSERT(GFX_LoadGfxNode(&nValue, nIndex, pUnit), 0x4D4);
        GFXUTIL_SetGfxEntryByte(pUnit, nIndex, 1);
        return 1;
    }
    D2_ASSERT(0, 0x4DC);
    return 0;
}

// 0x0046EA50
static inline int GFX_LoadGfxNodeSetByte(D2UnitStrc* pUnit, int nIndex)
{
    int nValue;
    if (!GFX_LoadGfxNode(&nValue, nIndex, pUnit))
    {
        return 0;
    }
    GFXUTIL_SetGfxEntryByte(pUnit, nIndex, 1);
    return 1;
}

// 0x0046EA80
static inline void GFX_ResetGfxBytes20(D2UnitStrc* pUnit)
{
    for (unsigned int i = 0; i < 20; ++i)
    {
        GFXUTIL_SetGfxEntryByte(pUnit, i, 0);
    }
}

// 0x0046EAA0
static inline void GFX_ResetGfxBytes16(D2UnitStrc* pUnit)
{
    for (int i = 0; i < 16; ++i)
    {
        GFXUTIL_SetGfxEntryByte(pUnit, i, 0);
    }
}

// 0x0046EAC0
static void __stdcall GFX_ResetGfxIndex(D2UnitStrc* pUnit, int nIndex)
{
    D2_ASSERT(nIndex < GFX_INDEX_COUNT, 0x65F);
    for (int i = 0; i < GFX_INDEX_COUNT; ++i)
    {
        GFXUTIL_SetGfxEntryByte(pUnit, i, 0);
    }
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    D2_ASSERT(pGfxData, 0x668);
    D2GfxListNodeStrc* pNode = pGfxData->pList;
    while (pNode)
    {
        D2GfxListNodeStrc* pNext = pNode->pNext;
        FOG_Free(pNode, ".\\ENGINE\\Gfx.cpp", 0x66D, 0);
        pNode = pNext;
    }
    pGfxData->pList = 0;
}

// 0x0046EB50
static inline void GFX_ResetGfxBytes8(D2UnitStrc* pUnit)
{
    for (int i = 0; i < 8; ++i)
    {
        GFXUTIL_SetGfxEntryByte(pUnit, i, 0);
    }
}

// 0x0046EB70
static void GFX_FreeOverlays(D2UnitGfxDataStrc* pGfxData)
{
    D2UnitOverlayStrc* pOverlay = pGfxData->pOverlays;
    while (pOverlay)
    {
        D2UnitOverlayStrc* pNext = pOverlay->pNext;
        if (pOverlay->pResource)
        {
            DLIGHTMAP_ReleaseLight(pOverlay->pResource);
        }
        FOG_Free(pOverlay, ".\\ENGINE\\Gfx.cpp", 0x690, 0);
        pOverlay = pNext;
    }
}

// 0x0046EBB0
D2UnitGfxDataStrc* __cdecl GFX_AllocGfxData()
{
    D2UnitGfxDataStrc* pGfxData = (D2UnitGfxDataStrc*)FOG_Alloc(sizeof(D2UnitGfxDataStrc), ".\\ENGINE\\Gfx.cpp", 0x804, 0);
    D2_ASSERT(pGfxData, 0x805);
    memset(pGfxData, 0, sizeof(D2UnitGfxDataStrc));
    pGfxData->nBasePalShift = 2;
    pGfxData->nPalShift = 2;
    return pGfxData;
}

// 0x0046EC10
void __fastcall GFX_FreeGfxData(D2UnitStrc* pUnit)
{
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    D2_ASSERT(pGfxData, 0x814);
    D2GfxListNodeStrc* pNode = pGfxData->pList;
    while (pNode)
    {
        D2GfxListNodeStrc* pNext = pNode->pNext;
        FOG_Free(pNode, ".\\ENGINE\\Gfx.cpp", 0x81A, 0);
        pNode = pNext;
    }
    GFX_FreeOverlays(pGfxData);
    FOG_Free(pGfxData, ".\\ENGINE\\Gfx.cpp", 0x820, 0);
}

// 0x0046EC80
void __fastcall GFX_FreeGfxNodes(D2UnitStrc* pUnit)
{
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    D2_ASSERT(pGfxData, 0x82A);
    D2GfxListNodeStrc* pNode = pGfxData->pList;
    while (pNode)
    {
        D2GfxListNodeStrc* pNext = pNode->pNext;
        FOG_Free(pNode, ".\\ENGINE\\Gfx.cpp", 0x830, 0);
        pNode = pNext;
    }
    pGfxData->pList = 0;
}

// 0x0046ECE0
void __fastcall GFX_PruneGfxNodes(D2UnitStrc* pUnit)
{
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    D2_ASSERT(pGfxData, 0x83D);
    D2GfxListNodeStrc* pPrev = 0;
    D2GfxListNodeStrc* pNode = pGfxData->pList;
    while (pNode)
    {
        D2GfxListNodeStrc* pNext = pNode->pNext;
        if (pNode->nMode && pNode->nMode != GFX_MODE_KEEP)
        {
            FOG_Free(pNode, ".\\ENGINE\\Gfx.cpp", 0x847, 0);
            if (!pPrev)
            {
                pGfxData->pList = pNext;
            }
            else
            {
                pPrev->pNext = pNext;
            }
        }
        else
        {
            pPrev = pNode;
        }
        pNode = pNext;
    }
}

// 0x0046ED50
static unsigned char GFX_GetHealthBarColor(D2UnitStrc* pUnit)
{
    if (!gbHealthBarColorsInit)
    {
        gabHealthBarColors[0] = PALETTE_FindPaletteIndex(0, 0xC0, 0);
        gabHealthBarColors[1] = PALETTE_FindPaletteIndex(0xE0, 0xE0, 0);
        gabHealthBarColors[2] = PALETTE_FindPaletteIndex(0xE0, 0, 0);
        gabHealthBarColors[3] = PALETTE_FindPaletteIndex(0, 0, 0xC0);
        gbHealthBarColorsInit = 1;
    }
    int nType;
    int nClass;
    int nMode;
    int nTypeValue = UNIT_INVALID;
    if (pUnit)
    {
        nTypeValue = pUnit->dwUnitType;
    }
    nType = nTypeValue;
    const int nClassValue = !pUnit ? -1 : pUnit->dwClassId;
    nClass = nClassValue;
    nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nMode, ".\\ENGINE\\Gfx.cpp", 0x991);
    if (nType != UNIT_MONSTER)
    {
        return gabHealthBarColors[0];
    }
    D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecordInl(nClass);
    if (pMonStatsTxtRecord->nMonStatsFlags[MONSTATSFLAGINDEX_INTERACT >> 3] & gdwBitMasks[MONSTATSFLAGINDEX_INTERACT & 7])
    {
        return gabHealthBarColors[3];
    }
    int nMaxLife = STATLIST_GetMaxLifeFromUnit(pUnit);
    if (!nMaxLife)
    {
        return gabHealthBarColors[0];
    }
    int nPercent = 100 * STATLIST_UnitGetStatValue(pUnit, STAT_HITPOINTS, 0) / nMaxLife;
    if (nPercent < 33)
    {
        return gabHealthBarColors[2];
    }
    if (nPercent < 66)
    {
        return gabHealthBarColors[1];
    }
    return gabHealthBarColors[0];
}

// 0x0046EE80
int __fastcall GFX_DrawItemCel(D2UnitStrc* pItem, int nX, int nY)
{
    const int nType = pItem ? pItem->dwUnitType : UNIT_INVALID;
    if (nType != 4)
    {
        return 0;
    }
    int nSize = 0;
    if (ITEMS_GetItemType(pItem) == ITEMTYPE_GOLD)
    {
        unsigned int nGold = STATLIST_UnitGetStatValue(pItem, STAT_GOLD, 0);
        if (nGold >= 0x64)
        {
            if (nGold < 0x1F4)
            {
                nSize = 1;
            }
            else
            {
                nSize = nGold < 0x1388 ? 2 : 3;
            }
        }
    }
    D2GfxDataStrc tContext;
    memset(&tContext, 0, sizeof(tContext));
    int nOut;
    const int bReady = GFXUTIL_InitUnitCelContext(&tContext, pItem, 0, nSize, 0, &nOut, 1, -1)
        && D2CMPSpriteValidate(&tContext, 0, 1)
        && GFXUTIL_IsCelOnScreen(tContext.pCel, nX, nY + CelGetHeight(tContext.pCel), 0);
    if (!bReady)
    {
        return 0;
    }
    unsigned char nShift;
    const int nPalette = ITEMS_GetColor(0, pItem, &nShift, 1);
    int nDrawMode = 5;
    if (ITEMS_CheckItemFlag(pItem, 0x400000, 0xAC2, ".\\ENGINE\\Gfx.cpp"))
    {
        nDrawMode = 1;
    }
    sub_004F6480(&tContext, nX, nY + CelGetHeight(tContext.pCel), -1, nDrawMode, nPalette);
    GFX_DrawUnitOverlays(pItem, 0xFF, 0, nX + ((unsigned int)CelGetWidth(tContext.pCel) >> 1), nY + ((unsigned int)CelGetHeight(tContext.pCel) >> 1), 0);
    return 1;
}

// 0x0046EFD0
void __fastcall AUTOMAP_DrawFramedBox(int nX, int nY, int nWidth, int nHeight, int nArg5, int nArg6)
{
    D2GFX_DrawBox(nX, nY, nX + nWidth, nY + nHeight, nArg5, nArg6);
}

// 0x0046F000
void __fastcall GFX_ResetGfx(D2UnitStrc* pUnit)
{
    for (int i = 0; i < GFX_INDEX_COUNT; ++i)
    {
        GFX_ResetGfxIndex(pUnit, i);
    }
}

// 0x0046F020
void __fastcall GFX_FillGfxEntries(D2UnitStrc* pUnit, unsigned char nValue)
{
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    D2_ASSERT(pGfxData, 0xBBA);
    for (int i = 0; i < GFX_ENTRY_COUNT; ++i)
    {
        pGfxData->aEntries[i][0] = nValue;
    }
}

// 0x0046F060
D2GfxMotionStrc* __fastcall GFX_GetGfxMotion(D2UnitStrc* pUnit)
{
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    if (pGfxData)
        return pGfxData->pMotion;
    return 0;
}

// 0x0046F070
void __fastcall GFX_SetGfxMotionFlag(D2UnitStrc* pUnit, D2GfxMotionStrc* pMotion)
{
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    if (pGfxData)
    {
        pGfxData->pMotion = pMotion;
    }
}

// 0x0046F090
static int GFX_IsNotMonsterOrNoFlag2(D2UnitStrc* pUnit)
{
    if (!sub_M449_IsUnitTypeInl(pUnit, 1))
    {
        return 1;
    }

    const int nClassId = pUnit->dwClassId;
    return !MONSTERREGION_CheckMonStats2Flag(nClassId, 2);
}

inline D2OverlayTxt* DATATBLS_GetOverlayTxtRecordInline(int nOverlay)
{
    if (nOverlay >= 0 && nOverlay < sgptDataTables->nOverlayTxtRecordCount)
    {
        return &sgptDataTables->pOverlayTxt[nOverlay];
    }
    return 0;
}

// 0x0046F0C0
void __fastcall AUTOMAP_RemoveUnitOverlay(D2UnitStrc* pUnit, int nArg, int nValue)
{
    if (!pUnit)
    {
        return;
    }
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    if (!pGfxData)
    {
        return;
    }
    D2_ASSERT(DATATBLS_GetOverlayTxtRecordInline(nValue), 0xCA9);
    D2UnitOverlayStrc* pOverlay = pGfxData->pOverlays;
    while (pOverlay)
    {
        D2UnitOverlayStrc* pNext = pOverlay->pNext;
        if (pOverlay->nOverlay == nValue)
        {
            GFX_RemoveStateOverlay(pUnit, pOverlay);
            return;
        }
        const int nType = pOverlay->nType;
        if ((nType == 4 || nType == 9) && (pOverlay->nCurrent == nValue || pOverlay->nNextOverlay == nValue))
        {
            GFX_RemoveStateOverlay(pUnit, pOverlay);
            return;
        }
        pOverlay = pNext;
    }
}

// 0x0046F170
void __fastcall GFX_RemoveOverlays(D2UnitStrc* pUnit)
{
    D2UnitGfxDataStrc* ptGfxInfo = CUNIT_GetGfxData(pUnit);
    D2_ASSERT(ptGfxInfo, 0xCCF);
    D2UnitOverlayStrc* pOverlay = ptGfxInfo->pOverlays;
    while (pOverlay)
    {
        D2UnitOverlayStrc* pNext = pOverlay->pNext;
        GFX_RemoveStateOverlay(pUnit, pOverlay);
        pOverlay = pNext;
    }
}

// 0x0046F1C0
void __fastcall GFX_SetGfxBasePalShift(D2UnitGfxDataStrc* pGfxData, int nValue)
{
    D2_ASSERT(pGfxData, 0xCE4);
    pGfxData->nBasePalShift = nValue;
}

// 0x0046F1F0
int __fastcall GFX_GetGfxBasePalShift(D2UnitGfxDataStrc* pGfxData)
{
    D2_ASSERT(pGfxData, 0xCF1);
    return pGfxData->nBasePalShift;
}

// 0x0046F220
void __fastcall GFX_SetGfxPalShift(D2UnitGfxDataStrc* pGfxData, int nValue)
{
    D2_ASSERT(pGfxData, 0xCFD);
    pGfxData->nPalShift = nValue;
}

// 0x0046F250
int __fastcall GFX_GetGfxPalShift(D2UnitGfxDataStrc* pGfxData)
{
    D2_ASSERT(pGfxData, 0xD0A);
    return pGfxData->nPalShift;
}

// 0x0046F280
void __fastcall GFX_ClearGfxBytes(D2UnitStrc* pUnit, int nIndex)
{
    if (nIndex >= GFX_INDEX_COUNT)
    {
        return;
    }
    switch (GFX_GetConvertedUnitType(pUnit))
    {
    case 0:
        GFX_ResetGfxBytes20(pUnit);
        break;
    case 1:
        GFX_ResetGfxBytes16(pUnit);
        break;
    case 2:
        GFX_ResetGfxBytes8(pUnit);
        break;
    default:
        D2_ASSERT(0, 0xD3E);
        break;
    }
}

// 0x0046F310
void __fastcall GFX_LoadGlobalHashedFile(unsigned char nIndex)
{
    char szPath[0x104];
    wsprintfA(szPath, gszPathFormat, gszDataGlobal, gaszHashedFileNames[nIndex]);
    GFX_LoadHashedFile(&gtGlobalHashedFile, szPath);
}

// 0x0046F360
void __cdecl sub_0046F360_Empty()
{
}

// 0x0046F370
static void GFX_FreeHashedEntries(D2HashedFileStrc* pTable)
{
    for (int i = 0; i < 0x200; ++i)
    {
        D2HashedFileEntryStrc* pEntry = pTable->pEntries[i];
        while (pEntry)
        {
            D2HashedFileEntryStrc* pNext = pEntry->pNext;
            if (pEntry->nFlags & 1)
            {
                unsigned char* pData = pEntry->pData;
                gnCofMemoryUsed -= pEntry->nSize + sizeof(D2HashedFileEntryStrc);
                FOG_Free(pData, ".\\ENGINE\\Gfx.cpp", 0xE3C, 0);
                FOG_Free(pEntry, ".\\ENGINE\\Gfx.cpp", 0xE3D, 0);
            }
            pEntry = pNext;
        }
    }
}

// 0x0046F3F0
inline void __cdecl GFX_FreeGlobalHashedFile()
{
    GFX_FreeHashedEntries(&gtUnitGfxHashedFile);
    gnCofMemoryUsed -= gtUnitGfxHashedFile.nSize;
    if (gtUnitGfxHashedFile.pData)
    {
        FOG_Free(gtUnitGfxHashedFile.pData, ".\\ENGINE\\Gfx.cpp", 0xE50, 0);
    }
    memset(&gtUnitGfxHashedFile, 0, sizeof(gtUnitGfxHashedFile));
}

// 0x0046F440
inline void __cdecl GFX_FreeActHashedFile()
{
    GFX_FreeHashedEntries(&gtGlobalHashedFile);
    gnCofMemoryUsed -= gtGlobalHashedFile.nSize;
    if (gtGlobalHashedFile.pData)
    {
        FOG_Free(gtGlobalHashedFile.pData, ".\\ENGINE\\Gfx.cpp", 0xE61, 0);
    }
    memset(&gtGlobalHashedFile, 0, sizeof(gtGlobalHashedFile));
}

// 0x0046F490
static void __stdcall GFX_BuildMonsterCofPath(int nMode, char* szPath, unsigned int* pCode, int nMonsterId)
{
    if (!((nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount) ? &sgptDataTables->pMonStatsTxt[nMonsterId] : 0))
    {
        return;
    }

    D2MonStats2Txt* pMonStats2TxtRecord = DATATBLS_GetMonStats2TxtRecordInl(((nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount) ? &sgptDataTables->pMonStatsTxt[nMonsterId] : 0)->wMonStatsEx);
    if (!pMonStats2TxtRecord)
    {
        return;
    }

    unsigned int dwMonCode = ((nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount) ? &sgptDataTables->pMonStatsTxt[nMonsterId] : 0)->dwCode;
    D2MonModeTxt* pModeTxtRecord = DATATBLS_GetMonModeTxtRecord(nMode, 1);
    D2_ASSERT(pModeTxtRecord, 0xE86);

    unsigned int dwToken = pModeTxtRecord->dwToken;
    if (nMode && nMode != 0xC)
    {
        *pCode = pMonStats2TxtRecord->dwBaseW;
    }
    else if (pMonStats2TxtRecord->nFlags[2] & gdwBitMasks[0])
    {
        *pCode = pMonStats2TxtRecord->dwBaseW;
    }
    else
    {
        *pCode = 0x20687468;
    }

    for (unsigned int i = 0; i < gnCofModeCodeCount; ++i)
    {
        if (nMode == gaCofModeCodes[i].nMode)
        {
            dwToken = gaCofModeCodes[i].dwCode;
        }
    }

    char szToken[4];
    char szWeapon[4];
    char szMonster[4];
    const unsigned char* pCodeBytes = (const unsigned char*)pCode;
    const unsigned char* pMonBytes = (const unsigned char*)&dwMonCode;
    szWeapon[0] = pCodeBytes[0] == 0x20 ? 0 : pCodeBytes[0];
    szWeapon[1] = pCodeBytes[1] == 0x20 ? 0 : pCodeBytes[1];
    szWeapon[2] = pCodeBytes[2] == 0x20 ? 0 : pCodeBytes[2];
    szWeapon[3] = 0;
    szMonster[0] = pMonBytes[0] == 0x20 ? 0 : pMonBytes[0];
    szMonster[1] = pMonBytes[1] == 0x20 ? 0 : pMonBytes[1];
    szMonster[2] = pMonBytes[2] == 0x20 ? 0 : pMonBytes[2];
    szMonster[3] = 0;
    szToken[0] = (unsigned char)dwToken == 0x20 ? 0 : (unsigned char)dwToken;
    szToken[1] = (unsigned char)(dwToken >> 8) == 0x20 ? 0 : (unsigned char)(dwToken >> 8);
    szToken[2] = (unsigned char)(dwToken >> 16) == 0x20 ? 0 : (unsigned char)(dwToken >> 16);
    szToken[3] = 0;
    wsprintfA(szPath, "%s\\%s\\COF\\%s%s%s.COF", gszMonstersDir, szMonster, szMonster, szToken, szWeapon);
}


static D2HashedFileEntryStrc* __stdcall GFX_LoadHashedEntry(D2HashedFileStrc* pTable, const char* szPath);


// 0x0046F650
static void __stdcall GFX_LoadMonsterCof(D2MonStatsTxt* pMonStatsTxtRecord, int nMode, int bLoadNow, D2MonCofInfoStrc* pInfo)
{
    char szPath[0x104] = { 0 };
    unsigned int dwCode;
    GFX_BuildMonsterCofPath(nMode, szPath, &dwCode, pInfo->nMonsterId);

    D2HashedFileEntryStrc* pEntry = GFX_FindHashedEntry(&gtGlobalHashedFile, szPath);
    if (!pEntry)
    {
        pEntry = GFX_LoadHashedEntry(&gtGlobalHashedFile, szPath);
        D2_ASSERT(pEntry, 0xEC3);
    }

    unsigned char* pData = pEntry->pData;
    D2_ASSERT(pData, 0xEC9);
    D2GfxLayerHeaderStrc* pHeader = sub_004DB040_GetLayerHeader(pData);
    D2_ASSERT(pHeader, 0xECB);
    unsigned char* pOrder = GFXUTIL_GetLayerOrder(pData, 0, 0);
    D2_ASSERT(pOrder, 0xED0);

    for (int i = 0; i < pHeader->nLayers; ++i)
    {
        const int nLayer = pOrder[i];
        D2_ASSERT(nLayer < 0x10, 0xED7);
        if (pInfo->nCount)
        {
            for (unsigned int j = 0; j < pInfo->nCount; ++j)
            {
                D2GfxDataStrc tContext;
                memset(&tContext, 0, sizeof(tContext));
                if (GFXUTIL_InitMonsterCelContext(&tContext, 0, 0, nLayer, nMode, dwCode, pEntry, pInfo, pMonStatsTxtRecord, j))
                {
                    if (bLoadNow)
                    {
                        if (!D2CMPSpriteValidate(&tContext, 1, 1))
                        {
                            tContext.nArg34 = 0;
                            D2CMPSpriteRequest(&tContext);
                        }
                    }
                    else
                    {
                        D2CMPSpriteValidate(&tContext, 0, 0);
                    }
                }
            }
        }
        else
        {
            D2GfxDataStrc tContext;
            memset(&tContext, 0, sizeof(tContext));
            if (GFXUTIL_InitMonsterCelContext(&tContext, 0, 0, nLayer, nMode, dwCode, pEntry, pInfo, pMonStatsTxtRecord, 0))
            {
                if (bLoadNow)
                {
                    if (!D2CMPSpriteValidate(&tContext, 1, 1))
                    {
                        tContext.nArg34 = 0;
                        D2CMPSpriteRequest(&tContext);
                    }
                }
                else
                {
                    D2CMPSpriteValidate(&tContext, 0, 0);
                }
            }
        }
    }
}

// 0x0046F870
void __fastcall GFX_LoadMonsterCofs(int nMonsterId, int bLoadNow)
{
    D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecordInl(nMonsterId);
    if (!pMonStatsTxtRecord)
    {
        return;
    }

    D2MonStats2Txt* pMonStats2TxtRecord = DATATBLS_GetMonStats2TxtRecordInl(DATATBLS_GetMonStatsTxtRecordInl(nMonsterId)->wMonStatsEx);
    if (!pMonStats2TxtRecord)
    {
        return;
    }

    for (int i = 0; i < gnCofModeCount; ++i)
    {
        const int nMode = gaCofModes[i];
        if (pMonStats2TxtRecord->nModeFlags[nMode >> 3] & gdwBitMasks[nMode & 7])
        {
            D2MonCofInfoStrc tInfo;
            memset(&tInfo, 0, sizeof(tInfo));
            tInfo.nMonsterId = nMonsterId;
            GFX_LoadMonsterCof(pMonStatsTxtRecord, nMode, bLoadNow, &tInfo);
        }
    }
}

// 0x0046F950
void __fastcall GFX_RequeuePlayerMode(D2UnitStrc* pUnit)
{
    if (!CUNIT_IsDeadOrDying(pUnit) && pUnit && pUnit->dwUnitType == UNIT_PLAYER)
        PLAYER_ApplyUnitCommand(7, pUnit, 0, 1);
}

// 0x0046F9B0
void __cdecl sub_0046F9B0_Empty()
{
}

// 0x0046F9C0
void __cdecl sub_0046F9C0_Empty()
{
}

// 0x0046F9D0
D2MonGfxCacheStrc* __fastcall GFX_GetMonGfxCache(int nMonsterId)
{
    return &gpPoolBlock[nMonsterId];
}

static inline D2MonStats2Txt* CLIENT_GetMonStats2TxtRecord(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        const int nMonStatsEx = sgptDataTables->pMonStatsTxt[nMonsterId].wMonStatsEx;
        if (nMonStatsEx >= 0 && nMonStatsEx < sgptDataTables->nMonStats2TxtRecordCount)
        {
            return &sgptDataTables->pMonStats2Txt[nMonStatsEx];
        }
    }
    return 0;
}

int __fastcall MONSTERUNIQUE_TestMonModeFlag(int nMonsterId, int nMode)
{
    D2MonStats2Txt* pMonStats2TxtRecord = CLIENT_GetMonStats2TxtRecord(nMonsterId);
    if (!pMonStats2TxtRecord)
    {
        return 0;
    }
    return pMonStats2TxtRecord->nModeFlags[nMode >> 3] & gdwBitMasks[nMode & 7];
}

// 0x0046F9E0
static void GFX_LoadMonsterModeGfx(D2UnitStrc* pUnit, int nIndex)
{
    int nUnitType;
    int nClassId;
    int nMode;

    int nTypeValue = 6;
    if (pUnit)
    {
        nTypeValue = pUnit->dwUnitType;
    }

    nUnitType = nTypeValue;
    const int nClassValue = !pUnit ? -1 : pUnit->dwClassId;
    nClassId = nClassValue;
    nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nUnitType, &nClassId, &nMode, ".\\ENGINE\\Gfx.cpp", 0x498);
    const int nConvertedMode = nMode;
    if (nIndex == 0xE)
    {
        nIndex = nConvertedMode;
    }

    if (!MONSTERUNIQUE_TestMonModeFlag(nClassId, nIndex))
    {
        return;
    }

    if (nIndex == 0xC)
    {
        GFX_FreeGfxNodes(pUnit);
        GFX_FillGfxEntries(pUnit, 0);
        GFX_LoadMonsterGfx(pUnit, nIndex);
        return;
    }

    if (nIndex == 0xE)
    {
        nIndex = nConvertedMode;
    }
    GFX_LoadMonsterGfx(pUnit, nIndex);
}

void __fastcall GFX_LoadMonsterCofs(int nMonsterId, int bLoadNow);


// 0x0046FA80
void* __fastcall GFX_LoadUnitGfxNode(D2UnitStrc* pUnit, int nWeaponClassId, int nIndex)
{
    int nClassId;
    int nUnitType;
    int nMode;

    int nTypeValue = 6;
    if (pUnit)
    {
        nTypeValue = pUnit->dwUnitType;
    }

    nUnitType = nTypeValue;
    const int nClassValue = !pUnit ? -1 : pUnit->dwClassId;
    nClassId = nClassValue;
    nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nUnitType, &nClassId, &nMode, ".\\ENGINE\\Gfx.cpp", 0x502);
    if (nIndex == -1)
    {
        nIndex = nMode;
    }

    if (nUnitType == 1)
    {
        GFX_LoadMonsterModeGfx(pUnit, nIndex);
        return GFXUTIL_FindGfxListNode(pUnit, nWeaponClassId, nIndex);
    }

    if (nUnitType == UNIT_PLAYER)
    {
        GFX_LoadGfxNodeSetByte(pUnit, nIndex);
        return GFXUTIL_FindGfxListNode(pUnit, nWeaponClassId, -1);
    }

    if (nUnitType == 2)
    {
        GFX_LoadObjectGfx(pUnit, nIndex);
        return GFXUTIL_FindGfxListNode(pUnit, nWeaponClassId, -1);
    }

    return 0;
}

struct D2InventoryStrc;

struct D2UnitStrc;





// 0x0046FB60
static int __stdcall GFX_LoadUnitLayers(int bAsync, int nMode, D2UnitStrc* pUnit)
{
    int nResult = 1;
    D2InventoryStrc* pInventory;
    D2UnitStrc* pOwner;
    if (IsShapeShifted(pUnit) && STATES_CheckStateMaskOnUnit(pUnit, 0x25) && (pOwner = CUNIT_GetOwnerUnit(pUnit)) != 0)
    {
        pInventory = pOwner->pInventory;
    }
    else
    {
        pInventory = pUnit->pInventory;
    }
    int nWeaponClass;
    const int nToken = COMPOSIT_GetWeaponClassId(pUnit, pInventory, &nWeaponClass, nMode, 0);
    void* pGfxNode = GFXUTIL_FindGfxListNode(pUnit, nToken, nMode);
    if (!pGfxNode)
    {
        pGfxNode = GFX_LoadUnitGfxNode(pUnit, nToken, nMode);
    }
    if (!pGfxNode)
    {
        char szBuffer[256];
        const int nClassArg = pUnit->dwClassId;
        const int nTypeArg = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
        sprintf(szBuffer, gszAsyncLoadFailed, bAsync, nTypeArg, nClassArg, nMode, nWeaponClass, nToken);
        return 0;
    }

    D2GfxLayerStrc* pLayer = GetNodeLayer(pUnit, nMode);
    if (!pLayer)
    {
        return 0;
    }

    D2GfxLayerHeaderStrc* pHeader = sub_004DB040_GetLayerHeader(pLayer);
    D2_ASSERT(pHeader, 0x6C3);
    int nA;
    const int nArg = pHeader->nArg;
    nA = 0;
    int nDirection = UNITS_GetDirection(pUnit);
    int nType = pUnit->dwUnitType;
    int nClass = pUnit->dwClassId;
    int nAnimMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nAnimMode, ".\\ENGINE\\Gfx.cpp", 0x6CD);
    int nB;
    GFXUTIL_GetLayerInfo(pUnit, nType, nClass, nMode, &nDirection, &nA, &nB, nArg, 0);
    unsigned char* pOrder = GFXUTIL_GetLayerOrder(pLayer, nA, 0);
    D2_ASSERT(pOrder, 0x6D6);
    for (int i = 0; i < pHeader->nLayers; ++i)
    {
        const int nLayer = pOrder[i];
        D2_ASSERT(nLayer < 0x10, 0x6DD);
        D2GfxDataStrc tContext;
        memset(&tContext, 0, sizeof(tContext));
        int nItemId;
        if (GFXUTIL_InitUnitCelContext(&tContext, pUnit, 0, UNITS_GetDirection(pUnit), 0, &nItemId, nLayer, nMode))
        {
            if (!D2CMPSpriteValidate(&tContext, bAsync, bAsync))
            {
                tContext.nArg34 = 0;
                if (!D2CMPSpriteRequest(&tContext))
                {
                    return -1;
                }
                if (!(tContext.dwFlags & 4))
                {
                    nResult = 0;
                }
            }
        }
    }
    return nResult;
}

// 0x0046FDA0
static void __stdcall GFX_PreloadMonsterMode(int bAsync, D2UnitStrc* pUnit, int nMode)
{
    int nAnimMode;
    int nType;
    int nClass;

    int nTypeValue = 6;
    if (pUnit)
    {
        nTypeValue = pUnit->dwUnitType;
    }

    nType = nTypeValue;
    const int nClassValue = !pUnit ? -1 : pUnit->dwClassId;
    nClass = nClassValue;
    nAnimMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nAnimMode, ".\\ENGINE\\Gfx.cpp", 0x70A);
    if (nClass >= sgptDataTables->nMonStatsTxtRecordCount || gpPoolBlock[nClass].nModeFlags[nMode])
    {
        return;
    }
    if (!gpPoolBlock[nClass].aPending[nMode])
    {
        if (GFX_LoadUnitLayers(bAsync, nMode, pUnit) != 1)
        {
            gpPoolBlock[nClass].aPending[nMode] = 0;
            gpPoolBlock[nClass].nModeFlags[nMode] = 0;
        }
        else
        {
            gpPoolBlock[nClass].aPending[nMode] = 1;
        }
    }
    else if (!D2CMPSpriteFindAsynchSiblings(nType, nMode, nClass))
    {
        gpPoolBlock[nClass].nModeFlags[nMode] = 1;
    }
}

// 0x0046FEB0
static void __stdcall GFX_PreloadMonsterModes(int bAsync, D2UnitStrc* pUnit)
{
    const int nId = GFX_GetConvertedClassId(pUnit);
    if (nId < 0 || nId >= sgptDataTables->nMonStatsTxtRecordCount)
    {
        return;
    }
    const int nIndex = sgptDataTables->pMonStatsTxt[nId].wMonStatsEx;
    if (nIndex < 0 || nIndex >= sgptDataTables->nMonStats2TxtRecordCount)
    {
        return;
    }
    D2MonStats2Txt* pMonStats2 = &sgptDataTables->pMonStats2Txt[nIndex];
    if (!pMonStats2)
    {
        return;
    }
    for (unsigned int i = 0; i < gnCofModeCount; ++i)
    {
        const unsigned int nMode = gaCofModes[i];
        if (pMonStats2->nModeFlags[nMode >> 3] & gdwBitMasks[nMode & 7])
        {
            GFX_PreloadMonsterMode(bAsync, pUnit, nMode);
        }
    }
}

// 0x0046FF50
static void __stdcall GFX_PreloadPlayerMode(int bAsync, D2UnitStrc* pUnit, int nMode)
{
    int nAnimMode;
    int nType;
    int nClass;

    int nTypeValue = 6;
    if (pUnit)
    {
        nTypeValue = pUnit->dwUnitType;
    }

    nType = nTypeValue;
    const int nClassValue = !pUnit ? -1 : pUnit->dwClassId;
    nClass = nClassValue;
    nAnimMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nAnimMode, ".\\ENGINE\\Gfx.cpp", 0x751);
    if (gaPlayerGfxCache[nClass].nModeFlags[nMode])
    {
        return;
    }
    if (!gaPlayerGfxCache[nClass].aPending[nMode])
    {
        if (GFX_LoadUnitLayers(bAsync, nMode, pUnit) != 1)
        {
            gaPlayerGfxCache[nClass].aPending[nMode] = 0;
            gaPlayerGfxCache[nClass].nModeFlags[nMode] = 0;
        }
        else
        {
            gaPlayerGfxCache[nClass].aPending[nMode] = 1;
        }
    }
    else if (!D2CMPSpriteFindAsynchSiblings(nType, nMode, nClass))
    {
        gaPlayerGfxCache[nClass].nModeFlags[nMode] = 1;
    }
}

// 0x00470040
static void GFX_PreloadPlayerModes(int bAsync, D2UnitStrc* pUnit)
{
    for (unsigned int i = 0; i < gnPlayerModeCount; ++i)
    {
        GFX_PreloadPlayerMode(bAsync, pUnit, gaPlayerModes[i]);
    }
}

// 0x00470070
static void GFX_PreloadRoomUnits(int bAsync)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(CUNIT_GetPlayerUnit());
    if (!pRoom)
    {
        return;
    }

    D2ActiveRoomStrc** ppRooms;
    int nRooms;
    int nAnimMode;
    int nClass;
    int nType;
    DUNGEON_GetAdjacentRoomsListFromRoom(pRoom, &ppRooms, &nRooms);
    int nCounter = 0;
    for (unsigned int i = 0; i < nRooms; ++i)
    {
        if (gbPreloadForce)
        {
            if (!bAsync || gbCharArchiveLoaded)
            {
                if ((nCounter++ & 0x1F) != 0)
                {
                    UIDrawLoadScreen(1);
                }
            }
        }

        if (!gbPreloadForce && D2CMPSpriteNumAsyncLoads() >= 0x1E)
        {
            return;
        }

        for (D2UnitStrc* pUnit = ppRooms[i]->pUnitFirst; pUnit; pUnit = pUnit->ptRoomNext)
        {
          {
            int nTypeValue;
            if (!pUnit)
            {
                nTypeValue = 6;
            }
            else
            {
                nTypeValue = pUnit->dwUnitType;
            }

            nType = nTypeValue;
            const int nClassValue = !pUnit ? -1 : pUnit->dwClassId;
            nClass = nClassValue;
            nAnimMode = UNITS_GetAnimOrSeqMode(pUnit);
            D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nAnimMode, ".\\ENGINE\\Gfx.cpp", 0x7AA);
            if (nType == 1)
            {
                if (nClass < sgptDataTables->nMonStatsTxtRecordCount && (nAnimMode != 0xC || !gpPoolBlock[nClass].nModeFlags[0xC]))
                {
                    GFX_PreloadMonsterModes(bAsync, pUnit);
                }
            }
            else if (nType == 0)
            {
                if (gbCharArchiveLoaded)
                {
                    bAsync = 0;
                }

                for (unsigned int j = 0; j < gnPlayerModeCount; ++j)
                {
                    GFX_PreloadPlayerMode(bAsync, pUnit, gaPlayerModes[j]);
                }
            }

            if (!gbPreloadForce && D2CMPSpriteNumAsyncLoads() >= 0x1E)
            {
                return;
            }
          }
        }
    }
}

// 0x00470200
void __fastcall GFX_InitGfxTables(int nValue)
{
    gdwLastPreloadTick = 0;
    gnCofMemoryLimit = nValue;
    memset(&gtUnitGfxHashedFile, 0, sizeof(gtUnitGfxHashedFile));
    memset(&gtGlobalHashedFile, 0, sizeof(gtGlobalHashedFile));
    memset(gaPlayerGfxCache, 0, sizeof(gaPlayerGfxCache));
    const int nSize = sgptDataTables->nMonStatsTxtRecordCount * sizeof(D2MonGfxCacheStrc);
    gpPoolBlock = (D2MonGfxCacheStrc*)FOG_AllocPool(0, nSize, ".\\ENGINE\\Gfx.cpp", 0x7E1, 0);
    memset(gpPoolBlock, 0, nSize);
    gbCharArchiveLoaded = D2Win_10185_CheckCharMpq();
    GFXUTIL_InitModeTokens();
}

// 0x00470290
void __cdecl GFX_FreeHashedFiles()
{
    GFX_FreeGlobalHashedFile();
    GFX_FreeActHashedFile();
    if (gpPoolBlock)
    {
        FOG_FreePool(0, gpPoolBlock, ".\\ENGINE\\Gfx.cpp", 0x7F9, 0);
        gpPoolBlock = 0;
    }
}

static void GFX_PreloadPlayerModes(int bAsync, D2UnitStrc* pUnit);


// 0x00470350
inline void __fastcall GFX_PreloadTick(int bAsync)
{
    if (gbPreloadForce || GetTickCount() >= gdwLastPreloadTick + 0x258)
    {
        GFX_PreloadRoomUnits(bAsync);
        gdwLastPreloadTick = GetTickCount();
    }
}

// 0x00470390
void __fastcall GFX_AddUnitOverlay(D2UnitStrc* pUnit, int nOverlay, int nType, int nArg4, int nArg5, int nArg6, int nArg7, int nArg8)
{
    if (nOverlay < 0 || nOverlay >= sgptDataTables->nOverlayTxtRecordCount)
        return;

    D2OverlayTxt* pTxt = &sgptDataTables->pOverlayTxt[nOverlay];
    if (!pTxt)
        return;

    if (!FOG_IsExpansion() && pTxt->wVersion >= 0x64)
        return;

    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    if (pUnit)
    {
        if (UNIT_HasFlagEx(pUnit, 0x40000))
            return;

        if (pUnit->dwUnitType == UNIT_MONSTER && MONSTERREGION_CheckMonStats2Flag(pUnit->dwClassId, 2))
            return;
    }

    if (nType == 8 && sub_0046E100(pUnit, nOverlay))
        return;

    if (nOverlay < 0x8C || nOverlay > 0x8E && nOverlay != 0x9E)
        AUTOMAP_RemoveUnitOverlay(pUnit, pTxt->nPreDraw, nOverlay);

    D2UnitOverlayStrc* pNew = (D2UnitOverlayStrc*)FOG_Alloc(sizeof(D2UnitOverlayStrc), ".\\ENGINE\\Gfx.cpp", 0xC48, 0);
    D2_ASSERT(pNew, 0xC49);
    memset(pNew, 0, sizeof(D2UnitOverlayStrc));
    pNew->nType = nType;
    pNew->nOverlay = nOverlay;
    pNew->nFrames = GFXUTIL_GetOverlayFrameCount(pUnit, pNew);
    switch (nType)
    {
    case 2:
        pNew->nCurrent = 1;
        break;
    case 6:
        pNew->nFrame = ITEMS_RollLimitedRandomNumber(&pPlayer->pSeed, pNew->nFrames);
        break;
    default:
        pNew->nCurrent = nArg5;
        pNew->nNextOverlay = nArg6;
        pNew->nNextState = nArg7;
        break;
    }

    pNew->nXOffset = pTxt->dwOffsetX;
    pNew->nYOffset = pTxt->dwOffsetY;
    switch (UNITS_GetOverlayHeight(pUnit))
    {
    case -1:
        pNew->nYOffset += 0x4B;
        break;
    case 0:
        pNew->nYOffset += pTxt->dwHeight[0];
        break;
    case 1:
        pNew->nYOffset += pTxt->dwHeight[1];
        break;
    case 2:
        pNew->nYOffset += pTxt->dwHeight[2];
        break;
    case 3:
        pNew->nYOffset += pTxt->dwHeight[3];
        break;
    }

    if (pTxt->dwRadius)
    {
        pNew->pLight = DLIGHTMAP_MakeLightEntry(pUnit, 1, pTxt->dwInitRadius, 0xFF, pTxt->nRed, pTxt->nGreen, pTxt->nBlue);
        if (pTxt->dwRadius != pTxt->dwInitRadius)
            DLIGHTMAP_SetLightSize(pNew->pLight, pTxt->dwRadius);
    }

    D2UnitGfxDataStrc* pGfx = CUNIT_GetGfxData(pUnit);
    D2_ASSERT(pGfx, 0xC7A);
    pNew->bFront = pTxt->nPreDraw;
    pNew->pNext = pGfx->pOverlays;
    pGfx->pOverlays = pNew;
    if (pNew->nType == 8)
    {
        pNew->nState = nArg5;
        GFX_SyncStateOverlay(pNew, pGfx);
    }

    if (nArg4)
        pNew->nFrame = ITEMS_RollLimitedRandomNumber(&pPlayer->pSeed, nArg4 << 8);

    pNew->nSpeed = pTxt->dwAnimRate << 4;
    if (nArg8)
        pNew->nSpeed += ITEMS_RollLimitedRandomNumber(&pPlayer->pSeed, nArg8 << 4);

    pNew->dwDelay = pTxt->dwLoopWaitTime;
}

// 0x00470610
void __fastcall GFX_RefreshUnitGfx(D2UnitStrc* pUnit, int nArg)
{
    int nClassId;
    int nUnitType;
    int nMode;

    int nTypeValue = 6;
    if (pUnit)
    {
        nTypeValue = pUnit->dwUnitType;
    }

    nUnitType = nTypeValue;
    const int nClassValue = !pUnit ? -1 : pUnit->dwClassId;
    nClassId = nClassValue;
    nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nUnitType, &nClassId, &nMode, ".\\ENGINE\\Gfx.cpp", 0xD17);
    switch (nUnitType)
    {
    case UNIT_PLAYER:
        GFX_LoadGfxNodeSetByte(pUnit, nMode);
        return;

    case UNIT_MONSTER:
        GFX_LoadMonsterModeGfx(pUnit, nMode);
        return;

    case UNIT_OBJECT:
        GFX_LoadObjectGfx(pUnit, nMode);
        return;

    default:
        D2_ASSERT(0, 0xD26);
        return;
    }
}

// 0x004706E0
void __fastcall GFX_GetUnitCelOffsets(D2UnitStrc* pUnit, int nComponent, int* pOffsetX, int* pOffsetY)
{
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    int nUnitType = pUnit->dwUnitType;
    int nClassId = pUnit->dwClassId;
    int nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nUnitType, &nClassId, &nMode, ".\\ENGINE\\Gfx.cpp", 0xD4D);

    D2UnitStrc* pOwner;
    D2InventoryStrc* pInventory;
    if (STATES_IsUnitShapeShiftedInl(pUnit) && STATES_CheckStateMaskOnUnit(pUnit, 0x25) && (pOwner = CUNIT_GetOwnerUnit(pUnit)) != 0)
    {
        pInventory = pOwner->pInventory;
    }
    else
    {
        pInventory = pUnit->pInventory;
    }

    int nWeaponClassCode;
    const int nWeaponClass = COMPOSIT_GetWeaponClassId(pUnit, pInventory, &nWeaponClassCode, nMode, 0);
    if (!GFXUTIL_FindGfxListNode(pUnit, nWeaponClass, -1) && !GFX_LoadUnitGfxNode(pUnit, nWeaponClass, -1))
    {
        return;
    }

    const int nGfxMode = nMode;
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    if (!pGfxData)
    {
        return;
    }

    D2GfxListNodeStrc* pNode = pGfxData->pList;
    while (pNode && pNode->nMode != nGfxMode)
    {
        pNode = pNode->pNext;
    }

    if (!pNode || !pNode->pFileEntry->pData)
    {
        return;
    }

    D2GfxDataStrc tContext;
    memset(&tContext, 0, sizeof(tContext));

    int nOut;
    if (GFXUTIL_InitUnitCelContext(&tContext, pUnit, 0, PATH_GetDirection(pPath), pUnit->nSeqCurrentFramePrecise >> 8, &nOut, nComponent, -1) && D2CMPSpriteValidate(&tContext, 0, 1))
    {
        D2_ASSERT(tContext.pCel, 0xD7A);
        *pOffsetX = CelGetOffsetX(tContext.pCel);
        *pOffsetY = CelGetOffsetY(tContext.pCel);
    }
}

// 0x00470860
int __fastcall GFX_HitTestUnitGfx(D2UnitStrc* pUnit, int nOriginX, int nOriginY, int nX, int nY)
{
    D2UnitStrc* pOwner;
    D2InventoryStrc* pInventory;
    if (STATES_IsUnitShapeShiftedInl(pUnit) && STATES_CheckStateMaskOnUnit(pUnit, 0x25) && (pOwner = CUNIT_GetOwnerUnit(pUnit)) != 0)
    {
        pInventory = pOwner->pInventory;
    }
    else
    {
        pInventory = pUnit->pInventory;
    }

    int nWeaponClassCode;
    const int nWeaponClass = COMPOSIT_GetWeaponClassId(pUnit, pInventory, &nWeaponClassCode, -1, 1);
    if (!GFXUTIL_FindGfxListNode(pUnit, nWeaponClass, -1))
    {
        GFX_LoadUnitGfxNode(pUnit, nWeaponClass, -1);
    }

    int nUnitType = pUnit->dwUnitType;
    int nClassId = pUnit->dwClassId;
    int nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nUnitType, &nClassId, &nMode, ".\\ENGINE\\Gfx.cpp", 0xD90);

    const int nGfxMode = nMode;
    D2UnitGfxDataStrc* pGfxData = CUNIT_GetGfxData(pUnit);
    if (!pGfxData)
    {
        return 0;
    }

    D2GfxListNodeStrc* pNode = pGfxData->pList;
    while (pNode && pNode->nMode != nGfxMode)
    {
        pNode = pNode->pNext;
    }

    if (!pNode || !pNode->pFileEntry->pData)
    {
        return 0;
    }

    D2GfxLayerHeaderStrc* ptGfxInfo = sub_004DB040_GetLayerHeader(pNode->pFileEntry->pData);
    D2_ASSERT(ptGfxInfo, 0xDA4);

    if (nX < ptGfxInfo->nLeft + nOriginX - 16 || nX >= ptGfxInfo->nRight + nOriginX + 16)
    {
        return 0;
    }

    if (nY < ptGfxInfo->nTop + nOriginY - 16 || nY >= ptGfxInfo->nBottom + nOriginY + 16)
    {
        return 0;
    }

    return 1;
}






static inline D2InventoryStrc* GetInventory(D2UnitStrc* unit) {
 if(IsShapeShifted(unit) && STATES_CheckStateMaskOnUnit(unit,37)) {
  D2UnitStrc* owner=CUNIT_GetOwnerUnit(unit);
  if(owner) return owner->pInventory;
 }
 return unit->pInventory;
}

static inline void* GetModeGfx(D2UnitStrc* unit,int mode) {
 D2UnitGfxDataStrc* data=CUNIT_GetGfxData(unit);
 if(!data) return 0;
 D2GfxListNodeStrc* node=data->pList;
 if(!node) return 0;
 do {
  if(node->nMode==mode) return node->pTarget->pLayer;
  node=node->pNext;
 } while(node);
 return 0;
}

// 0x004709A0
int __fastcall GFX_IsUnitOnScreen(D2UnitStrc* unit,int x,int y,int unused,int centered)
{
 int weapon;
 int weaponClass=COMPOSIT_GetWeaponClassId(unit,GetInventory(unit),&weapon,-1,1);
 if(!GFXUTIL_FindGfxListNode(unit,weaponClass,-1)) GFX_LoadUnitGfxNode(unit,weaponClass,-1);
 int type=unit->dwUnitType;
 int classId=unit->dwClassId;
 int mode=UNITS_GetAnimOrSeqMode(unit);
 D2COMMON_11013_ConvertMode(unit,&type,&classId,&mode,".\\ENGINE\\Gfx.cpp",3522);
 void* gfx=GetModeGfx(unit,mode);
 if(!gfx) return 0;
 D2GfxLayerHeaderStrc* header=sub_004DB040_GetLayerHeader(gfx);
 if(!header) { FOG_DisplayHalt("",FOG_GetReturnAddress(),3539); exit(-1); }
 int width=gnScreenWidth;
 int height=gnScreenHeight;
 int left=header->nLeft+x;
 if(centered) left-=(header->nBottom-header->nTop)/2;
 if(left>=width-1) return 0;
 if(header->nRight+x<0) return 0;
 if(header->nBottom+y<0) return 0;
 return header->nTop+y<height-1;
}

// 0x00470B10
void __fastcall GFX_PreloadForce(int nAct){
    gbPreloadForce = 1;
    GFX_PreloadRoomUnits(0);
    gdwLastPreloadTick = GetTickCount();
    GFX_PreloadTick(1);
    gbPreloadForce = 0;
}

// 0x00470B70
void __fastcall GFX_ResetMonsterModeGfx(D2UnitStrc* pUnit)
{
    int nAnimMode;
    int nType;
    int nClass;

    int nTypeValue = 6;
    if (pUnit)
    {
        nTypeValue = pUnit->dwUnitType;
    }

    nType = nTypeValue;
    const int nClassValue = !pUnit ? -1 : pUnit->dwClassId;
    nClass = nClassValue;
    nAnimMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nAnimMode, ".\\ENGINE\\Gfx.cpp", 0x1072);
    switch (nType)
    {
    case 1:
        if (nClass < sgptDataTables->nMonStatsTxtRecordCount)
        {
            gpPoolBlock[nClass].nModeFlags[nAnimMode] = 0;
            gpPoolBlock[nClass].aPending[nAnimMode] = 0;

            int bAsync = 1;
            if (!UNITS_GetRoom(pUnit) || WINDOW_GetState() || UI_IsLoadingScreenActive())
            {
                bAsync = 0;
            }

            GFX_PreloadMonsterModes(bAsync, pUnit);
        }
        break;
    }
}

// 0x00470C30
void __fastcall GFX_UpdateStateOverlays(D2UnitStrc* pUnit)
{
    D2UnitOverlayStrc* pNode;
    int nNextOverlay;
    D2UnitGfxDataStrc* pOwner = CUNIT_GetGfxData(pUnit);
    D2_ASSERT(pOwner, 0x2FE);

    const unsigned int dwTick = GetTickCount();
    int nOverlay;
    int nState;
    for (;;)
    {
        for (pNode = pOwner->pOverlays; pNode; pNode = pNode->pNext)
        {
            if (pNode->dwStamp != dwTick)
            {
                break;
            }
        }
        if (!pNode)
        {
            return;
        }

        pNode->dwStamp = dwTick;
        int bRemove = 0;
        switch (pNode->nType)
        {
        case 0:
            if (GFX_GetConvertedUnitMode(pUnit) != pNode->nCurrent)
            {
                bRemove = 1;
            }
            break;

        case 2:
            if (!pNode->nCurrent)
            {
                bRemove = 1;
            }
            break;

        case 1:
            if (!pNode->nCurrent)
            {
                bRemove = 1;
            }
            --pNode->nCurrent;
            break;

        case 6:
            if (!pNode->nCurrent)
            {
                if (GetTickCount() - pNode->dwDelayStart < pNode->dwDelay)
                {
                    continue;
                }
                pNode->nCurrent = 1;
            }
            break;

        case 8:
            if (!STATES_CheckState(pUnit, pNode->nState))
            {
                bRemove = 1;
            }
            else if (pNode->nActive)
            {
                if (pNode->nCurrent >= 50)
                {
                    GFX_RecalcStateOverlays(pOwner, pUnit, pNode);
                }
                else
                {
                    ++pNode->nCurrent;
                }
            }
            break;
        }

        if (bRemove)
        {
            GFX_RemoveStateOverlay(pUnit, pNode);
            continue;
        }

        pNode->nFrame += pNode->nSpeed;
        if (pNode->nFrame < pNode->nFrames)
        {
            continue;
        }

        switch (pNode->nType)
        {
        case 5:
            pNode->nSpeed = 0;
            pNode->nFrame = pNode->nFrames - 1;
            pNode->nCurrent = 1;
            break;

        case 2:
            pNode->nCurrent = 0;
            break;

        case 4:
            nOverlay = pNode->nCurrent;
            nNextOverlay = pNode->nNextOverlay;
            GFX_RemoveStateOverlay(pUnit, pNode);
            if (nOverlay != -1)
            {
                GFX_AddUnitOverlay(pUnit, nOverlay, 3, 0, 0, 0, 0, 0);
            }
            if (nNextOverlay != -1)
            {
                GFX_AddUnitOverlay(pUnit, nNextOverlay, 3, 0, 0, 0, 0, 0);
            }
            break;

        case 9:
            nOverlay = pNode->nCurrent;
            nNextOverlay = pNode->nNextOverlay;
            nState = pNode->nNextState;
            GFX_RemoveStateOverlay(pUnit, pNode);
            if (!STATES_CheckState(pUnit, nState))
            {
                break;
            }
            if (nOverlay != -1)
            {
                GFX_AddUnitOverlay(pUnit, nOverlay, 8, 0, nState, 0, 0, 0);
            }
            if (nNextOverlay != -1)
            {
                GFX_AddUnitOverlay(pUnit, nNextOverlay, 8, 0, nState, 0, 0, 0);
            }
            break;

        case 1:
        case 3:
        case 8:
            pNode->nFrame -= pNode->nFrames;
            break;

        case 6:
            pNode->nFrame -= pNode->nFrames;
            pNode->nCurrent = 0;
            pNode->dwDelayStart = GetTickCount();
            break;

        case 7:
            GFX_RemoveStateOverlay(pUnit, pNode);
            GFX_AddUnitOverlay(pUnit, 0x8C, 4, 0, 0x8D, 0x8E, 0, 0);
            break;
        }
    }
}

// 0x00470EC0
static int __stdcall GFX_DrawGfxUnit(unsigned int dwColor, int nArg, int bOverlay, D2UnitStrc* pUnit, int nX, int nY)
{
    int nTypeValue = UNIT_INVALID;
    if (pUnit) nTypeValue = pUnit->dwUnitType;
    int nUnitType = nTypeValue;
    const int nClassValue = !pUnit ? -1 : pUnit->dwClassId;
    int nClassId = nClassValue;
    int nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nUnitType, &nClassId, &nMode, ".\\ENGINE\\Gfx.cpp", 0x52B);
    int nDrawX = nX - PLAYER_GetScreenOffsetX();
    int nDrawY = nY - PLAYER_GetScreenOffsetY();
    int bPerspective = D2GFX_CheckPerspective();
    int nBorder = UI_GetPanelSlideMode();
    if (bPerspective)
    {
        switch (nBorder)
        {
        case 1: nDrawX -= gnScreenWidth / 4; break;
        case 2: nDrawX += gnScreenWidth / 4; break;
        }
    }
    int bRestoreTown = 0;
    int nTown = D2GFX_CheckUnitPerspective();
    if (nTown && bPerspective && pUnit == CUNIT_GetPlayerUnit() && nUnitType == 0)
    {
        D2GFX_SetTownMode(0);
        bRestoreTown = 1;
        bPerspective = 0;
    }
    if (!GFX_IsUnitOnScreen(pUnit, nDrawX, nDrawY, 1, 0))
    {
        if (bRestoreTown) D2GFX_SetTownMode(nTown);
        return 0;
    }
    if (bOverlay) GFX_DrawUnitOverlays(pUnit, dwColor, 1, -1, -1, bRestoreTown);
    int nFrame, nFrameCount;
    UNITS_GetShiftedFrameMetrics(pUnit, &nFrame, &nFrameCount);
    unsigned char* pPalShift = 0;
    if (pUnit->nPaletteIndex) pPalShift = D2Win_10175_GetPL2Shift(pUnit->nPaletteIndex - 1);
    D2InventoryStrc* pInventory;
    D2UnitStrc* pOwner;
    if (IsShapeShifted(pUnit) && STATES_CheckStateMaskOnUnit(pUnit, 0x25) && (pOwner = CUNIT_GetOwnerUnit(pUnit)) != 0)
        pInventory = pOwner->pInventory;
    else
        pInventory = pUnit->pInventory;
    int nWeaponClass;
    int nWeaponToken = COMPOSIT_GetWeaponClassId(pUnit, pInventory, &nWeaponClass, nMode, 0);
    if (!GFXUTIL_FindGfxListNode(pUnit, nWeaponToken, -1))
    {
        if (!GFX_LoadUnitGfxNode(pUnit, nWeaponToken, -1)) return 0;
    }
    void* pLayer = GetNodeLayer(pUnit, nMode);
    if (!pLayer) return 0;
    D2GfxLayerHeaderStrc* pHeader = sub_004DB040_GetLayerHeader(pLayer);
    if (!pPalShift) pPalShift = PALSHIFT_GetPalShift(pUnit);
    int bTransparent = CUNIT_IsSelectedUnit(pUnit);
    int nDirection = UNITS_GetDirection(pUnit);
    int nDirectionIndex, nDirectionCount;
    GFXUTIL_GetLayerInfo(pUnit, nUnitType, nClassId, nMode, &nDirection, &nDirectionIndex, &nDirectionCount, pHeader->nArg, 1);
    unsigned char* pLayerOrder = GFXUTIL_GetLayerOrder(pLayer, nDirectionIndex, nFrame);
    D2_ASSERT(pLayerOrder, 0x58E);
    int bObjectPerspective = 0;
    if (nUnitType == UNIT_OBJECT && DATATBLS_GetObjectsTxtRecord(!pUnit ? -1 : pUnit->dwClassId)->nOrderFlag[nMode] == 1)
        bObjectPerspective = 1;
    int bUseItemShift = 1;
    if (STATES_CheckStateMaskGreenOnUnit(pUnit))
    {
        if (pUnit != CUNIT_GetPlayerUnit())
        {
            bUseItemShift = 0;
        }
        else if (!VIEW_IsAcceleratedRenderMode())
        {
            bUseItemShift = 0;
        }
    }
    int nItemId;
    int nDrawMode;
    for (int nIndex = 0; nIndex < pHeader->nLayers; ++nIndex)
    {
        int nComponent = pLayerOrder[nIndex];
        unsigned char* pPalette = pPalShift;
        if (nComponent == 15)
        {
            pPalette = 0;
            if (nUnitType == 1)
            {
                D2MonStats2Txt* pRecord = UNITS_GetMonStats2TxtRecordFromMonsterId(GAME_GetUnitClassId(pUnit));
                if (pRecord && pRecord->nLocalBlood && GAME_GetColorFlag()) pPalette = DLIGHTMAP_GetLocalBloodPalette();
            }
        }
        else if (nComponent == 14)
        {
            D2UnitStrc* pOwner = CUNIT_GetOwnerUnit(pUnit);
            if (pOwner && (pOwner->dwUnitType == UNIT_MISSILE || STATES_CheckState(pOwner, STATE_ATTACHED)))
                sub_004DC7B0_DrawUnitByType(pOwner, dwColor, 1);
            continue;
        }
        D2GfxDataStrc tCel;
        memset(&tCel, 0, sizeof(tCel));
        nItemId = -1;
        if (!GFXUTIL_InitUnitCelContext(&tCel, pUnit, 0, nDirection, nFrame, &nItemId, nComponent, -1)) continue;
        nDrawMode = 5;
        int bCompTrans = GFXUTIL_GetCompTransparency(pUnit, nComponent, &nDrawMode, nItemId);
        if (bUseItemShift && (nUnitType != 0 || pUnit->nPaletteIndex != 0x6C))
            pPalette = GFXUTIL_GetBodyLocItemShift(pUnit, nComponent, pPalette);
        if (GFXUTIL_GetCofLayerOverrideTransLvl(pLayer, nComponent))
        {
            if (nArg) nDrawMode = 1;
            else if (!bCompTrans) nDrawMode = GFXUTIL_GetCofLayerNewTransLvl(pLayer, nComponent);
            if (bPerspective && bObjectPerspective)
            {
                int nPrecX = UNITS_GetPrecisionX(pUnit);
                int nPrecY = UNITS_GetPrecisionY(pUnit);
                TEXTURE_CelFlatSpriteDraw(&tCel, nPrecX, nPrecY, dwColor, nDrawMode, nBorder, pPalette);
            }
            else TEXTURE_CelDraw(&tCel, nDrawX, nDrawY, dwColor, nDrawMode, pPalette);
        }
        else if (!bTransparent && !bCompTrans && !nArg)
        {
            if (bPerspective && bObjectPerspective)
            {
                int nPrecX = UNITS_GetPrecisionX(pUnit);
                int nPrecY = UNITS_GetPrecisionY(pUnit);
                TEXTURE_CelFlatSpriteDraw(&tCel, nPrecX, nPrecY, dwColor, 5, nBorder, pPalette);
            }
            else TEXTURE_CelDraw(&tCel, nDrawX, nDrawY, dwColor, 5, pPalette);
        }
        else
        {
            if (nArg) nDrawMode = 1;
            else if (!bCompTrans && bTransparent)
            {
                unsigned int nAlpha = (dwColor & 0xFF) * 2;
                nDrawMode = 7;
                nAlpha = D2_MIN(D2_MAX(nAlpha, 0x40u), 0xFFu);
                dwColor = (dwColor & 0xFFFFFF00) | nAlpha;
            }
            TEXTURE_CelDraw(&tCel, nDrawX, nDrawY, dwColor, nDrawMode, pPalette);
        }
    }
    if (bOverlay) GFX_DrawUnitOverlays(pUnit, dwColor, 0, -1, -1, bRestoreTown);
    if (bRestoreTown) D2GFX_SetTownMode(nTown);
    return 1;
}

// 0x00471450
int __fastcall GFX_DrawSimpleUnitShadow(D2UnitStrc* pUnit)
{
    if (UNITS_IsFlag5SetInl(pUnit) || STATES_CheckState(pUnit, STATE_INVIS))
    {
        return 0;
    }

    int nType;
    int nClass;
    int nMode;
    int nTypeValue = UNIT_INVALID;
    if (pUnit)
    {
        nTypeValue = pUnit->dwUnitType;
    }
    nType = nTypeValue;
    const int nClassValue = !pUnit ? -1 : pUnit->dwClassId;
    nClass = nClassValue;
    nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nMode, ".\\ENGINE\\Gfx.cpp", 0x86F);
    int bPerspective = sub_004F51D0_IsPerspective();
    int nOffsetX = 0;
    int nOffsetY = 0;
    if (nType == UNIT_OBJECT)
    {
        D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(nClass);
        D2_ASSERT(pObjectsTxtRecord, 0x87A);
        if (!pObjectsTxtRecord->bDraw || !pObjectsTxtRecord->nBlocksLight[nMode])
        {
            return 0;
        }
        nOffsetX = pObjectsTxtRecord->nXOffset;
        nOffsetY = pObjectsTxtRecord->nYOffset;
    }
    int nX = nOffsetX - PLAYER_GetScreenOffsetX() + UNITS_GetClientCoordX(pUnit) + GFXUTIL_GetMotionAX(pUnit);
    int nY = nOffsetY - PLAYER_GetScreenOffsetY() + UNITS_GetClientCoordY(pUnit) + GFXUTIL_GetMotionAY(pUnit);
    if (bPerspective)
    {
        switch (UI_GetPanelSlideMode())
        {
        case 1:
            nX += -(gnScreenWidth / 4);
            break;
        case 2:
            nX += gnScreenWidth / 4;
            break;
        }
        nY += 16;
    }
    if (!GFX_IsUnitOnScreen(pUnit, nX, nY, 0, 1))
    {
        return 0;
    }
    unsigned char nDirection = UNITS_GetDirection(pUnit);
    int nFrameNo;
    int nFrameCount;
    UNITS_GetShiftedFrameMetrics(pUnit, &nFrameNo, &nFrameCount);
    D2GfxDataStrc tContext;
    memset(&tContext, 0, sizeof(tContext));
    int nOut;
    if (!GFXUTIL_InitUnitCelContext(&tContext, pUnit, 0, nDirection, nFrameNo, &nOut, 1, -1))
    {
        return 0;
    }
    TEXTURE_CelDrawShadow(&tContext, nX, nY);
    return 1;
}

// 0x00471620
int __fastcall GFX_DrawUnitShadow(D2UnitStrc* pUnit)
{
    if (UNITS_IsFlag5SetInl(pUnit) || STATES_CheckState(pUnit, STATE_INVIS))
        return 0;

    if (!GFXUTIL_IsPlayerMonsterOrObject(pUnit))
    {
        GFX_DrawSimpleUnitShadow(pUnit);
        return 1;
    }

    int nWeaponClass;
    D2UnitStrc* pOwner;
    D2InventoryStrc* pInventory;
    int nWeaponClassId;
    int nUnused;
    int nFrameCount;
    int nVisible;
    int nComponent;
    int nClass;
    int nType;
    int nDrawY;
    unsigned char* pOrder;
    int bPerspective;
    int nFrame;
    void* pGfx;
    int nDirection;
    int nMode;
    D2GfxLayerHeaderStrc* pHeader;
    int nDrawX;
    int nPrevMode;
    int bTownMode;
    int nX;
    int nY;

    bTownMode = 0;
    nPrevMode = D2GFX_CheckUnitPerspective();
    if (nPrevMode && D2GFX_CheckPerspective() && pUnit == CUNIT_GetPlayerUnit() && !GFX_GetConvertedUnitType(pUnit))
    {
        D2GFX_SetTownMode(0);
        bTownMode = 1;
    }

    bPerspective = D2GFX_CheckPerspective();
    if (bPerspective)
    {
        int nHalf = GFXUTIL_GetMotionRawAZ(pUnit) / 2;
        int nPrecX = UNITS_GetPrecisionX(pUnit) - nHalf;
        int nPrecY = UNITS_GetPrecisionY(pUnit) - nHalf;
        if (!SCALE_CheckPerspectivePosition(nPrecX, nPrecY))
        {
            if (bTownMode)
                D2GFX_SetTownMode(nPrevMode);
            return 0;
        }

        SCALE_AdjustPerspectivePosition(nPrecX, nPrecY, 0, &nX, &nY);
        nX += PLAYER_GetScreenOffsetX();
        nY += PLAYER_GetScreenOffsetY() + 16;
    }
    else
    {
        int nHalf = PARTICLE_GetGfxClientZ(pUnit) / 2;
        nX = UNITS_GetClientCoordX(pUnit) + nHalf;
        nY = UNITS_GetClientCoordY(pUnit) + nHalf;
    }

    if (bTownMode)
        nY -= 8;

    nX += PARTICLE_GetGfxOffsetX(pUnit);
    nY += PARTICLE_GetGfxClientY(pUnit);

    nDrawX = nX - PLAYER_GetScreenOffsetX() - 2;
    nDrawY = nY - PLAYER_GetScreenOffsetY();
    if (pUnit && pUnit->dwUnitType == UNIT_OBJECT)
    {
        const int nObjectId = pUnit->dwClassId;
        D2ObjectsTxt* pObjectsTxt = DATATBLS_GetObjectsTxtRecord(nObjectId);
        nDrawX += pObjectsTxt->nXOffset;
        nDrawY += pObjectsTxt->nYOffset;
    }

    if (bPerspective)
    {
        switch (UI_GetPanelSlideMode())
        {
        case 1:
            nDrawX += -(gnScreenWidth / 4);
            break;
        case 2:
            nDrawX += gnScreenWidth / 4;
            break;
        }
    }

    if (!GFX_IsUnitOnScreen(pUnit, nDrawX, nDrawY, 0, 1))
    {
        if (bTownMode)
            D2GFX_SetTownMode(nPrevMode);
        return 0;
    }

    int nTypeValue = 6;
    if (pUnit)
    {
        nTypeValue = pUnit->dwUnitType;
    }
    nType = nTypeValue;
    const int nClassValue = !pUnit ? -1 : pUnit->dwClassId;
    nClass = nClassValue;
    nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nMode, ".\\ENGINE\\Gfx.cpp", 0x926);

    UNITS_GetShiftedFrameMetrics(pUnit, &nFrame, &nFrameCount);

    if (IsShapeShifted(pUnit) && STATES_CheckStateMaskOnUnit(pUnit, 0x25) && (pOwner = CUNIT_GetOwnerUnit(pUnit)) != 0)
        pInventory = pOwner->pInventory;
    else
        pInventory = pUnit->pInventory;

    nWeaponClass = COMPOSIT_GetWeaponClassId(pUnit, pInventory, &nWeaponClassId, nMode, 0);
    if (!GFXUTIL_FindGfxListNode(pUnit, nWeaponClass, -1) && !GFX_LoadUnitGfxNode(pUnit, nWeaponClass, -1))
        return 0;

    pGfx = (void*)GFX_GetNodeValue(pUnit, nMode);
    if (!pGfx)
        return 0;

    pHeader = sub_004DB040_GetLayerHeader(pGfx);
    nDirection = UNITS_GetDirection(pUnit);
    GFXUTIL_GetLayerInfo(pUnit, nType, nClass, nMode, &nDirection, &nComponent, &nUnused, pHeader->nArg, 1);
    pOrder = GFXUTIL_GetLayerOrder(pGfx, nComponent, nFrame);
    D2_ASSERT(pOrder, 0x94E);

    nVisible = 0;
    if (GFXUTIL_GetComponentsMaxHeight(pUnit, pHeader, pOrder, &nVisible, nDirection, nFrame) <= 0)
    {
        if (bTownMode)
            D2GFX_SetTownMode(nPrevMode);
        return 0;
    }

    for (unsigned int i = 0; i < pHeader->nLayers; i++)
    {
        int nLayer = pOrder[i];
        D2_ASSERT(nLayer < 16, 0x960);
        if (GFXUTIL_GetCofLayerShadow(pGfx, nLayer))
        {
            D2GfxDataStrc tContext;
            int nOut;
            memset(&tContext, 0, sizeof(tContext));
            if (GFXUTIL_InitUnitCelContext(&tContext, pUnit, 0, nDirection, nFrame, &nOut, nLayer, -1))
                TEXTURE_CelDrawShadow(&tContext, nDrawX, nDrawY);
        }
    }

    if (bTownMode)
        D2GFX_SetTownMode(nPrevMode);
    return 1;
}

// 0x00471A30
int __fastcall GFX_GetHealthBarOffset(D2UnitStrc* pUnit)
{
    int nOffsetX = 0;
    int nOffsetY = 0;
    int nType;
    int nClass;
    int nMode;
    int nTypeValue = UNIT_INVALID;
    if (pUnit)
    {
        nTypeValue = pUnit->dwUnitType;
    }
    nType = nTypeValue;
    const int nClassValue = !pUnit ? -1 : pUnit->dwClassId;
    nClass = nClassValue;
    nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nMode, ".\\ENGINE\\Gfx.cpp", 0x9B6);
    int bPerspective = sub_004F51D0_IsPerspective();
    if (nType == UNIT_OBJECT)
    {
        D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(nClass);
        D2_ASSERT(pObjectsTxtRecord, 0x9BE);
        if (!pObjectsTxtRecord->bDraw || !pObjectsTxtRecord->nBlocksLight[nMode])
        {
            return 0;
        }
        nOffsetY = pObjectsTxtRecord->nYOffset;
        nOffsetX = pObjectsTxtRecord->nXOffset;
    }
    int nX = nOffsetX - PLAYER_GetScreenOffsetX() + UNITS_GetClientCoordX(pUnit);
    int nY = nOffsetY - PLAYER_GetScreenOffsetY() + UNITS_GetClientCoordY(pUnit);
    if (bPerspective)
    {
        switch (UI_GetPanelSlideMode())
        {
        case 1:
            nX += -(gnScreenWidth / 4);
            break;
        case 2:
            nX += gnScreenWidth / 4;
            break;
        }
    }
    if (!GFX_IsUnitOnScreen(pUnit, nX, nY, 0, 0))
    {
        return 0;
    }
    unsigned char nColor = GFX_GetHealthBarColor(pUnit);
    unsigned char nDirection = UNITS_GetDirection(pUnit);
    int nFrameNo;
    int nFrameCount;
    UNITS_GetShiftedFrameMetrics(pUnit, &nFrameNo, &nFrameCount);
    D2GfxDataStrc tContext;
    memset(&tContext, 0, sizeof(tContext));
    int nOut;
    if (!GFXUTIL_InitUnitCelContext(&tContext, pUnit, 0, nDirection, nFrameNo, &nOut, 1, -1))
    {
        return 0;
    }
    TEXTURE_CelDrawHilight(&tContext, nX, nY, nColor);
    return 1;
}

// 0x00471BD0
int __fastcall GFX_DrawUnitHealthBar(D2UnitStrc* pUnit)
{
    int nX;
    int nY;
    int bPerspective = sub_004F51D0_IsPerspective();
    if (pUnit && pUnit->dwUnitType >= UNIT_PLAYER && pUnit->dwUnitType <= UNIT_OBJECT)
    {
        if (bPerspective)
        {
            int nZ = PARTICLE_GetGfxClientZ(pUnit);
            SCALE_AdjustPerspectivePosition(UNITS_GetPrecisionX(pUnit), UNITS_GetPrecisionY(pUnit), nZ, &nX, &nY);
            switch (UI_GetPanelSlideMode())
            {
            case 1:
                nX += -(gnScreenWidth / 4);
                break;
            case 2:
                nX += gnScreenWidth / 4;
                break;
            }
            nY += 0x10;
            nX += sub_004DA0B0_GetUnitGfxOffsetX(pUnit);
            nY += PARTICLE_GetGfxClientY(pUnit);
        }
        else
        {
            nX = UNITS_GetClientCoordX(pUnit) - PLAYER_GetScreenOffsetX() + sub_004DA0B0_GetUnitGfxOffsetX(pUnit);
            nY = UNITS_GetClientCoordY(pUnit) - PLAYER_GetScreenOffsetY() + PARTICLE_GetGfxClientY(pUnit);
            nY += PARTICLE_GetGfxClientZ(pUnit);
        }
        if (!GFX_IsUnitOnScreen(pUnit, nX, nY, 0, 0))
        {
            return 0;
        }
        unsigned char nColor = GFX_GetHealthBarColor(pUnit);
        int nType = pUnit->dwUnitType;
        int nClass = pUnit->dwClassId;
        int nMode = UNITS_GetAnimOrSeqMode(pUnit);
        D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nMode, ".\\ENGINE\\Gfx.cpp", 0xA2F);
        int nDirection = UNITS_GetDirection(pUnit);
        int nFrameNo;
        int nFrameCount;
        UNITS_GetShiftedFrameMetrics(pUnit, &nFrameNo, &nFrameCount);
        D2InventoryStrc* pInventory;
        D2UnitStrc* pOwner;
        if (STATES_IsUnitShapeShiftedInl(pUnit) && STATES_CheckStateMaskOnUnit(pUnit, 0x25) && (pOwner = CUNIT_GetOwnerUnit(pUnit)) != 0)
        {
            pInventory = pOwner->pInventory;
        }
        else
        {
            pInventory = pUnit->pInventory;
        }
        int nWeaponClassId;
        int nComponent = COMPOSIT_GetWeaponClassId(pUnit, pInventory, &nWeaponClassId, nMode, 0);
        if (!GFXUTIL_FindGfxListNode(pUnit, nComponent, -1) && !GFX_LoadUnitGfxNode(pUnit, nComponent, -1))
        {
            return 0;
        }
        void* pGfx = sub_0046E570_GetGfxEntry(pUnit, nMode);
        if (!pGfx)
        {
            return 0;
        }
        D2GfxLayerHeaderStrc* pHeader = sub_004DB040_GetLayerHeader(pGfx);
        int nA;
        int nB;
        GFXUTIL_GetLayerInfo(pUnit, nType, nClass, nMode, &nDirection, &nA, &nB, pHeader->nArg, 1);
        unsigned char* pLayers = GFXUTIL_GetLayerOrder(pGfx, nA, nFrameNo);
        D2_ASSERT(pLayers, 0xA56);
        int nVisible = 0;
        if (GFXUTIL_GetComponentsMaxHeight(pUnit, pHeader, pLayers, &nVisible, nDirection, nFrameNo) > 0)
        {
            for (unsigned int i = 0; i < pHeader->nLayers; ++i)
            {
                int nLayer = pLayers[i];
                if (GFXUTIL_UpdateUnitGfx(pUnit, nLayer))
                {
                    D2GfxDataStrc tContext;
                    memset(&tContext, 0, sizeof(tContext));
                    int nOut;
                    if (GFXUTIL_InitUnitCelContext(&tContext, pUnit, 0, nDirection, nFrameNo, &nOut, nLayer, -1))
                    {
                        TEXTURE_CelDrawHilight(&tContext, nX, nY, nColor);
                    }
                }
            }
            return 1;
        }
        return 0;
    }
    GFX_GetHealthBarOffset(pUnit);
    return 1;
}

// 0x00471EC0
int __fastcall GFX_DrawUnit(D2UnitStrc* pUnit, unsigned int dwColor, int nX, int nY, int nArg, int bOverlay)
{
    const int bPerspective = D2GFX_CheckPerspective();
    if (pUnit && pUnit->dwUnitType == UNIT_TILE)
    {
        return 0;
    }

    if (CUNIT_TickDrawDelay(pUnit))
    {
        GFX_DrawUnitHealthBar(pUnit);
    }

    int nTypeValue = UNIT_INVALID;
    if (pUnit)
    {
        nTypeValue = pUnit->dwUnitType;
    }

    int nUnitType = nTypeValue;
    const int nClassValue = !pUnit ? -1 : pUnit->dwClassId;
    int nClassId = nClassValue;
    int nMode = UNITS_GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(pUnit, &nUnitType, &nClassId, &nMode, ".\\ENGINE\\Gfx.cpp", 0xAF0);

    int nOffsetX = 0;
    int nOffsetY = 0;
    nX += PARTICLE_GetGfxOffsetX(pUnit);
    nY += PARTICLE_GetGfxClientY(pUnit);
    nY += PARTICLE_GetGfxClientZ(pUnit);
    if (nUnitType == UNIT_OBJECT)
    {
        D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(nClassId);
        D2_ASSERT(pObjectsTxtRecord, 0xAFD);
        if (!pObjectsTxtRecord->bDraw)
        {
            return 0;
        }

        nOffsetX = pObjectsTxtRecord->nXOffset;
        nOffsetY = pObjectsTxtRecord->nYOffset;
        nX += pObjectsTxtRecord->nXOffset;
        nY += pObjectsTxtRecord->nYOffset;
    }

    if (GFXUTIL_IsPlayerMonsterOrObject(pUnit))
    {
        return GFX_DrawGfxUnit(dwColor, nArg, bOverlay, pUnit, nX, nY);
    }

    const unsigned char nDirection = UNITS_GetDirection(pUnit);
    int nFrame;
    int nFrameCount;
    UNITS_GetShiftedFrameMetrics(pUnit, &nFrame, &nFrameCount);

    const int nPaletteShift = pUnit->nPaletteIndex;
    unsigned char* pPalShift = 0;
    if (nPaletteShift && pUnit != CUNIT_GetPlayerUnit())
    {
        pPalShift = D2Win_10175_GetPL2Shift(nPaletteShift - 1);
    }

    int nCelDirection = nDirection;
    if (nUnitType == UNIT_ITEM && ITEMS_GetItemType(pUnit) == ITEMTYPE_GOLD)
    {
        const unsigned int nGold = STATLIST_UnitGetStatValue(pUnit, STAT_GOLD, 0);
        if (nGold < 100)
        {
            nCelDirection = 0;
        }
        else if (nGold < 500)
        {
            nCelDirection = 1;
        }
        else
        {
            nCelDirection = nGold < 5000 ? 2 : 3;
        }
    }

    D2GfxDataStrc tCelContext;
    memset(&tCelContext, 0, sizeof(tCelContext));
    int nCelOut;
    if (!GFXUTIL_InitUnitCelContext(&tCelContext, pUnit, 0, nCelDirection, nFrame, &nCelOut, 1, -1))
    {
        return 0;
    }

    if (!D2CMPSpriteValidate(&tCelContext, 0, 1))
    {
        return 0;
    }

    int nDrawX = nOffsetX + nX - PLAYER_GetScreenOffsetX();
    const int nDrawY = nOffsetY + nY - PLAYER_GetScreenOffsetY();
    if (bPerspective)
    {
        switch (UI_GetPanelSlideMode())
        {
        case 1:
            nDrawX -= gnScreenWidth / 4;
            break;
        case 2:
            nDrawX += gnScreenWidth / 4;
            break;
        }
    }

    const int bSelected = SELECT_GetSelectedUnit() == pUnit;
    if (bSelected)
    {
        unsigned int nAlpha = (dwColor & 0xFF) * 2;
        nAlpha = D2_MIN(D2_MAX(nAlpha, 0x40u), 0xFFu);

        dwColor = (dwColor & 0xFFFFFF00) | nAlpha;
    }

    if (nUnitType == UNIT_MISSILE)
    {
        D2MissilesTxt* pMissilesTxtRecord = VIEW_GetMissilesTxtRecord(pUnit->dwClassId);
        int nDrawMode = 5;
        if (pMissilesTxtRecord->nTrans == 1)
        {
            nDrawMode = 3;
        }
        if (pMissilesTxtRecord->nTrans == 2)
        {
            nDrawMode = 4;
        }
        if (bSelected)
        {
            nDrawMode = 7;
        }

        unsigned char* pPalette;
        if (pMissilesTxtRecord->nLocalBlood && GAME_GetColorFlag())
        {
            pPalette = DLIGHTMAP_GetLocalBloodPalette();
        }
        else
        {
            pPalette = pPalShift;
        }

        TEXTURE_CelDraw(&tCelContext, nDrawX, nDrawY, dwColor, nDrawMode, pPalette);
        return 1;
    }

    int nDrawMode = 5;
    if (bSelected)
    {
        nDrawMode = 7;
    }

    unsigned char* pPalette;
    {
        unsigned char nShift;
        if (nUnitType != UNIT_ITEM || (pPalette = (unsigned char*)ITEMS_GetColor(0, pUnit, &nShift, 0)) == 0)
        {
            pPalette = pPalShift;
        }
    }

    TEXTURE_CelDraw(&tCelContext, nDrawX, nDrawY, dwColor, nDrawMode, pPalette);
    if (bOverlay)
    {
        GFX_DrawUnitOverlays(pUnit, dwColor, 0, -1, -1, 0);
    }

    return 1;
}

// 0x00472530
static inline void GFX_SetPhaseActive(int bValue)
{
    gbPhaseActive = bValue;
    if (bValue)
        GFX_SetWeatherPhase(2);
}

// 0x00475B80
unsigned char* __stdcall GFX_BuildLerpTable(unsigned int nCount, int nSteps)
{
    unsigned char* pTable = (unsigned char*)HELL_AllocExecutableMemory(nCount * nCount * nSteps + 3);
    unsigned char* pOut = pTable;
    for (int i = 0; i < nCount; ++i)
    {
        for (int j = 0; j < nCount; ++j)
        {
            int nStep = ((j - i) << 16) / nSteps;
            int nValue = i << 16;
            for (unsigned int k = 0; k < nSteps; ++k)
            {
                *pOut++ = nValue / 65536;
                nValue += nStep;
            }
        }
    }
    return pTable;
}

// 0x00480420
void __fastcall GFX_RefreshPathTarget(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit, 0x26);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2_ASSERT(pPath, 0x2A);
    if (PATH_GetTargetUnit(pPath))
    {
        int nUnitType;
        int nUnitGUID;
        PATH_GetTargetTypeAndGUID(pPath, &nUnitType, &nUnitGUID);
        D2UnitStrc* pTarget = CUNIT_FindClientUnit(nUnitGUID, nUnitType);
        if (pTarget != PATH_GetTargetUnit(pPath))
        {
            PATH_SetPathTarget(pPath, 0);
        }
    }
}

extern "C" const char gszPathFormat[6] = "%s\\%s"; // 0x006D4124

extern const char* const gaszHashedFileNames[5] = { "cmncof_a1.d2", "cmncof_a2.d2", "cmncof_a3.d2", "cmncof_a4.d2", "cmncof_a6.d2" }; // 0x006D6C30

extern "C" const char gszMonstersDir[21] = "DATA\\GLOBAL\\MONSTERS"; // 0x006D6CAC

extern int gaPlayerModes[8] = { 5, 6, 1, 2, 3, 7, 10, 4 }; // 0x00712AA0

extern unsigned int gnPlayerModeCount = 8; // 0x00712AC0

extern D2CofModeEntryStrc gaCofModeCodes[1] = { { 0x20206867, 13 } }; // 0x00712B04

extern unsigned int gnCofModeCodeCount = 1; // 0x00712B0C

extern "C" const char gszAsyncLoadFailed[100] = "sAsyncLoadBlock failed on async:%d unittype:%d unitclass:%d unitmode:%d weaponclass:%d wclass:%d\n"; // 0x006D6CC8

extern int gaCofModes[15] = { 12, 0, 1, 2, 15, 4, 3, 5, 7, 6, 13, 8, 9, 10, 11 }; // 0x00712AC4

extern int gnCofModeCount = 15; // 0x00712B00
