#include "D2Common.h"
#include "D2CommonInternal.h"
#include "D2StatIds.h"
#include "D2Win32Base.h"
#include "D2StormLink.h"
#include "D2CmpCache.h"
#include "D2Unicode.h"
#include "D2Drlg.h"
#include "D2DrlgRooms.h"
#include "D2DrlgTiles.h"
#include "D2MissileDamage.h"
#include "D2Path.h"
#include "D2Win32Types.h"
#include "D2TxtTables.h"
#include "D2Structs.h"
#include "D2DataTbls.h"
#include "D2Txt.h"
#include "D2Skills.h"
#include "D2MissileData.h"
#include "D2ClientApi.h"
#include "D2LanguageNames.h"

struct D2PoolSystemStrc;
extern D2DataTablesStrc* sgptDataTables;                                                                    // 0x00744304

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize);                                // 0x00681EF0

void* __fastcall FOG_AllocPool(D2PoolSystemStrc* pMemPool, int nSize, const char* szFile, int nLine, int n0);    // 0x0040B430

int __fastcall FOG_FreePool(D2PoolSystemStrc* pMemPool, void* pFree, const char* szFile, int nLine, int n0); // 0x0040B480

extern const unsigned int gdwBitMasks[]; // 0x006CE268

#define D2_MAX(a, b) (((a) > (b)) ? (a) : (b))

#define D2_MIN(a, b) (((a) < (b)) ? (a) : (b))

int __stdcall STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer); // 0x00625480

int __stdcall MONSTERS_GetHirelingTypeId(D2UnitStrc* pHireling); // 0x0063EE90

int __stdcall SKILLS_GetElementalLength(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bFlag); // 0x00644F20

int __stdcall SKILLS_GetWeaponMasteryBonus(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType); // 0x00645830

D2UnitStrc* __stdcall UNITS_GetEquippedWeaponFromMonster(D2UnitStrc* pMonster); // 0x00622830

void __stdcall UNITS_MergeDualWieldWeaponStatLists(D2UnitStrc* pUnit, int bSet); // 0x00623C80

void __stdcall sub_00622E90_Nop(D2UnitStrc* pUnit, int nUnused); // 0x00622E90

int __stdcall SKILLS_GetMinPhysDamage(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bAddWeaponDamage); // 0x00647BC0

int __stdcall SKILLS_GetMaxPhysDamage(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bAddWeaponDamage); // 0x00647D00

int __stdcall SKILLS_GetMinElemDamage(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery); // 0x00644D50

int __stdcall SKILLS_GetMaxElemDamage(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery); // 0x00644E40

struct D2MissileDataStrc;
struct D2MissileStreamStrc;

struct D2MissilesTxt;

struct D2StatStrc;

struct D2MissileDamageDataStrc;

#pragma pack(push, 1)

#pragma pack(pop)

typedef char check_pointer_width[sizeof(void*)==4?1:-1];

void __stdcall MISSILE_SetTotalFrames(D2UnitStrc* pMissile, int nTotalFrames); // 0x0064A2B0

void __stdcall MISSILE_SetCurrentFrame(D2UnitStrc* pMissile, int nCurrentFrame); // 0x0064A330

void __stdcall MISSILE_SetActivateFrame(D2UnitStrc* pMissile, int nActivateFrame); // 0x0064A5F0

void __stdcall MISSILE_SetAnimSpeed(D2UnitStrc* pMissile, int nAnimSpeed); // 0x0064A690

extern D2DataTablesStrc* gpDataTables_00744304; // 0x00744304

extern void* gpfnMissileCalcFunctions[]; // 0x00745828

extern int gnMissileCalcFunctionCount; // 0x00745848

// __forceinline: 0x64A470 inlines this lookup; with plain inline it stays a call there
__forceinline D2MissilesTxt* DATATBLS_GetMissilesTxtRecordInline(int nMissileId)
{
    if (nMissileId >= 0 && nMissileId < sgptDataTables->nMissilesTxtRecordCount)
    {
        return &sgptDataTables->pMissilesTxt[nMissileId];
    }
    return 0;
}

static inline unsigned int GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit) return 0xFFFFFFFFu;
    return pUnit->dwUnitId;
}

static inline int GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit) return 6;
    return pUnit->dwUnitType;
}

// 0x0064A100
void __stdcall MISSILE_AllocMissileData(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && !pMissile->pMissileData)
    {
        D2MissileDataStrc* pMissileData = (D2MissileDataStrc*)FOG_AllocPool(pMissile->pMemoryPool, sizeof(D2MissileDataStrc), ".\\UNITS\\Missile.cpp", 34, 0);
        memset(pMissileData, 0x00, sizeof(D2MissileDataStrc));
        pMissileData->dwOwnerGUID = D2UnitInvalidGUID;
        pMissile->pMissileData = pMissileData;
    }
}

// 0x0064A150
void __stdcall MISSILE_FreeMissileData(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        FOG_FreePool(pMissile->pMemoryPool, pMissile->pMissileData, ".\\UNITS\\Missile.cpp", 62, 0);
        pMissile->pMissileData = 0;
    }
}

// 0x0064A190
unsigned int __stdcall MISSILE_GetFlags(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        return pMissile->pMissileData->fFlags;
    }
    return 0;
}

// 0x0064A1C0
void __stdcall MISSILE_SetFlags(D2UnitStrc* pMissile, unsigned int dwFlags)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        pMissile->pMissileData->fFlags = dwFlags;
    }
}

// 0x0064A1E0
void __stdcall MISSILE_SetLevel(D2UnitStrc* pMissile, int nLevel)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        pMissile->pMissileData->nLevel = (short)nLevel;
    }
}

// 0x0064A210
int __stdcall MISSILE_GetLevel(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        return pMissile->pMissileData->nLevel;
    }
    return 0;
}

// 0x0064A240
void __stdcall MISSILE_SetSkill(D2UnitStrc* pMissile, int nSkill)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        nSkill = nSkill > 0 ? nSkill : 0;
        if (nSkill >= 32767)
        {
            nSkill = 32767;
        }
        pMissile->pMissileData->nSkill = nSkill;
    }
}

// 0x0064A280
int __stdcall MISSILE_GetSkill(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        return pMissile->pMissileData->nSkill;
    }
    return 0;
}

// 0x0064A2B0
void __stdcall MISSILE_SetTotalFrames(D2UnitStrc* pMissile, int nTotalFrames)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        nTotalFrames = D2_MIN(D2_MAX(nTotalFrames, -32768), 32767);
        pMissile->pMissileData->nTotalFrames = nTotalFrames;
    }
}

// 0x0064A300
int __stdcall MISSILE_GetTotalFrames(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        return pMissile->pMissileData->nTotalFrames;
    }
    return 0;
}

