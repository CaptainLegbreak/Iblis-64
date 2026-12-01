#include "D2MissileIds.h"
#include "D2ItemTypes.h"
#include "D2StateIds.h"
#include "D2SkillIds.h"
#include "D2StatIds.h"
#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2Constants.h"
#include "D2Structs.h"
#include "D2Path.h"
#include "D2DataTbls.h"
#include "D2Drlg.h"
#include "D2LevelTxt.h"
#include "D2Txt.h"
#include "D2GameTypes.h"
#include "D2Records.h"
#include "D2AnimData.h"
#include "D2WinSplitText.h"
#include "D2FogSystemInfo.h"
#include "D2ClientBallistic.h"
#include "FogApi.h"
#include "FogApi.h"
#include "D2CommonApi.h"
#include "D2CommonApi2.h"
#include "D2CMPApi.h"
#include "D2CommonApi3.h"
#include "D2LanguageNames.h"
#include "D2ClientApi.h"
#include "D2GameApi.h"

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

#define D2_MAX(a, b) (((a) > (b)) ? (a) : (b))

#define D2_MIN(a, b) (((a) < (b)) ? (a) : (b))

#define BITARRAY_CHECK(pBytes, nBit) ((pBytes)[(nBit) >> 3] & gdwBitMasks[(nBit) & 7])

// Row numbers in WeaponClass.txt (hth, bow, 1hs, 1ht, stf, 2hs, 2ht, xbw, ...).
struct D2PoolSystemStrc;
enum D2C_WeaponClassRows
{
    WEAPONCLASS_XBW = 7,
};

struct D2MissilesTxt;

struct D2R01LightStrc;


struct R00601DC0;

struct D2MissileStrc;

struct D2FogSystemInfoStrc;

struct D2PacketSize06Strc;

struct D2AreaScanFindStrc;

struct D2SkillsTxt;

struct D2MonStats2Txt;

union D2SeedStrc;

struct D2MonStatsTxt;

struct D2ClientSkillArgsStrc;

struct D2PathDirectionStrc;

struct D2StaticPathStrc;


struct D2BallisticStrc;

struct D2DrlgCoordsStrc;

struct D2AreaScanStrc;

struct D2StatesTxt;

struct R00601DC0
{
    void* pUnk0x00;
    void* m_pFile;
    bool sub_00601DC0_IsOpen();
};

extern "C" const char gszEmptyAssertText; // 0x006CC837



extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09


#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize); // 0x00681EF0

D2UnitStrc* __fastcall sub_004C52E0(D2UnitStrc* pUnit, int* pTargetX, int* pTargetY); // 0x004C52E0

#include "D2Packets.h"

struct D2AreaScanFindStrc
{
    D2UnitStrc* pFirst;
    unsigned int nBest;
    D2UnitStrc* pSecond;
    unsigned int nArgA;
    unsigned int nArgB;
    int nOut;
};




int __fastcall MISSILE_DoSkillWithTempTarget(void* pArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6, int nArg7); // 0x004CA060





void __stdcall PATH_SetDirection(D2DynamicPathStrc* pDynamicPath, unsigned char nDirection); // 0x006488A0

typedef void (__fastcall* StatListRemoveCallback)(D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);







D2R01LightStrc* __fastcall DLIGHTMAP_MakeLightEntry(D2UnitStrc* pUnit, int nArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6); // 0x00474160

void __fastcall DLIGHTMAP_SetLightSize(D2R01LightStrc* pLight, int nRadius); // 0x00474290

void __fastcall DLIGHTMAP_ReleaseLight(void* pResource); // 0x004743D0


int __fastcall SKILLS_DoClientSkill(D2UnitStrc* pUnit, int nSkillId, int nArg, int nMode); // 0x004C6680

void __stdcall STATLIST_SetStatRemoveCallback(D2StatListStrc* pStatList, StatListRemoveCallback pfStatRemove); // 0x00625CE0

void __fastcall SKILLS_HandleMoveSkillEnd(D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList); // 0x004C7890

void __stdcall D2COMMON_10475_PostStatToStatList(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bResetFlag); // 0x00626E10

void __stdcall STATLIST_SetStatIfListIsValid(D2StatListStrc* pStatList, int nStatId, int nValue, int nLayer); // 0x00627150


void __fastcall SOUNDINST_StopSound(int nHandle); // 0x004BA840

typedef int (__fastcall* CLIENTSKILLSTARTFN)(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);

extern const unsigned int gdwBitMasks[]; // 0x006CE268

extern CLIENTSKILLSTARTFN gpfnClientSkillStartFuncs[]; // 0x00727A90





int __fastcall SPELLSEL_GetSkillMaxLevel(int nSkillId); // 0x004AA8B0

int __fastcall SOUNDINST_PlaySound(int nSoundId, D2UnitStrc* pUnit, int nDelay, int nArg3, int nArg4); // 0x004B9A00




void __stdcall D2COMMON_10160_PathUpdateDirection(D2DynamicPathStrc* pDynamicPath, D2PathDirectionStrc tDirection); // 0x00648820

void __stdcall PATH_SetTargetPos(D2DynamicPathStrc* pDynamicPath, unsigned short nX, unsigned short nY); // 0x00648AD0


extern const int gaSpiralOuterY[7]; // 0x006DADC0

extern const int gaSpiralOuterX[7]; // 0x006DADE0

extern const int gaSpiralOuterB[7]; // 0x006DAE00

extern const int gaSpiralInnerY[4]; // 0x006DAE1C

extern const int gaSpiralOuterA[7]; // 0x006DAE2C

extern const int gaSpiralInnerX[4]; // 0x006DAE48




D2GfxMotionStrc* __fastcall GFX_GetGfxMotion(D2UnitStrc* pUnit); // 0x0046F060

D2MonStatsTxt* __fastcall DATATBLS_GetMonStatsTxtRecord(int nMonsterId); // 0x00451F80



int __fastcall SKILLS_IsAlliedUnit(D2UnitStrc* pUnitA, D2UnitStrc* pUnitB); // 0x004C5910



struct D2AreaScanStrc
{
    D2UnitStrc* pUnit;
    int nCount;
    void* pArg;
};

typedef int (__fastcall* AREASCANFN)(D2AreaScanStrc* pScan, D2UnitStrc* pUnit);

void __stdcall DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRoomList, unsigned int* pnNumRooms); // 0x00619790


int __fastcall SKILLS_CanScanUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags); // 0x004C5960


typedef int (__fastcall* CLIENTSKILLDOFN)(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);

extern CLIENTSKILLDOFN gpfnClientSkillDoFuncs[]; // 0x00727BA8

int __fastcall SKILLS_ScanFindUnit(D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nArg, int* pOut); // 0x004C5EB0

void __fastcall SKILLS_SetMissileDirection(D2UnitStrc* pMissile, int nDirection); // 0x004C7470

void __fastcall SKILLS_ScanArea(D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, AREASCANFN pfCallback, void* pArg, int bCheckType); // 0x004C5C40

int __fastcall SKILLS_ScanCountCallback(D2AreaScanStrc* pScan, D2UnitStrc* pUnit); // 0x004C5E20

extern const int gaRingTargetY[64]; // 0x006DABC0

extern const int gaRingTargetX[64]; // 0x006DACC0

struct D2PetTypeTxt;

struct D2SkillDescTxt;

int __fastcall ROSTERPETS_FindRosterIndex(int nUnitId); // 0x00479150





extern "C" const char gszSkillsCppFile[]; // 0x006DAB88

#define SKILLSFLAGINDEX_LOB 1

#define SKILLSFLAGINDEX_PRGSTACK 7

typedef int (__fastcall* ClientSkillDo)(D2UnitStrc*,int,int);

extern int gnClientSkillDoFuncs; // 0x00727DB0

extern ClientSkillDo gpfnClientSkillDoFuncs[]; // 0x00727BA8

D2UnitStrc* __fastcall SKILLS_FireMissileAtTarget(int,D2UnitStrc*,int,int,int,int,int,int); // 0x004C57B0

unsigned int __cdecl GAME_GetTickCounter(); // 0x0044DA90



int __fastcall SKILLS_StartSkillAtPos(D2UnitStrc* pUnit, D2ClientSkillArgsStrc* pArgs); // 0x004C6F40

static int SKILLS_GetAttackMode(D2UnitStrc* pUnit); // 0x004C5710

static int SKILLS_CheckSkillTarget(D2UnitStrc* pUnit, int nSkillId); // 0x004C58A0

static void __stdcall SKILLS_SwapDualWieldSkill(D2ClientSkillArgsStrc* pArgs, D2UnitStrc* pUnit); // 0x004C6DE0

int __fastcall SKILLS_StartSkillOnUnit(D2UnitStrc* pUnit, D2ClientSkillArgsStrc* pArgs); // 0x004C6EB0

static int __stdcall SKILLS_StartClientSkill(int nOwnerGUID, int nSkillLevel, D2UnitStrc* pUnit, int nSkillId); // 0x004C6140




D2UnitStrc* __fastcall SKILLS_ScanFindUnit(D2UnitStrc* pUnit, int nX, int nY, int nRange, int nArg5, int nUnitId, int nArg7); // 0x004C5EB0





bool R00601DC0::sub_00601DC0_IsOpen()
{
    return m_pFile != 0;
}

unsigned int __fastcall SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax); // 0x0045C390

// 0x00457300
void __fastcall SKILLS_InitGfxCaches(D2PoolSystemStrc* pMemPool, int bCelPool)
{
    D2FogSystemInfoStrc* pInfo = FOG_GetSystemInfo();
    D2_ASSERT(pInfo, 0x30);
    if (pInfo->dwTotalPhys < 0x167D000)
    {
        LOGMANAGER_WriteLogLine("This machine doesn't have enough physical memory (> %.2f MB) for minimal performance!", (float)pInfo->dwTotalPhys / 1048576.0);
        exit(-1);
    }
    unsigned int nSize = pInfo->dwTotalPhys - 0xB00000;
    unsigned int nCacheSize = nSize * 10 / 100;
    nCacheSize = D2_MIN(D2_MAX(nCacheSize, 0x300000u), 0x500000u);
    SOUNDHDR_SetCacheMax(nCacheSize);
    unsigned int nRest = nSize - nCacheSize;
    if (bCelPool)
    {
        nRest -= 0x600000;
        D2CMPTileCacheInit(pMemPool, 0x600000);
    }
    nRest -= 0x200000;
    unsigned int nMaxSize = D2_MIN(D2_MAX(nRest / 3, 0x1800000u), 0x4000000u);
    D2CMPSpriteCacheInit(pMemPool, nMaxSize, 0x7D000, nSize);
    GFX_InitGfxTables(0x200000);
}

// 0x004C51B0
void __fastcall SKILLS_ClearUnitActionState(D2PacketSize06Strc* pPacket)
{
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->nUnitGUID, pPacket->nUnitType);
    if (pUnit)
    {
        ITEM_ClearUninterruptableState(pUnit);
    }
}

int __stdcall SKILLS_Return1(int nArg); // 0x00643880

int __stdcall sub_00646260_AlwaysOne(int nArg); // 0x00646260

int __stdcall sub_00646270_AlwaysOne(int nArg); // 0x00646270

int __fastcall SKILLS_GetMinimum(int nA, int nB, int nUnused1, int nUnused2); // 0x006436E0

int __fastcall MISSILE_GetMinimum(int nA, int nB, int nUnused1, int nUnused2); // 0x0064B700

int __fastcall SKILLS_GetMaximum(int nA, int nB, int nUnused1, int nUnused2); // 0x006436F0

int __fastcall MISSILE_GetMaximum(int nA, int nB, int nUnused1, int nUnused2); // 0x0064B710

int __stdcall sub_00648390_AlwaysZero(int nUnused1, int nUnused2); // 0x00648390

// 0x004C51D0
int __cdecl SKILLS_GetStatesTxtRecordCount()
{
    return sgptDataTables->nStatesTxtRecordCount;
}

// 0x004C5390
void __fastcall SKILLS_ScaleUpDirection(int* pX, int* pY)
{
    int nDistance = *pX * *pX + *pY * *pY;
    if (nDistance < 4)
    {
        *pX <<= 2;
        *pY <<= 2;
        nDistance = *pX * *pX + *pY * *pY;
    }

    if (nDistance < 16)
    {
        *pX <<= 1;
        *pY <<= 1;
    }
}

inline D2SkillsTxt* SKILLS_GetSkillsTxtRecord(int nSkillId)
{
    if (nSkillId >= 0 && nSkillId < sgptDataTables->nSkillsTxtRecordCount)
    {
        return &sgptDataTables->pSkillsTxt[nSkillId];
    }
    return 0;
}

// 0x004C53D0
void __fastcall SKILLS_ScaleDownDirection(int* pX, int* pY)
{
    int nY = *pY;
    int nX = -*pX;
    while (nX * nX + nY * nY > 3)
    {
        nY /= 2;
        nX /= 2;
    }
    *pX = nY;
    *pY = nX;
}

// 0x004C54F0
int __fastcall SKILLS_CanThrow(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }
    if (pUnit->dwUnitType != UNIT_PLAYER)
    {
        return 1;
    }
    D2UnitStrc* pWeapon = UNITS_GetWeaponForSkill(pUnit, 0);
    int bNoAmmo = 1;
    if (!pWeapon)
    {
        return 1;
    }
    if (ITEMS_GetAmmoType(pWeapon))
    {
        bNoAmmo = 0;
        if (!SKILLS_GetSkillIdFromSkill(UNITS_GetUsedSkill(pUnit), ".\\SKILLS\\Skills.cpp", 0xB6)
            && STATLIST_UnitGetItemStatOrSkillStatValue(pWeapon, STAT_ITEM_MAGICARROW, 0))
        {
            return 1;
        }
    }
    D2InventoryStrc* pInventory = pUnit->pInventory;
    if (!pInventory)
    {
        return 0;
    }
    D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
    if (pItem && (!bNoAmmo || pItem == pWeapon)
        && (ITEMS_CheckIfStackable(pItem) || ITEMS_CheckIfThrowable(pItem) || STATLIST_UnitGetItemStatOrSkillStatValue(pItem, STAT_ITEM_THROWABLE, 0)))
    {
        return ITEMS_CanItemBeUsedForThrowSkill(pItem);
    }
    pItem = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
    if (pItem && (!bNoAmmo || pItem == pWeapon)
        && (ITEMS_CheckIfStackable(pItem) || ITEMS_CheckIfThrowable(pItem) || STATLIST_UnitGetItemStatOrSkillStatValue(pItem, STAT_ITEM_THROWABLE, 0)))
    {
        return ITEMS_CanItemBeUsedForThrowSkill(pItem);
    }
    return 0;
}

// 0x004C5620
void __stdcall SKILLS_SetSpeedToTarget(D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    int nTargetX;
    int nTargetY;
    if (ITEM_GetTargetPosition(pUnit, &nTargetX, &nTargetY))
    {
        int nDistance = DRLG_GetDistanceToXY(pUnit, nTargetX, nTargetY);
        if (nDistance < 1)
        {
            nDistance = 1;
        }
        UNITS_SetAnimationSpeed(pMissile, 0xA00 / nDistance);
        MISSILE_SetCurrentFrame(pMissile, nDistance + 2);
        pMissile->nSeqCurrentFramePrecise = 0x200;
    }
}

static inline D2MissilesTxt* DATATBLS_GetMissilesTxtRecordInline(int nMissileId)
{
    if (nMissileId >= 0 && nMissileId < sgptDataTables->nMissilesTxtRecordCount)
        return &sgptDataTables->pMissilesTxt[nMissileId];
    return 0;
}

// 0x004C5680
void __fastcall SKILLS_AttachMissileLight(D2UnitStrc* pUnit, int nMissileId)
{
    D2MissilesTxt* pMissilesTxt = DATATBLS_GetMissilesTxtRecordInline(nMissileId);
    if (pMissilesTxt->nLight)
    {
        D2R01LightStrc* pLight = DLIGHTMAP_MakeLightEntry(pUnit, 1, 1, 0xFF, pMissilesTxt->nRGB[0], pMissilesTxt->nRGB[1], pMissilesTxt->nRGB[2]);
        DLIGHTMAP_SetLightSize(pLight, pMissilesTxt->nLight);
        void* pOld = SKILLS_SwapSkillListLight(pUnit, pLight);
        if (pOld)
            DLIGHTMAP_ReleaseLight(pOld);
    }
}

static inline D2SkillsTxt* SKILLCLT_GetSkillsTxtRecord(int nSkillId)
{
    if (nSkillId >= 0 && nSkillId < sgptDataTables->nSkillsTxtRecordCount)
    {
        return &sgptDataTables->pSkillsTxt[nSkillId];
    }
    return NULL;
}

static inline D2MonStatsTxt* SKILLCLT_GetMonStatsTxtRecord(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        return &sgptDataTables->pMonStatsTxt[nMonsterId];
    }
    return NULL;
}

static inline unsigned int SKILLCLT_RollSeed(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = (unsigned __int64)pSeed->nLowSeed * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

static inline unsigned char SKILLCLT_GetUnitTypeByte(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType;
}

static __forceinline void SKILLCLT_SetCastState(D2UnitStrc* pUnit)
{
    if (pUnit && (pUnit->dwUnitType == UNIT_PLAYER || pUnit->dwUnitType == UNIT_MONSTER))
    {
        UNITMODE_SetUnitMode(pUnit, 1);
    }
}

// 0x004C5710
static int SKILLS_GetAttackMode(D2UnitStrc* pUnit)
{
    int nMode = 7;
    D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
    int bRandom = 1;
    if (pTarget && pTarget->dwUnitType == UNIT_MONSTER)
    {
        D2MonStats2Txt* pMonStats2TxtRecord = UNITS_GetMonStats2TxtRecordFromMonsterId(pTarget->dwClassId);
        if (pMonStats2TxtRecord->nHeight == 2)
        {
            nMode = 8;
            bRandom = 0;
        }
        if (pMonStats2TxtRecord->nHeight == 1)
        {
            bRandom = 0;
        }
    }

    if (COMPOSIT_IsWeaponBowOrXBow(pUnit))
    {
        nMode = 7;
        bRandom = 0;
    }

    D2UnitStrc* pWeapon;
    int nBodyLoc;
    int bIsLeftHand;
    if (!INVENTORY_GetEquippedWeapon(pUnit->pInventory, &pWeapon, &nBodyLoc, &bIsLeftHand))
    {
        return 7;
    }

    if (bRandom)
    {
        const char nRoll = SKILLCLT_RollSeed(&pUnit->pSeed) & 0x3F;
        if (nRoll < 0x20)
        {
            return 8;
        }
    }

    return nMode;
}

inline D2MissilesTxt* SKILLS_GetMissilesTxtRecord(int nMissileId)
{
    if (nMissileId >= 0 && nMissileId < sgptDataTables->nMissilesTxtRecordCount)
    {
        return &sgptDataTables->pMissilesTxt[nMissileId];
    }

    return 0;
}

inline int UNITS_GetUnitXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;

    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetXPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

inline int UNITS_GetUnitYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;

    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetYPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

// 0x004C57B0
D2UnitStrc* __fastcall SKILLS_FireMissileAtTarget(int nMissile, D2UnitStrc* pUnit, int nSkill, int nSkillLevel, int nOffsetX, int nOffsetY, int nTargetX, int nTargetY)
{
    D2MissileStrc tMissileParams;
    memset(&tMissileParams, 0, sizeof(tMissileParams));
    tMissileParams.dwFlags = 0x21;
    tMissileParams.pOwner = pUnit;
    tMissileParams.nX = UNITS_GetUnitXPosition(pUnit) + nOffsetX;
    tMissileParams.nY = UNITS_GetUnitYPosition(pUnit) + nOffsetY;
    tMissileParams.nSkill = nSkill;
    tMissileParams.nSkillLevel = nSkillLevel;
    tMissileParams.nMissile = nMissile;

    if (nTargetX && nTargetY)
    {
        tMissileParams.nTargetX = nTargetX;
        tMissileParams.nTargetY = nTargetY;
    }
    else if (!sub_004C52E0(pUnit, &tMissileParams.nTargetX, &tMissileParams.nTargetY))
    {
        return 0;
    }

    if (!tMissileParams.nTargetX || !tMissileParams.nTargetY)
    {
        return 0;
    }

    return MISSILE_CreateClientMissile(&tMissileParams);
}

// 0x004C58A0
static int SKILLS_CheckSkillTarget(D2UnitStrc* pUnit, int nSkillId)
{
    D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
    if (!pTarget)
    {
        return 1;
    }

    D2SkillsTxt* pSkillsTxtRecord = SKILLCLT_GetSkillsTxtRecord(nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    if (BITARRAY_CHECK(pSkillsTxtRecord->nFlags, 21))
    {
        const int nType = pTarget->dwUnitType;
        if (nType == 1 && pTarget->dwAnimMode == 12)
        {
            return BITARRAY_CHECK(pSkillsTxtRecord->nFlags, 24) != 0;
        }

        if (nType == 0)
        {
            return 1;
        }
    }

    return 1;
}

// 0x004C5910
int __fastcall SKILLS_IsAlliedUnit(D2UnitStrc* pUnitA, D2UnitStrc* pUnitB)
{
    int nUnitIdB;
    if (!pUnitB)
    {
        nUnitIdB = -1;
    }
    else
    {
        nUnitIdB = pUnitB->dwUnitId;
        if (pUnitB->dwUnitType == UNIT_MONSTER)
        {
            nUnitIdB = ROSTERPETS_FindRosterIndex(nUnitIdB);
            if (nUnitIdB == -1)
                return 0;
        }
    }
    return ROSTER_IsSameParty(!pUnitA ? -1 : pUnitA->dwUnitId, nUnitIdB) != 0;
}

struct D2ActiveRoomStrc;

struct D2UnitStrc;

static __forceinline int UNIT_HasFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
    {
        return (pUnit->dwFlags & nFlag) != 0;
    }
    return 0;
}

// 0x004C5960
int __fastcall SKILLS_CanScanUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags)
{
    const int nType = pTarget ? pTarget->dwUnitType : UNIT_INVALID;
    switch (nType)
    {
    case 0:
    {
        if (!(nFlags & 1))
        {
            return 0;
        }
        const int nMode = pTarget->dwAnimMode;
        if (nFlags & 0x1000)
        {
            if (nMode != 0x11)
            {
                return 0;
            }
        }
        else
        {
            if (nMode == 0x11 || nMode == 0)
            {
                return 0;
            }
        }
        break;
    }
    case 1:
    {
        if (!(nFlags & 2))
        {
            return 0;
        }
        const int nMode = pTarget->dwAnimMode;
        if (nFlags & 0x1000)
        {
            if (nMode != 0x0C)
            {
                return 0;
            }
        }
        else
        {
            if (nMode == 0x0C || nMode == 0)
            {
                return 0;
            }
        }

        if (nFlags & 4 && !MONSTERS_IsUndead(pTarget)
            || nFlags & 0x4000 && MONSTERS_IsBoss(0, pTarget)
            || nFlags & 0x40000 && MONSTERS_IsPrimeEvil(pTarget))
        {
            return 0;
        }
        break;
    }
    case 2:
    {
        if (!(nFlags & 0x10))
        {
            return 0;
        }
        break;
    }
    case 3:
    {
        if (!(nFlags & 8))
        {
            return 0;
        }
        D2MissilesTxt* pMissilesTxtRecord = VIEW_GetMissilesTxtRecord(pTarget->dwClassId);
        if (!pMissilesTxtRecord || pMissilesTxtRecord->nMissileFlags[0] & gdwBitMasks[1])
        {
            return 0;
        }
        break;
    }
    case 4:
    {
        if (!(nFlags & 0x20))
        {
            return 0;
        }
        break;
    }
    default:
        return 0;
    }

    if (nFlags & 0x80 && !UNIT_HasFlag(pTarget, 4))
    {
        return 0;
    }
    if (nFlags & 0x400 && !UNIT_HasFlag(pTarget, 8))
    {
        return 0;
    }
    if (nFlags & 0x100 && DUNGEON_IsRoomInTown(UNITS_GetRoom(pTarget)))
    {
        return 0;
    }

    if (nFlags & 0x10000)
    {
        if (!SKILLS_IsAlliedUnit(pUnit, pTarget))
        {
            return 0;
        }
        if (pTarget->dwUnitType == UNIT_MONSTER)
        {
            D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(pTarget->dwClassId);
            if (!pMonStatsTxtRecord || pMonStatsTxtRecord->nMonStatsFlags[1] & gdwBitMasks[0])
            {
                return 0;
            }
        }
    }
    if (nFlags & 0x8000 && !CUNIT_IsHostileTo(pUnit, pTarget))
    {
        return 0;
    }
    if (nFlags & 0x20000 && !UNITS_IsInMeleeRange(pUnit, pTarget, 0))
    {
        return 0;
    }
    if (nFlags & 0x80000 && STATES_CheckState(pTarget, STATE_JUSTHIT))
    {
        return 0;
    }

    if (nFlags & 0x200)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        if (!pRoom || !UNITS_GetRoom(pTarget))
        {
            return 0;
        }
        D2CoordStrc coords;
        coords.nX = CLIENTS_GetUnitX(pUnit);
        coords.nY = CLIENTS_GetUnitY(pUnit);
        D2CoordStrc targetCoords;
        targetCoords.nX = CLIENTS_GetUnitX(pTarget);
        targetCoords.nY = CLIENTS_GetUnitY(pTarget);
        if (COLLISION_RayTrace(pRoom, &coords, &targetCoords, 4))
        {
            return 0;
        }
    }
    return 1;
}

static inline int U04_IsNearRoomY(const D2DrlgCoordsStrc* pCoords, int nY, int nRadius)
{
    return nY + nRadius >= pCoords->nSubtileY || nY - nRadius <= pCoords->nSubtileHeight + pCoords->nSubtileY;
}

// 0x004C5BD0
static int SKILLS_IsPointNearRoom(D2ActiveRoomStrc* pRoom, int nX, int nY, int nRadius)
{
    D2DrlgCoordsStrc tCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &tCoords);
    if (nX + nRadius >= tCoords.nSubtileX)
    {
        return U04_IsNearRoomY(&tCoords, nY, nRadius);
    }

    if (nX - nRadius <= tCoords.nSubtileWidth + tCoords.nSubtileX)
    {
        return U04_IsNearRoomY(&tCoords, nY, nRadius);
    }

    return 0;
}

int __fastcall sub_U04_Emit_00641930(D2ActiveRoomStrc** ppRooms, int nCount, int nX, int nY)
{
    for (int i = 0; i < nCount; ++i)
    {
        if (SKILLS_IsPointNearRoom(ppRooms[i], nX, nY, 2))
        {
            return i;
        }
    }
    return -1;
}



static inline int UNITS_GetXPositionInline(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nXPos;
    }

    return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
}

static inline int UNITS_GetYPositionInline(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos;
    }

    return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
}