// 0x0064A330
void __stdcall MISSILE_SetCurrentFrame(D2UnitStrc* pMissile, int nCurrentFrame)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        nCurrentFrame = D2_MIN(D2_MAX(nCurrentFrame, -32768), 32767);
        pMissile->pMissileData->nCurrentFrame = nCurrentFrame;
    }
}

// 0x0064A380
int __stdcall MISSILE_GetCurrentFrame(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        return pMissile->pMissileData->nCurrentFrame;
    }
    return 0;
}

// 0x0064A3B0
int __stdcall MISSILE_GetRemainingFrames(D2UnitStrc* pMissile)
{
    D2MissileDataStrc* pMissileData = (pMissile && pMissile->dwUnitType == UNIT_MISSILE) ? pMissile->pMissileData : 0;
    if (pMissileData)
    {
        return pMissileData->nTotalFrames - pMissileData->nCurrentFrame;
    }
    return 0;
}

// 0x0064A3E0
int __stdcall MISSILE_GetClassId(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE)
    {
        return pMissile->dwClassId;
    }
    return 0;
}

// 0x0064A400
void __stdcall MISSILE_SetOwner(D2UnitStrc* pMissile, D2UnitStrc* pOwner)
{
    D2MissilesTxt* pMissilesTxtRecord = 0;
    if (pMissile && (!pMissile ? 6 : pMissile->dwUnitType) == 3)
    {
        pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecordInline(pMissile->dwClassId);
        if (pMissilesTxtRecord && pMissilesTxtRecord->nMissileFlags[0 >> 3] & gdwBitMasks[0 & 7])
        {
            D2MissileDataStrc* pMissileData = pMissile->pMissileData;
            if (pMissileData)
            {
                if (pOwner)
                {
                    pMissileData->nOwnerType = pOwner->dwUnitType;
                    pMissileData->dwOwnerGUID = pOwner->dwUnitId;
                }
                else
                {
                    pMissileData->dwOwnerGUID = -1;
                }
            }
        }
    }
}

// 0x0064A470
int __stdcall MISSILE_CheckUnitIfOwner(D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    if (pMissile && pUnit && pMissile->dwUnitType == UNIT_MISSILE)
    {
        D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecordInline(pMissile->dwClassId);
        if (pMissilesTxtRecord && pMissilesTxtRecord->nMissileFlags[0 >> 3] & gdwBitMasks[0 & 7])
        {
            D2MissileDataStrc* pData = pMissile->pMissileData;
            if (pData && pData->nOwnerType == GetUnitType(pUnit) && pData->dwOwnerGUID == GetUnitId(pUnit))
            {
                return 1;
            }
        }
    }

    return 0;
}

// 0x0064A4E0
void __stdcall MISSILE_SetStreamMissile(D2UnitStrc* pMissile, int nStreamMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        pMissile->pMissileData->nStreamMissile = nStreamMissile;
    }
}

// 0x0064A510
int __stdcall MISSILE_GetStreamMissile(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        return pMissile->pMissileData->nStreamMissile;
    }
    return -1;
}

// 0x0064A540
void __stdcall MISSILE_SetStreamRange(D2UnitStrc* pMissile, short nStreamRange)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        pMissile->pMissileData->nStreamRange = nStreamRange;
    }
}

// 0x0064A570
int __stdcall MISSILE_GetStreamRange(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        return pMissile->pMissileData->nStreamRange;
    }
    return 0;
}

// 0x0064A5A0
int __stdcall MISSILE_GetHitClass(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE)
    {
        D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecordInline(pMissile->dwClassId);
        if (pMissilesTxtRecord)
        {
            return pMissilesTxtRecord->nHitClass;
        }
    }
    return 0;
}

// 0x0064A5F0
void __stdcall MISSILE_SetActivateFrame(D2UnitStrc* pMissile, int nActivateFrame)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        nActivateFrame = D2_MIN(D2_MAX(nActivateFrame, -32768), 32767);
        pMissile->pMissileData->nActivateFrame = nActivateFrame;
    }
}

// 0x0064A640
int __stdcall MISSILE_GetActivateFrame(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        return pMissile->pMissileData->nActivateFrame;
    }
    return 0;
}

// 0x0064A670
int __stdcall MISSILE_GetAnimSpeed(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE)
    {
        return pMissile->wAnimSpeed;
    }
    return 0;
}

// 0x0064A690
void __stdcall MISSILE_SetAnimSpeed(D2UnitStrc* pMissile, int nAnimSpeed)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE)
    {
        pMissile->wAnimSpeed = D2_MIN(D2_MAX(nAnimSpeed, -32768), 32767);
    }
}

// 0x0064A6D0
void __fastcall MISSILE_SetStream(D2UnitStrc* pMissile, D2MissileStreamStrc* pStream)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        pMissile->pMissileData->pStream = pStream;
    }
}

// 0x0064A6F0
D2MissileStreamStrc* __fastcall MISSILE_GetStream(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        return (D2MissileStreamStrc*)pMissile->pMissileData->pStream;
    }
    return 0;
}

// 0x0064A710
void __stdcall MISSILE_SetTargetX(D2UnitStrc* pMissile, int nTargetX)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        pMissile->pMissileData->nTargetX = nTargetX;
    }
}

// 0x0064A730
int __stdcall MISSILE_GetTargetX(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        return pMissile->pMissileData->nTargetX;
    }

    return 0;
}

// 0x0064A7F0
void __stdcall MISSILE_GetHomeType(D2UnitStrc* pMissile, int* nHomeType, int* nHomeGUID)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE)
    {
        D2MissileDataStrc* pMissileData = pMissile->pMissileData;
        if (!pMissileData)
        {
            *nHomeType = 0;
            *nHomeGUID = D2UnitInvalidGUID;
        }
        else
        {
            *nHomeType = pMissileData->nHomeType;
            *nHomeGUID = pMissileData->dwHomeGUID;
        }
    }
    else
    {
        *nHomeType = 0;
        *nHomeGUID = D2UnitInvalidGUID;
    }
}

// 0x0064A760
void __stdcall MISSILE_SetTargetY(D2UnitStrc* pMissile, int nTargetY)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        pMissile->pMissileData->nTargetY = nTargetY;
    }
}

// 0x0064A780
int __stdcall MISSILE_GetTargetY(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        return pMissile->pMissileData->nTargetY;
    }

    return 0;
}

// 0x0064A7B0
void __stdcall MISSILE_SetHomeType(D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE)
    {
        D2MissileDataStrc* pMissileData = pMissile->pMissileData;
        if (pMissileData)
        {
            if (pTarget)
            {
                pMissileData->nHomeType = pTarget->dwUnitType;
                pMissileData->dwHomeGUID = pTarget->dwUnitId;
            }
            else
            {
                pMissileData->nHomeType = 0;
                pMissileData->dwHomeGUID = -1;
            }
        }
    }
}

static inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = (unsigned __int64)pSeed->nHighSeed + (unsigned __int64)pSeed->nLowSeed * 1791398085u;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

static inline unsigned int SEED_RollLimitedRandomNumber_Inline(D2SeedStrc* pSeed, int nMax)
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

// 0x0064A850
static int __stdcall MISSILE_CheckCritical(D2UnitStrc* unit, D2UnitStrc* item)
{
    int chance = STATLIST_UnitGetStatValue(unit, 337, 0);
    if ((int)SEED_RollLimitedRandomNumber_Inline(&unit->pSeed, 100) < chance)
        return 1;
    chance = STATLIST_UnitGetItemStatOrSkillStatValue(unit, 141, 0);
    if (chance)
    {
        if ((int)SEED_RollLimitedRandomNumber_Inline(&unit->pSeed, 100) < chance)
            return 1;
    }
    if (item)
    {
        chance = SKILLS_GetWeaponMasteryBonus(unit, item, 0, 2);
        if (chance)
        {
            if ((int)SEED_RollLimitedRandomNumber_Inline(&unit->pSeed, 100) < chance)
                return 1;
        }
    }
    return 0;
}

// 0x0064A930
static void MISSILE_AddElements(D2MissileDamageDataStrc* damage, D2UnitStrc* unit, int shift)
{
    damage->nFireMinDamage += STATLIST_UnitGetStatValue(unit, 48, 0) << shift;
    damage->nFireMaxDamage += STATLIST_UnitGetStatValue(unit, 49, 0) << shift;
    damage->nLightMinDamage += STATLIST_UnitGetStatValue(unit, 50, 0) << shift;
    damage->nLightMaxDamage += STATLIST_UnitGetStatValue(unit, 51, 0) << shift;
    damage->nMagicMinDamage += STATLIST_UnitGetStatValue(unit, 52, 0) << shift;
    damage->nMagicMaxDamage += STATLIST_UnitGetStatValue(unit, 53, 0) << shift;
    damage->nColdMinDamage += STATLIST_UnitGetStatValue(unit, 54, 0) << shift;
    damage->nColdMaxDamage += STATLIST_UnitGetStatValue(unit, 55, 0) << shift;
    damage->nColdLength += STATLIST_UnitGetStatValue(unit, 56, 0);
    damage->nPoisonMinDamage += STATLIST_UnitGetStatValue(unit, 57, 0);
    damage->nPoisonMaxDamage += STATLIST_UnitGetStatValue(unit, 58, 0);
    int length = STATLIST_UnitGetStatValue(unit, 101, 0);
    if (length > 0)
        damage->nPoisonLength += length;
    else
    {
        damage->nPoisonLength += STATLIST_UnitGetStatValue(unit, 59, 0);
        damage->nPoisonCount += STATLIST_UnitGetStatValue(unit, 326, 0);
    }
    damage->nLifeDrainMinDamage += STATLIST_UnitGetStatValue(unit, 60, 0);
    damage->nManaDrainMinDamage += STATLIST_UnitGetStatValue(unit, 62, 0);
    damage->nBurningMin += STATLIST_UnitGetStatValue(unit, 316, 0);
    damage->nBurningMax += STATLIST_UnitGetStatValue(unit, 317, 0);
    damage->nBurnLength += STATLIST_UnitGetStatValue(unit, 315, 0);
}

// 0x0064AA60
static void MISSILE_ScaleElements(D2MissileDamageDataStrc* damage, int factor)
{
    if (factor != 128)
    {
        damage->nFireMinDamage = damage->nFireMinDamage * factor / 128;
        damage->nFireMaxDamage = damage->nFireMaxDamage * factor / 128;
        damage->nLightMinDamage = damage->nLightMinDamage * factor / 128;
        damage->nLightMaxDamage = damage->nLightMaxDamage * factor / 128;
        damage->nMagicMinDamage = damage->nMagicMinDamage * factor / 128;
        damage->nMagicMaxDamage = damage->nMagicMaxDamage * factor / 128;
        damage->nColdMinDamage = damage->nColdMinDamage * factor / 128;
        damage->nColdMaxDamage = damage->nColdMaxDamage * factor / 128;
        damage->nColdLength = damage->nColdLength * factor / 128;
        damage->nPoisonMinDamage = damage->nPoisonMinDamage * factor / 128;
        damage->nPoisonMaxDamage = damage->nPoisonMaxDamage * factor / 128;
        damage->nPoisonCount = damage->nPoisonCount * factor / 128;
        damage->nLifeDrainMinDamage = damage->nLifeDrainMinDamage * factor / 128;
        damage->nManaDrainMinDamage = damage->nManaDrainMinDamage * factor / 128;
        damage->nBurningMin = damage->nBurningMin * factor / 128;
        damage->nBurningMax = damage->nBurningMax * factor / 128;
        damage->nBurnLength = damage->nBurnLength * factor / 128;
    }
}

// 0x0064ABA0
static int MISSILE_GetElementBonus(D2UnitStrc* unit, int kind, int amount)
{
    int bonus;
    switch (kind)
    {
    case 1:
        bonus = STATLIST_UnitGetStatValue(unit, 329, 0);
        if (bonus) return DATATBLS_ApplyRatio(amount, bonus, 100);
        break;
    case 2:
        bonus = STATLIST_UnitGetStatValue(unit, 330, 0);
        if (bonus) return DATATBLS_ApplyRatio(amount, bonus, 100);
        break;
    case 4:
    case 12:
        bonus = STATLIST_UnitGetStatValue(unit, 331, 0);
        if (bonus) return DATATBLS_ApplyRatio(amount, bonus, 100);
        break;
    case 5:
        bonus = STATLIST_UnitGetStatValue(unit, 332, 0);
        if (bonus) return DATATBLS_ApplyRatio(amount, bonus, 100);
        break;
    }
    return 0;
}

inline unsigned int MISSILE_GetFlagsInline(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        return pMissile->pMissileData->fFlags;
    }

    return 0;
}

inline void MISSILE_SetFlagsInline(D2UnitStrc* pMissile, unsigned int dwFlags)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        pMissile->pMissileData->fFlags = dwFlags;
    }
}