// 0x004C5C40
void __fastcall SKILLS_ScanArea(D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, AREASCANFN pfCallback, void* pArg, int bCheckType)
{
    if (!pUnit || !pfCallback)
    {
        return;
    }

    if (!nRange)
    {
        return;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
    {
        return;
    }

    if (!nX || !nY)
    {
        nX = CLIENTS_GetUnitX(pUnit);
        nY = CLIENTS_GetUnitY(pUnit);
    }

    if (!nFlags)
    {
        nFlags = 0x583;
    }

    D2AreaScanStrc tScan;
    tScan.pArg = pArg;
    tScan.pUnit = pUnit;
    tScan.nCount = 0;
    const int nRangeSq = nRange * nRange;

    D2ActiveRoomStrc** ppRoomList;
    unsigned int nNumRooms;
    DUNGEON_GetAdjacentRoomsListFromRoom(pRoom, &ppRoomList, &nNumRooms);

    for (unsigned int i = 0; i < nNumRooms; ++i)
    {
        if ((nFlags & 0x2000) && DUNGEON_IsRoomInTown(ppRoomList[i]))
        {
            continue;
        }

        if (!SKILLS_IsPointNearRoom(ppRoomList[i], nX, nY, nRange))
        {
            continue;
        }

        D2UnitStrc* pTarget = ppRoomList[i]->pUnitFirst;
        while (pTarget)
        {
            D2UnitStrc* pNext = pTarget->ptRoomNext;
            if (pTarget != pUnit
                && nRangeSq >= PATH_ComputeSquaredDistance(nX, nY, UNITS_GetXPositionInline(pTarget), UNITS_GetYPositionInline(pTarget))
                && SKILLS_CanScanUnit(pUnit, pTarget, nFlags)
                && (!bCheckType || pTarget->dwUnitType != UNIT_MONSTER || !MONSTERUNIQUE_CheckMonStatsFlag(pTarget->dwClassId, 0x1B))
                && pfCallback(&tScan, pTarget))
            {
                ++tScan.nCount;
            }
            pTarget = pNext;
        }
    }
}

// 0x004C5E20
int __fastcall SKILLS_ScanCountCallback(D2AreaScanStrc* pScan, D2UnitStrc* pUnit)
{
    *(int*)pScan->pArg += 1;
    return 1;
}

// 0x004C5E30
int __fastcall SKILLS_ScanCount(D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags)
{
    int nResult = 0;
    SKILLS_ScanArea(pUnit, nX, nY, nRange, nFlags | 0xA783, SKILLS_ScanCountCallback, &nResult, 0);
    return nResult;
}

// 0x004C5E70
int __fastcall SKILLS_ScanFindCallback(D2AreaScanStrc* pScan, D2UnitStrc* pUnit)
{
    D2AreaScanFindStrc* pFind = (D2AreaScanFindStrc*)pScan->pArg;
    const unsigned int nUnitId = !pUnit ? -1 : pUnit->dwUnitId;
    if (nUnitId > pFind->nArgB && nUnitId < pFind->nBest)
    {
        pFind->nOut += 1;
        pFind->nBest = nUnitId;
        pFind->pFirst = pUnit;
        return 1;
    }
    if (nUnitId <= pFind->nArgA)
    {
        pFind->nArgA = nUnitId;
        pFind->pSecond = pUnit;
    }
    pFind->nOut += 1;
    return 1;
}

struct Unicode;


// 0x004C5EB0
int __fastcall SKILLS_ScanFindUnit(D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nArg, int* pOut)
{
    D2AreaScanFindStrc tFind = { 0, -1, 0, nArg, nArg, 0 };

    if (!nFlags)
    {
        nFlags = 0x583;
    }

    SKILLS_ScanArea(pUnit, nX, nY, nRange, nFlags | 0xA280, SKILLS_ScanFindCallback, &tFind, 0);

    D2UnitStrc* pResult = tFind.pFirst;
    if (!pResult)
    {
        pResult = tFind.pSecond;
    }

    if (pOut)
    {
        *pOut = tFind.nOut;
    }

    return (int)pResult;
}

// 0x004C5F30
int __fastcall SKILLS_CheckWeaponStart(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (COMPOSIT_IsWeaponBowOrXBow(pUnit))
    {
        if (!SKILLS_CanThrow(pUnit))
        {
            return 0;
        }
    }
    else
    {
        D2UnitStrc* pWeapon = UNITS_GetWeaponForSkill(pUnit, 0);
        if (pWeapon && ITEMSIsA(pWeapon, 0x26))
        {
            return 0;
        }
    }
    return 1;
}

// 0x004C5F70
int __fastcall SKILLS_CheckThrowStart(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (!SKILLS_CanThrow(pUnit))
    {
        return 0;
    }
    return UNITS_GetWeaponForSkill(pUnit, 0) != 0;
}

static inline D2PetTypeTxt* DATATBLS_GetPetTypeTxtRecord(int nPetType)
{
    if (nPetType >= 0 && nPetType < sgptDataTables->nPetTypeTxtRecordCount)
    {
        return &sgptDataTables->pPetTypeTxt[nPetType];
    }
    return 0;
}

// 0x004C5FA0
int __fastcall SKILLS_CheckPetTarget(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
    if (!pTarget)
    {
        return 0;
    }

    if ((!pTarget ? 6 : pTarget->dwUnitType) != UNIT_MONSTER)
    {
        return 0;
    }

    const int nOwnerId = ROSTERPETS_FindRosterIndex(!pTarget ? -1 : pTarget->dwUnitId);
    if (nOwnerId != (!pUnit ? -1 : pUnit->dwUnitId))
    {
        return 0;
    }

    D2PetTypeTxt* pPetTypeTxtRecord = DATATBLS_GetPetTypeTxtRecord(ROSTER_GetPetType(!pTarget ? -1 : pTarget->dwUnitId));
    if (!pPetTypeTxtRecord)
    {
        return 0;
    }

    return (pPetTypeTxtRecord->nPetFlags[3 >> 3] & gdwBitMasks[3 & 7]) != 0;
}

// 0x004C6020
int __stdcall sub_004C6020_AlwaysOne(int nArg)
{
    return 1;
}


// 0x004C6030
int __fastcall SKILLS_UseBowOrCallTarget(D2UnitStrc* pUnit, int nArg2, int nArg3)
{
    if (pUnit)
    {
        pUnit->dwFlags |= 0x40;
    }

    if (COMPOSIT_IsWeaponBowOrXBow(pUnit))
    {
        const int nValue = D2COMMON_11039_CheckWeaponIsMissileBased(pUnit, &nArg3);
        if (nValue != -1)
        {
            AUTOMAP_RequestAtTarget(pUnit, nValue, nArg2, nArg3);
        }
    }
    else
    {
        sub_004E4050_Nothing(pUnit, CUNIT_GetPathTargetUnit(pUnit));
    }

    return 1;
}

// 0x004C60A0
int __fastcall SKILLS_ThrowWeapon(D2UnitStrc* pUnit, int nSkillId, int nArg)
{
    int nX;
    int nY;
    D2UnitStrc* pItem;
    int nMissile;

    if (pUnit)
    {
        pUnit->dwFlags |= 0x40;
    }

    pItem = UNITS_GetWeaponForSkill(pUnit, 0);
    if (!pItem)
    {
        return 0;
    }

    nMissile = ITEMS_GetMissileType(pItem);
    if (ITEMS_GetItemType(pItem) == ITEMTYPE_MISSILE_POTION)
    {
        ITEM_GetTargetPosition(pUnit, &nX, &nY);
        MISSILE_SubmitOffsetRequest(pUnit, nMissile, 0, 0, nX, nY, nSkillId, 1, 0);
        return 1;
    }

    AUTOMAP_RequestAtTarget(pUnit, nMissile, nSkillId, 1);
    return 1;
}

// 0x004C6140
static int __stdcall SKILLS_StartClientSkill(int nOwnerGUID, int nSkillLevel, D2UnitStrc* pUnit, int nSkillId)
{
    D2SkillsTxt* pSkillsTxtRecord = SKILLCLT_GetSkillsTxtRecord(nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    if (pSkillsTxtRecord->nLineOfSight)
    {
        int nX;
        int nY;
        if (ITEM_GetTargetPosition(pUnit, &nX, &nY))
        {
        int nCollisionMask;
        switch (pSkillsTxtRecord->nLineOfSight)
        {
        case 1:
            nCollisionMask = 4;
            break;
        case 2:
            nCollisionMask = 0x1C09;
            break;
        case 3:
            nCollisionMask = 0x180;
            break;
        case 4:
            nCollisionMask = 0x804;
            break;
        case 5:
            nCollisionMask = 0x805;
            break;
        default:
            return 0;
        }

        if (!SKILLS_TestLineToUnit(nX, nY, pUnit, nCollisionMask))
        {
            return 0;
        }
        }
    }

    if (!SKILLS_CheckSkillTarget(pUnit, nSkillId))
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill || SKILLS_GetSkillIdFromSkill(pSkill, ".\\SKILLS\\Skills.cpp", 0x504) != nSkillId)
    {
        pSkill = SKILLS_GetSkillById(pUnit, nSkillId, nOwnerGUID);
        if (!pSkill)
        {
            SKILLS_AddSkill(pUnit, nSkillId);
            pSkill = SKILLS_GetSkillById(pUnit, nSkillId, nOwnerGUID);
            if (pSkill && pUnit == CUNIT_GetPlayerUnit() && nOwnerGUID == -1)
            {
                SKILLS_SetFlags(pSkill, 8);
            }

            const int nMaxLevel = SPELLSEL_GetSkillMaxLevel(nSkillId);
            if (nSkillLevel > nMaxLevel)
            {
                SKILLS_AssignSkill(pUnit, nSkillId, nMaxLevel, 0, ".\\SKILLS\\Skills.cpp", 0x513);
                D2Common_11030(pUnit, nSkillId, nSkillLevel - nMaxLevel);
            }
            else
            {
                SKILLS_AssignSkill(pUnit, nSkillId, nSkillLevel, 0, ".\\SKILLS\\Skills.cpp", 0x518);
            }

            if (!pSkill)
            {
                return 0;
            }
        }

        UNITS_SetUsedSkill(pUnit, pSkill);
    }

    if (nOwnerGUID != -1)
    {
        int nItemOwnerGUID;
        int nItemSkillId;
        int nCharges;
        if (!SKILLS_GetSkillInfo(pSkill, &nItemOwnerGUID, &nItemSkillId, &nSkillLevel, &nCharges) || !nCharges)
        {
            return 0;
        }
    }

    if (pUnit != CUNIT_GetPlayerUnit())
    {
        const int nMaxLevel = SPELLSEL_GetSkillMaxLevel(nSkillId);
        if (nSkillLevel > nMaxLevel)
        {
            SKILLS_AssignSkill(pUnit, nSkillId, nMaxLevel, 0, ".\\SKILLS\\Skills.cpp", 0x53A);
            D2Common_11030(pUnit, nSkillId, nSkillLevel - nMaxLevel);
        }
        else
        {
            SKILLS_AssignSkill(pUnit, nSkillId, nSkillLevel, 0, ".\\SKILLS\\Skills.cpp", 0x53F);
        }
    }
    else
    {
        nSkillLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);
    }

    D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
    if (pTarget && !BITARRAY_CHECK(pSkillsTxtRecord->nFlags, 26) && CUNIT_IsTargetBlocked(pUnit, pTarget))
    {
        return 0;
    }

    if (!BITARRAY_CHECK(pSkillsTxtRecord->nFlags, 8) && DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit)))
    {
        UNITS_SetUsedSkill(pUnit, NULL);
        int aArgs[7] = {};
        sub_00480C10_UnitEvent(7, pUnit, aArgs, 0);
        if (pUnit == CUNIT_GetPlayerUnit())
        {
            UNITSND_PlayPlayerSpeech(pUnit, 0x18);
        }
        return 0;
    }

    int nMode;
    if (pUnit && !SKILLCLT_GetUnitTypeByte(pUnit) && !nSkillId)
    {
        nMode = SKILLS_GetAttackMode(pUnit);
    }
    else
    {
        nMode = SKILLS_GetSkillModeFromUnit(pUnit, pSkill);
    }

    if (nMode)
    {
        UNITMODE_SetUnitMode(pUnit, nMode);
    }
    else if (!STATES_CheckState(pUnit, STATE_INFERNO) || !BITARRAY_CHECK(pSkillsTxtRecord->nFlags, 11))
    {
        SKILLCLT_SetCastState(pUnit);
    }

    int nResult = 1;
    const short nStartFunc = pSkillsTxtRecord->wStartFunc;
    if (nStartFunc >= 0 && nStartFunc < gnClientSkillStartFuncs && gpfnClientSkillStartFuncs[nStartFunc])
    {
        nResult = gpfnClientSkillStartFuncs[nStartFunc](pUnit, nSkillId, nSkillLevel);
        if (!nResult)
        {
            UNITS_SetUsedSkill(pUnit, NULL);
            SKILLCLT_SetCastState(pUnit);
            if (BITARRAY_CHECK(pSkillsTxtRecord->nFlags, 12))
            {
                goto Done;
            }
        }
    }

    short nSound;
    nSound = pSkillsTxtRecord->wStSound;
    if (nOwnerGUID != -1 && pSkillsTxtRecord->wItemStartSound > 0)
    {
        nSound = pSkillsTxtRecord->wItemStartSound;
    }

    if (nSound > 0)
    {
        if (BITARRAY_CHECK(pSkillsTxtRecord->nFlags, 13))
        {
            const int nDirection = UNITS_GetHitClass(pUnit);
            UNITSND_GetAnimRate(pUnit, nDirection);
            const int nDelay = UNITSND_GetAnimRate(pUnit, nDirection) - 3;
            SOUNDINST_PlaySound(nSound, pUnit, nDelay, 0, 0);
        }
        else
        {
            SOUNDINST_PlaySound(nSound, pUnit, 0, 0, 0);
        }
    }

    if (BITARRAY_CHECK(pSkillsTxtRecord->nFlags, 14))
    {
        const int nSoundId = UNITSND_GetDirectionRate(pUnit, UNITS_GetHitClass(pUnit));
        if (nSoundId)
        {
            const int nDirection = UNITS_GetHitClass(pUnit);
            UNITSND_GetAnimRate(pUnit, nDirection);
            const int nRate = UNITSND_GetAnimRate(pUnit, nDirection);
            SOUNDINST_PlaySound(nSoundId, pUnit, nRate, 0, 0);
        }
    }

    short nClassSound;
    nClassSound = pSkillsTxtRecord->wStartSoundClass;
    if ((nOwnerGUID == -1 || pSkillsTxtRecord->wItemStartSound <= 0) && nClassSound > 0 && (!pUnit ? 6 : pUnit->dwUnitType) == 0 && (!pUnit ? -1 : pUnit->dwClassId) == (unsigned char)pSkillsTxtRecord->nCharClass)
    {
        if (BITARRAY_CHECK(pSkillsTxtRecord->nFlags, 13))
        {
            const int nDirection = UNITS_GetHitClass(pUnit);
            UNITSND_GetAnimRate(pUnit, nDirection);
            const int nDelay = UNITSND_GetAnimRate(pUnit, nDirection) - 3;
            SOUNDINST_PlaySound(nClassSound, pUnit, nDelay, 0, 0);
        }
        else
        {
            SOUNDINST_PlaySound(nClassSound, pUnit, 0, 0, 0);
        }
    }

    int nOverlay;
    nOverlay = pSkillsTxtRecord->wCastOverlay;
    if (nOwnerGUID != -1 && pSkillsTxtRecord->wItemCastOverlay > 0)
    {
        nOverlay = pSkillsTxtRecord->wItemCastOverlay;
    }

    if (nOverlay > 0 && nOverlay < sgptDataTables->nOverlayTxtRecordCount && !GFX_HasOverlay(pUnit, nOverlay))
    {
        GFX_AddUnitOverlay(pUnit, nOverlay, 2, 0, 0, 0, 0, 0);
    }

Done:
    if (nResult && pSkillsTxtRecord->wAuraFunc > 0)
    {
        SKILLS_AttachMissileLight(pUnit, pSkillsTxtRecord->wAuraFunc);
    }

    return nResult;
}

// 0x004C6660
int __fastcall SKILLS_CallStartSkill(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nOwnerGUID)
{
    return SKILLS_StartClientSkill(nOwnerGUID, nSkillLevel, pUnit, nSkillId);
}

static void __fastcall ITEM_GetAdjacentPosition(D2UnitStrc* pUnit, int* pX, int* pY)
{
    const int nDirection = UNITS_GetDirection(pUnit) >> 3;
    int aOffsetX[8] = { 0, -1, -2, -1, 0, 1, 2, 1 };
    int aOffsetY[8] = { 2, 1, 0, -1, -2, -1, 0, 1 };

    int nX;
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        nX = pUnit->pStaticPath->tGameCoords.nX;
        break;

    default:
        if (pUnit->pDynamicPath)
        {
            nX = PATH_GetXPosition(pUnit->pDynamicPath);
        }
        else
        {
            nX = 0;
        }
        break;
    }
    *pX = aOffsetX[nDirection] + nX;

    int nY;
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        nY = pUnit->pStaticPath->tGameCoords.nY;
        break;

    default:
        if (pUnit->pDynamicPath)
        {
            nY = PATH_GetYPosition(pUnit->pDynamicPath);
        }
        else
        {
            nY = 0;
        }
        break;
    }
    *pY = aOffsetY[nDirection] + nY;
}

int __fastcall ITEM_GetTargetPosition(D2UnitStrc* pUnit, int* pX, int* pY)
{
    int nY;
    D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
    if (pTarget)
    {
        int nX;
        switch (pTarget->dwUnitType)
        {
        case UNIT_OBJECT:
        case UNIT_ITEM:
        case UNIT_TILE:
            nX = pTarget->pStaticPath->tGameCoords.nX;
            break;

        default:
            if (pTarget->pDynamicPath)
            {
                nX = PATH_GetXPosition(pTarget->pDynamicPath);
            }
            else
            {
                nX = 0;
            }
            break;
        }
        *pX = nX;

        switch (pTarget->dwUnitType)
        {
        case UNIT_OBJECT:
        case UNIT_ITEM:
        case UNIT_TILE:
            nY = pTarget->pStaticPath->tGameCoords.nY;
            break;

        default:
            if (pTarget->pDynamicPath)
            {
                nY = PATH_GetYPosition(pTarget->pDynamicPath);
            }
            else
            {
                nY = 0;
            }
            break;
        }
    }
    else
    {
        D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
        *pX = D2COMMON_10175_PathGetFirstPointX(pPath);
        nY = D2COMMON_10176_PathGetFirstPointY(pPath);
    }
    *pY = nY;

    if (!*pX || !nY)
    {
        ITEM_GetAdjacentPosition(pUnit, pX, pY);
    }
    return 1;
}

static inline D2SkillsTxt* GetSkillRecord(int id)
{if(id>=0 && id<sgptDataTables->nSkillsTxtRecordCount)return &sgptDataTables->pSkillsTxt[id];return 0;}

// 0x004C6680
int __fastcall SKILLS_DoClientSkill(D2UnitStrc* unit,int skillId,int skillLevel,int mode)
{
 D2SkillsTxt* skill=GetSkillRecord(skillId);
 if(!skill)return 0;
 if(skill->clientDo<0 || skill->clientDo>=gnClientSkillDoFuncs)return 0;
 int result=0;
 if(skill->wAuraFunc>0){
  int x=0,y=0,targetX=0,targetY=0;
  if(mode){
   ITEM_GetTargetPosition(unit,&x,&y);
   if(x && y){
    targetX=x;targetY=y;
    x-=CLIENTS_GetUnitX(unit);
    y-=CLIENTS_GetUnitY(unit);
    targetX+=x;targetY+=y;
   }
  }
  D2UnitStrc* missile;
  if(skill->nFlags[0] & (unsigned char)gdwBitMasks[1])
   missile=MISSILE_SubmitOffsetRequest(unit,skill->wAuraFunc,x,y,targetX,targetY,skillId,skillLevel,0);
  else missile=SKILLS_FireMissileAtTarget(skill->wAuraFunc,unit,skillId,skillLevel,x,y,targetX,targetY);
  if(missile)result=1;
  if(unit)unit->dwFlags|=0x40;
 }
 int index=skill->clientDo;
 if(mode && skill->clientDoSecondary>1)index=skill->clientDoSecondary;
 if(index>=0 && index<gnClientSkillDoFuncs && gpfnClientSkillDoFuncs[index]){
  if(gpfnClientSkillDoFuncs[index](unit,skillId,skillLevel))result=1;
 }else{
  if(unit)unit->dwFlags|=0x40;
  result=1;
 }
 void* resource=SKILLS_SwapSkillListLight(unit,0);
 if(resource)DLIGHTMAP_ReleaseLight(resource);
 if(!result)return 0;
 if(skill->wDoSound>0)SOUNDINST_PlaySound(skill->wDoSound,unit,0,0,0);
 if(skill->wTgtSound>0){
  D2UnitStrc* target=CUNIT_GetPathTargetUnit(unit);
  if(target)SOUNDINST_PlaySound(skill->wTgtSound,target,0,0,0);
 }
 if(skill->wTgtOverlay>0){
  D2UnitStrc* target=CUNIT_GetPathTargetUnit(unit);
  if(target)GFX_AddUnitOverlay(target,skill->wTgtOverlay,2,0,0,0,0,0);
 }
 int delay=SKILLS_EvaluateSkillFormula(unit,skill->dwDelay,skillId,skillLevel);
 if(delay>0 && CUNIT_GetPlayerUnit()==unit){
  if(delay>12)delay=12;
  if(skill->nAnim!=18 || !(unit->dwSeqFrame & 0xffffff00))
   GAME_SetSkillDelayUntil(GAME_GetTickCounter()+delay);
 }
 return 1;
}

// 0x004C68F0
int __fastcall SKILLS_DoUsedSkill(D2UnitStrc* pUnit)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
        return 0;
    int nSkillId = SKILLS_GetSkillIdFromSkill(pSkill, ".\\SKILLS\\Skills.cpp", 0x697);
    int nLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);
    return SKILLS_DoClientSkill(pUnit, nSkillId, nLevel, 0);
}

// 0x004C6930
void __fastcall SKILLS_DoSkillPrgFunc(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel, int nX, int nY, unsigned char nMode)
{
    if (!pUnit)
    {
        return;
    }

    D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nSkillId);
    if (!pSkillsTxtRecord)
    {
        return;
    }

    const int nOldValue = pUnit->dwInitSeed;
    int nTargetX;
    int nTargetY;
    const int bHasTargetPos = ITEM_GetTargetPosition(pUnit, &nTargetX, &nTargetY);
    D2UnitStrc* pOldTarget = CUNIT_GetPathTargetUnit(pUnit);

    if (pTarget)
    {
        UNITS_SetTargetUnitForDynamicUnit(pUnit, pTarget);
        pUnit->dwInitSeed = nMode;
    }
    else if (nX && nY)
    {
        PATH_SetTargetPos(pUnit->pDynamicPath, nX, nY);
        pUnit->dwInitSeed = nMode;
    }

    if (nX && !nY)
    {
        pUnit->dwInitSeed = nX;
    }

    const short nFunc = pSkillsTxtRecord->wCltPrgFunc[0];
    if (nFunc >= 0 && nFunc < gnClientSkillDoFuncs && gpfnClientSkillDoFuncs[nFunc]
        && gpfnClientSkillDoFuncs[nFunc](pUnit, nSkillId, nSkillLevel))
    {
        if (pSkillsTxtRecord->wDoSound > 0)
        {
            SOUNDINST_PlaySound(pSkillsTxtRecord->wDoSound, pUnit, 0, 0, 0);
        }

        if (pSkillsTxtRecord->wTgtSound > 0)
        {
            D2UnitStrc* pCurrentTarget = CUNIT_GetPathTargetUnit(pUnit);
            if (pCurrentTarget)
            {
                SOUNDINST_PlaySound(pSkillsTxtRecord->wTgtSound, pCurrentTarget, 0, 0, 0);
            }
        }

        if (pSkillsTxtRecord->wTgtOverlay > 0)
        {
            D2UnitStrc* pCurrentTarget = CUNIT_GetPathTargetUnit(pUnit);
            if (pCurrentTarget)
            {
                GFX_AddUnitOverlay(pCurrentTarget, pSkillsTxtRecord->wTgtOverlay, 2, 0, 0, 0, 0, 0);
            }
        }
    }

    UNITS_SetTargetUnitForDynamicUnit(pUnit, pOldTarget);
    if (bHasTargetPos && !pOldTarget)
    {
        PATH_SetTargetPos(pUnit->pDynamicPath, nTargetX, nTargetY);
    }

    pUnit->dwInitSeed = nOldValue;
}

// 0x004C6AC0
void __fastcall SKILLS_DoSkill(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel, int nX, int nY, int nCharges)
{
    if (!pUnit)
    {
        return;
    }

    D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nSkillId);
    if (!pSkillsTxtRecord)
    {
        return;
    }

    if (pSkillsTxtRecord->nAuraState < 0 || pSkillsTxtRecord->nAuraState >= sgptDataTables->nStatesTxtRecordCount)
    {
        return;
    }

    if (pSkillsTxtRecord->wAuraStat[0] < 0 || pSkillsTxtRecord->wAuraStat[0] >= sgptDataTables->nItemStatCostTxtRecordCount)
    {
        return;
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, pSkillsTxtRecord->nAuraState);
    if (!pStatList)
    {
        pStatList = STATLIST_AllocStatList(0, 0, 0, !pUnit ? 6 : pUnit->dwUnitType, !pUnit ? -1 : pUnit->dwUnitId);
        if (!pStatList)
        {
            return;
        }

        STATLIST_SetState(pStatList, pSkillsTxtRecord->nAuraState);
        D2COMMON_10475_PostStatToStatList(pUnit, pStatList, 1);
        STATLIST_SetStatIfListIsValid(pStatList, pSkillsTxtRecord->wAuraStat[0], nCharges, 0);
    }

    int nTargetX;
    int nTargetY;
    const int bHasTargetPos = ITEM_GetTargetPosition(pUnit, &nTargetX, &nTargetY);
    D2UnitStrc* pOldTarget = CUNIT_GetPathTargetUnit(pUnit);

    if (pTarget)
    {
        UNITS_SetTargetUnitForDynamicUnit(pUnit, pTarget);
    }
    else if (nX && nY)
    {
        PATH_SetTargetPos(pUnit->pDynamicPath, nX, nY);
    }

    const int nOldValue = pUnit->dwInitSeed;
    if (nX && !nY)
    {
        pUnit->dwInitSeed = nX;
    }

    --nCharges;
    if (pSkillsTxtRecord->nFlags[SKILLSFLAGINDEX_PRGSTACK >> 3] & gdwBitMasks[SKILLSFLAGINDEX_PRGSTACK & 7])
    {
        for (int i = 0; i < nCharges; ++i)
        {
            if (gpfnClientSkillDoFuncs[pSkillsTxtRecord->wCltPrgFunc[i]])
            {
                STATLIST_SetStatIfListIsValid(pStatList, pSkillsTxtRecord->wAuraStat[0], i + 1, 0);
                gpfnClientSkillDoFuncs[pSkillsTxtRecord->wCltPrgFunc[i]](pUnit, nSkillId, nSkillLevel);
            }
        }

        STATLIST_SetStatIfListIsValid(pStatList, pSkillsTxtRecord->wAuraStat[0], nCharges + 1, 0);
    }

    const short nFunc = pSkillsTxtRecord->wCltPrgFunc[nCharges];
    if (nFunc >= 0 && nFunc < gnClientSkillDoFuncs)
    {
        if (pSkillsTxtRecord->wAuraFunc > 0)
        {
            if (pSkillsTxtRecord->nFlags[SKILLSFLAGINDEX_LOB >> 3] & gdwBitMasks[SKILLSFLAGINDEX_LOB & 7])
            {
                int nMissileX;
                int nMissileY;
                ITEM_GetTargetPosition(pUnit, &nMissileX, &nMissileY);
                MISSILE_SubmitOffsetRequest(pUnit, pSkillsTxtRecord->wAuraFunc, 0, 0, nMissileX, nMissileY, nSkillId, nSkillLevel, 0);
            }
            else
            {
                AUTOMAP_RequestAtTarget(pUnit, pSkillsTxtRecord->wAuraFunc, nSkillId, nSkillLevel);
            }

            pUnit->dwFlags |= 0x40;
        }

        if (gpfnClientSkillDoFuncs[pSkillsTxtRecord->wCltPrgFunc[nCharges]])
        {
            if (gpfnClientSkillDoFuncs[pSkillsTxtRecord->wCltPrgFunc[nCharges]](pUnit, nSkillId, nSkillLevel))
            {
                if (pSkillsTxtRecord->wDoSound > 0)
                {
                    SOUNDINST_PlaySound(pSkillsTxtRecord->wDoSound, pUnit, 0, 0, 0);
                }

                if (pSkillsTxtRecord->wTgtSound > 0)
                {
                    D2UnitStrc* pCurrentTarget = CUNIT_GetPathTargetUnit(pUnit);
                    if (pCurrentTarget)
                    {
                        SOUNDINST_PlaySound(pSkillsTxtRecord->wTgtSound, pCurrentTarget, 0, 0, 0);
                    }
                }

                if (pSkillsTxtRecord->wTgtOverlay > 0)
                {
                    D2UnitStrc* pCurrentTarget = CUNIT_GetPathTargetUnit(pUnit);
                    if (pCurrentTarget)
                    {
                        GFX_AddUnitOverlay(pCurrentTarget, pSkillsTxtRecord->wTgtOverlay, 2, 0, 0, 0, 0, 0);
                    }
                }
            }
        }
        else
        {
            pUnit->dwFlags |= 0x40;
        }
    }

    UNITS_SetTargetUnitForDynamicUnit(pUnit, pOldTarget);
    if (bHasTargetPos)
    {
        PATH_SetTargetPos(pUnit->pDynamicPath, nTargetX, nTargetY);
    }

    if (nX && !nY)
    {
        pUnit->dwInitSeed = nOldValue;
    }
}

// 0x004C6DE0
static void __stdcall SKILLS_SwapDualWieldSkill(D2ClientSkillArgsStrc* pArgs, D2UnitStrc* pUnit)
{
    if (pArgs->nSkillId != 0)
    {
        return;
    }

    D2InventoryStrc* pInventory = pUnit->pInventory;
    D2UnitStrc* pRightHand = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
    if (pRightHand && (!ITEMS_CanBeEquipped(pRightHand) || ITEMS_GetItemType(pRightHand) == ITEMTYPE_MISSILE_POTION))
    {
        pRightHand = NULL;
    }

    D2UnitStrc* pLeftHand = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
    if (pLeftHand && (!ITEMS_CanBeEquipped(pLeftHand) || ITEMS_GetItemType(pLeftHand) == ITEMTYPE_MISSILE_POTION))
    {
        pLeftHand = NULL;
    }

    if (ITEMSIsA(pRightHand, 0x2D) && ITEMSIsA(pLeftHand, 0x2D))
    {
        D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, SKILL_ATTACK, -1);
        if (!SKILLS_GetParam4(pSkill))
        {
            pArgs->nSkillId = 5;
            SKILLS_SetParam4(pSkill, 5);
            pSkill = SKILLS_GetSkillById(pUnit, SKILL_LEFTHANDSWING, -1);
        }
        else
        {
            SKILLS_SetParam4(pSkill, 0);
        }

        UNITS_SetUsedSkill(pUnit, pSkill);
    }
}