// 0x0064AC60
void __stdcall MISSILE_SetDamageStats(D2UnitStrc* pOwner, D2UnitStrc* pMissile, D2MissileDamageDataStrc* pMissileDamageData, int nLevel)
{
    D2StatStrc pStat[128];

    const int nType = pMissile ? pMissile->dwUnitType : UNIT_INVALID;
    if (nType == UNIT_MISSILE)
    {
        unsigned int dwFlags = MISSILE_GetFlagsInline(pMissile);
        if (pMissileDamageData->nFlags & 1)
        {
            dwFlags |= 1;
        }
        if (pMissileDamageData->nFlags & 4)
        {
            dwFlags |= 2;
        }
        MISSILE_SetFlagsInline(pMissile, dwFlags);

        STATLIST_SetUnitStat(pMissile, STAT_LEVEL, nLevel, 0);
        STATLIST_SetUnitStat(pMissile, STAT_MINDAMAGE, pMissileDamageData->nMinDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_MAXDAMAGE, pMissileDamageData->nMaxDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_FIREMINDAM, pMissileDamageData->nFireMinDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_FIREMAXDAM, pMissileDamageData->nFireMaxDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_FIRELENGTH, pMissileDamageData->nFireLength, 0);
        STATLIST_SetUnitStat(pMissile, STAT_LIGHTMINDAM, pMissileDamageData->nLightMinDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_LIGHTMAXDAM, pMissileDamageData->nLightMaxDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_MAGICMINDAM, pMissileDamageData->nMagicMinDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_MAGICMAXDAM, pMissileDamageData->nMagicMaxDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_COLDMINDAM, pMissileDamageData->nColdMinDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_COLDMAXDAM, pMissileDamageData->nColdMaxDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_COLDLENGTH, pMissileDamageData->nColdLength, 0);
        STATLIST_SetUnitStat(pMissile, STAT_POISONMINDAM, pMissileDamageData->nPoisonMinDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_POISONMAXDAM, pMissileDamageData->nPoisonMaxDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_POISONLENGTH, pMissileDamageData->nPoisonLength, 0);
        STATLIST_SetUnitStat(pMissile, STAT_POISON_COUNT, pMissileDamageData->nPoisonCount, 0);
        STATLIST_SetUnitStat(pMissile, STAT_LIFEDRAINMINDAM, pMissileDamageData->nLifeDrainMinDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_LIFEDRAINMAXDAM, pMissileDamageData->nLifeDrainMaxDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_MANADRAINMINDAM, pMissileDamageData->nManaDrainMinDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_MANADRAINMAXDAM, pMissileDamageData->nManaDrainMaxDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_STAMDRAINMINDAM, pMissileDamageData->nStaminaDrainMinDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_STAMDRAINMAXDAM, pMissileDamageData->nStaminaDrainMaxDamage, 0);
        STATLIST_SetUnitStat(pMissile, STAT_STUNLENGTH, pMissileDamageData->nStunLength, 0);
        STATLIST_SetUnitStat(pMissile, STAT_BURNINGMIN, pMissileDamageData->nBurningMin, 0);
        STATLIST_SetUnitStat(pMissile, STAT_BURNINGMAX, pMissileDamageData->nBurningMax, 0);
        STATLIST_SetUnitStat(pMissile, STAT_FIRELENGTH, pMissileDamageData->nBurnLength, 0);
        STATLIST_SetUnitStat(pMissile, STAT_ITEM_DEMONDAMAGE_PERCENT, pMissileDamageData->nDemonDamagePercent, 0);
        STATLIST_SetUnitStat(pMissile, STAT_ITEM_UNDEADDAMAGE_PERCENT, pMissileDamageData->nUndeadDamagePercent, 0);
        STATLIST_SetUnitStat(pMissile, STAT_ITEM_DAMAGETARGETAC, pMissileDamageData->nDamageTargetAC, 0);
        STATLIST_SetUnitStat(pMissile, STAT_DAMAGEPERCENT, pMissileDamageData->nDamagePercent, 0);

        if (pMissileDamageData->nFlags & 0x100)
        {
            STATLIST_SetUnitStat(pMissile, STAT_SKILL_BYPASS_UNDEAD, 1, 0);
        }

        if (pMissileDamageData->nFlags & 0x200)
        {
            STATLIST_SetUnitStat(pMissile, STAT_SKILL_BYPASS_DEMONS, 1, 0);
        }

        if (pMissileDamageData->nFlags & 0x400)
        {
            STATLIST_SetUnitStat(pMissile, STAT_SKILL_BYPASS_BEASTS, 1, 0);
        }

        if (pMissileDamageData->nFlags & 2)
        {
            STATLIST_SetUnitStat(pMissile, STAT_ITEM_DEADLYSTRIKE, 1, 0);
        }

        if (pOwner)
        {
            const int nStats = STATLIST_CopyStats(pOwner, STAT_DAMAGE_VS_MONTYPE, pStat, 128);
            for (int i = 0; i < nStats; ++i)
            {
                STATLIST_SetUnitStat(pMissile, STAT_DAMAGE_VS_MONTYPE, pStat[i].nValue, pStat[i].nLayer);
            }
        }
    }
}

// 0x0064AF20
int __stdcall MISSILE_GetMinDamage(D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel)
{
    if (pMissile && pMissile->dwUnitType != UNIT_MISSILE)
    {
        return 0;
    }

    if (nMissileId < 0 && pMissile)
    {
        nMissileId = pMissile->dwClassId;
    }

    int nMissileIdLevel = nLevel;
    if (nLevel <= 0 && pMissile)
    {
        if (pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
        {
            nMissileIdLevel = pMissile->pMissileData->nLevel;
        }
        else
        {
            nMissileIdLevel = 0;
        }
    }

    D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecordInline(nMissileId);
    if (!pMissilesTxtRecord)
    {
        return 0;
    }

    int nDamage = pMissilesTxtRecord->dwMinDamage + SKILLS_CalculateDamageBonusByLevel(nMissileIdLevel, pMissilesTxtRecord->dwMinLevDam);
    if (pMissilesTxtRecord->dwDmgSymPerCalc != -1)
    {
        const int nPercentage = MISSILE_EvaluateMissileFormula(pMissile, pOwner, pMissilesTxtRecord->dwDmgSymPerCalc, nMissileId, nMissileIdLevel);
        if (nPercentage)
        {
            nDamage += DATATBLS_ApplyRatio(nDamage, nPercentage, 100);
        }
    }

    return nDamage << pMissilesTxtRecord->nHitShift;
}

// 0x0064AFF0
int __stdcall MISSILE_GetMaxDamage(D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel)
{
    if (pMissile && pMissile->dwUnitType != UNIT_MISSILE)
    {
        return 0;
    }

    if (nMissileId < 0 && pMissile)
    {
        nMissileId = pMissile->dwClassId;
    }

    int nMissileIdLevel = nLevel;
    if (nLevel <= 0 && pMissile)
    {
        if (pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
        {
            nMissileIdLevel = pMissile->pMissileData->nLevel;
        }
        else
        {
            nMissileIdLevel = 0;
        }
    }

    D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecordInline(nMissileId);
    if (!pMissilesTxtRecord)
    {
        return 0;
    }

    int nDamage = pMissilesTxtRecord->dwMaxDamage + SKILLS_CalculateDamageBonusByLevel(nMissileIdLevel, pMissilesTxtRecord->dwMaxLevDam);
    if (pMissilesTxtRecord->dwDmgSymPerCalc != -1)
    {
        const int nPercentage = MISSILE_EvaluateMissileFormula(pMissile, pOwner, pMissilesTxtRecord->dwDmgSymPerCalc, nMissileId, nMissileIdLevel);
        if (nPercentage)
        {
            nDamage += DATATBLS_ApplyRatio(nDamage, nPercentage, 100);
        }
    }

    return nDamage << pMissilesTxtRecord->nHitShift;
}

// 0x0064B0C0
unsigned char __stdcall MISSILE_GetElemTypeFromMissileId(int nMissileId)
{
    D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecordInline(nMissileId);
    if (!pMissilesTxtRecord)
    {
        return 0;
    }

    return pMissilesTxtRecord->nElemType;
}

// 0x0064B100
int __stdcall MISSILE_GetMinElemDamage(D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel)
{
    if (pMissile && pMissile->dwUnitType != UNIT_MISSILE)
    {
        return 0;
    }

    if (nMissileId < 0 && pMissile)
    {
        nMissileId = pMissile->dwClassId;
    }

    int nMissileIdLevel = nLevel;
    if (nLevel <= 0 && pMissile)
    {
        if (pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
        {
            nMissileIdLevel = pMissile->pMissileData->nLevel;
        }
        else
        {
            nMissileIdLevel = 0;
        }
    }

    D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecordInline(nMissileId);
    if (!pMissilesTxtRecord)
    {
        return 0;
    }

    int nDamage = pMissilesTxtRecord->dwElemMin + SKILLS_CalculateDamageBonusByLevel(nMissileIdLevel, pMissilesTxtRecord->dwMinElemLev);
    if (pMissilesTxtRecord->dwElemDmgSymPerCalc != -1)
    {
        const int nPercentage = MISSILE_EvaluateMissileFormula(pMissile, pOwner, pMissilesTxtRecord->dwElemDmgSymPerCalc, nMissileId, nMissileIdLevel);
        if (nPercentage)
        {
            nDamage += DATATBLS_ApplyRatio(nDamage, nPercentage, 100);
        }
    }

    return nDamage << pMissilesTxtRecord->nHitShift;
}

// 0x0064B1D0
int __stdcall MISSILE_GetMaxElemDamage(D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel)
{
    if (pMissile && pMissile->dwUnitType != UNIT_MISSILE)
    {
        return 0;
    }

    if (nMissileId < 0 && pMissile)
    {
        nMissileId = pMissile->dwClassId;
    }

    int nMissileIdLevel = nLevel;
    if (nLevel <= 0 && pMissile)
    {
        if (pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
        {
            nMissileIdLevel = pMissile->pMissileData->nLevel;
        }
        else
        {
            nMissileIdLevel = 0;
        }
    }

    D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecordInline(nMissileId);
    if (!pMissilesTxtRecord)
    {
        return 0;
    }

    int nDamage = pMissilesTxtRecord->dwElemMax + SKILLS_CalculateDamageBonusByLevel(nMissileIdLevel, pMissilesTxtRecord->dwMaxElemLev);
    if (pMissilesTxtRecord->dwElemDmgSymPerCalc != -1)
    {
        const int nPercentage = MISSILE_EvaluateMissileFormula(pMissile, pOwner, pMissilesTxtRecord->dwElemDmgSymPerCalc, nMissileId, nMissileIdLevel);
        if (nPercentage)
        {
            nDamage += DATATBLS_ApplyRatio(nDamage, nPercentage, 100);
        }
    }

    return nDamage << pMissilesTxtRecord->nHitShift;
}

static inline D2MissilesTxt* GetMissileRecord(int nMissileId)
{
    if (nMissileId >= 0 && nMissileId < sgptDataTables->nMissilesTxtRecordCount)
        return &sgptDataTables->pMissilesTxt[nMissileId];
    return 0;
}

// 0x0064B2A0
int __stdcall MISSILE_GetElementalLength(D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel)
{
    D2MissilesTxt* pRecord = GetMissileRecord(nMissileId);
    if (!pRecord)
        return 0;
    if (nLevel <= 0)
        return pRecord->nElementLength;

    int nBonus;
    if (nLevel > 16)
        nBonus = 7 * pRecord->nElementLengthPerLevel[0] + 8 * pRecord->nElementLengthPerLevel[1] + (nLevel - 16) * pRecord->nElementLengthPerLevel[2];
    else if (nLevel > 8)
        nBonus = 7 * pRecord->nElementLengthPerLevel[0] + (nLevel - 8) * pRecord->nElementLengthPerLevel[1];
    else
        nBonus = (nLevel - 1) * pRecord->nElementLengthPerLevel[0];
    return pRecord->nElementLength + nBonus;
}

static inline int GAME_GetUnitTypeOrInvalid(D2UnitStrc* pUnit)
{
    int nType = 6;
    if (pUnit)
    {
        nType = pUnit->dwUnitType;
    }
    return nType;
}

static inline unsigned int MISSILE_GetLevelInline(D2UnitStrc* pMissile)
{
    D2MissileDataStrc* pMissileData = GAME_GetUnitTypeOrInvalid(pMissile) == 3 ? pMissile->pMissileData : 0;
    if (!pMissileData)
    {
        return 0;
    }

    return pMissileData->nLevel;
}

// 0x0064B340
int __stdcall MISSILE_GetSpecialParamValue(D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned char nParamId, int nMissileId, int nLevel)
{
    int nResult;
    {
    if (pMissile && pMissile->dwUnitType != UNIT_MISSILE)
    {
        nResult = 0;
        goto Done;
    }

    D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecordInline(nMissileId);
    if (!pMissilesTxtRecord)
    {
        nResult = 0;
        goto Done;
    }

    switch (nParamId)
    {
    case 0: nResult = pMissilesTxtRecord->dwParam[0];
    goto Done;
    case 1: nResult = pMissilesTxtRecord->dwParam[1];
    goto Done;
    case 2: nResult = pMissilesTxtRecord->dwParam[2];
    goto Done;
    case 3: nResult = pMissilesTxtRecord->dwParam[3];
    goto Done;
    case 4: nResult = pMissilesTxtRecord->dwParam[4];
    goto Done;
    case 5: nResult = pMissilesTxtRecord->dwCltParam[0];
    goto Done;
    case 6: nResult = pMissilesTxtRecord->dwCltParam[1];
    goto Done;
    case 7: nResult = pMissilesTxtRecord->dwCltParam[2];
    goto Done;
    case 8: nResult = pMissilesTxtRecord->dwCltParam[3];
    goto Done;
    case 9: nResult = pMissilesTxtRecord->dwCltParam[4];
    goto Done;
    case 10: nResult = pMissilesTxtRecord->dwHitPar[0];
    goto Done;
    case 11: nResult = pMissilesTxtRecord->dwHitPar[1];
    goto Done;
    case 12: nResult = pMissilesTxtRecord->dwHitPar[2];
    goto Done;
    case 13: nResult = pMissilesTxtRecord->dwCltHitPar[0];
    goto Done;
    case 14: nResult = pMissilesTxtRecord->dwCltHitPar[1];
    goto Done;
    case 15: nResult = pMissilesTxtRecord->dwCltHitPar[2];
    goto Done;
    case 16: nResult = pMissilesTxtRecord->dwDmgParam[0];
    goto Done;
    case 17: nResult = pMissilesTxtRecord->dwDmgParam[1];
    goto Done;
    case 18: nResult = nLevel;
    goto Done;
    case 19: nResult = MISSILE_GetMinElemDamage(pMissile, pOwner, nMissileId, nLevel) >> 8;
    goto Done;
    case 20: nResult = MISSILE_GetMaxElemDamage(pMissile, pOwner, nMissileId, nLevel) >> 8;
    goto Done;
    case 21: nResult = MISSILE_GetElementalLength(pMissile, pOwner, nMissileId, nLevel);
    goto Done;
    case 22: nResult = MISSILE_GetMinElemDamage(pMissile, pOwner, nMissileId, nLevel);
    goto Done;
    case 23: nResult = MISSILE_GetMaxElemDamage(pMissile, pOwner, nMissileId, nLevel);
    goto Done;
    case 24: nResult = MISSILE_GetMinDamage(pMissile, pOwner, nMissileId, nLevel) >> 8;
    goto Done;
    case 25: nResult = MISSILE_GetMaxDamage(pMissile, pOwner, nMissileId, nLevel) >> 8;
    goto Done;
    case 26: nResult = MISSILE_GetMinDamage(pMissile, pOwner, nMissileId, nLevel);
    goto Done;
    case 27: nResult = MISSILE_GetMaxDamage(pMissile, pOwner, nMissileId, nLevel);
    goto Done;
    case 28: nResult = pMissilesTxtRecord->wLevRange * nLevel + pMissilesTxtRecord->wRange;
    goto Done;
    case 29: nResult = pMissilesTxtRecord->dwParam[0] + (nLevel - 1) * pMissilesTxtRecord->dwParam[1];
    goto Done;
    case 30: nResult = SKILLS_CalcDiminishingValue(nLevel, pMissilesTxtRecord->dwParam[0], pMissilesTxtRecord->dwParam[1]);
    goto Done;
    case 31: nResult = pMissilesTxtRecord->dwParam[2] + (nLevel - 1) * pMissilesTxtRecord->dwParam[3];
    goto Done;
    case 32: nResult = SKILLS_CalcDiminishingValue(nLevel, pMissilesTxtRecord->dwParam[2], pMissilesTxtRecord->dwParam[3]);
    goto Done;
    case 33: nResult = pMissilesTxtRecord->dwCltParam[0] + (nLevel - 1) * pMissilesTxtRecord->dwCltParam[1];
    goto Done;
    case 34: nResult = SKILLS_CalcDiminishingValue(nLevel, pMissilesTxtRecord->dwCltParam[0], pMissilesTxtRecord->dwCltParam[1]);
    goto Done;
    case 35: nResult = pMissilesTxtRecord->dwCltParam[2] + (nLevel - 1) * pMissilesTxtRecord->dwCltParam[3];
    goto Done;
    case 36: nResult = SKILLS_CalcDiminishingValue(nLevel, pMissilesTxtRecord->dwCltParam[2], pMissilesTxtRecord->dwCltParam[3]);
    goto Done;
    case 37: nResult = pMissilesTxtRecord->dwHitPar[0] + (nLevel - 1) * pMissilesTxtRecord->dwHitPar[1];
    goto Done;
    case 38: nResult = SKILLS_CalcDiminishingValue(nLevel, pMissilesTxtRecord->dwHitPar[0], pMissilesTxtRecord->dwHitPar[1]);
    goto Done;
    case 39: nResult = pMissilesTxtRecord->dwCltHitPar[0] + (nLevel - 1) * pMissilesTxtRecord->dwCltHitPar[1];
    goto Done;
    case 40: nResult = SKILLS_CalcDiminishingValue(nLevel, pMissilesTxtRecord->dwCltHitPar[0], pMissilesTxtRecord->dwCltHitPar[1]);
    goto Done;
    case 41: nResult = pMissilesTxtRecord->dwDmgParam[0] + (nLevel - 1) * pMissilesTxtRecord->dwDmgParam[1];
    goto Done;
    case 42: nResult = SKILLS_CalcDiminishingValue(nLevel, pMissilesTxtRecord->dwDmgParam[0], pMissilesTxtRecord->dwDmgParam[1]);
    goto Done;
    }

    nResult = 0;
    }
Done:
    return nResult;
}

// 0x0064B6E0
int __fastcall MISSILE_GetCalcParamValue(int nParamId, void* pUserData)
{
    D2MissileCalcStrc* pMissileCalc = (D2MissileCalcStrc*)pUserData;
    if (!pMissileCalc)
    {
        return 0;
    }

    return MISSILE_GetSpecialParamValue(pMissileCalc->pMissile, pMissileCalc->pOwner, nParamId, pMissileCalc->nMissileId, pMissileCalc->nMissileLevel);
}

// 0x0064B700
int __fastcall MISSILE_GetMinimum(int nA, int nB, int nUnused1, int nUnused2)
{
    return nA < nB ? nA : nB;
}

// 0x0064B710
int __fastcall MISSILE_GetMaximum(int nA, int nB, int nUnused1, int nUnused2)
{
    return nA > nB ? nA : nB;
}

// 0x0064B720
int __fastcall MISSILE_GetRandomNumberInRange(int nMin, int nMax, int nUnused, void* pUserData)
{
    D2UnitStrc* pMissile = (D2UnitStrc*)pUserData;
    if (!pMissile)
    {
        return 0;
    }
    if (nMin >= nMax)
    {
        return nMin;
    }
    return nMin + ITEMS_RollLimitedRandomNumber(&pMissile->pSeed, nMax - nMin + 1);
}

// 0x0064B760
int __fastcall MISSILE_GetSpecialParamValueForSkillMissile(int nSkillId, int nParamId, int nUnused, void* pUserData)
{
    D2MissileCalcStrc* pMissileCalc = (D2MissileCalcStrc*)pUserData;
    if (!pMissileCalc)
    {
        return 0;
    }

    int nSkillLevel = 0;
    if (pMissileCalc->pOwner)
    {
        D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromUnitAndId(pMissileCalc->pOwner, nSkillId);
        if (pSkill)
        {
            nSkillLevel = SKILLS_GetSkillLevel(pMissileCalc->pOwner, pSkill, 1);
        }
    }

    return SKILLS_GetSpecialParamValue(pMissileCalc->pOwner, nParamId, nSkillId, nSkillLevel);
}

// 0x0064B7C0
int __stdcall MISSILE_EvaluateMissileFormula(D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel)
{
    D2MissileCalcStrc pMissileCalc;
    if (pMissile)
    {
        const int nType = GAME_GetUnitTypeOrInvalid(pMissile);
        if (nType != 3)
        {
            return 0;
        }

        if (nMissileId < 0)
        {
            nMissileId = pMissile->dwClassId;
        }

        if (nLevel < 0)
        {
            nLevel = MISSILE_GetLevelInline(pMissile);
        }
    }

    if (!sgptDataTables->pMissCode)
    {
        return 0;
    }

    if (nCalc >= sgptDataTables->nMissCodeSize)
    {
        return 0;
    }

    pMissileCalc.pMissile = pMissile;
    pMissileCalc.pOwner = pOwner;
    pMissileCalc.nMissileId = nMissileId;
    pMissileCalc.nMissileLevel = nLevel;

    return DATATBLS_CalcEvaluateExpression(sgptDataTables->pMissCode + nCalc, sgptDataTables->nMissCodeSize - nCalc, MISSILE_GetCalcParamValue, gpfnMissileCalcFunctions, gnMissileCalcFunctionCount, &pMissileCalc);
}

// 0x0064B860
void __stdcall MISSILE_CalculateDamageData(D2MissileDamageDataStrc* pMissileDamageData, D2UnitStrc* pOwner, D2UnitStrc* pOrigin, D2UnitStrc* pMissile, int nLevel)
{
    memset(pMissileDamageData, 0, sizeof(D2MissileDamageDataStrc));
    if (!pOwner) return;
    if (!pMissile) return;
    if (pMissile->dwUnitType != 3) return;
    int missileId = pMissile->dwClassId;
    D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecordInline(missileId);
    if (!pMissilesTxtRecord) return;

    int sourceDamage, originDamage, element;
    int physicalMin, physicalMax, elementMin, elementMax, elementLength;
    if (pMissilesTxtRecord->nSkill <= 0 && !(pMissilesTxtRecord->nMissileFlags[1] & gdwBitMasks[7]))
    {
        sourceDamage = pMissilesTxtRecord->nSrcDamage;
        originDamage = pMissilesTxtRecord->nSrcMissDmg;
        physicalMin = MISSILE_GetMinDamage(pMissile, pOwner, missileId, nLevel);
        physicalMax = MISSILE_GetMaxDamage(pMissile, pOwner, missileId, nLevel);
        element = pMissilesTxtRecord->nElemType;
        elementMin = MISSILE_GetMinElemDamage(pMissile, pOwner, missileId, nLevel);
        elementMax = MISSILE_GetMaxElemDamage(pMissile, pOwner, missileId, nLevel);
        elementLength = MISSILE_GetElementalLength(pMissile, pOwner, missileId, nLevel);
        if (pMissilesTxtRecord->nMissileFlags[1] & gdwBitMasks[0])
        {
            elementMin += MISSILE_GetElementBonus(pOwner, element, elementMin);
            elementMax += MISSILE_GetElementBonus(pOwner, element, elementMax);
        }
    }
    else
    {
        int skill = pMissilesTxtRecord->nSkill;
        if (pMissilesTxtRecord->nMissileFlags[1] & gdwBitMasks[7])
        {
            skill = MISSILE_GetSkill((D2UnitStrc*)pMissile);
            if (skill <= 0) skill = pMissilesTxtRecord->nSkill;
        }
        D2SkillsTxt* pSkillsTxtRecord = SCMD_GetSkillsTxtRecord(skill);
        if (!pSkillsTxtRecord) return;
        originDamage = 0;
        sourceDamage = pSkillsTxtRecord->nSrcDam;
        if (pMissilesTxtRecord->nSrcDamage == 255) sourceDamage = 0;
        physicalMin = SKILLS_GetMinPhysDamage(pOwner, skill, nLevel, 0);
        physicalMax = SKILLS_GetMaxPhysDamage(pOwner, skill, nLevel, 0);
        element = pSkillsTxtRecord->nEType;
        elementMin = SKILLS_GetMinElemDamage(pOwner, skill, nLevel, 1);
        elementMax = SKILLS_GetMaxElemDamage(pOwner, skill, nLevel, 1);
        elementLength = SKILLS_GetElementalLength(pOwner, skill, nLevel, 1);
    }
    if (pMissilesTxtRecord->nHoly & 1) pMissileDamageData->nFlags |= 0x100;
    if (pMissilesTxtRecord->nHoly & 2) pMissileDamageData->nFlags |= 0x200;
    if (pMissilesTxtRecord->nHoly & 4) pMissileDamageData->nFlags |= 0x400;

    int sourceMin = 0;
    int sourceMax = 0;
    int percent = 0;
    int itemBonus = 0, maximumPercent = 0;
    D2UnitStrc* item = 0;
    if (sourceDamage)
    {
        pMissileDamageData->nFlags |= 1;
        if (pOwner->dwUnitType == 0)
            item = UNITS_GetWeaponForSkill(pOwner, 1);
        else if (pOwner->dwUnitType == 1 && pOwner->pInventory)
            item = UNITS_GetEquippedWeaponFromMonster(pOwner);
        if (MISSILE_CheckCritical(pOwner, item)) pMissileDamageData->nFlags |= 2;
        int bonus = 0;
        if (item && item->dwUnitType == 4)
        {
            if ((pMissilesTxtRecord->nMissileFlags[1] & gdwBitMasks[6]) && ITEMS_CheckWeaponIfTwoHanded(item))
                sourceDamage /= 2;
            bonus = SKILLS_GetWeaponMasteryBonus(pOwner, item, 0, 1);
            int strengthFactor = ITEMS_GetStrengthBonus(item);
            if (strengthFactor)
                bonus += STATLIST_UnitGetStatValue(pOwner, 0, 0) * strengthFactor / 100;
            int dexterityFactor = ITEMS_GetDexBonus(item);
            if (dexterityFactor)
                bonus += STATLIST_UnitGetStatValue(pOwner, 2, 0) * dexterityFactor / 100;
            if (ITEMS_CheckIfThrowable(item))
            {
                sourceMin = STATLIST_UnitGetStatValue(pOwner, 159, 0) << 8;
                sourceMax = STATLIST_UnitGetStatValue(pOwner, 160, 0) << 8;
            }
            else if (pOwner->pInventory && INVENTORY_GetWieldType(pOwner, pOwner->pInventory) == 2)
            {
                sourceMin = STATLIST_UnitGetStatValue(pOwner, 23, 0) << 8;
                sourceMax = STATLIST_UnitGetStatValue(pOwner, 24, 0) << 8;
            }
            else
            {
                sourceMin = STATLIST_UnitGetStatValue(pOwner, 21, 0) << 8;
                sourceMax = STATLIST_UnitGetStatValue(pOwner, 22, 0) << 8;
            }
            if (ITEMSIsA(item, 57)) pMissileDamageData->nUndeadDamagePercent += 50;
        }
        else
        {
            if (pOwner->dwUnitType == 1 && MONSTERS_GetHirelingTypeId(pOwner))
                percent = STATLIST_UnitGetStatValue(pOwner, 2, 0);
            sourceMin = STATLIST_UnitGetStatValue(pOwner, 21, 0) << 8;
            sourceMax = STATLIST_UnitGetStatValue(pOwner, 22, 0) << 8;
        }
        sourceMin = sourceMin * sourceDamage / 128;
        sourceMax = sourceMax * sourceDamage / 128;
        percent += STATLIST_UnitGetStatValue(pOwner, 25, 0) + bonus;
        itemBonus = STATLIST_UnitGetStatValue(pOwner, 18, 0);
        maximumPercent = STATLIST_UnitGetStatValue(pOwner, 17, 0);
        const int nDemonBonus = STATLIST_UnitGetStatValue(pOwner, 121, 0);
        pMissileDamageData->nDemonDamagePercent += nDemonBonus;
        const int nUndeadBonus = STATLIST_UnitGetStatValue(pOwner, 122, 0);
        pMissileDamageData->nUndeadDamagePercent += nUndeadBonus;
        const int nArmorReduction = STATLIST_UnitGetStatValue(pOwner, 120, 0);
        pMissileDamageData->nDamageTargetAC += nArmorReduction;
        if (STATLIST_UnitGetStatValue(pOwner, 103, 0)) pMissileDamageData->nFlags |= 0x100;
        if (STATLIST_UnitGetStatValue(pOwner, 104, 0)) pMissileDamageData->nFlags |= 0x200;
        if (STATLIST_UnitGetStatValue(pOwner, 106, 0)) pMissileDamageData->nFlags |= 0x400;
    }
    else if (originDamage && pOrigin)
    {
        if (MISSILE_CheckCritical(pOrigin, 0)) pMissileDamageData->nFlags |= 2;
        sourceMin = STATLIST_UnitGetStatValue(pOrigin, 21, 0) * originDamage / 128;
        sourceMax = STATLIST_UnitGetStatValue(pOrigin, 22, 0) * originDamage / 128;
        percent = STATLIST_UnitGetStatValue(pOrigin, 25, 0);
        itemBonus = STATLIST_UnitGetStatValue(pOrigin, 18, 0);
        maximumPercent = STATLIST_UnitGetStatValue(pOrigin, 17, 0);
        const int nDemonBonus = STATLIST_UnitGetStatValue(pOrigin, 121, 0);
        pMissileDamageData->nDemonDamagePercent += nDemonBonus;
        const int nUndeadBonus = STATLIST_UnitGetStatValue(pOrigin, 122, 0);
        pMissileDamageData->nUndeadDamagePercent += nUndeadBonus;
        const int nArmorReduction = STATLIST_UnitGetStatValue(pOrigin, 120, 0);
        pMissileDamageData->nDamageTargetAC += nArmorReduction;
    }
    percent += STATLIST_UnitGetStatValue(pMissile, 25, 0);
    if (itemBonus > maximumPercent) percent += itemBonus;
    else percent += maximumPercent;
    if (percent <= -90) percent = -90;
    pMissileDamageData->nDamagePercent = percent;
    pMissileDamageData->nMinDamage = sourceMin + physicalMin;
    pMissileDamageData->nMaxDamage = sourceMax + physicalMax;
    if (element)
    {
        switch (element)
        {
        case 1: pMissileDamageData->nFireMinDamage = elementMin; pMissileDamageData->nFireMaxDamage = elementMax; pMissileDamageData->nFireLength = elementLength; break;
        case 2: pMissileDamageData->nLightMinDamage = elementMin; pMissileDamageData->nLightMaxDamage = elementMax; break;
        case 3: pMissileDamageData->nMagicMinDamage = elementMin; pMissileDamageData->nMagicMaxDamage = elementMax; break;
        case 4: case 12: pMissileDamageData->nColdMinDamage = elementMin; pMissileDamageData->nColdMaxDamage = elementMax; pMissileDamageData->nColdLength = elementLength; break;
        case 5: pMissileDamageData->nPoisonMinDamage = elementMin; pMissileDamageData->nPoisonMaxDamage = elementMax; pMissileDamageData->nPoisonLength = elementLength; break;
        case 6: pMissileDamageData->nLifeDrainMinDamage = elementMin; pMissileDamageData->nLifeDrainMaxDamage = elementMax; break;
        case 7: pMissileDamageData->nManaDrainMinDamage = elementMin; pMissileDamageData->nManaDrainMaxDamage = elementMax; break;
        case 8: pMissileDamageData->nStaminaDrainMinDamage = elementMin; pMissileDamageData->nStaminaDrainMaxDamage = elementMax; break;
        case 9: pMissileDamageData->nStunLength = elementLength; break;
        case 11: pMissileDamageData->nBurningMin = elementMin; pMissileDamageData->nBurningMax = elementMax; pMissileDamageData->nBurnLength = elementLength; break;
        }
    }
    if (sourceDamage)
    {
        UNITS_MergeDualWieldWeaponStatLists(pOwner, 1);
        MISSILE_AddElements(pMissileDamageData, pOwner, 8);
        MISSILE_ScaleElements(pMissileDamageData, sourceDamage);
        sub_00622E90_Nop(pOwner, 1);
    }
    else if (originDamage && pOrigin)
    {
        MISSILE_AddElements(pMissileDamageData, pOrigin, 0);
        MISSILE_ScaleElements(pMissileDamageData, originDamage);
    }
}

extern void* gpfnMissileCalcFunctions[8] = { (void*)(unsigned int)&MISSILE_GetMinimum, (void*)0x2, (void*)(unsigned int)&MISSILE_GetMaximum, (void*)0x2, (void*)(unsigned int)&MISSILE_GetRandomNumberInRange, (void*)0x2, (void*)(unsigned int)&MISSILE_GetSpecialParamValueForSkillMissile, (void*)0x2 }; // 0x00745828

extern int gnMissileCalcFunctionCount = 4; // 0x00745848