// 0x004C6EB0
int __fastcall SKILLS_StartSkillOnUnit(D2UnitStrc* pUnit, D2ClientSkillArgsStrc* pArgs)
{
    if (UNITS_CanDualWield(pUnit) && (!pUnit || pUnit->dwUnitType != UNIT_MONSTER))
    {
        SKILLS_SwapDualWieldSkill(pArgs, pUnit);
    }

    D2UnitStrc* pTarget = CUNIT_FindClientUnit(pArgs->nArg2, pArgs->nArg1);
    if (pTarget)
    {
        UNITS_SetTargetUnitForDynamicUnit(pUnit, pTarget);
        CUNIT_SetPathTargetToTargetUnit(pUnit, 0);
        return SKILLS_StartClientSkill(pArgs->nOwnerGUID, pArgs->nSkillLevel, pUnit, pArgs->nSkillId);
    }

    sub_00480C10_UnitEvent(7, pUnit, NULL, 0);
    LOG_11100(1, 2, 4, 0x40, ".\\SKILLS\\Skills.cpp", 0x7C2, "StartsStartSkillID - Invalid Target");
    return 0;
}

// 0x004C6F40
int __fastcall SKILLS_StartSkillAtPos(D2UnitStrc* pUnit, D2ClientSkillArgsStrc* pArgs)
{
    const int nX = pArgs->nArg1;
    const int nY = pArgs->nArg2;
    if (UNITS_CanDualWield(pUnit))
    {
        SKILLS_SwapDualWieldSkill(pArgs, pUnit);
    }

    PATH_SetTargetPos(pUnit->pDynamicPath, nX, nY);
    UNITS_UpdateDirectionAndSpeed(pUnit, nX, nY);
    D2MonStatsTxt* pMonStatsTxtRecord = NULL;
    const int nType = pUnit->dwUnitType;
    if (nType == 1)
    {
        pMonStatsTxtRecord = SKILLCLT_GetMonStatsTxtRecord(pUnit->dwClassId);
    }
    else if (nType == 0)
    {
        pMonStatsTxtRecord = NULL;
    }

    if (pMonStatsTxtRecord && pMonStatsTxtRecord->dwCode == 0x20204250)
    {
        D2PathDirectionStrc tDirection;
        tDirection.nDirection = (PATH_GetNewDirection(pUnit->pDynamicPath) + 0x38) % 64;
        D2COMMON_10160_PathUpdateDirection(pUnit->pDynamicPath, tDirection);
    }

    UNITS_SetTargetUnitForDynamicUnit(pUnit, NULL);
    return SKILLS_StartClientSkill(pArgs->nOwnerGUID, pArgs->nSkillLevel, pUnit, pArgs->nSkillId);
}

static inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = (unsigned __int64)pSeed->nHighSeed + (unsigned __int64)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

// 0x004C7000
static inline void __stdcall SKILLS_SpawnRing(D2MissileStrc* pAltParams, D2MissileStrc* pParams)
{
    if (pAltParams)
    {
        for (int i = 0; i < 64; ++i)
        {
            if (SEED_RollRandomNumber(&pParams->pOwner->pSeed) % 6)
            {
                pParams->nTargetX = gaRingTargetX[i];
                pParams->nTargetY = gaRingTargetY[i];
                MISSILE_CreateClientMissile(pParams);
            }
            else
            {
                pAltParams->nTargetX = gaRingTargetX[i];
                pAltParams->nTargetY = gaRingTargetY[i];
                MISSILE_CreateClientMissile(pAltParams);
            }
        }
    }
    else
    {
        for (int i = 0; i < 64; ++i)
        {
            pParams->nTargetX = gaRingTargetX[i];
            pParams->nTargetY = gaRingTargetY[i];
            if (pParams->nMissile == MISSILE_DIABFIRE)
                pParams->dwFlags ^= 0x4000;
            MISSILE_CreateClientMissile(pParams);
        }
    }
}

// 0x004C70D0
void __fastcall SKILLS_StartUnitEffect(D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nMissile, int nAltMissile,
    int nSkill, int nSkillLevel, int nVelocity)
{
    D2MissileStrc tParams;
    memset(&tParams, 0, sizeof(tParams));
    tParams.dwFlags = 3;
    tParams.nX = UNITS_GetUnitXPosition(pUnit);
    tParams.nY = UNITS_GetUnitYPosition(pUnit);
    tParams.nMissile = nMissile;
    tParams.pOwner = pOwner;
    tParams.nSkill = nSkill;
    tParams.nSkillLevel = nSkillLevel;
    if (nVelocity)
    {
        tParams.dwFlags |= 4;
        tParams.nVelocity = nVelocity;
    }
    if (nAltMissile == -1)
    {
        SKILLS_SpawnRing(0, &tParams);
        return;
    }
    D2MissileStrc tAltParams = tParams;
    tAltParams.nMissile = nAltMissile;
    SKILLS_SpawnRing(&tAltParams, &tParams);
}

// 0x004C71F0
void __fastcall SKILLS_CreateSpiralMissiles(int nCount, D2MissileStrc* pMissileParams)
{
    D2_ASSERT((nCount - 1) / 5 <= 7, 0x848);

    pMissileParams->nTargetX = 14;
    pMissileParams->nTargetY = -14;
    MISSILE_CreateClientMissile(pMissileParams);

    int nRemaining = nCount - 1;
    for (int i = 0; i < 7; i++)
    {
        if (!nRemaining)
        {
            break;
        }

        for (int j = 0; j < 4 && nRemaining > 0; j++)
        {
            pMissileParams->nTargetX = gaSpiralInnerX[j] * gaSpiralOuterA[i];
            pMissileParams->nTargetY = gaSpiralInnerY[j] * gaSpiralOuterB[i];
            MISSILE_CreateClientMissile(pMissileParams);
            pMissileParams->nTargetX = gaSpiralInnerX[j] * gaSpiralOuterB[i];
            pMissileParams->nTargetY = gaSpiralInnerY[j] * gaSpiralOuterA[i];
            MISSILE_CreateClientMissile(pMissileParams);
            nRemaining -= 2;
        }

        pMissileParams->nTargetX = gaSpiralOuterX[i];
        pMissileParams->nTargetY = gaSpiralOuterY[i];
        MISSILE_CreateClientMissile(pMissileParams);
        nRemaining -= 1;
    }
}

inline D2StatesTxt* SKILLS_GetStatesTxtRecord(int nStateId)
{
    if (nStateId >= 0 && nStateId < sgptDataTables->nStatesTxtRecordCount)
    {
        return &sgptDataTables->pStatesTxt[nStateId];
    }

    return 0;
}

// 0x004C72F0
void __fastcall SKILLS_RunStateActiveFuncs(D2UnitStrc* pUnit)
{
    if (!STATES_CheckStateMaskActiveOnUnit(pUnit))
    {
        return;
    }

    for (int i = 0; i < sgptDataTables->nActionStates; ++i)
    {
        const short nState = sgptDataTables->pActionStates[i];
        if (STATES_CheckState(pUnit, nState))
        {
            D2StatesTxt* pStatesTxtRecord = SKILLS_GetStatesTxtRecord(nState);
            if (pStatesTxtRecord && pStatesTxtRecord->wCltActiveFunc >= 0 && pStatesTxtRecord->wCltActiveFunc < gnClientSkillDoFuncs
                && gpfnClientSkillDoFuncs[pStatesTxtRecord->wCltActiveFunc])
            {
                int nA = 0;
                int nB = 1;
                D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, nState);
                if (pStatList)
                {
                    nA = STATLIST_GetStatValue(pStatList, STAT_MODIFIERLIST_SKILL, 0);
                    nB = STATLIST_GetStatValue(pStatList, STAT_MODIFIERLIST_LEVEL, 0);
                }
                gpfnClientSkillDoFuncs[pStatesTxtRecord->wCltActiveFunc](pUnit, nA, nB);
            }
        }
    }
}

// 0x004C7400
D2UnitStrc* __fastcall SKILLS_CreateTargetedMissile(D2UnitStrc* pUnit, int nMissile, int nSkill, int nSkillLevel,
    int nTargetX, int nTargetY)
{
    D2UnitStrc* pResult;
    if ((nTargetX && nTargetY) || (pResult = sub_004C52E0(pUnit, &nTargetX, &nTargetY)) != 0)
    {
        D2MissileStrc tMissileParams;
        memset(&tMissileParams, 0, sizeof(tMissileParams));
        tMissileParams.dwFlags = 1;
        tMissileParams.pOwner = pUnit;
        tMissileParams.nX = nTargetX;
        tMissileParams.nY = nTargetY;
        tMissileParams.nSkill = nSkill;
        tMissileParams.nSkillLevel = nSkillLevel;
        tMissileParams.nMissile = nMissile;
        pResult = MISSILE_CreateClientMissile(&tMissileParams);
    }
    return pResult;
}

// 0x004C7470
void __fastcall SKILLS_SetMissileDirection(D2UnitStrc* pMissile, int nDirection)
{
    PATH_SetDirection(pMissile->pDynamicPath, nDirection);
}

static inline unsigned int SEED_RollLimitedRandomNumberInline(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
    {
        return 0;
    }

    if ((nMax - 1) & nMax)
    {
        return SEED_RollRandomNumber(pSeed) % nMax;
    }

    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// 0x004C7480
void __fastcall SKILLS_SpawnMissileRing(D2UnitStrc* pUnit, D2MissileStrc* pMissileParams, int nRange, int nCount)
{
    int nDirection = SEED_RollRandomNumber(&pUnit->pSeed) & 3;
    const int nX = pMissileParams->nX;
    const int nY = pMissileParams->nY;
    for (int i = 0; i < nCount; ++i)
    {
        int nOffsetX;
        int nOffsetY;
        switch (nDirection)
        {
        case 0:
            nOffsetX = -16;
            nOffsetY = -16;
            break;
        case 1:
            nOffsetX = -16;
            nOffsetY = 16;
            break;
        case 2:
            nOffsetX = 16;
            nOffsetY = 16;
            break;
        case 3:
            nOffsetX = 16;
            nOffsetY = -16;
            break;
        default:
            nOffsetX = 0;
            nOffsetY = 0;
            break;
        }

        nDirection = (nDirection + 1) % 4;
        pMissileParams->nX = SEED_RollLimitedRandomNumberInline(&pUnit->pSeed, 2 * nRange) - nRange + nX;
        pMissileParams->nY = SEED_RollLimitedRandomNumberInline(&pUnit->pSeed, 2 * nRange) - nRange + nY;
        pMissileParams->nTargetX = pMissileParams->nX + nOffsetX;
        pMissileParams->nTargetY = pMissileParams->nY + nOffsetY;
        pMissileParams->pInitFunc = SKILLS_SetMissileDirection;
        pMissileParams->nInitArg = nDirection << 4;
        MISSILE_CreateClientMissile(pMissileParams);
    }
}

// 0x004C7630
int __fastcall SKILLS_RaiseTargetUnitEvent(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    int args[7];
    memset(args, 0, sizeof(args));
    args[0] = 0;
    args[1] = -1;
    int nType = 6;
    if (pTarget)
    {
        nType = pTarget->dwUnitType;
    }
    args[2] = nType;
    int nId;
    if (!pTarget)
    {
        nId = -1;
    }
    else
    {
        nId = pTarget->dwUnitId;
    }
    args[3] = nId;
    args[4] = 1;
    sub_00480C10_UnitEvent(0x16, pUnit, args, 1);
    return 1;
}

// 0x004C76A0
int __fastcall VIEW_GetWeaponClassMask(D2UnitStrc* pUnit)
{
    int nWeaponClassId = 0;
    COMPOSIT_GetWeaponClassId(pUnit, pUnit->pInventory, &nWeaponClassId, -1, 1);
    return nWeaponClassId == WEAPONCLASS_XBW ? 0x1F : 0;
}


// 0x004C76D0
void __fastcall SKILLS_ScaleFramePrecise(D2UnitStrc* pUnit, int nPercent)
{
    pUnit->nSeqCurrentFramePrecise = (pUnit->nSeqCurrentFramePrecise >> 8) * (100 - nPercent) / 100 << 8;
}

static inline int CLIENTS_GetUnitXInline(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nXPos;
    }
    return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
}

static inline int CLIENTS_GetUnitYInline(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos;
    }
    return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
}

// 0x004C7700
int __fastcall SKILLS_ScatterRequestsAroundTarget(D2UnitStrc* pMissile, int nMissile, int nCount, int nRange, int nSkill, int nSkillLevel)
{
    int nTargetX;
    int nTargetY;
    if (!ITEM_GetTargetPosition(pMissile, &nTargetX, &nTargetY))
    {
        return 0;
    }

    D2SeedStrc* pSeed = &pMissile->pSeed;
    SEED_InitLowSeed(pSeed, nTargetX);
    for (int i = 0; i < nCount; ++i)
    {
        const int nX = SEED_RollLimitedRandomNumberInline(pSeed, 2 * nRange) - nRange + nTargetX;
        const int nY = SEED_RollLimitedRandomNumberInline(pSeed, 2 * nRange) - nRange + nTargetY;
        if (PATH_ComputeSquaredDistance(CLIENTS_GetUnitXInline(pMissile), CLIENTS_GetUnitYInline(pMissile), nX, nY) >= 4)
        {
            MISSILE_SubmitOffsetRequest(pMissile, nMissile, 0, 0, nX, nY, nSkill, nSkillLevel, 0);
        }
    }

    return 1;
}

// 0x004C7950
void __fastcall SKILLS_AttachMoveSkillEndList(D2UnitStrc* pUnit)
{
    D2StatListStrc* pStatList = STATLIST_AllocStatList(0, 6, 0x32, !pUnit ? 6 : pUnit->dwUnitType, !pUnit ? -1 : pUnit->dwUnitId);
    if (pStatList)
    {
        STATLIST_SetStatRemoveCallback(pStatList, SKILLS_HandleMoveSkillEnd);
        D2COMMON_10475_PostStatToStatList(pUnit, pStatList, 1);
    }
}

// 0x004C7890
void __fastcall SKILLS_HandleMoveSkillEnd(D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
        return;
    if (STATES_CheckState(pUnit, STATE_SKILL_MOVE))
        return;
    if (SKILLS_GetFlags(pSkill) & 2)
        return;
    const int nSkillId = SKILLS_GetSkillIdFromSkill(pSkill, ".\\SKILLS\\Skills.cpp", 2365);
    D2SkillsTxt* pSkillsTxt = GetSkillRecord(nSkillId);
    if (!pSkillsTxt)
        return;
    switch (pSkillsTxt->wSrvDoFunc)
    {
    case 67:
        SKILLS_EndCharge(pUnit, nSkillId);
        break;
    case 77:
    case 78:
        SKILLSBAR_ResetLeapCollision(pUnit);
        break;
    case 76:
        SKILLS_EndLoopSoundSkill(pUnit, nSkillId);
        break;
    }
}

static inline D2SkillDescTxt* SKILLCLT_GetSkillDescTxtRecord(int nSkillDesc)
{
    if (nSkillDesc >= 0 && nSkillDesc < sgptDataTables->nSkillDescTxtRecordCount)
    {
        return &sgptDataTables->pSkillDescTxt[nSkillDesc];
    }
    return 0;
}

static inline D2SkillDescTxt* sub_004C7990_GetSkillDescFromSkillId(int nSkillId)
{
    D2SkillsTxt* pSkillsTxtRecord = SKILLCLT_GetSkillsTxtRecord(nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    return SKILLCLT_GetSkillDescTxtRecord(pSkillsTxtRecord->wSkillDesc);
}

// 0x004C7990
void __fastcall SKILLS_ApplySkillLevelBonus(D2UnitStrc* pUnit, int nA, int nB, unsigned char nC)
{
    D2_ASSERT(pUnit, 2410);
    D2_ASSERT(nA, 2411);
    D2_ASSERT(pUnit->pSkills, 2413);

    int nSkillId;
    D2SkillStrc* pSkill = SKILLS_GetFirstSkillFromSkillList(pUnit->pSkills);
    while (pSkill)
    {
        D2SkillStrc* pNextSkill = SKILLS_GetNextSkill(pSkill);
        D2SkillsTxt* pSkillsTxtRecord = SKILLCLT_GetSkillsTxtRecord(nSkillId = SKILLS_GetSkillIdFromSkill(pSkill, ".\\SKILLS\\Skills.cpp", 2420));
        if (!pSkillsTxtRecord)
        {
            continue;
        }

        D2SkillDescTxt* pSkillDescTxtRecord = sub_004C7990_GetSkillDescFromSkillId(nSkillId);
        if (!pSkillDescTxtRecord)
        {
            continue;
        }

        if (SKILLS_GetSkillLevel(pUnit, pSkill, 1) > 0 && SKILLS_IsEnhanceable(nSkillId)
            && (!nB || pSkillsTxtRecord->nEType == nB)
            && (nC == 4 || pSkillDescTxtRecord->nSkillPage == nC + 1)
            && SKILLS_GetOwnerGUIDFromSkill(pSkill) == -1)
        {
            D2Common_11031(pUnit, nSkillId, nA);

            D2SkillStrc* pUnitSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
            if (pUnitSkill && !SKILLS_GetSkillLevel(pUnit, pUnitSkill, 1))
            {
                SKILLS_RemoveSkill(pUnit, nSkillId, ".\\SKILLS\\Skills.cpp", 2465);
            }
        }

        pSkill = pNextSkill;
    }

    SKILLS_RefreshPassiveSkills(pUnit);
}

// 0x004C7B20
int __fastcall SKILLS_IsTargetPosClear(D2UnitStrc* pUnit, int nMissile)
{
    D2MissilesTxt* pMissilesTxtRecord = SKILLS_GetMissilesTxtRecord(nMissile);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    int nTargetX = 0;
    int nTargetY = 0;

    D2_ASSERT(pMissilesTxtRecord, 0x9BF);

    if (!pRoom)
    {
        return 0;
    }

    sub_004C52E0(pUnit, &nTargetX, &nTargetY);
    if (!nTargetX || !nTargetY)
    {
        return 0;
    }

    return !COLLISION_CheckMaskWithSizeXY(pRoom, nTargetX, nTargetY, pMissilesTxtRecord->nSize, pMissilesTxtRecord->nSize, 5);
}

// 0x004C7BD0
int __fastcall SKILLS_GetExtendedMeleeRange(D2UnitStrc* pUnit)
{
    return UNITS_GetMeleeRange(pUnit) + 4;
}

// 0x004C7BE0
void __fastcall SKILLS_ApplyClientSkillCalc(D2UnitStrc* pUnit, int nValue)
{
    D2StatListStrc* pStatList = STATLIST_AllocStatList(0, 4, 0, !pUnit ? 6 : pUnit->dwUnitType, !pUnit ? -1 : pUnit->dwUnitId);
    if (pStatList)
    {
        D2COMMON_10475_PostStatToStatList(pUnit, pStatList, 1);
        STATLIST_SetStatIfListIsValid(pStatList, STAT_ATTACKRATE, nValue, 0);
        UnitUpdateAnimRateAndVel(pUnit, ".\\SKILLS\\Skills.cpp", 0x9E5);
    }
}

extern void* gpfnClientStateEvents[2]; // 0x00727DB4

int __fastcall CUNITEVENT_AddCltUnitEvent(void* pArg1, int nArg2, int nArg3, int nArg4, void* pfnCallback, int nArg6, int nArg7); // 0x004DC110

// 0x004C7C40
int __fastcall SKILLS_CallClientStateEvent(void* pArg1, int nArg2, int nArg3, int nArg4, unsigned int nIndex, int nArg6, int nArg7)
{
    if (nIndex <= 1)
    {
        void* pfnCallback = gpfnClientStateEvents[nIndex];
        if (pfnCallback)
        {
            return CUNITEVENT_AddCltUnitEvent(pArg1, nArg2, nArg3, nArg4, pfnCallback, nArg6, nArg7);
        }
    }

    return 0;
}

// 0x004C7C80
int __cdecl SKILLS_GetMissilesTxtRecordCount()
{
    return sgptDataTables->nMissilesTxtRecordCount;
}

// 0x004C7C90
int __fastcall SKILLS_TestTarget11018(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
    if (!pTarget)
    {
        return 0;
    }

    return SKILLS_IsSelectableSoftCorpse(pTarget) != 0;
}

// 0x004C7CB0
int __fastcall SKILLS_BurstTargetCorpse(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
    if (!pTarget)
    {
        return 0;
    }

    if (pUnit)
    {
        pUnit->dwFlags |= 0x40;
    }

    MONSTER_SpawnBloodMissiles(pTarget, 5, 0);
    return 1;
}

inline D2SkillsTxt* DATATBLS_GetSkillsTxtRecord(int nSkillId)
{
    if (nSkillId >= 0 && nSkillId < sgptDataTables->nSkillsTxtRecordCount)
    {
        return &sgptDataTables->pSkillsTxt[nSkillId];
    }

    return 0;
}

// 0x004C7CF0
int __fastcall SKILLS_EvaluateClientSkillCalc(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxtRecord = DATATBLS_GetSkillsTxtRecord(nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    SKILLS_ApplyClientSkillCalc(pUnit, SKILLS_EvaluateSkillFormula(pUnit, pSkillsTxtRecord->dwCltCalc[0], nSkillId, nSkillLevel));
    return 1;
}

// 0x004C7D50
int __fastcall SKILLS_LeapToTarget(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if ((pUnit->dwSeqFrame & ~0xFF) < 0x600)
    {
        SOUNDINST_PlaySound(UNITSND_GetDirectionRate(pUnit, UNITS_GetHitClass(pUnit)), pUnit, 4, 0, 0);
        D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
        if (pTarget && pUnit->pDynamicPath)
        {
            PATH_SetDirectionToPoint(pUnit->pDynamicPath, CLIENTS_GetUnitX(pTarget), CLIENTS_GetUnitY(pTarget), 0);
        }
        return 1;
    }

    D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
    int nUnitId = -1;
    if (pTarget)
    {
        nUnitId = pTarget->dwUnitId;
    }
    D2UnitStrc* pDest = SKILLS_ScanFindUnit(pUnit, 0, 0, 3, 0, nUnitId, 0);
    if (pDest && pUnit->pDynamicPath)
    {
        PATH_SetDirectionToPoint(pUnit->pDynamicPath, CLIENTS_GetUnitX(pDest), CLIENTS_GetUnitY(pDest), 0);
    }
    return 1;
}

// 0x004C7E10
int __fastcall SKILLS_FireWeaponMissile(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pItem = UNITS_GetWeaponForSkill(pUnit, 1);
    if (!pItem)
    {
        return 0;
    }

    ITEMS_CheckIfThrowable(pItem);
    if ((pUnit->dwSeqFrame & ~0xFF) >= 0x900)
    {
        pUnit->dwFlags |= 0x40;
    }

    if (!ITEMS_CheckIfThrowable(pItem) && STATLIST_UnitGetItemStatOrSkillStatValue(pItem, STAT_ITEM_THROWABLE, 0))
    {
        return 0;
    }

    const int nMissile = ITEMS_GetMissileType(pItem);
    if (nMissile <= 0)
    {
        return 0;
    }

    if (nMissile >= sgptDataTables->nMissilesTxtRecordCount)
    {
        return 0;
    }

    if (ITEMSIsA(pItem, 0x26))
    {
        if (!MISSILE_SubmitOffsetRequest(pUnit, nMissile, 0, 0, 0, 0, nSkillId, nSkillLevel, 0))
        {
            return 0;
        }
    }
    else
    {
        AUTOMAP_RequestAtTarget(pUnit, nMissile, nSkillId, nSkillLevel);
    }
    return 1;
}

// 0x004C7EE0
int __fastcall SKILLS_TestTarget11019(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
    if (!pTarget)
    {
        return 0;
    }

    return SKILLS_IsFindItemCorpse(pTarget) != 0;
}

// 0x004C7F00
int __fastcall SKILLS_BurstSoftTargetCorpse(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
    if (!pTarget)
    {
        return 0;
    }

    if (!UNITS_IsSoftMonster(pTarget))
    {
        return 0;
    }

    if (pUnit)
    {
        pUnit->dwFlags |= 0x40;
    }

    MONSTER_SpawnBloodMissiles(pTarget, 5, 0);
    return 1;
}

// 0x004C7F50
int __fastcall SKILLS_SpawnPairAtTarget(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
    if (!pTarget)
    {
        return 0;
    }

    if (!UNITS_IsSoftMonster(pTarget))
    {
        return 0;
    }

    if (pUnit)
    {
        pUnit->dwFlags |= 0x40;
    }

    D2CoordStrc tCoord;
    tCoord.nX = CLIENTS_GetUnitX(pTarget);
    tCoord.nY = CLIENTS_GetUnitY(pTarget);

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
    if (!pRoom)
    {
        return 0;
    }

    pRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, tCoord.nX, tCoord.nY);
    if (!pRoom)
    {
        return 0;
    }

    if (!COLLISION_GetFreeCoordinates(pRoom, &tCoord, 2, 0x1000, 1))
    {
        return 0;
    }

    if (pTarget->dwUnitType != UNIT_MONSTER)
    {
        return 0;
    }

    int nMissile = pSkillsTxtRecord->wCltMissileA;
    D2MonStats2Txt* pMonStats2TxtRecord = UNITS_GetMonStats2TxtRecordFromMonsterId(pTarget->dwClassId);
    if (!pMonStats2TxtRecord)
    {
        return 0;
    }

    if (pMonStats2TxtRecord->nFlags[1] & gnBitMasks_006CE268[3])
    {
        nMissile = pSkillsTxtRecord->wCltMissileC;
    }
    else if (pMonStats2TxtRecord->nFlags[1] & gnBitMasks_006CE268[2])
    {
        nMissile = pSkillsTxtRecord->wCltMissileB;
    }

    if (nMissile >= 0 && nMissile < sgptDataTables->nMissilesTxtRecordCount)
    {
        D2MissileStrc tMissileParams;
        memset(&tMissileParams, 0, sizeof(tMissileParams));
        tMissileParams.dwFlags = 0x2001;
        tMissileParams.pOwner = pUnit;
        tMissileParams.nSkill = nSkillId;
        tMissileParams.nSkillLevel = nSkillLevel;
        tMissileParams.nMissile = nMissile;
        tMissileParams.nX = tCoord.nX;
        tMissileParams.nY = tCoord.nY;
        MISSILE_CreateClientMissile(&tMissileParams);
        tMissileParams.nMissile = MISSILE_CORPSEEXPLOSION;
        MISSILE_CreateClientMissile(&tMissileParams);
        return 1;
    }

    return 0;
}

inline int UNITS_GetXInline(D2UnitStrc* pUnit)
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

inline int UNITS_GetYInline(D2UnitStrc* pUnit)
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

static inline D2UnitStrc* SKILLS_FindDestinationById(D2UnitStrc* pUnit, int nUnitId)
{
    return SKILLS_ScanFindUnit(pUnit, 0, 0, 3, 3, nUnitId, 0);
}




// 0x004D16C0
void __fastcall SKILLS_SpawnOffsetMissile(int nUnitId, int nUnused, D2UnitStrc* pMissile, D2UnitStrc* pOwner)
{
    D2UnitStrc* pFound = CUNIT_FindClientUnit(nUnitId, 2);
    if (!pFound)
    {
        return;
    }

    const int nOffsetX = UNITS_GetUnitXPosition(pMissile) - UNITS_GetUnitXPosition(pFound);
    const int nOffsetY = UNITS_GetUnitYPosition(pMissile) - UNITS_GetUnitYPosition(pFound);

    D2MissileStrc tMissileParams;
    memset(&tMissileParams, 0, sizeof(tMissileParams));
    tMissileParams.pOwner = pOwner;
    tMissileParams.pOrigin = pMissile;
    tMissileParams.nSkill = MISSILE_GetSkill(pMissile);
    tMissileParams.nSkillLevel = MISSILE_GetLevel(pMissile);
    tMissileParams.nMissile = MISSILE_HFSPIRIT1;

    D2UnitStrc* pNewMissile = MISSILE_CreateClientMissile(&tMissileParams);
    if (pNewMissile)
    {
        PARTICLE_ResetGfxMotion(pNewMissile);
        GFXUTIL_SetMotionVectorA(pNewMissile, 0, 0, 0);
        GFXUTIL_SetMotionVectorB(pNewMissile, 0, 0, 2, 1);
        GFXUTIL_SetMotionVectorD(pNewMissile, 0, 0, 0, 1);
        MISSILE_SetTargetX(pNewMissile, nOffsetX);
        MISSILE_SetTargetY(pNewMissile, nOffsetY);
    }
}





int __fastcall SKILLSBAR_SkillCltDoLeap(D2UnitStrc*, int, int); // 0x004C8C60
int __fastcall SKILLSBAR_SkillCltDoLeapAttack(D2UnitStrc*, int, int); // 0x004C8ED0
int __fastcall SKILLSBAR_SkillCltDoCollide(D2UnitStrc*, int, int); // 0x004C9320
int __fastcall SKILLS_MissileAroundUnit(D2UnitStrc*, int, int); // 0x004C9490
extern "C" void __cdecl sub_004C97C0(); // 0x004C97C0
int __fastcall SKILLS_CltDoClearSeqSpeed(D2UnitStrc*, int, int); // 0x004E0A30
int __fastcall GFXUTIL_CltDoSetAnimFrameFromCalc(D2UnitStrc*, int, int); // 0x004E0F40
int __fastcall MISSILE_SkillDoClearTarget(D2UnitStrc*, int, int); // 0x004E1090
extern "C" void __cdecl sub_004E1120(); // 0x004E1120
int __fastcall SKILLS_CltDoMissilePair(D2UnitStrc*, int, int); // 0x004E1620
int __fastcall SKILLS_SpawnSkillMissileRing(D2UnitStrc*, int, int); // 0x004E1770
int __fastcall SKILLS_CltDoChargedMissile(D2UnitStrc*, int, int); // 0x004E1A20
extern "C" void __cdecl PLRSKILLS_FireAtTarget(); // 0x004E1B10
int __fastcall SKILLSMON_FireVolley(D2UnitStrc*, int, int); // 0x004E1D30
int __fastcall SKILLSMON_ChargeFrames(D2UnitStrc*, int, int); // 0x004E1E50
int __fastcall SKILLDESC_CltDoMissileWall(D2UnitStrc*, int, int); // 0x004E1FF0
int __fastcall SKILLSMON_MissileRing(D2UnitStrc*, int, int); // 0x004E21D0
int __fastcall SKILLSMON_RepeatOnTarget(D2UnitStrc*, int, int); // 0x004E2410
int __fastcall SKILLSMON_SpreadTwoMissiles(D2UnitStrc*, int, int); // 0x004E2530
int __fastcall SKILLDESC_CltDoFrameSteps(D2UnitStrc*, int, int); // 0x004E2630
int __fastcall SKILLSMON_StreamAtTarget(D2UnitStrc*, int, int); // 0x004E26C0
int __fastcall SKILLDESC_CltDoComponentMissileA(D2UnitStrc*, int, int); // 0x004E2A40
int __fastcall SKILLDESC_CltDoComponentMissileB(D2UnitStrc*, int, int); // 0x004E2B30
int __fastcall SKILLDESC_CltDoWeaponOrSkillMissile(D2UnitStrc*, int, int); // 0x004E2C20
int __fastcall GFXUTIL_CltDoTest(D2UnitStrc*, int, int); // 0x004E3330
int __fastcall MISSILE_StartMissileEffect(D2UnitStrc*, int, int); // 0x004E34E0
int __fastcall SKILLSMON_FlankTarget(D2UnitStrc*, int, int); // 0x004E3590
int __fastcall SKILLDESC_CltDoMissileAtTargetOffset(D2UnitStrc*, int, int); // 0x004E37C0
int __fastcall SKILLDESC_CltDoMissileIfCollision(D2UnitStrc*, int, int); // 0x004E3910
int __fastcall SKILLDESC_CltDoFirstMissile(D2UnitStrc*, int, int); // 0x004E3A30
int __fastcall SKILLDESC_CltDoScatterMissile(D2UnitStrc*, int, int); // 0x004E3EB0
int __fastcall SKILLDESC_CltDoTurnedMissile(D2UnitStrc*, int, int); // 0x004EFCF0
int __fastcall SKILLDESC_CltDoLobMissile(D2UnitStrc*, int, int); // 0x004EFDF0
extern "C" void __cdecl sub_004F0050(); // 0x004F0050
int __fastcall SKILLSEMON_CltMissileRequest(D2UnitStrc*, int, int); // 0x004F03C0
int __fastcall SKILLSEMON_CreateTargetMissile(D2UnitStrc*, int, int); // 0x004F0430
int __fastcall SKILLSMON_SetParamTimes(D2UnitStrc*, int, int); // 0x004F0710
extern "C" void __cdecl sub_004F0830(); // 0x004F0830
int __fastcall SKILLSMON_TimedMissile(D2UnitStrc*, int, int); // 0x004F0B50
int __fastcall SKILLSMON_RequestAtSkillPos(D2UnitStrc*, int, int); // 0x004F0CD0
int __fastcall SKILLSMON_MoveToSkillPos(D2UnitStrc*, int, int); // 0x004F0E30
int __fastcall SKILLSEMON_UpdateRiderPath(D2UnitStrc*, int, int); // 0x004F0EF0
extern "C" void __cdecl sub_004F0F30(); // 0x004F0F30
int __fastcall SKILLSMON_MissileFromTarget(D2UnitStrc*, int, int); // 0x004F1120
int __fastcall SKILLDESC_CltDoMissileLine(D2UnitStrc*, int, int); // 0x004F11D0
int __fastcall SKILLDESC_CltDoFirstMissileTurned(D2UnitStrc*, int, int); // 0x004F1370
int __fastcall SKILLS_MissilesOnUnitsInRadius(D2UnitStrc*, int, int); // 0x004F1430
int __fastcall SKILLDESC_CltDoMissileFanA(D2UnitStrc*, int, int); // 0x004F1850
int __fastcall SKILLDESC_CltDoMissileFanB(D2UnitStrc*, int, int); // 0x004F18F0
int __fastcall SKILLDESC_CltDoMissileFanC(D2UnitStrc*, int, int); // 0x004F1990
int __fastcall SKILLS_CltDoSpray(D2UnitStrc*, int, int); // 0x004F1C80
int __fastcall PLRSKILLS_MotionMissiles(D2UnitStrc*, int, int); // 0x004F1D80
int __fastcall SKILLS_FireTwinCltMissiles(D2UnitStrc*, int, int); // 0x004F1F20
int __fastcall SKILLS_CheckTargetSetFlag(D2UnitStrc*, int, int); // 0x004F2060
int __fastcall SKILLDESC_CltDoMissileRows(D2UnitStrc*, int, int); // 0x004F2340
int __fastcall SKILLDESC_CltDoRepeatMissile(D2UnitStrc*, int, int); // 0x004F25A0
int __fastcall SKILLDESC_CltDoTargetMissile(D2UnitStrc*, int, int); // 0x004F2720
int __fastcall SKILLSMON_StreamFromTarget(D2UnitStrc*, int, int); // 0x004F2790
int __fastcall SKILLDESC_CltDoMissileScatterAtTarget(D2UnitStrc*, int, int); // 0x004F29F0
int __fastcall SKILLDESC_CltDoUnitEffect(D2UnitStrc*, int, int); // 0x004F2E90
int __fastcall SKILLS_CltMissileRing(D2UnitStrc*, int, int); // 0x004F2F20
int __fastcall SKILLS_CltMissileRing2(D2UnitStrc*, int, int); // 0x004F2FE0
int __fastcall SKILLDESC_CltDoTargetPrgOverlay(D2UnitStrc*, int, int); // 0x004F30A0
int __fastcall SKILLDESC_CltDoPrgOverlay(D2UnitStrc*, int, int); // 0x004F31A0
int __fastcall SKILLDESC_CltDoPositionMissile(D2UnitStrc*, int, int); // 0x004F33B0
int __fastcall SKILLS_CltMissileBurst(D2UnitStrc*, int, int); // 0x004F3430
int __fastcall SKILLSMON_LightAtTarget(D2UnitStrc*, int, int); // 0x004F3530
int __fastcall SKILLDESC_CltDoParamMissile(D2UnitStrc*, int, int); // 0x004F38D0
int __fastcall SKILLSMON_UseSkillParamsA(D2UnitStrc*, int, int); // 0x004F3C80
int __fastcall SKILLSMON_UseSkillParamsB(D2UnitStrc*, int, int); // 0x004F3E50
int __fastcall SKILLS_DoSkillSound(D2UnitStrc*, int, int); // 0x004F4590
int __fastcall SKILLSMON_MissileLine(D2UnitStrc*, int, int); // 0x004F4610
int __fastcall SKILLDESC_CltDoTargetedMissile(D2UnitStrc*, int, int); // 0x004F47B0
int __fastcall SKILLDESC_CltDoMirrorMissiles(D2UnitStrc*, int, int); // 0x004F48F0
int __fastcall SKILLSBAR_SkillCltStartPosition(D2UnitStrc*, int, int); // 0x004C83C0
int __fastcall SKILLSBAR_SkillCltStartLeap(D2UnitStrc*, int, int); // 0x004C8D90
int __fastcall SKILLSBAR_SkillCltStartRun(D2UnitStrc*, int, int); // 0x004C9120
int __fastcall GFXUTIL_CltStartClearCollision(D2UnitStrc*, int, int); // 0x004E0BD0
int __fastcall GFXUTIL_CltStartPathToTarget(D2UnitStrc*, int, int); // 0x004E0EB0
int __fastcall PLRSKILLS_SkillStartMarkTarget(D2UnitStrc*, int, int); // 0x004E0FD0
int __fastcall SKILLS_ClearTargetFlags(D2UnitStrc*, int, int); // 0x004E12D0
int __fastcall SKILLS_SetTargetFlags(D2UnitStrc*, int, int); // 0x004E1720
int __fastcall SKILLS_NeedTarget(D2UnitStrc*, int, int); // 0x004E1740
int __fastcall MISSILE_SkillStartCltCalc(D2UnitStrc*, int, int); // 0x004E18F0
extern "C" void __cdecl sub_004E2320(); // 0x004E2320
int __fastcall GFXUTIL_CltDoMissileA(D2UnitStrc*, int, int); // 0x004E24D0
int __fastcall MISSILE_SkillStartSpawnRing(D2UnitStrc*, int, int); // 0x004E27C0
int __fastcall SKILLDESC_CltDoPrgState(D2UnitStrc*, int, int); // 0x004E3060
int __fastcall MISSILE_CheckTargetInRange(D2UnitStrc*, int, int); // 0x004E3350
int __fastcall SKILLSMON_CheckTargetRoom(D2UnitStrc*, int, int); // 0x004E39A0
int __fastcall SKILLDESC_CltDoSoundMissile(D2UnitStrc*, int, int); // 0x004F0160
int __fastcall SKILLDESC_CltDoDirectionMissile(D2UnitStrc*, int, int); // 0x004F01F0
int __fastcall SKILLSMON_RequestMissile(D2UnitStrc*, int, int); // 0x004F0350
extern "C" void __cdecl SKILLSEMON_CltMissileFan(); // 0x004F0650
int __fastcall SKILLSMON_StartTimedState(D2UnitStrc*, int, int); // 0x004F0AB0
int __fastcall SKILLSMON_StoreTargetPos(D2UnitStrc*, int, int); // 0x004F0C20
int __fastcall SKILLSMON_StoreTargetInfo(D2UnitStrc*, int, int); // 0x004F0DD0
int __fastcall SKILLS_AuraStateOverlay(D2UnitStrc*, int, int); // 0x004F1640
int __fastcall GFXUTIL_CltDoSetParamFromCalc(D2UnitStrc*, int, int); // 0x004F20C0
int __fastcall SKILLS_StartStateListEntry(D2UnitStrc*, int, int); // 0x004F2590
int __fastcall SKILLSEMON_ApplyCltCalc(D2UnitStrc*, int, int); // 0x004F26D0
int __fastcall GFXUTIL_CltDoMissileC(D2UnitStrc*, int, int); // 0x004F34D0
int __fastcall SKILLDESC_CltStartMissileC(D2UnitStrc*, int, int); // 0x004F3810
int __fastcall SKILLS_SetTargetPosParams(D2UnitStrc*, int, int); // 0x004F3870
int __fastcall SKILLDESC_CltStartSetTargetParams(D2UnitStrc*, int, int); // 0x004F39A0
int __fastcall SKILLSMON_CheckTargetRoom2(D2UnitStrc*, int, int); // 0x004F3EB0
int __fastcall SKILLSNEC_CheckNecromancerSkill(D2UnitStrc*, int, int); // 0x004F3F50
int __fastcall PLRSKILLS_MissileByOverlay(D2UnitStrc*, int, int); // 0x004F4000
int __fastcall SKILLS_CanThrowCheck(D2UnitStrc*, int, int); // 0x004F4140
int __fastcall SKILLS_ClearSkillParam(D2UnitStrc*, int, int); // 0x004F4150
extern "C" void __cdecl sub_004F4170(); // 0x004F4170
extern "C" void __cdecl sub_004F42E0(); // 0x004F42E0
int __fastcall SKILLS_InitializeSkillTarget(D2UnitStrc*, int, int); // 0x004F4450
int __fastcall SKILLSAMA_CltDoRepeatAttack(D2UnitStrc*, int, int); // 0x004F4C20
int __fastcall SKILLSPAL_StartCharge(D2UnitStrc*, int, int); // 0x004C9B40
int __fastcall SKILLSMON_CreateTargetMissile(D2UnitStrc*, int, int); // 0x004E3720
int __fastcall SKILLSMON_ClearUsedSkillFlags(D2UnitStrc*, int, int); // 0x004E1E30
int __fastcall SKILLDESC_CltDoChargedMissile(D2UnitStrc*, int, int); // 0x004F4A30
int __fastcall SKILLDESC_CreateMissileAtTarget(D2UnitStrc*, int, int); // 0x004F4D90
int __fastcall SKILLDESC_CanTargetHostile(D2UnitStrc*, int, int); // 0x004F2010
int __fastcall SKILLDESC_IsAuraStateOff(D2UnitStrc*, int, int); // 0x004F23E0
int __fastcall SKILLDESC_IsTargetPlayerOrMonster(D2UnitStrc*, int, int); // 0x004F2870
int __fastcall GFXUTIL_CltDoResetActionFrame(D2UnitStrc*, int, int); // 0x004E0C60
int __fastcall GFXUTIL_CltDoResetActionFrame2(D2UnitStrc*, int, int); // 0x004E12F0
int __fastcall SKILLDESC_DecrementParam(D2UnitStrc*, int, int); // 0x004F2160
int __fastcall GFXUTIL_SkillDoFrameOffset(D2UnitStrc*, int, int); // 0x004E0D40
int __fastcall SKILLDESC_VolleyAtTarget(D2UnitStrc*, int, int); // 0x004E2F40
int __fastcall SKILLDESC_MissileAtTargetUnit(D2UnitStrc*, int, int); // 0x004E3C50
int __fastcall GFXUTIL_SkillStartPlace(D2UnitStrc*, int, int); // 0x004E0A40
int __fastcall GFXUTIL_SetSkillTargetPos(D2UnitStrc*, int, int); // 0x004E0C90
int __fastcall SKILLS_CastMissileBurst(D2UnitStrc*, int, int); // 0x004E1320

#pragma pack(push, 1)
struct d2data_006DADDC_t
{
    unsigned char b0[4];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct d2data_006DADFC_t
{
    unsigned char b0[4];
};
#pragma pack(pop)

extern "C" const struct d2data_006DADDC_t gData_006DADDC; // 0x006DADDC
extern "C" const struct d2data_006DADFC_t gData_006DADFC; // 0x006DADFC

extern const int gaSpiralOuterY[7] = { 0, 0, 20, -20, 14, 14, -14 }; // 0x006DADC0

extern "C" const struct d2data_006DADDC_t gData_006DADDC = {
    { 0xF2, 0xFF, 0xFF, 0xFF }
}; // 0x006DADDC

extern const int gaSpiralOuterX[7] = { 20, -20, 0, 0, 14, -14, -14 }; // 0x006DADE0

extern "C" const struct d2data_006DADFC_t gData_006DADFC = {
    { 0x0E }
}; // 0x006DADFC

extern const int gaSpiralOuterB[7] = { 8, 2, 11, 4, 13, 6, 9 }; // 0x006DAE00

extern const int gaSpiralInnerY[4] = { -1, -1, 1, 1 }; // 0x006DAE1C

extern const int gaSpiralOuterA[7] = { 18, 20, 17, 20, 15, 19, 18 }; // 0x006DAE2C

extern const int gaSpiralInnerX[4] = { -1, 1, 1, -1 }; // 0x006DAE48

extern int gnClientSkillDoFuncs = 130; // 0x00727DB0

extern const int gaRingTargetY[64] = {
    0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
    30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
    0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
    -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2
}; // 0x006DABC0

extern const int gaRingTargetX[64] = {
    30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
    0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
    -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
    0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29
}; // 0x006DACC0

extern CLIENTSKILLDOFN gpfnClientSkillDoFuncs[130] = {
    0, (CLIENTSKILLDOFN)&SKILLS_UseBowOrCallTarget, (CLIENTSKILLDOFN)&SKILLS_ThrowWeapon, (CLIENTSKILLDOFN)&SKILLS_CheckTargetSetFlag, (CLIENTSKILLDOFN)&SKILLDESC_DecrementParam, (CLIENTSKILLDOFN)&SKILLDESC_CltDoMissileRows, (CLIENTSKILLDOFN)&SKILLDESC_CltDoRepeatMissile, (CLIENTSKILLDOFN)&SKILLDESC_CltDoTargetMissile, (CLIENTSKILLDOFN)&SKILLSMON_StreamFromTarget, (CLIENTSKILLDOFN)&SKILLDESC_CltDoMissileScatterAtTarget, (CLIENTSKILLDOFN)&SKILLDESC_CltDoUnitEffect, (CLIENTSKILLDOFN)&SKILLS_CltMissileRing, (CLIENTSKILLDOFN)&SKILLDESC_CltDoTargetPrgOverlay, (CLIENTSKILLDOFN)&SKILLDESC_CltDoPrgOverlay, (CLIENTSKILLDOFN)&SKILLDESC_CltDoPositionMissile, (CLIENTSKILLDOFN)&SKILLS_CltMissileBurst,
    (CLIENTSKILLDOFN)&SKILLS_DoSkillSound, (CLIENTSKILLDOFN)&SKILLSMON_MissileLine, (CLIENTSKILLDOFN)&SKILLDESC_CltDoTargetedMissile, (CLIENTSKILLDOFN)&SKILLDESC_CltDoMirrorMissiles, (CLIENTSKILLDOFN)&SKILLDESC_CltDoChargedMissile, (CLIENTSKILLDOFN)&SKILLSAMA_CltDoRepeatAttack, (CLIENTSKILLDOFN)&SKILLDESC_CreateMissileAtTarget, (CLIENTSKILLDOFN)&SKILLDESC_VolleyAtTarget, (CLIENTSKILLDOFN)&GFXUTIL_CltDoTest, (CLIENTSKILLDOFN)&MISSILE_StartMissileEffect, (CLIENTSKILLDOFN)&SKILLSMON_FlankTarget, (CLIENTSKILLDOFN)&SKILLSMON_CreateTargetMissile, (CLIENTSKILLDOFN)&SKILLDESC_CltDoMissileIfCollision, (CLIENTSKILLDOFN)&SKILLDESC_CltDoFirstMissile, (CLIENTSKILLDOFN)&SKILLSMON_LightAtTarget, (CLIENTSKILLDOFN)&SKILLDESC_CltDoParamMissile,
    (CLIENTSKILLDOFN)&SKILLSMON_UseSkillParamsA, (CLIENTSKILLDOFN)&SKILLSMON_UseSkillParamsB, (CLIENTSKILLDOFN)&SKILLS_MissileAroundUnit, (CLIENTSKILLDOFN)&MISSILE_SkillStartAtTargetPos, (CLIENTSKILLDOFN)&SKILLS_CreateMissileAtTarget, (CLIENTSKILLDOFN)&SKILLS_CltDoCharge, (CLIENTSKILLDOFN)&SKILLS_BurstTargetCorpse, (CLIENTSKILLDOFN)&SKILLS_LeapToTarget, (CLIENTSKILLDOFN)&SKILLS_BurstSoftTargetCorpse, (CLIENTSKILLDOFN)&SKILLS_SpawnPairAtTarget, (CLIENTSKILLDOFN)&SKILLS_FireWeaponMissile, (CLIENTSKILLDOFN)&SKILLSBAR_SkillCltDoLeap, (CLIENTSKILLDOFN)&SKILLSBAR_SkillCltDoLeapAttack, (CLIENTSKILLDOFN)&SKILLSBAR_SkillCltDoCollide, (CLIENTSKILLDOFN)&SKILLS_CltDoClearSeqSpeed, (CLIENTSKILLDOFN)&GFXUTIL_CltDoResetActionFrame,
    (CLIENTSKILLDOFN)&GFXUTIL_SkillDoFrameOffset, (CLIENTSKILLDOFN)&GFXUTIL_CltDoSetAnimFrameFromCalc, (CLIENTSKILLDOFN)&MISSILE_SkillDoClearTarget, (CLIENTSKILLDOFN)&sub_004E1120, (CLIENTSKILLDOFN)&GFXUTIL_CltDoResetActionFrame2, (CLIENTSKILLDOFN)&SKILLS_CastMissileBurst, (CLIENTSKILLDOFN)&SKILLS_CltDoMissilePair, (CLIENTSKILLDOFN)&SKILLS_SpawnSkillMissileRing, (CLIENTSKILLDOFN)&SKILLS_CltDoChargedMissile, (CLIENTSKILLDOFN)&PLRSKILLS_FireAtTarget, (CLIENTSKILLDOFN)&SKILLSMON_FireVolley, (CLIENTSKILLDOFN)&SKILLSMON_ChargeFrames, (CLIENTSKILLDOFN)&SKILLDESC_CltDoMissileWall, (CLIENTSKILLDOFN)&SKILLSMON_MissileRing, (CLIENTSKILLDOFN)&SKILLSMON_RepeatOnTarget, (CLIENTSKILLDOFN)&SKILLSMON_SpreadTwoMissiles,
    (CLIENTSKILLDOFN)&SKILLDESC_CltDoFrameSteps, (CLIENTSKILLDOFN)&SKILLSMON_StreamAtTarget, (CLIENTSKILLDOFN)&SKILLDESC_CltDoWeaponOrSkillMissile, (CLIENTSKILLDOFN)&SKILLDESC_CltDoMissileFanA, (CLIENTSKILLDOFN)&SKILLDESC_CltDoMissileFanB, (CLIENTSKILLDOFN)&SKILLDESC_CltDoMissileFanC, (CLIENTSKILLDOFN)&SKILLDESC_CltDoTurnedMissile, (CLIENTSKILLDOFN)&SKILLDESC_CltDoLobMissile, (CLIENTSKILLDOFN)&sub_004F0050, (CLIENTSKILLDOFN)&SKILLSEMON_CltMissileRequest, (CLIENTSKILLDOFN)&SKILLSEMON_CreateTargetMissile, (CLIENTSKILLDOFN)&SKILLSMON_SetParamTimes, (CLIENTSKILLDOFN)&sub_004F0830, (CLIENTSKILLDOFN)&SKILLSMON_TimedMissile, (CLIENTSKILLDOFN)&SKILLSMON_RequestAtSkillPos, (CLIENTSKILLDOFN)&SKILLSMON_MoveToSkillPos,
    (CLIENTSKILLDOFN)&SKILLDESC_CltDoMissileLine, (CLIENTSKILLDOFN)&SKILLDESC_CltDoFirstMissileTurned, (CLIENTSKILLDOFN)&SKILLS_MissilesOnUnitsInRadius, (CLIENTSKILLDOFN)&SKILLS_CltMissileRing2, (CLIENTSKILLDOFN)&SKILLDESC_MissileAtTargetUnit, (CLIENTSKILLDOFN)&SKILLS_TickEvent, (CLIENTSKILLDOFN)&sub_004C97C0, (CLIENTSKILLDOFN)&SKILLDESC_CltDoScatterMissile, (CLIENTSKILLDOFN)&SKILLSEMON_UpdateRiderPath, (CLIENTSKILLDOFN)&sub_004F0F30, (CLIENTSKILLDOFN)&SKILLS_CltDoSpray, (CLIENTSKILLDOFN)&SKILLS_FireTwinCltMissiles, (CLIENTSKILLDOFN)&PLRSKILLS_MotionMissiles, (CLIENTSKILLDOFN)&SKILLSMON_MissileFromTarget, (CLIENTSKILLDOFN)&SKILLDESC_CltDoComponentMissileA, (CLIENTSKILLDOFN)&SKILLDESC_CltDoComponentMissileB,
    (CLIENTSKILLDOFN)&SKILLDESC_CltDoMissileAtTargetOffset
}; // 0x00727BA8

extern int gnClientSkillStartFuncs = 70; // 0x00727A8C

extern CLIENTSKILLSTARTFN gpfnClientSkillStartFuncs[70] = {
    0, (CLIENTSKILLSTARTFN)&SKILLS_CheckWeaponStart, (CLIENTSKILLSTARTFN)&SKILLS_CheckThrowStart, (CLIENTSKILLSTARTFN)&SKILLS_CheckPetTarget, (CLIENTSKILLSTARTFN)&sub_004C6020_AlwaysOne, (CLIENTSKILLSTARTFN)&SKILLDESC_CanTargetHostile, (CLIENTSKILLSTARTFN)&GFXUTIL_CltDoSetParamFromCalc, (CLIENTSKILLSTARTFN)&SKILLDESC_IsAuraStateOff, (CLIENTSKILLSTARTFN)&SKILLS_StartStateListEntry, (CLIENTSKILLSTARTFN)&SKILLSEMON_ApplyCltCalc, (CLIENTSKILLSTARTFN)&SKILLDESC_IsTargetPlayerOrMonster, (CLIENTSKILLSTARTFN)&SKILLS_CanThrowCheck, (CLIENTSKILLSTARTFN)&SKILLS_ClearSkillParam, (CLIENTSKILLSTARTFN)&sub_004F4170, (CLIENTSKILLSTARTFN)&sub_004F42E0, (CLIENTSKILLSTARTFN)&SKILLDESC_CltDoPrgState,
    (CLIENTSKILLSTARTFN)&MISSILE_CheckTargetInRange, (CLIENTSKILLSTARTFN)&SKILLSMON_CheckTargetRoom, (CLIENTSKILLSTARTFN)&GFXUTIL_CltDoMissileC, (CLIENTSKILLSTARTFN)&SKILLDESC_CltStartMissileC, (CLIENTSKILLSTARTFN)&SKILLS_SetTargetPosParams, (CLIENTSKILLSTARTFN)&SKILLDESC_CltStartSetTargetParams, (CLIENTSKILLSTARTFN)&SKILLSMON_CheckTargetRoom2, (CLIENTSKILLSTARTFN)&SKILLSNEC_CheckNecromancerSkill, (CLIENTSKILLSTARTFN)&PLRSKILLS_MissileByOverlay, (CLIENTSKILLSTARTFN)&SKILLSPAL_StartCharge, (CLIENTSKILLSTARTFN)&SKILLS_TestTarget11018, (CLIENTSKILLSTARTFN)&SKILLS_EvaluateClientSkillCalc, (CLIENTSKILLSTARTFN)&SKILLS_TestTarget11019, (CLIENTSKILLSTARTFN)&SKILLSBAR_SkillCltStartPosition, (CLIENTSKILLSTARTFN)&SKILLSBAR_SkillCltStartLeap, (CLIENTSKILLSTARTFN)&SKILLSBAR_SkillCltStartRun,
    (CLIENTSKILLSTARTFN)&GFXUTIL_SkillStartPlace, (CLIENTSKILLSTARTFN)&GFXUTIL_CltStartClearCollision, (CLIENTSKILLSTARTFN)&GFXUTIL_SetSkillTargetPos, (CLIENTSKILLSTARTFN)&GFXUTIL_CltStartPathToTarget, (CLIENTSKILLSTARTFN)&PLRSKILLS_SkillStartMarkTarget, (CLIENTSKILLSTARTFN)&SKILLS_ClearTargetFlags, (CLIENTSKILLSTARTFN)&SKILLS_SetTargetFlags, (CLIENTSKILLSTARTFN)&SKILLS_NeedTarget, (CLIENTSKILLSTARTFN)&MISSILE_SkillStartCltCalc, (CLIENTSKILLSTARTFN)&SKILLSMON_ClearUsedSkillFlags, (CLIENTSKILLSTARTFN)&sub_004E2320, (CLIENTSKILLSTARTFN)&GFXUTIL_CltDoMissileA, (CLIENTSKILLSTARTFN)&MISSILE_SkillStartSpawnRing, (CLIENTSKILLSTARTFN)&SKILLS_AuraStateOverlay, (CLIENTSKILLSTARTFN)&SKILLDESC_CltDoSoundMissile, (CLIENTSKILLSTARTFN)&SKILLDESC_CltDoDirectionMissile,
    (CLIENTSKILLSTARTFN)&SKILLSMON_RequestMissile, (CLIENTSKILLSTARTFN)&SKILLSEMON_CltMissileFan, (CLIENTSKILLSTARTFN)&SKILLSMON_StoreTargetPos, (CLIENTSKILLSTARTFN)&SKILLSMON_StoreTargetInfo, (CLIENTSKILLSTARTFN)&SKILLSMON_StartTimedState, (CLIENTSKILLSTARTFN)&SKILLS_InitializeSkillTarget
}; // 0x00727A90
