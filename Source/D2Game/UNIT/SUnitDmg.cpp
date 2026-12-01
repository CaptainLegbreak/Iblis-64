#include "D2GameEvents.h"
#include "D2ObjectIds.h"
#include "D2ItemTypes.h"
#include "D2StateIds.h"
#include "D2MonsterIds.h"
#include "D2StatIds.h"
#include "D2Game.h"
#include "D2GameObjs.h"
#include "D2GameRecords.h"
#include "D2UnitData.h"
#include "D2Structs.h"
#include "D2Path.h"
#include "D2DataTbls.h"
#include "D2GameStrc.h"
#include "D2Txt.h"
#include "D2GameTypes.h"
#include "D2Drlg.h"
#include "D2ItemsWorld.h"
#include "D2LevelTxt.h"
#include "D2Constants.h"
#include "D2ObjModes.h"
#include "D2PlayerModes.h"
#include "D2MonModes.h"
#include "FogApi.h"
#include "D2CommonApi.h"
#include "D2ClientApi.h"

#define UNIT_MONSTER 1

#define MONSTATS2FLAGINDEX_DEADCOL_0057AF00 0x13

#define STAT_ITEM_DEMONDAMAGE_PERCENT 121

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

#define UNIT_OBJECT 2

#define ITEMQUAL_NORMAL 2

#define STAT_STAMINA 10



#define UNITFLAG_TARGETABLE 0x00000002

#define UNITFLAG_SKSRVDOFUNC 0x00000040

#define GOLD_PILE_COUNT 32

#define UNIT_PLAYER 0

#define STAT_HITPOINTS 6

#define DAMAGEHITFLAG_2 2

#define DAMAGERESULTFLAG_SUCCESSFULHIT 1

#define DAMAGERESULTFLAG_WILLDIE 0x02

#define UNIT_INVALID 6

#define STAT_LEVEL 12

struct D2PoolSystemStrc;
struct D2CombatStrc;

struct D2ObjectControlStrc;

struct D2MonStatsTxt;

struct D2MonsterDataStrc;

struct Context;

struct Record;

struct D2DrlgCoordsStrc;

struct D2CurseStrc;

struct D2ObjOperateFnStrc;

union D2SeedStrc;

struct D2DamageStrc;

struct D2UnitStrc;

struct D2GameStrc;

struct D2DataTablesStrc;

struct Unit;

struct D2CoordStrc;

struct D2ObjectsTxt;

struct D2PetInfoStrc;

struct D2HirelingTxt;

struct D2PartyExpStrc;

struct D2CombatStrc
{
    D2GameStrc* pGame;
    int dwAttackerType;
    int dwAttackerId;
    int dwDefenderType;
    int dwDefenderId;
    D2DamageStrc tDamage;
    D2CombatStrc* pNext;
};

extern const unsigned int gdwBitMasks[]; // 0x006CE268

int __fastcall GAME_GetUnitTypeOrInvalid(D2UnitStrc* pUnit); // 0x0044BE50

#include "D2GameFuncs.h"
#include "D2CommonApi2.h"
#include "D2CommonApi3.h"



static int SUNITDMG_ApplyPierce(Context* c, Record* r, int nResistance);

struct Context
{
    D2GameStrc* game;
    D2DifficultyLevelsTxt* difficulty;
    D2UnitStrc* attacker;
    D2UnitStrc* defender;
    int attackerFlag;
    int defenderFlag;
    D2DamageStrc* damage;
    int nDamageReduction[3];
};

extern Record gVar_00732980_Records[12]; // 0x00732980

extern int __fastcall sub_00451F30_HasFlags(D2UnitStrc*,unsigned int); // 0x00451F30

void __fastcall DEBUG_Stub9(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,int,int,int,const char*,unsigned char); // 0x005347D0

void __fastcall DEBUG_ReportAbsorb(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,const char*); // 0x005347E0

typedef void (__fastcall* StatListRemoveCallback)(D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);

extern "C" const char gszEmptyAssertText; // 0x006CC837


__declspec(noreturn) void __cdecl exit(int code); // 0x00681E09

int __fastcall FOG_FreePool(D2PoolSystemStrc* pMemPool, void* pFree, const char* szFile, int nLine, int n0); // 0x0040B480















D2UnitStrc* __fastcall SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID); // 0x00552F60


#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, D2_SIZE_T nSize);

void* __fastcall FOG_AllocPool(D2PoolSystemStrc* pMemPool, int nSize, const char* szFile, int nLine, int n0); // 0x0040B430


typedef char chkCombatNext_M125[(int)&((D2CombatStrc*)0)->pNext == 0x84 ? 1 : -1];

typedef char chkUnitCombat_M125[(int)&((D2UnitStrc*)0)->pCombat == 0xAC ? 1 : -1];

struct D2PartyExpStrc
{
    D2UnitStrc* pDefenderUnit;
    D2UnitStrc* pMembers[8];
    int nMemberLevels[8];
    int nMembers;
    int nLevelSum;
};

extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize); // 0x00681EF0


typedef void(__fastcall* PartyCallbackFunction)(D2GameStrc*, D2UnitStrc*, void*);

void __fastcall PARTY_IteratePartyMembersInSameLevel(D2GameStrc* pGame, D2UnitStrc* pUnit, PartyCallbackFunction pCallback, void* pArgs); // 0x005405A0

void __fastcall SUNITDMG_PartyCallback_ComputePartyExperience(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg); // 0x0057E5A0

void __fastcall SUNIT_AttachSound(D2UnitStrc* pUnit, int nUpdateType, D2UnitStrc* pUpdateUnit); // 0x00553380


short __fastcall SUNIT_GetPartyId(D2UnitStrc* pPlayer); // 0x00554630

struct D2PartyExperienceStrc {
    D2UnitStrc* pReference;
    D2UnitStrc* players[8];
    int levels[8];
    int count, totalLevel;
};

int __stdcall PATH_GetXPosition(D2DynamicPathStrc* hPath); // 0x006488C0

int __stdcall PATH_GetYPosition(D2DynamicPathStrc* hPath); // 0x00648900

int __fastcall CLIENTS_GetUnitX(D2UnitStrc* unit); // 0x0045ADF0

int __fastcall CLIENTS_GetUnitY(D2UnitStrc* unit); // 0x0045AE20

struct D2BodyLocWeightStrc
{
    int nBodyLoc;
    int nWeight;
};

extern D2BodyLocWeightStrc gaBodyLocWeights[];                                                     // 0x00732B90

extern int gnBodyLocWeightCount;                                                                   // 0x00732BC8


void __fastcall SUNITDMG_FreeAttackerDefenderCombatList(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender); // 0x0057C9F0


void __fastcall SKILLS_ApplyThornsDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage); // 0x005D10C0

#define D2MAX(a, b) (((a) > (b)) ? (a) : (b))

#define D2MIN(a, b) (((a) < (b)) ? (a) : (b))

struct D2SkillsTxt;

struct D2ModeChangeStrc;

struct D2DamageHitClassMappingStrc;

extern "C" const D2DamageHitClassMappingStrc gaDamageHitClassMapping[8]; // 0x006E16D8


D2MonStatsTxt* __fastcall DATATBLS_GetMonStatsTxtRecord(int nMonsterId); // 0x00451F80



unsigned char __fastcall MONSTERMODE_GetHpPercent128(D2UnitStrc* pUnit); // 0x005A5650


void __fastcall DEBUG_ReportHitChance(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nChance, int nRand); // 0x005347B0

static unsigned char gnHitClassCounter; // 0x0088CAD0

#define STAT_ITEM_UNDEADDAMAGE_PERCENT 122

#define STAT_MANA 8

#define STAT_DAMAGE_VS_MONTYPE 180

#define MONSTATSFLAGINDEX_KILLABLE 15

#define MONSTATS2FLAGINDEX_OBJCOL 18

struct D2DifficultyLevelsTxt;

void __fastcall SUNITDMG_RemoveShatterState(D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList); // 0x0057AD80


void __fastcall SUNITDMG_RemoveFreezeState(D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList); // 0x0057B170



void __stdcall STATLIST_SetStatRemoveCallback(D2StatListStrc* pStatList, StatListRemoveCallback pfStatRemove); // 0x00625CE0


void __stdcall D2COMMON_10475_PostStatToStatList(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bResetFlag); // 0x00626E10

static unsigned int SUNITDMG_GetHitClass(D2DamageStrc* pDamage, unsigned int nBaseHitClass); // 0x0057CE30

static void SUNITDMG_SetHitClassIfUnset(D2DamageStrc* pDamage); // 0x0057CEC0


void __stdcall sub_0066A220_Stub(D2UnitStrc* pPlayer, int nMonsterId); // 0x0066A220

void __fastcall DEBUG_Stub6(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nChance, int nRand, const char* szText); // 0x005347C0


static int __stdcall SUNITDMG_ApplyDodge(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bAvoid); // 0x0057DD60

static void __stdcall SUNITDMG_ApplyPoisonDamage(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nPoisonDamage, int nPoisonLength);

static void __stdcall SUNITDMG_ApplyBurnDamage(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nBurnDamage, int nBurnLength);

static void __stdcall SUNITDMG_ApplyFreezeState(D2UnitStrc* pAttacker, int nFreezeLength, D2UnitStrc* pDefender);

static void __stdcall SUNITDMG_ApplyLeech(D2UnitStrc* pDefender, D2UnitStrc* pAttacker, D2GameStrc* pGame, D2DamageStrc* pDamage);

static void __stdcall SUNITDMG_ApplyStun(D2UnitStrc* pAttacker, int nStunLength, D2UnitStrc* pDefender);

static void __stdcall SUNITDMG_ApplyColdState(D2UnitStrc* pAttacker, int nColdLength, D2UnitStrc* pDefender);


extern "C" void _ReadWriteBarrier(void);

#pragma intrinsic(_ReadWriteBarrier)

struct D2InventoryStrc;

static void __stdcall SUNITDMG_DamageItems(D2UnitStrc* pAttacker, D2GameStrc* pGame, D2UnitStrc* pDefender);

void __fastcall SUNITDMG_DrainItemDurability(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nUnused);

struct D2SkillStrc;

struct D2DamageContextStrc;

struct D2ResistTableEntryStrc;

struct D2UnitFindArgStrc;

struct D2DamageContextStrc
{
    void* pGame;
    void* pDifficultyLevelsTxt;
    D2UnitStrc* pAttacker;
    D2UnitStrc* pDefender;
    int bAttackerIsMonster;
    int bDefenderIsMonster;
    D2DamageStrc* pDamage;
};

struct D2ResistTableEntryStrc
{
    int nOffsetInDamageStrc;
    int nResStatId;
    int nMaxResStatId;
    int nPierceStatId;
    int nAbsorbPctStatId;
    int nAbsorbStatId;
};

static int __cdecl SUNITDMG_AbsorbDamage(D2DamageContextStrc* pContext, D2ResistTableEntryStrc* pEntry, int nValue);

static int SUNITDMG_GetWieldedTypeStatMax(D2UnitStrc* pUnit); // 0x0057DCA0

typedef int (__fastcall* DAMAGECALLBACK)(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);

extern "C" __declspec(dllimport) int __stdcall IsBadCodePtr(DAMAGECALLBACK lpfn); // 0x006CC34C

void __stdcall UNITFINDS_InitializeUnitFindData(D2PoolSystemStrc* pMemPool, D2UnitFindDataStrc* pUnitFindData, D2ActiveRoomStrc* pRoom, int nX, int nY, int nSize, int (__fastcall * pfnUnitTest)(D2UnitStrc* pUnit, D2UnitFindArgStrc* pUnitFindArg), D2UnitFindArgStrc* pUnitFindArg); // 0x0065A950


static int __stdcall SUNITDMG_AddStatDamage(int nStatMin, int nStatPct, int nMinPct, int nMaxPct, int nDamage, int nStatMax, D2UnitStrc* pUnit);

static void SUNITDMG_AddUndeadDamagePercent(D2DamageStrc* pDamage, D2UnitStrc* pAttacker, D2UnitStrc* pDefender);

static void __stdcall SUNITDMG_AddMonTypeDamagePercent(D2UnitStrc* pAttacker, D2DamageStrc* pDamage, D2UnitStrc* pDefender);

static int __stdcall SUNITDMG_ApplyResistancesAndAbsorb(int ignore,Context* c,Record* r);

static int __cdecl SUNITDMG_GetDamageReductionShift(Context* c);

static void __cdecl SUNITDMG_ApplyFreezeDurationModifiers(Context* c);

void __fastcall SUNITDMG_CalculateTotalDamage(D2GameStrc* game,D2UnitStrc* attacker,D2UnitStrc* defender,D2DamageStrc* damage);

static int __cdecl SUNITDMG_GetEffectiveResistance(Context* c,Record* r);


static int SUNITDMG_ApplyLevelDifferenceFactor(int nAttackerLevel, int nExperience, int nDefenderLevel);

static int __stdcall SUNITDMG_ApplyLevelExpRatio(int nLevel, int nResult);

static unsigned int __stdcall SUNITDMG_CapHirelingExperience(D2GameStrc* pGame, D2UnitStrc* pAttacker, int nAttackerLevel, unsigned int nResult);

static int __stdcall SUNITDMG_ComputeExperienceGain(D2GameStrc* pGame, D2UnitStrc* pAttacker, int nAttackerLevel, int nDefenderLevel, int nDefenderExperience);

static void __stdcall SUNITDMG_AddExperienceForPlayer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOldLevel, unsigned int nExperienceGained);

static void __stdcall SUNITDMG_DistributePartyExperience(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pDefender, int nPlayerLevel, int nDefenderLevel, int nDefenderExperience);

static D2UnitStrc* __stdcall SUNITDMG_GetExperienceOwner(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender);

static void __stdcall SUNITDMG_AddExperienceForHireling(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pHireling, int nLevel, int nExperienceBonus);

static int __stdcall SUNITDMG_AddLeechedLife(D2UnitStrc* pUnit, int nLifeLeeched);

static int __stdcall SUNITDMG_AddLeechedMana(D2UnitStrc* pUnit, int nManaLeeched);

static int SUNITDMG_DrainMana(D2UnitStrc* pUnit, int nDrain);

static int SUNITDMG_DrainStamina(D2UnitStrc* pUnit, int nDrain);


static int __stdcall SUNITDMG_ComputeExperienceGain(D2GameStrc* pGame, int nAttackerLevel, D2UnitStrc* pAttacker, int nDefenderLevel, int nDefenderExperience);

struct D2PlayerDataStrc;


void __fastcall SUNITDMG_SetExperienceForTargetLevel(D2GameStrc* pGame, D2UnitStrc* pUnit, int nTargetLevel);

static inline D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecordInline(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        return &sgptDataTables->pMonStatsTxt[nMonsterId];
    }

    return 0;
}

// 0x0057A830
int __fastcall SUNITDMG_CheckMonType(int nMonType1, int nMonType2)
{
    if (nMonType1 > 0 && nMonType1 < sgptDataTables->nMonTypeTxtRecordCount
        && nMonType2 > 0 && nMonType2 < sgptDataTables->nMonTypeTxtRecordCount)
    {
        return sgptDataTables->pMonTypeNest[(nMonType1 >> 5) + nMonType2 * sgptDataTables->nMonTypeIndex] & gdwBitMasks[nMonType1 & 31];
    }

    return 0;
}

// 0x0057A880
static int __stdcall SUNITDMG_RollDamageValueInRange(D2UnitStrc* pUnit, int nMin, int nMax, int nMinPct, int nMaxPct, int nDamage)
{
    if (nMax > 0)
    {
        nMin += DATATBLS_ApplyRatio(nMin, nMinPct, 100);
        nMax += DATATBLS_ApplyRatio(nMax, nMaxPct, 100);
        nDamage += nMin;
        if (nMax > nMin)
        {
            nDamage += ITEMS_RollLimitedRandomNumber(&pUnit->pSeed, nMax - nMin);
        }
    }

    return nDamage < 0 ? 0 : nDamage;
}

// 0x0057A8E0
static int __stdcall SUNITDMG_AddStatDamage(int nStatMin, int nStatPct, int nMinPct, int nMaxPct, int nDamage, int nStatMax, D2UnitStrc* pUnit)
{
    const int nMax = STATLIST_UnitGetStatValue(pUnit, nStatMax, 0) << 8;
    if (nMax < 8)
    {
        return nDamage < 0 ? 0 : nDamage;
    }

    const int nMin = STATLIST_UnitGetStatValue(pUnit, nStatMin, 0) << 8;
    if (nStatPct != -1)
    {
        const int nPct = STATLIST_UnitGetStatValue(pUnit, nStatPct, 0);
        nMinPct += nPct;
        nMaxPct += nPct;
    }

    return SUNITDMG_RollDamageValueInRange(pUnit, nMin, nMax, nMinPct, nMaxPct, nDamage);
}

// 0x0057A950
static inline void SUNITDMG_DrainLife(D2UnitStrc* pUnit, int nDrain)
{
    if (nDrain > 0)
    {
        int nLife = STATLIST_UnitGetStatValue(pUnit, STAT_HITPOINTS, 0) - nDrain;
        if (nLife < DRAIN_MIN)
        {
            nLife = 0;
        }
        STATLIST_SetUnitStat(pUnit, STAT_HITPOINTS, nLife, 0);
    }
}

// 0x0057A980
static int __stdcall SUNITDMG_AddLeechedLife(D2UnitStrc* pUnit, int nLifeLeeched)
{
    if (nLifeLeeched <= 0)
    {
        return 0;
    }

    if (SUNIT_IsDead(pUnit))
    {
        return 0;
    }

    if (STATES_CheckState(pUnit, STATE_DEATH_DELAY))
    {
        return 0;
    }

    const int nMaxHp = STATLIST_GetMaxLifeFromUnit(pUnit);
    const int nHp = STATLIST_UnitGetStatValue(pUnit, STAT_HITPOINTS, 0);
    const int nNewHp = (nHp + nLifeLeeched < nMaxHp) ? nHp + nLifeLeeched : nMaxHp;
    STATLIST_SetUnitStat(pUnit, STAT_HITPOINTS, nNewHp, 0);

    if (nNewHp != nMaxHp)
    {
        return nLifeLeeched;
    }

    return nMaxHp - nHp;
}

// 0x0057AA00
static int __stdcall SUNITDMG_AddLeechedMana(D2UnitStrc* pUnit, int nManaLeeched)
{
    if (nManaLeeched <= 0)
    {
        return 0;
    }

    const int nMaxMana = STATLIST_GetMaxManaFromUnit(pUnit);
    const int nMana = STATLIST_UnitGetStatValue(pUnit, STAT_MANA, 0);
    const int nNewMana = (nMana + nManaLeeched < nMaxMana) ? nMana + nManaLeeched : nMaxMana;
    STATLIST_SetUnitStat(pUnit, STAT_MANA, nNewMana, 0);

    if (nNewMana != nMaxMana)
    {
        return nManaLeeched;
    }

    return nMaxMana - nMana;
}

// 0x0057AA60
static int SUNITDMG_DrainMana(D2UnitStrc* pUnit, int nDrain)
{
    if (nDrain <= 0)
    {
        return 0;
    }

    int nMana = STATLIST_UnitGetStatValue(pUnit, STAT_MANA, 0) - nDrain;
    if (nMana < DRAIN_MIN)
    {
        nMana = 0;
    }

    STATLIST_SetUnitStat(pUnit, STAT_MANA, nMana, 0);
    return nMana ? nDrain : 0;
}

// 0x0057AAA0
static int SUNITDMG_DrainStamina(D2UnitStrc* pUnit, int nDrain)
{
    if (nDrain <= 0)
    {
        return 0;
    }

    int nStamina = STATLIST_UnitGetStatValue(pUnit, STAT_STAMINA, 0) - nDrain;
    if (nStamina < 0 || nStamina < DRAIN_MIN)
    {
        nStamina = 0;
    }

    STATLIST_SetUnitStat(pUnit, STAT_STAMINA, nStamina, 0);
    return nStamina ? nDrain : 0;
}

static inline unsigned int sub_I19_RollSeedInline(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = (unsigned __int64)pSeed->nHighSeed + (unsigned __int64)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

// 0x0057AAE0
static void __stdcall SUNITDMG_ApplyStun(D2UnitStrc* pAttacker, int nStunLength, D2UnitStrc* pDefender)
{
    if (nStunLength <= 0)
    {
        return;
    }

    if (pDefender && pDefender->dwUnitType == UNIT_MONSTER)
    {
        if (MONSTERUNIQUE_CheckMonTypeFlag(pDefender, 8) && (int)(sub_I19_RollSeedInline(&pAttacker->pSeed) % 100) < 90)
        {
            return;
        }

        if (MONSTERS_IsBoss(0, pDefender))
        {
            return;
        }

        if (!DATATBLS_GetMonStatsTxtRecord(pDefender->dwClassId)->nVelocity)
        {
            return;
        }

        if (MONSTERS_GetHirelingTypeId(pDefender) && nStunLength >= 13)
        {
            nStunLength = 13;
        }
        else if (nStunLength > 250)
        {
            nStunLength = 250;
        }
    }
    else if (nStunLength > 250)
    {
        nStunLength = 250;
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pDefender, STATE_STUNNED);
    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pAttacker);
    const int nStunEndFrame = pGame->dwGameFrame + nStunLength;
    if (!pStatList)
    {
        D2StatListStrc* pNewStatList = STATLIST_AllocStatList(pGame->pMemoryPool, 2, nStunEndFrame, !pAttacker ? 6 : pAttacker->dwUnitType, !pAttacker ? -1 : pAttacker->dwUnitId);
        EVENT_SetEvent(pGame, pDefender, 12, nStunEndFrame, 0, 0);
        STATLIST_SetState(pNewStatList, STATE_STUNNED);
        STATLIST_SetStatRemoveCallback(pNewStatList, SKILLS_RemoveStateAndRefreshPassives);
        D2COMMON_10475_PostStatToStatList(pDefender, pNewStatList, 1);
        STATES_ToggleState(pDefender, 21, 1);
    }
    else
    {
        STATLIST_SetExpireFrame(pStatList, nStunEndFrame);
        EVENT_SetEvent(pGame, pDefender, 12, nStunEndFrame, 0, 0);
    }
}

// 0x0057AC50
static void __stdcall SUNITDMG_ApplyPoisonDamage(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nPoisonDamage, int nPoisonLength)
{
    if (nPoisonLength <= 0 || nPoisonDamage <= 0)
    {
        return;
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pDefender, STATE_POISON);
    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pAttacker);
    if ((!pDefender ? 6 : pDefender->dwUnitType) == 1)
    {
        D2GAME_EVENTS_Delete(pGame, pDefender, 3, 0);
        EVENT_SetEvent(pGame, pDefender, 3, pGame->dwGameFrame + 1, 0, 0);
    }

    const int nExpireFrame = nPoisonLength + pGame->dwGameFrame;
    if (!pStatList)
    {
        STATES_ToggleState(pDefender, 2, 1);
        D2StatListStrc* pNewStatList = STATLIST_AllocStatList(pGame->pMemoryPool, 2, nExpireFrame, !pAttacker ? 6 : pAttacker->dwUnitType, !pAttacker ? -1 : pAttacker->dwUnitId);
        EVENT_SetEvent(pGame, pDefender, 12, nExpireFrame, 0, 0);
        STATLIST_SetStatValue(pNewStatList, 0x4A, -nPoisonDamage, 0);
        STATLIST_SetState(pNewStatList, STATE_POISON);
        STATLIST_SetStatRemoveCallback(pNewStatList, SKILLS_RemoveStateAndRefreshPassives);
        D2COMMON_10475_PostStatToStatList(pDefender, pNewStatList, 1);
    }
    else if (-STATLIST_GetStatValue(pStatList, STAT_HPREGEN, 0) <= nPoisonDamage)
    {
        STATLIST_SetListExpireFrame(pStatList, nExpireFrame);
        EVENT_SetEvent(pGame, pDefender, 12, nExpireFrame, 0, 0);
        STATLIST_SetStatIfListIsValid(pStatList, STAT_HPREGEN, -nPoisonDamage, 0);
    }
}

// 0x0057AD80
void __fastcall SUNITDMG_RemoveShatterState(D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList)
{
    if (SUNIT_IsDead(pUnit) && STATES_CheckStateMaskStayDeathOnUnitByStateId(pUnit, nState))
    {
        return;
    }

    STATES_ToggleState(pUnit, nState, 0);
    if (!SUNIT_IsDead(pUnit))
    {
        STATES_ToggleState(pUnit, 107, 0);
    }

    UnitUpdateAnimRateAndVel(pUnit, ".\\UNIT\\SUnitDmg.cpp", 338);
}

// 0x0057ADD0
static void __stdcall SUNITDMG_ApplyBurnDamage(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nBurnDamage, int nBurnLength)
{
    if (nBurnLength <= 0 || nBurnDamage <= 0)
    {
        return;
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pDefender, STATE_BURNING);
    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pAttacker);
    if ((!pDefender ? 6 : pDefender->dwUnitType) == 1)
    {
        D2GAME_EVENTS_Delete(pGame, pDefender, 3, 0);
        EVENT_SetEvent(pGame, pDefender, 3, pGame->dwGameFrame + 1, 0, 0);
    }

    const int nExpireFrame = nBurnLength + pGame->dwGameFrame;
    if (!pStatList)
    {
        STATES_ToggleState(pDefender, 0x73, 1);
        D2StatListStrc* pNewStatList = STATLIST_AllocStatList(pGame->pMemoryPool, 2, nExpireFrame, !pAttacker ? 6 : pAttacker->dwUnitType, !pAttacker ? -1 : pAttacker->dwUnitId);
        EVENT_SetEvent(pGame, pDefender, 12, nExpireFrame, 0, 0);
        STATLIST_SetStatValue(pNewStatList, 0x4A, -nBurnDamage, 0);
        STATLIST_SetState(pNewStatList, STATE_BURNING);
        STATLIST_SetStatRemoveCallback(pNewStatList, SKILLS_RemoveStateAndRefreshPassives);
        D2COMMON_10475_PostStatToStatList(pDefender, pNewStatList, 1);
    }
    else if (-STATLIST_GetStatValue(pStatList, STAT_HPREGEN, 0) <= nBurnDamage)
    {
        STATLIST_SetListExpireFrame(pStatList, nExpireFrame);
        EVENT_SetEvent(pGame, pDefender, 12, nExpireFrame, 0, 0);
        STATLIST_SetStatIfListIsValid(pStatList, STAT_HPREGEN, -nBurnDamage, 0);
    }
}

// 0x0057AF00
static int SUNITDMG_IsMonsterWithoutDeadCol(D2UnitStrc* pUnit)
{
    const int nUnitType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nUnitType != UNIT_MONSTER)
        return 0;

    const int nClassId = pUnit->dwClassId;
    return !MONSTERREGION_CheckMonStats2Flag(nClassId, MONSTATS2FLAGINDEX_DEADCOL_0057AF00);
}

// 0x0057AF30
int __fastcall SUNITDMG_GetColdEffect(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != UNIT_MONSTER)
    {
        return -50;
    }

    D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecordInline(pUnit->dwClassId);
    if (!pMonStatsTxtRecord)
    {
        return -50;
    }

    return pMonStatsTxtRecord->nColdEffect[pGame->nDifficulty];
}

// 0x0057AF80
static void __stdcall SUNITDMG_ApplyColdState(D2UnitStrc* pAttacker, int nColdLength, D2UnitStrc* pDefender)
{
    if (nColdLength <= 0)
    {
        return;
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pDefender, STATE_COLD);
    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pAttacker);
    int nColdEffect;
    if (!pDefender || pDefender->dwUnitType != UNIT_MONSTER)
    {
        nColdEffect = -50;
    }
    else
    {
        const int nClassId = pDefender->dwClassId;
        D2MonStatsTxt* pMonStatsTxtRecord = (nClassId >= 0 && nClassId < sgptDataTables->nMonStatsTxtRecordCount) ? &sgptDataTables->pMonStatsTxt[nClassId] : 0;
        if (!pMonStatsTxtRecord)
        {
            nColdEffect = -50;
        }
        else
        {
            nColdEffect = pMonStatsTxtRecord->nColdEffect[pGame->nDifficulty];
        }
    }

    if (!nColdEffect)
    {
        return;
    }

    if (pDefender && pDefender->dwUnitType == UNIT_MONSTER && nColdEffect < 0)
    {
        const int nColdDivisor = DATATBLS_GetDifficultyLevelsTxtRecord(pGame->nDifficulty)->dwMonsterColdDiv;
        if (nColdDivisor)
        {
            nColdLength /= nColdDivisor;
        }
    }

    nColdLength = (nColdLength > 1) ? nColdLength : 1;

    const int nExpireFrame = pGame->dwGameFrame + nColdLength;
    if (!pStatList)
    {
        STATES_ToggleState(pDefender, 11, 1);

        D2StatListStrc* pNewStatList = STATLIST_AllocStatList(pGame->pMemoryPool, 2, nExpireFrame, !pAttacker ? 6 : pAttacker->dwUnitType, !pAttacker ? -1 : pAttacker->dwUnitId);
        EVENT_SetEvent(pGame, pDefender, 12, nExpireFrame, 0, 0);
        STATLIST_SetState(pNewStatList, STATE_COLD);
        STATLIST_SetStatRemoveCallback(pNewStatList, SUNITDMG_RemoveShatterState);
        D2COMMON_10475_PostStatToStatList(pDefender, pNewStatList, 1);
        STATLIST_SetStatValue(pNewStatList, 0x43, nColdEffect, 0);
        STATLIST_SetStatValue(pNewStatList, 0x44, nColdEffect, 0);
        STATLIST_SetStatValue(pNewStatList, 0x45, nColdEffect, 0);
        UnitUpdateAnimRateAndVel(pDefender, ".\\UNIT\\SUnitDmg.cpp", 0x1DC);
    }
    else if (STATLIST_GetExpireFrame(pStatList) < nExpireFrame)
    {
        STATLIST_SetExpireFrame(pStatList, nExpireFrame);
        EVENT_SetEvent(pGame, pDefender, 12, nExpireFrame, 0, 0);
    }

    if ((int)(sub_I19_RollSeedInline(&pDefender->pSeed) % 100) < 20 && pDefender && pDefender->dwUnitType == UNIT_MONSTER
        && !MONSTERREGION_CheckMonStats2Flag(pDefender->dwClassId, 0x13))
    {
        STATES_ToggleState(pDefender, 0x6B, 1);
        return;
    }

    STATES_ToggleState(pDefender, 0x6B, 0);
}

int __fastcall sub_M424_Emit_0057AF00(D2UnitStrc* pUnit, int nBias)
{
    return SUNITDMG_IsMonsterWithoutDeadCol(pUnit) + nBias;
}

// 0x0057B170
void __fastcall SUNITDMG_RemoveFreezeState(D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList)
{
    if (SUNIT_IsDead(pUnit) && STATES_CheckStateMaskStayDeathOnUnitByStateId(pUnit, nState))
    {
        return;
    }

    STATES_ToggleState(pUnit, nState, 0);
    SUNIT_SetCombatMode(SUNIT_GetGameFromUnit(pUnit), pUnit, 1);

    if (!pUnit || pUnit->dwUnitType != UNIT_MONSTER)
    {
        return;
    }

    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pUnit);
    if (!pGame)
    {
        return;
    }

    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData)
    {
        D2MonStatsTxt* pMonStatsTxtRecord = (D2MonStatsTxt*)pUnit->pMonsterData->pMonstatsTxt;
        if (pMonStatsTxtRecord)
        {
            int nAiDelay;
            if (!pGame->nGameType && !pGame->dwGameType)
            {
                nAiDelay = pMonStatsTxtRecord->nAIdel[0];
            }
            else
            {
                nAiDelay = pMonStatsTxtRecord->nAIdel[pGame->nDifficulty];
            }

            if (nAiDelay <= 0)
            {
                nAiDelay = 15;
            }

            D2GAME_EVENTS_Delete(pGame, pUnit, 2, 0);
            EVENT_SetEvent(pGame, pUnit, 2, nAiDelay + pGame->dwGameFrame, 0, 0);
        }
    }
}

// 0x0057B230
static void __stdcall SUNITDMG_ApplyFreezeState(D2UnitStrc* pAttacker, int nFreezeLength, D2UnitStrc* pDefender)
{
    if (nFreezeLength <= 0)
    {
        return;
    }

    int nDefenderType = 6;
    if (pDefender)
    {
        nDefenderType = pDefender->dwUnitType;
    }

    switch (nDefenderType)
    {
    case 0:
        SUNITDMG_ApplyColdState(pAttacker, nFreezeLength, pDefender);
        return;

    case 1:
        if (STATES_CheckState(pDefender, STATE_UNINTERRUPTABLE))
        {
            return;
        }

        if (MONSTERS_IsBoss(DATATBLS_GetMonStatsTxtRecord(!pDefender ? -1 : pDefender->dwClassId), pDefender) || MONSTERUNIQUE_CheckMonTypeFlag(pDefender, 8u))
        {
            SUNITDMG_ApplyColdState(pAttacker, nFreezeLength, pDefender);
            return;
        }

        if (MONSTERS_GetHirelingTypeId(pDefender))
        {
            SUNITDMG_ApplyColdState(pAttacker, nFreezeLength, pDefender);
            return;
        }
        break;
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pDefender, STATE_FREEZE);
    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pAttacker);
    if (SUNITDMG_GetColdEffect(pGame, pDefender) >= 0)
    {
        return;
    }

    if ((!pDefender ? 6 : pDefender->dwUnitType) == 1)
    {
        const unsigned char v_nDifficulty_544 = pGame->nDifficulty;
        const int nFreezeDivisor = DATATBLS_GetDifficultyLevelsTxtRecord(v_nDifficulty_544)->dwMonsterFreezeDiv;
        D2_ASSERT(nFreezeDivisor, 0x254);
        nFreezeLength /= nFreezeDivisor;
    }

    int nExpireFrame = pGame->dwGameFrame + nFreezeLength;
    if (!pStatList)
    {
        STATES_ToggleState(pDefender, 1, 1);

        D2StatListStrc* pNewStatList = STATLIST_AllocStatList(pGame->pMemoryPool, 2u, nExpireFrame, !pAttacker ? 6 : pAttacker->dwUnitType, !pAttacker ? -1 : pAttacker->dwUnitId);
        STATLIST_SetState(pNewStatList, 1u);
        STATLIST_SetStatRemoveCallback(pNewStatList, SUNITDMG_RemoveFreezeState);
        D2COMMON_10475_PostStatToStatList(pDefender, pNewStatList, 1);
    }
    else
    {
        const int nStatListExpireFrame = STATLIST_GetExpireFrame(pStatList);
        if (nStatListExpireFrame < nExpireFrame)
        {
            STATLIST_SetExpireFrame(pStatList, nExpireFrame);
        }
        else
        {
            nExpireFrame = nStatListExpireFrame;
        }
    }

    EVENT_SetEvent(pGame, pDefender, EVENTTYPE_REMOVESTATE, nExpireFrame, 0, 0);
    D2_ASSERT((pDefender ? pDefender->dwUnitType : UNIT_INVALID) == 1, 0x276);
    D2GAME_EVENTS_Delete(pGame, pDefender, EVENTTYPE_AITHINK, 0);
    EVENT_SetEvent(pGame, pDefender, EVENTTYPE_AITHINK, pGame->dwGameFrame + nFreezeLength + 1, 0, 0);
}

// 0x0057B420
int __fastcall SUNITDMG_ApplyDamageBonuses(D2UnitStrc* pUnit, int bGetStats, D2UnitStrc* pItem, int nMinDmg, int nMaxDmg, int nDamagePercent, int nDamage, unsigned char nSrcDam)
{
    if (bGetStats)
    {
        if (!pItem) pItem = PLAYER_GetWeaponForSkill(pUnit);
        if (pItem)
        {
            if (INVENTORY_GetWieldType(pUnit, pUnit->pInventory) == 2)
            {
                nMinDmg = STATLIST_UnitGetStatValue(pUnit, STAT_SECONDARY_MINDAMAGE, 0);
                nMaxDmg = STATLIST_UnitGetStatValue(pUnit, STAT_SECONDARY_MAXDAMAGE, 0);
            }
            else
            {
                nMinDmg = STATLIST_UnitGetStatValue(pUnit, STAT_MINDAMAGE, 0);
                nMaxDmg = STATLIST_UnitGetStatValue(pUnit, STAT_MAXDAMAGE, 0);
            }
        }
        else
        {
            nMinDmg = STATLIST_UnitGetStatValue(pUnit, STAT_MINDAMAGE, 0);
            if (nMinDmg <= 0) nMinDmg = 1;
            nMaxDmg = STATLIST_UnitGetStatValue(pUnit, STAT_MAXDAMAGE, 0);
            if (nMaxDmg <= 1) nMaxDmg = 2;
        }
        nMinDmg <<= 8;
        nMaxDmg <<= 8;
    }
    const int nBonus = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, STAT_ITEM_NORMALDAMAGE, 0) << 8;
    nMinDmg += nBonus;
    nMaxDmg += nBonus;
    if (nMinDmg < 1) nMinDmg = 256;
    if (nMaxDmg <= nMinDmg) nMaxDmg = nMinDmg + 256;
    nDamagePercent += STATLIST_UnitGetStatValue(pUnit, STAT_DAMAGEPERCENT, 0);
    const int nMinPercent = STATLIST_UnitGetStatValue(pUnit, STAT_ITEM_MINDAMAGE_PERCENT, 0);
    const int nMaxPercent = STATLIST_UnitGetStatValue(pUnit, STAT_ITEM_MAXDAMAGE_PERCENT, 0);
    if (pItem)
    {
        int nFactor = ITEMS_GetStrengthBonus(pItem);
        if (nFactor) nDamagePercent += STATLIST_UnitGetStatValue(pUnit, STAT_STRENGTH, 0) * nFactor / 100;
        nFactor = ITEMS_GetDexBonus(pItem);
        if (nFactor) nDamagePercent += STATLIST_UnitGetStatValue(pUnit, STAT_DEXTERITY, 0) * nFactor / 100;
        nDamagePercent += SKILLS_GetWeaponMasteryBonus(pUnit, pItem, 0, 1);
    }
    else if (bGetStats) nDamagePercent += STATLIST_UnitGetStatValue(pUnit, STAT_STRENGTH, 0);
    if (nDamagePercent <= -90) nDamagePercent = -90;
    int nResult = nDamage;
    if (nMaxDmg > 0)
    {
        const int nMin = nMinDmg + DATATBLS_ApplyRatio(nMinDmg, nMinPercent + nDamagePercent, 100);
        const int nMax = nMaxDmg + DATATBLS_ApplyRatio(nMaxDmg, nMaxPercent + nDamagePercent, 100);
        nResult = nMin + nDamage;
        if (nMax > nMin) nResult += ITEMS_RollLimitedRandomNumber(&pUnit->pSeed, nMax - nMin);
    }
    nResult = nResult < 0 ? 0 : nResult;
    if (nSrcDam != 0x80) return DATATBLS_ApplyRatio(nResult, nSrcDam, 0x80);
    return nResult;
}

// 0x0057B630
static inline void __stdcall SUNITDMG_AddDemonDamagePercent(D2UnitStrc* pAttacker, D2UnitStrc* pTarget, D2DamageStrc* pDamage)
{
    if (MONSTERS_IsDemon(pTarget))
    {
        const int nBonus = STATLIST_UnitGetItemStatOrSkillStatValue(pAttacker, STAT_ITEM_DEMONDAMAGE_PERCENT, 0);
        if (nBonus > 0)
        {
            pDamage->dwEnDmgPct += nBonus;
        }
    }
}

// 0x0057B660
static void SUNITDMG_AddUndeadDamagePercent(D2DamageStrc* pDamage, D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    if (MONSTERS_IsUndead(pDefender))
    {
        int nPct = 0;
        D2UnitStrc* pWeapon = PLAYER_GetWeaponForSkill(pAttacker);
        if (pWeapon && ITEMSIsA(pWeapon, ITEMTYPE_BLUNT))
        {
            nPct = 50;
        }

        nPct += STATLIST_UnitGetItemStatOrSkillStatValue(pAttacker, STAT_ITEM_UNDEADDAMAGE_PERCENT, 0);
        if (nPct > 0)
        {
            pDamage->dwEnDmgPct += nPct;
        }
    }
}

static inline D2MonStatsTxt* U01_GetMonStatsTxtRecord(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        return &sgptDataTables->pMonStatsTxt[nMonsterId];
    }

    return 0;
}

static inline D2MonStatsTxt* U01_GetUnitMonStatsTxtRecord(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
    {
        return U01_GetMonStatsTxtRecord(pUnit->dwClassId);
    }

    return 0;
}

static inline int U01_MonTypeMatches(int nMonType1, int nMonType2)
{
    if (nMonType1 > 0 && nMonType1 < sgptDataTables->nMonTypeTxtRecordCount
        && nMonType2 > 0 && nMonType2 < sgptDataTables->nMonTypeTxtRecordCount)
    {
        return sgptDataTables->pMonTypeNest[(nMonType1 >> 5) + nMonType2 * sgptDataTables->nMonTypeIndex] & gdwBitMasks[nMonType1 & 0x1F];
    }

    return 0;
}

// 0x0057B6A0
static void __stdcall SUNITDMG_AddMonTypeDamagePercent(D2UnitStrc* pAttacker, D2DamageStrc* pDamage, D2UnitStrc* pDefender)
{
    const int nType = pDefender ? pDefender->dwUnitType : UNIT_INVALID;
    if (nType == UNIT_MONSTER)
    {
        D2MonStatsTxt* pMonStats = U01_GetUnitMonStatsTxtRecord(pDefender);
        if (pMonStats && pMonStats->wMonType > 0)
        {
            D2StatStrc tStats[128];
            const int nMonType = pMonStats->wMonType;
            const int nStats = STATLIST_CopyStats(pAttacker, STAT_DAMAGE_VS_MONTYPE, tStats, 128);
            for (int i = 0; i < nStats; ++i)
            {
                if (U01_MonTypeMatches(tStats[i].nLayer, nMonType))
                {
                    pDamage->dwEnDmgPct += tStats[i].nValue;
                }
            }
        }
    }
}

// 0x0057B7A0
static inline void SUNITDMG_ApplyDamageTargetAc(D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    const int nValue = STATLIST_UnitGetItemStatOrSkillStatValue(pAttacker, 0x78, 0);
    if (nValue)
    {
        int nNew = STATLIST_UnitGetStatValue(pDefender, STAT_ARMORCLASS, 0) + nValue;
        if (nNew < 0)
        {
            nNew = 0;
        }
        STATLIST_SetUnitStat(pDefender, STAT_ARMORCLASS, nNew, 0);
    }
}

// 0x0057B7D0
void __fastcall SUNITDMG_FillDamageValues(D2GameStrc* pGame,D2UnitStrc* pAttacker,D2UnitStrc* pDefender,D2DamageStrc* pDamage,int nWeapon,unsigned char nSrcDam)
{
    if (!pAttacker || !pDefender) return;
    if (!nSrcDam) nSrcDam=128;
    PLAYER_ApplyWeaponStatsForSkill(pAttacker,nWeapon);
    const int nAttackerType=pAttacker->dwUnitType;
    const int nDefenderType=pDefender->dwUnitType;
    pDamage->dwHitFlags|=0x20;
    if ((!nAttackerType || STATLIST_GetUnitAlignment(pAttacker)==2) && nDefenderType==1)
    {
        SUNITDMG_ApplyDamageTargetAc(pAttacker, pDefender);
        SUNITDMG_AddDemonDamagePercent(pAttacker, pDefender, pDamage);
        SUNITDMG_AddUndeadDamagePercent(pDamage,pAttacker,pDefender);
        SUNITDMG_AddMonTypeDamagePercent(pAttacker,pDamage,pDefender);
    }
    if(!(pDamage->dwHitFlags&1))
    {
        pDamage->dwPhysDamage=SUNITDMG_ApplyDamageBonuses(pAttacker,1,0,0,0,pDamage->dwEnDmgPct,pDamage->dwPhysDamage,nSrcDam);
        if(!nWeapon)
        {
            D2UnitStrc* pWeapon=PLAYER_GetWeaponForSkill(pAttacker);
            if(pWeapon)
            {
                int nChance=SKILLS_GetWeaponMasteryBonus(pAttacker,pWeapon,0,2);
                if(nChance>0 && SEED_RollInRange(&pAttacker->pSeed,0,100)<nChance) goto critical;
            }
        }
        {
            int nChance=STATLIST_UnitGetStatValue(pAttacker,STAT_PASSIVE_CRITICAL_STRIKE,0);
            if(nChance>0 && SEED_RollInRange(&pAttacker->pSeed,0,100)<nChance) goto critical;
            nChance=STATLIST_UnitGetItemStatOrSkillStatValue(pAttacker,STAT_ITEM_DEADLYSTRIKE,0);
            if(nChance<=0 || SEED_RollInRange(&pAttacker->pSeed,0,100)>=nChance) goto elemental;
        }
critical:
        pDamage->dwPhysDamage*=2;
        pDamage->wResultFlags|=0x2000;
    }
elemental:
    if(nSrcDam!=128)
    {
        pDamage->dwFireDamage=SUNITDMG_AddStatDamage(48,329,0,0,pDamage->dwFireDamage,49,pAttacker)*nSrcDam/128;
        pDamage->dwLtngDamage=SUNITDMG_AddStatDamage(50,330,0,0,pDamage->dwLtngDamage,51,pAttacker)*nSrcDam/128;
        pDamage->dwColdDamage=SUNITDMG_AddStatDamage(54,331,0,0,pDamage->dwColdDamage,55,pAttacker)*nSrcDam/128;
        pDamage->dwMagDamage=SUNITDMG_AddStatDamage(52,357,0,0,pDamage->dwMagDamage,53,pAttacker)*nSrcDam/128;
    }
    else
    {
        pDamage->dwFireDamage=SUNITDMG_AddStatDamage(48,329,0,0,pDamage->dwFireDamage,49,pAttacker);
        pDamage->dwLtngDamage=SUNITDMG_AddStatDamage(50,330,0,0,pDamage->dwLtngDamage,51,pAttacker);
        pDamage->dwColdDamage=SUNITDMG_AddStatDamage(54,331,0,0,pDamage->dwColdDamage,55,pAttacker);
        pDamage->dwMagDamage=SUNITDMG_AddStatDamage(52,357,0,0,pDamage->dwMagDamage,53,pAttacker);
    }
    int bHireling=MONSTERS_GetHirelingTypeId(pAttacker);
    if(nAttackerType==1 && !bHireling)
    {
        if(!(pDamage->dwHitFlags&4)) pDamage->dwLifeLeech+=SUNITDMG_AddStatDamage(60,-1,0,0,pDamage->dwLifeLeech,61,pAttacker)*nSrcDam/128;
        if(!(pDamage->dwHitFlags&8)) pDamage->dwManaLeech+=SUNITDMG_AddStatDamage(62,-1,0,0,pDamage->dwManaLeech,63,pAttacker)*nSrcDam/128;
        if(!(pDamage->dwHitFlags&16)) pDamage->dwStamLeech+=SUNITDMG_AddStatDamage(64,-1,0,0,pDamage->dwStamLeech,65,pAttacker)*nSrcDam/128;
    }
    else if(!nAttackerType || bHireling)
    {
        if(!(pDamage->dwHitFlags&4)) pDamage->dwLifeLeech+=STATLIST_UnitGetStatValue(pAttacker,STAT_LIFEDRAINMINDAM,0);
        if(!(pDamage->dwHitFlags&8)) pDamage->dwManaLeech+=STATLIST_UnitGetStatValue(pAttacker,STAT_MANADRAINMINDAM,0);
        if(STATLIST_UnitGetStatValue(pAttacker,STAT_SKILL_BYPASS_UNDEAD,0)) pDamage->dwHitFlags|=0x100;
        if(STATLIST_UnitGetStatValue(pAttacker,STAT_SKILL_BYPASS_DEMONS,0)) pDamage->dwHitFlags|=0x200;
        if(STATLIST_UnitGetStatValue(pAttacker,STAT_SKILL_BYPASS_BEASTS,0)) pDamage->dwHitFlags|=0x400;
    }
    int nPoisonMin=STATLIST_UnitGetStatValue(pAttacker,STAT_POISONMINDAM,0);
    int nPoisonMax=STATLIST_UnitGetStatValue(pAttacker,STAT_POISONMAXDAM,0);
    int nPoisonPct=0;
    if(nPoisonMax>0) nPoisonPct=STATLIST_UnitGetStatValue(pAttacker,STAT_PASSIVE_POIS_MASTERY,0);
    pDamage->dwPoisDamage=SUNITDMG_RollDamageValueInRange(pAttacker,nPoisonMin,nPoisonMax,nPoisonPct,nPoisonPct,pDamage->dwPoisDamage)*nSrcDam/128;
    if(pDamage->dwPoisDamage)
    {
        int nOverride=STATLIST_UnitGetStatValue(pAttacker,STAT_SKILL_POISON_OVERRIDE_LENGTH,0);
        if(nOverride>0) pDamage->dwPoisLen+=nOverride;
        else
        {
            pDamage->dwPoisLen+=STATLIST_UnitGetStatValue(pAttacker,STAT_POISONLENGTH,0);
            int nCount=STATLIST_UnitGetStatValue(pAttacker,STAT_POISON_COUNT,0);
            if(nCount>1) pDamage->dwPoisLen/=nCount;
        }
    }
    if(pDamage->dwColdDamage>0) pDamage->dwColdLen+=STATLIST_UnitGetStatValue(pAttacker,STAT_COLDLENGTH,0)*nSrcDam/128;
    if(!pDamage->dwStunLen) pDamage->dwStunLen+=STATLIST_UnitGetStatValue(pAttacker,STAT_STUNLENGTH,0)*nSrcDam/128;
    int nBurn=pDamage->dwBurnDamage*nSrcDam+316;
    nBurn+=ITEMS_RollLimitedRandomNumber(&pAttacker->pSeed,1);
    pDamage->dwBurnDamage+=(nBurn<0 ? 0:nBurn)/128;
    if(pDamage->dwBurnLen) pDamage->dwBurnLen+=STATLIST_UnitGetStatValue(pAttacker,STAT_FIRELENGTH,0)*nSrcDam/128;
    if((!nAttackerType || bHireling) && !(pDamage->wResultFlags&0x20)) SUNITEVENT_Trigger(pGame,3,pDefender,pAttacker,pDamage);
    if((unsigned char)pDamage->nConvType>0)
    {
        int nConverted=DATATBLS_ApplyRatio(pDamage->dwPhysDamage,pDamage->dwConvPct,100);
        pDamage->dwPhysDamage-=nConverted;
        pDamage->dwPhysDamage=pDamage->dwPhysDamage<=0 ? 0:pDamage->dwPhysDamage;
        unsigned char nType=pDamage->nConvType;
        if(nType==10) nType=(unsigned char)SEED_RollLimitedRandomNumber(&pAttacker->pSeed,5)+1;
        switch(nType)
        {
        case 1:pDamage->dwFireDamage+=nConverted;break;
        case 2:pDamage->dwLtngDamage+=nConverted;break;
        case 3:pDamage->dwMagDamage+=nConverted;break;
        case 4:pDamage->dwColdDamage+=nConverted;pDamage->dwColdLen=pDamage->dwColdLen<50 ? 50:pDamage->dwColdLen;break;
        case 5:pDamage->dwPoisDamage+=nConverted/8;pDamage->dwPoisLen=pDamage->dwPoisLen<50 ? 50:pDamage->dwPoisLen;break;
        case 11:pDamage->dwFireDamage+=nConverted;pDamage->dwBurnLen=pDamage->dwBurnLen<50 ? 50:pDamage->dwBurnLen;break;
        case 12:pDamage->dwColdDamage+=nConverted;pDamage->dwFrzLen=pDamage->dwFrzLen<50 ? 50:pDamage->dwFrzLen;break;
        }
    }
    D2GAME_MONSTER_ApplyCriticalDamage(pAttacker,pDefender,pDamage);
    PLAYER_RestoreWeaponStats(pAttacker,nWeapon);
}

// 0x0057BDD0
static inline int SUNITDMG_ApplyPierce(Context* c, Record* r, int nResistance)
{
    const int nPierceStat = r->pierceStat;
    if (nPierceStat == -1)
    {
        return nResistance;
    }

    if (nResistance >= 100 && c->defenderFlag)
    {
        return nResistance;
    }

    const int nPierce = STATLIST_UnitGetStatValue((D2UnitStrc*)c->attacker, nPierceStat, 0);
    if (!nPierce)
    {
        return nResistance;
    }

    return nResistance - nPierce;
}

// 0x0057BE00
static int __cdecl SUNITDMG_GetEffectiveResistance(Context* c,Record* r)
{
    int resistance=0;
    if(r->resistanceStat!=-1)
        resistance=STATLIST_UnitGetStatValue(c->defender,r->resistanceStat,0);
    resistance=SUNITDMG_ApplyPierce(c,r,resistance);
    if(!c->defenderFlag && r->resistanceStat!=36 && r->resistanceStat!=37)
    {
        if(c->game->bExpansion) resistance+=c->difficulty->dwResistPenalty;
        else
        {
            switch(c->game->nDifficulty)
            {
            case 1: resistance-=20; break;
            case 2: resistance-=50; break;
            }
        }
    }
    if(resistance<=0)
    {
        if(resistance<=-100)
        {
            resistance=-100;
        }
        return resistance;
    }
    else
    {
        if(!c->defenderFlag)
        {
            int maximum=75;
            const int nMaximumStat=r->maximumStat;
            if(nMaximumStat!=-1)
                maximum=STATLIST_UnitGetStatValue(c->defender,nMaximumStat,0)+75;
            else if(r->resistanceStat==36) maximum=50;
            if(maximum>=95) maximum=95;
            resistance=(resistance>-100 ? resistance : -100)<maximum ? (resistance>-100 ? resistance : -100) : maximum;
        }
        if(r->resistanceStat==36 && STATES_CheckState(c->attacker,47) && MONSTERS_IsUndead(c->defender))
        {
            resistance=0;
        }
        return resistance;
    }
}

// 0x0057BF10
static int __cdecl SUNITDMG_AbsorbDamage(D2DamageContextStrc* pContext, D2ResistTableEntryStrc* pEntry, int nValue)
{
    if (pEntry->nAbsorbPctStatId == -1)
    {
        return nValue;
    }

    int nAbsorbPct = STATLIST_UnitGetStatValue(pContext->pDefender, pEntry->nAbsorbPctStatId, 0);
    if (nAbsorbPct >= 40)
    {
        nAbsorbPct = 40;
    }

    if (nAbsorbPct > 0)
    {
        const int nAbsorbed = DATATBLS_ApplyRatio(nValue, nAbsorbPct, 100);
        pContext->pDamage->dwAbsLife += nAbsorbed;
        nValue -= nAbsorbed;
    }

    int nAbsorb = STATLIST_UnitGetStatValue(pContext->pDefender, pEntry->nAbsorbStatId, 0) << 8;
    if (nAbsorb > 0)
    {
        if (nAbsorb >= nValue)
        {
            nAbsorb = nValue;
        }

        pContext->pDamage->dwAbsLife += nAbsorb;
        nValue -= nAbsorb;
    }

    return nValue;
}

static int __cdecl sub_0057BF10_Absorb(Record* r,Context* c,int amount)
{
    if(r->absorbPercentStat!=-1)
    {
        int percent=STATLIST_UnitGetStatValue(c->defender,r->absorbPercentStat,0);
        if(percent>=40) percent=40;
        if(percent>0)
        {
            int absorbed=DATATBLS_ApplyRatio(amount,percent,100);
            c->damage->dwAbsLife+=absorbed;
            amount-=absorbed;
        }
        int absorbed=STATLIST_UnitGetStatValue(c->defender,r->absorbFlatStat,0)<<8;
        if(absorbed>0)
        {
            if(absorbed>=amount) absorbed=amount;
            c->damage->dwAbsLife+=absorbed;
            amount-=absorbed;
        }
    }
    return amount;
}

// 0x0057BF80
static int __stdcall SUNITDMG_ApplyResistancesAndAbsorb(int ignore,Context* c,Record* r)
{
    int* field=&FIELD(c->damage,r->damageOffset);
    int amount=*field;
    int originalAmount=amount;
    if(amount<=0) { *field=0; return 0; }
    int resistance=SUNITDMG_GetEffectiveResistance(c,r);
    if(ignore)
    {
        if(resistance>0) resistance=0;
    }
    else amount-=c->nDamageReduction[r->reductionIndex];
    if(amount>0 && resistance)
    {
        if(resistance>=100) resistance=100;
        amount=DATATBLS_ApplyRatio(amount,100-resistance,100);
    }
    DEBUG_Stub9(c->game,c->attacker,c->defender,originalAmount,resistance,c->nDamageReduction[r->reductionIndex],amount,r->name,r->flags);
    originalAmount=amount;
    if(!ignore)
    {
        amount=sub_0057BF10_Absorb(r,c,amount);
        DEBUG_ReportAbsorb(c->game,c->attacker,c->defender,originalAmount-amount,r->name);
    }
    *field=amount;
    return amount;
}

// 0x0057C060
static int __cdecl SUNITDMG_GetDamageReductionShift(Context* c)
{
    if(c->attacker && c->defender && c->attacker!=c->defender)
    {
        if(c->defender->dwUnitType==0)
        {
            if(c->attacker->dwUnitType==0 || MONSTERS_GetHirelingTypeId(c->attacker)) return 17;
            D2UnitStrc* attacker=c->attacker;
            if(sub_00451F30_HasFlags(attacker,0x80000000u) || MONSTERS_GetHirelingTypeId(attacker)) return 17;
        }
        else
        {
            if(MONSTERS_GetHirelingTypeId(c->defender) && MONSTERS_GetHirelingTypeId(c->attacker)) return 25;
            if(MONSTERS_GetHirelingTypeId(c->attacker) && MONSTERS_IsBoss(0,c->defender))
            {
                D2DifficultyLevelsTxt* difficulty=c->difficulty;
                if(difficulty) return difficulty->dwHireableBossDamagePercent;
                return 100;
            }
            if(MONSTERS_IsPrimeEvil(c->attacker))
            {
                D2UnitStrc* defender=c->defender;
                if(sub_00451F30_HasFlags(defender,0x80000000u)) return MONSTERS_GetHirelingTypeId(defender) ? 200 : 400;
            }
        }
    }
    return 100;
}

// 0x0057C140
static void __cdecl SUNITDMG_ApplyFreezeDurationModifiers(Context* c)
{
    if(c->damage->dwColdLen>0 || c->damage->dwFrzLen>0)
    {
        if(STATLIST_UnitGetItemStatOrSkillStatValue(c->defender,153,0))
        {
            c->damage->dwColdLen=0;
            c->damage->dwFrzLen=0;
        }
        else if(STATLIST_UnitGetItemStatOrSkillStatValue(c->defender,118,0))
        {
            c->damage->dwColdLen/=2;
            c->damage->dwFrzLen/=2;
        }
    }
    if(c->damage->dwPoisLen>0 && STATES_CheckState(c->defender,133)) c->damage->dwPoisLen=0;
    if(c->damage->dwBurnLen>0 && STATES_CheckState(c->defender,131)) c->damage->dwBurnLen=0;
}

// 0x0057C1E0
void __fastcall SUNITDMG_CalculateTotalDamage(D2GameStrc* game,D2UnitStrc* attacker,D2UnitStrc* defender,D2DamageStrc* damage)
{
    Context c;
    c.game=game;
    c.difficulty=DATATBLS_GetDifficultyLevelsTxtRecord(game->nDifficulty);
    c.attacker=attacker;
    c.defender=defender;
    c.damage=damage;
    c.attackerFlag=attacker && attacker->dwUnitType==1 && !MONSTERS_GetHirelingTypeId(attacker);
    c.defenderFlag=defender && defender->dwUnitType==1 && !MONSTERS_GetHirelingTypeId(defender);
    c.nDamageReduction[0]=0;
    int reduction=STATLIST_UnitGetStatValue(defender,34,0)<<8;
    if(reduction>0 && damage->dwPiercePct>0) reduction=DATATBLS_ApplyRatio(reduction,damage->dwPiercePct,1024);
    c.nDamageReduction[1]=reduction;
    reduction=STATLIST_UnitGetStatValue(defender,35,0)<<8;
    if(reduction>0 && damage->dwPiercePct>0) reduction=DATATBLS_ApplyRatio(reduction,damage->dwPiercePct,1024);
    c.nDamageReduction[2]=reduction;
    int scale=SUNITDMG_GetDamageReductionShift(&c);
    if(scale!=100)
    {
        Record* r=gVar_00732980_Records;
        int remaining=12;
        do
        {
            if(r->scales)
            {
                int* field=&FIELD(damage,r->damageOffset);
                if(*field>0) *field=DATATBLS_ApplyRatio(*field,scale,100);
            }
            ++r;
        } while(--remaining);
    }
    SUNITEVENT_Trigger(game,11,defender,attacker,damage);
    SUNITDMG_ApplyFreezeDurationModifiers(&c);
    int ignore=0;
    if(defender && defender->dwUnitType==1)
    {
        int classB=MONSTERS_IsUndead(defender);
        int classA=MONSTERS_IsDemon(defender);
        if(classB && (damage->dwHitFlags&256)) ignore=1;
        if(classA && (damage->dwHitFlags&512)) ignore=1;
        if(!classB && !classA && (damage->dwHitFlags&1024)) ignore=1;
    }
    else if(damage->dwHitFlags&1024) ignore=1;
    Record* r=gVar_00732980_Records;
    for(int i=0;i<12;++i,++r)
    {
        if(r->requiresAttackerFlag && !c.attackerFlag) break;
        SUNITDMG_ApplyResistancesAndAbsorb(ignore,&c,r);
    }
    damage->dwDmgTotal=damage->dwPhysDamage+(damage->dwPoisDamage+damage->dwColdDamage+damage->dwMagDamage+damage->dwLtngDamage+damage->dwFireDamage);
    if(c.attackerFlag) damage->dwDmgTotal+=damage->dwLifeLeech;
}

static inline D2MonStatsTxt* MONSTERS_GetMonStatsTxtRecordFromUnitInline(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData)
    {
        return (D2MonStatsTxt*)pUnit->pMonsterData->pMonstatsTxt;
    }

    return 0;
}

// 0x0057C3E0
int __fastcall SUNITDMG_GetMonsterDrain(D2UnitStrc* pUnit, int nUnused, D2GameStrc* pGame)
{
    const int nUnitType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nUnitType != UNIT_MONSTER)
    {
        return 100;
    }

    D2MonStatsTxt* pMonStatsTxtRecord = MONSTERS_GetMonStatsTxtRecordFromUnitInline(pUnit);
    if (!pMonStatsTxtRecord)
    {
        return 0;
    }

    return pMonStatsTxtRecord->nDrain[pGame->nDifficulty];
}

static inline D2MonStatsTxt* SUNITDMG_GetMonStatsTxtRecordFromUnit(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData)
    {
        return (D2MonStatsTxt*)pUnit->pMonsterData->pMonstatsTxt;
    }

    return 0;
}

static __forceinline int SUNITDMG_GetConvertedUnitType(D2UnitStrc* pAttacker)
{
    const int nTypeValue = !pAttacker ? 6 : pAttacker->dwUnitType;
    int nUnitType = nTypeValue;
    const int nClassValue = !pAttacker ? -1 : pAttacker->dwClassId;
    int nClassId = nClassValue;
    const int nModeValue = !pAttacker ? 0 : pAttacker->dwAnimMode;
    int nAnimMode = nModeValue;
    D2COMMON_11013_ConvertMode(pAttacker, &nUnitType, &nClassId, &nAnimMode, ".\\UNIT\\SUnitDmg.cpp", 0x64C);
    return nUnitType;
}

// 0x0057C420
static void __stdcall SUNITDMG_ApplyLeech(D2UnitStrc* pDefender, D2UnitStrc* pAttacker, D2GameStrc* pGame, D2DamageStrc* pDamage)
{
    if (!pDamage->dwLifeLeech && !pDamage->dwManaLeech)
    {
        return;
    }

    int nDrain;
    const int nDefenderType = pDefender ? pDefender->dwUnitType : UNIT_INVALID;
    if (nDefenderType != 1)
    {
        nDrain = 100;
    }
    else
    {
        D2MonStatsTxt* pMonStatsTxtRecord = SUNITDMG_GetMonStatsTxtRecordFromUnit(pDefender);
        if (!pMonStatsTxtRecord)
        {
            return;
        }

        nDrain = pMonStatsTxtRecord->nDrain[pGame->nDifficulty];
        if (nDrain <= 0)
        {
            return;
        }
    }

    pDamage->dwLifeLeech *= 64;
    pDamage->dwManaLeech *= 64;

    if (pAttacker && pAttacker->dwUnitType == UNIT_PLAYER)
    {
        D2GameStrc* pAttackerGame = SUNIT_GetGameFromUnit(pAttacker);
        D2DifficultyLevelsTxt* pDifficultyLevelsTxtRecord = DATATBLS_GetDifficultyLevelsTxtRecord(pAttackerGame->nDifficulty);
        if (pDifficultyLevelsTxtRecord->dwLifeStealDiv)
        {
            pDamage->dwLifeLeech /= pDifficultyLevelsTxtRecord->dwLifeStealDiv;
        }

        if (pDifficultyLevelsTxtRecord->dwManaStealDiv)
        {
            pDamage->dwManaLeech /= pDifficultyLevelsTxtRecord->dwManaStealDiv;
        }
    }
    else if (!pAttacker || pAttacker->dwUnitType != UNIT_MONSTER || !MONSTERS_GetHirelingTypeId(pAttacker))
    {
        if (SUNITDMG_GetConvertedUnitType(pAttacker))
        {
            const int nMana = STATLIST_UnitGetStatValue(pDefender, STAT_MANA, 0);
            const int nStamina = STATLIST_UnitGetStatValue(pDefender, STAT_STAMINA, 0);
            pDamage->dwLifeLeech /= 64;
            pDamage->dwManaLeech /= 64;
            int nTotalLeech = 0;
            nTotalLeech += ((pDamage->dwLifeLeech < pDamage->dwPhysDamage) ? pDamage->dwLifeLeech : pDamage->dwPhysDamage);
            nTotalLeech += ((pDamage->dwManaLeech < nMana) ? pDamage->dwManaLeech : nMana);
            nTotalLeech += ((pDamage->dwStamLeech < nStamina) ? pDamage->dwStamLeech : nStamina);
            if (nTotalLeech)
            {
                if (nDrain != 100)
                {
                    nTotalLeech = DATATBLS_ApplyRatio(nTotalLeech, nDrain, 100);
                }

                const int nMaxHp = STATLIST_GetMaxLifeFromUnit(pAttacker);
                const int nHp = STATLIST_UnitGetStatValue(pAttacker, STAT_HITPOINTS, 0);
                nTotalLeech = (nTotalLeech < nMaxHp - nHp) ? nTotalLeech : nMaxHp - nHp;
                if (nTotalLeech > 0)
                {
                    STATLIST_AddUnitStat(pAttacker, STAT_HITPOINTS, nTotalLeech, 0);
                    UNITS_SetOverlay(pAttacker, 0x97, 0);
                }
            }
            return;
        }
    }

    int bManaLeeched = 0;
    const int nPhysDamage = pDamage->dwPhysDamage;
    if (nPhysDamage <= 0)
    {
        return;
    }

    if (pDamage->dwManaLeech)
    {
        int nLeechedMana = DATATBLS_ApplyRatio(nPhysDamage, pDamage->dwManaLeech, 100);
        if (nDrain != 100)
        {
            nLeechedMana = DATATBLS_ApplyRatio(nLeechedMana, nDrain, 100);
        }

        SUNITDMG_AddLeechedMana(pAttacker, nLeechedMana / 64);
        bManaLeeched = 1;
    }

    if (pDamage->dwLifeLeech)
    {
        int nLeechedHp = DATATBLS_ApplyRatio(nPhysDamage, pDamage->dwLifeLeech, 100);
        if (nDrain != 100)
        {
            nLeechedHp = DATATBLS_ApplyRatio(nLeechedHp, nDrain, 100);
        }

        SUNITDMG_AddLeechedLife(pAttacker, nLeechedHp / 64);
        if (bManaLeeched)
        {
            if (!SEED_RollLimitedRandomNumber(&pAttacker->pSeed, 2))
            {
                UNITS_SetOverlay(pAttacker, 0x97, 0);
            }
            else
            {
                UNITS_SetOverlay(pAttacker, 0x98, 0);
            }
        }
        else
        {
            UNITS_SetOverlay(pAttacker, 0x97, 0);
        }
    }
    else if (bManaLeeched)
    {
        UNITS_SetOverlay(pAttacker, 0x98, 0);
    }
}

// 0x0057C6C0
void __fastcall SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage)
{
    if (!SUNIT_AreUnitsHostile(pGame, pAttacker, pDefender) && !(pDamage->dwHitFlags & 0x1000))
    {
        pDamage->wResultFlags &= (unsigned short)~(1 | 2);
        return;
    }

    if (!UNITS_GetRoom(pDefender))
    {
        pDamage->wResultFlags &= (unsigned short)~(1 | 2);
        return;
    }

    if (DUNGEON_IsRoomInTown(UNITS_GetRoom(pDefender)))
    {
        if (!pAttacker || pAttacker->dwUnitType != UNIT_MONSTER)
        {
            pDamage->wResultFlags &= (unsigned short)~2;
            return;
        }

        D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(pAttacker->dwClassId);
        if (!pMonStatsTxtRecord || !(pMonStatsTxtRecord->nMonStatsFlags[1] & gdwBitMasks[2]))
        {
            pDamage->wResultFlags &= (unsigned short)~2;
            return;
        }
    }

    int nAttackerUnitType;
    if (!pAttacker)
    {
        nAttackerUnitType = 6;
    }
    else
    {
        nAttackerUnitType = pAttacker->dwUnitType;
    }

    int nDefenderUnitType;
    if (!pDefender)
    {
        nDefenderUnitType = 6;
    }
    else
    {
        nDefenderUnitType = pDefender->dwUnitType;
        if (nDefenderUnitType == 1 && !MONSTERUNIQUE_CheckMonStatsFlag(pDefender->dwClassId, 15))
        {
            return;
        }
    }

    if (SUNIT_IsDead(pDefender))
    {
        return;
    }

    UNITS_StoreLastAttacker(pDefender, pAttacker);

    if (bMissile)
    {
        SUNITDMG_CalculateTotalDamage(pGame, pAttacker, pDefender, pDamage);
    }

    if (!(pDamage->wResultFlags & 0x20) && pDamage->wResultFlags & 1)
    {
        if (bMissile)
        {
            if (pDamage->dwHitFlags & 0x20)
            {
                if (!(pDamage->dwHitFlags & 0x80))
                {
                    SUNITEVENT_Trigger(pGame, 6, pAttacker, pDefender, pDamage);
                }
                SUNITEVENT_Trigger(pGame, 2, pDefender, pAttacker, pDamage);
            }
        }
        else
        {
            SUNITEVENT_Trigger(pGame, 5, pAttacker, pDefender, pDamage);
            SUNITEVENT_Trigger(pGame, 1, pDefender, pAttacker, pDamage);
        }
    }

    const int nPhysDamage = pDamage->dwPhysDamage;
    pDamage->dwPhysDamage = (nPhysDamage < STATLIST_UnitGetStatValue(pDefender, STAT_HITPOINTS, 0)) ? nPhysDamage : STATLIST_UnitGetStatValue(pDefender, STAT_HITPOINTS, 0);

    SUNITDMG_ApplyLeech(pDefender, pAttacker, pGame, pDamage);

    if (nAttackerUnitType == 1 && pDamage->wResultFlags & 1)
    {
        MONSTERUNIQUE_ExecuteUModSuccessfulHitCallbacks(pGame, pAttacker);
    }

    SUNITDMG_AddLeechedLife(pDefender, pDamage->dwAbsLife);

    SUNITDMG_DrainLife(pDefender, pDamage->dwDmgTotal);

    SUNITDMG_DrainMana(pDefender, pDamage->dwManaLeech);
    SUNITDMG_DrainStamina(pDefender, pDamage->dwStamLeech);
    SUNITDMG_ApplyStun(pAttacker, pDamage->dwStunLen, pDefender);
    SUNITDMG_ApplyColdState(pAttacker, pDamage->dwColdLen, pDefender);
    SUNITDMG_ApplyFreezeState(pAttacker, pDamage->dwFrzLen, pDefender);
    SUNITDMG_ApplyPoisonDamage(pAttacker, pDefender, pDamage->dwPoisDamage, pDamage->dwPoisLen);
    SUNITDMG_ApplyBurnDamage(pAttacker, pDefender, pDamage->dwBurnDamage, pDamage->dwBurnLen);

    if (STATLIST_UnitGetStatValue(pDefender, STAT_HITPOINTS, 0) > 0)
    {
        pDamage->wResultFlags &= (unsigned short)~2;
        if (pDamage->dwDmgTotal && nDefenderUnitType == 1)
        {
            if (STATLIST_UnitGetStatValue(pDefender, STAT_HPREGEN, 0))
            {
                D2GAME_EVENTS_Delete(pGame, pDefender, 3, 0);
                EVENT_SetEvent(pGame, pDefender, 3, pGame->dwGameFrame + 1, 0, 0);
            }
            SKILLS_RemoveStatesOnHit(pDefender);
        }
    }
    else
    {
        pDamage->wResultFlags |= 2;
    }

    if (!(pDamage->wResultFlags & 0x20) && pDamage->wResultFlags & 2)
    {
        SUNITEVENT_Trigger(pGame, 10, pDefender, pAttacker, pDamage);
        SUNITEVENT_Trigger(pGame, 9, pAttacker, pDefender, pDamage);
    }
}

// 0x0057C980
void __fastcall SUNITDMG_FreeAttackerCombatList(D2GameStrc* pGame, D2UnitStrc* pAttacker)
{
    D2CombatStrc* pCombat = pAttacker->pCombat;
    if (pCombat)
    {
        D2CombatStrc* pPrevious = 0;
        do
        {
            D2CombatStrc* pNext = pCombat->pNext;

            if (pCombat->dwAttackerType == pAttacker->dwUnitType && pCombat->dwAttackerId == pAttacker->dwUnitId)
            {
                if (!pPrevious)
                {
                    pAttacker->pCombat = pNext;
                }
                else
                {
                    pPrevious->pNext = pNext;
                }

                FOG_FreePool(pGame->pMemoryPool, pCombat, ".\\UNIT\\SUnitDmg.cpp", 1897, 0);
            }
            else
            {
                pPrevious = pCombat;
            }

            pCombat = pNext;
        }
        while (pCombat);
    }
}

// 0x0057C9F0
void __fastcall SUNITDMG_FreeAttackerDefenderCombatList(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    if (!pAttacker || !pDefender)
    {
        return;
    }

    D2CombatStrc* pCombat = pAttacker->pCombat;
    if (pCombat)
    {
        D2CombatStrc* pPrevious = 0;
        do
        {
            D2CombatStrc* pNext = pCombat->pNext;

            if (pCombat->dwAttackerType == pAttacker->dwUnitType && pCombat->dwAttackerId == pAttacker->dwUnitId && pCombat->dwDefenderType == pDefender->dwUnitType && pCombat->dwDefenderId == pDefender->dwUnitId)
            {
                if (!pPrevious)
                {
                    pAttacker->pCombat = pNext;
                }
                else
                {
                    pPrevious->pNext = pNext;
                }

                FOG_FreePool(pGame->pMemoryPool, pCombat, ".\\UNIT\\SUnitDmg.cpp", 1951, 0);
            }
            else
            {
                pPrevious = pCombat;
            }

            pCombat = pNext;
        }
        while (pCombat);
    }
}

// 0x0057CA80
static void __stdcall SUNITDMG_AddCombatRecord(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage)
{
    if (pDefender && pDefender->dwUnitType == UNIT_OBJECT && (pDefender->dwClassId == 7 || pDefender->dwClassId == 11))
    {
        return;
    }

    if (pDefender->dwUnitType != UNIT_MONSTER && pDefender->dwUnitType != UNIT_PLAYER)
    {
        return;
    }

    D2CombatStrc* pCombat = (D2CombatStrc*)FOG_AllocPool(pGame->pMemoryPool, sizeof(D2CombatStrc), ".\\UNIT\\SUnitDmg.cpp", 1995, 0);
    pCombat->pGame = pGame;
    pCombat->dwAttackerType = pAttacker->dwUnitType;
    pCombat->dwAttackerId = pAttacker->dwUnitId;
    pCombat->dwDefenderType = pDefender->dwUnitType;
    pCombat->dwDefenderId = pDefender->dwUnitId;
    memcpy(&pCombat->tDamage, pDamage, sizeof(pCombat->tDamage));
    pCombat->pNext = pAttacker->pCombat;
    pAttacker->pCombat = pCombat;
}


// 0x0057CB00
static int __stdcall SUNITDMG_ShouldSkipHitRecovery(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nHitClass)
{
    if (STATES_CheckState(pUnit, STATE_FREEZE))
    {
        return 1;
    }

    if (pDamage->dwPoisDamage && pDamage->dwPoisDamage == pDamage->dwDmgTotal)
    {
        return 1;
    }

    if (pDamage->dwDmgTotal < 0x100)
    {
        return 1;
    }

    int nMaxLife = STATLIST_GetMaxLifeFromUnit(pUnit);
    int nDivisor;
    switch (nHitClass)
    {
    case 2:
        nDivisor = 8;
        break;

    case 6:
        nDivisor = 8;
        break;

    case 10:
        nDivisor = 8;
        break;

    case 11:
        nDivisor = 8;
        break;

    case 4:
        nDivisor = 0x20;
        break;

    case 8:
        nDivisor = 0x20;
        break;

    case 5:
        nDivisor = 0x40;
        break;

    case 1:
        nDivisor = 0x10;
        break;

    case 3:
        nDivisor = 0x10;
        break;

    case 7:
        nDivisor = 0x10;
        break;

    case 9:
        nDivisor = 0x10;
        break;

    case 12:
        nDivisor = 0x10;
        break;

    default:
        nDivisor = 0x10;
        break;
    }

    if (pDamage->dwDmgTotal < nMaxLife / nDivisor)
    {
        return 1;
    }

    if (pDamage->dwDmgTotal < nMaxLife / (nDivisor / 2) && !SEED_RollMasked(&pUnit->pSeed, 2))
    {
        return 1;
    }

    if (pDamage->dwDmgTotal < nMaxLife / (nDivisor / 4) && !SEED_RollMasked(&pUnit->pSeed, 4))
    {
        return 1;
    }

    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER && !MONSTERUNIQUE_TestMonModeFlag(pUnit->dwClassId, 3))
    {
        return 1;
    }

    return 0;
}

static inline int UNIT_GetType(D2UnitStrc* pUnit)
{
 return !pUnit ? 6 : pUnit->dwUnitType;
}

// 0x0057CC30
static void __stdcall SUNITDMG_OpenBarricadeObject(D2UnitStrc* pDefender, int nObjectId)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pDefender);
    if (!pRoom)
    {
        return;
    }

    D2UnitStrc* pNext;
    for (D2UnitStrc* pUnit = pRoom->pUnitFirst; pUnit; pUnit = pNext)
    {
        pNext = pUnit->ptRoomNext;
        if (pUnit->dwUnitType == UNIT_OBJECT && pUnit->dwClassId == nObjectId)
        {
            D2CoordStrc tCoords;
            UNITS_GetCoords(pUnit, &tCoords);
            D2CoordStrc tDefenderCoords;
            UNITS_GetCoords(pDefender, &tDefenderCoords);

            if (tCoords.nX == tDefenderCoords.nX && tCoords.nY == tDefenderCoords.nY)
            {
                UNITS_ChangeAnimMode(pUnit, OBJMODE_OPENED);
                UNITS_FreeCollisionPath(pUnit);
                return;
            }
        }
    }
}

static inline unsigned int sub_I18_UnitIsRevived(D2UnitStrc* pUnit)
{
    if (pUnit)
        return pUnit->dwFlags >> 31;
    return 0;
}

// 0x0057CCB0
void __fastcall SUNITDMG_KillMonster(D2GameStrc* pGame, D2UnitStrc* pDefender, D2UnitStrc* pAttacker, int bPetKill)
{
    unsigned int nUnitType = UNIT_INVALID;
    if (pDefender)
    {
        nUnitType = pDefender->dwUnitType;
    }

    switch (nUnitType)
    {
    case UNIT_PLAYER:
    {
        if (!pDefender || pDefender->dwAnimMode == PLRMODE_DEATH || pDefender->dwAnimMode == PLRMODE_DEAD)
        {
            return;
        }
        break;
    }
    case UNIT_MONSTER:
    {
        if (!pDefender || pDefender->dwAnimMode == MONMODE_DEATH || pDefender->dwAnimMode == MONMODE_DEAD)
        {
            return;
        }

        if (!MONSTERUNIQUE_CheckMonStatsFlag(pDefender->dwClassId, MONSTATSFLAGINDEX_KILLABLE))
        {
            return;
        }

        D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pDefender);
        if (bPetKill && pOwner && pOwner->dwUnitType == UNIT_PLAYER)
        {
            PLAYERPETS_HandlePetDeath(pGame, pOwner, pDefender);
        }
        break;
    }
    default:
        return;
    }

    if (pAttacker)
    {
        MONSTERMODE_DistributeExperienceIfEligible(pAttacker, pDefender, pGame);
        ARENA_ProcessKillEvent(pGame, pAttacker, pDefender);

        const unsigned int nMonsterId = pDefender->dwClassId;
        if (nMonsterId < sgptDataTables->nMonStatsTxtRecordCount && pAttacker->dwUnitType == UNIT_PLAYER)
        {
            sub_0066A220_Stub(pAttacker, nMonsterId);
        }
    }

    if (pDefender->dwUnitType == UNIT_MONSTER)
    {
        D2ModeChangeStrc modeChange;
        MONSTERMODE_GetModeChangeInfo(pDefender, MONMODE_DEATH, &modeChange);

        if (pAttacker)
        {
            modeChange.nDirection = UNITS_GetDirectionToCoords(pDefender, CLIENTS_GetUnitX(pAttacker), CLIENTS_GetUnitY(pAttacker));
        }
        else
        {
            modeChange.nDirection = PATH_GetDirection(pDefender->pDynamicPath);
        }

        modeChange.pTargetUnit = pAttacker;
        D2GAME_ModeChange(pGame, &modeChange, 1);

        if (!sub_I18_UnitIsRevived(pDefender))
        {
            QUESTS_ParseKill(pGame, pDefender, pAttacker);
        }

        const int nClassId = pDefender->dwClassId;
        if (MONSTERREGION_CheckMonStats2Flag(nClassId, MONSTATS2FLAGINDEX_OBJCOL))
        {
            if (nClassId == MONSTER_BARRICADEDOOR1)
            {
                SUNITDMG_OpenBarricadeObject(pDefender, 571);
                return;
            }

            if (nClassId == MONSTER_BARRICADEDOOR2)
            {
                SUNITDMG_OpenBarricadeObject(pDefender, 572);
            }
        }
    }
}

// 0x0057CE30
static unsigned int SUNITDMG_GetHitClass(D2DamageStrc* pDamage, unsigned int nBaseHitClass)
{
    unsigned int nHitClass = 0;
    int nIndex = gnHitClassCounter % 0x04;
    ++gnHitClassCounter;

    const int nEnd = nIndex + 0x04;

    while (nIndex < nEnd)
    {
        if (*(int*)((char*)pDamage + gaDamageHitClassMapping[nIndex].nDamageStrcOffset) > 0)
        {
            nHitClass = gaDamageHitClassMapping[nIndex].nHitClass;
            break;
        }

        ++nIndex;
    }

    if (!nHitClass)
    {
        if (pDamage->wResultFlags & 0x2000)
        {
            nHitClass = 0x10;
        }
    }

    if (!nBaseHitClass)
    {
        nBaseHitClass = 0x0D;
    }

    return nBaseHitClass | nHitClass;
}

// 0x0057CEA0
static inline void SUNITDMG_ApplyHitClass(D2DamageStrc* pDamage, D2UnitStrc* pAttacker)
{
    if (!pDamage->nHitClassActiveSet && !(pDamage->dwHitClass & 0xF))
    {
        pDamage->dwHitClass |= UNITS_GetHitClass(pAttacker);
    }
}

// 0x0057CEC0
static inline void SUNITDMG_SetHitClassIfUnset(D2DamageStrc* pDamage)
{
    if (!pDamage->nHitClassActiveSet && !(pDamage->dwHitClass & 0xF0))
    {
        pDamage->dwHitClass = SUNITDMG_GetHitClass(pDamage, pDamage->dwHitClass);
    }
}

// calling-convention shim (not game code)
int __fastcall sub_0057BF10_Shim(D2DamageContextStrc* pContext, D2ResistTableEntryStrc* pEntry, int nValue)
{
    return SUNITDMG_AbsorbDamage(pContext, pEntry, nValue);
}

// 0x0057CEE0
void __fastcall SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pUnit, D2DamageStrc* pDamage)
{
    if (UNITS_GetRoom(pUnit) && DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit)))
    {
        if (!pAttacker || pAttacker->dwUnitType != UNIT_MONSTER)
        {
            return;
        }

        D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(pAttacker->dwClassId);
        if (!pMonStatsTxtRecord || !(pMonStatsTxtRecord->nMonStatsFlags[0x0A >> 3] & gdwBitMasks[0x0A & 7]))
        {
            return;
        }
    }

    if (pDamage->wResultFlags & 1)
    {
        SUNITDMG_SetHitClassIfUnset(pDamage);
        pUnit->dwLastHitClass = pDamage->dwHitClass;
    }

    if (STATES_CheckState(pUnit, STATE_UNINTERRUPTABLE))
    {
        if (pDamage->wResultFlags & 0x02)
        {
            STATES_ToggleState(pUnit, 0x5C, 1);
        }
        return;
    }

    int nType = 0x06;
    if (pUnit)
    {
        nType = pUnit->dwUnitType;
    }

    switch (nType)
    {
    case 0:
    {
        if (pDamage->wResultFlags & 0x80)
        {
            D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, STATE_DODGE);
            if (pStatList)
            {
                D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromUnitAndId(pUnit, STATLIST_GetStatValue(pStatList, STAT_MODIFIERLIST_SKILL, 0));
                if (pSkill)
                {
                    SKILLS_SetFlags(pSkill, SKILLS_GetFlags(pSkill) | 0x04);
                    StartModeID(pGame, pUnit, pSkill, 0x0D, UNIT_GetType(pAttacker), !pAttacker ? -1 : pAttacker->dwUnitId, 0);
                }
            }
            return;
        }
        else if (pDamage->wResultFlags & 0x100)
        {
            D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, STATE_AVOID);
            if (pStatList)
            {
                D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromUnitAndId(pUnit, STATLIST_GetStatValue(pStatList, STAT_MODIFIERLIST_SKILL, 0));
                if (pSkill)
                {
                    SKILLS_SetFlags(pSkill, SKILLS_GetFlags(pSkill) | 0x04);
                    StartModeID(pGame, pUnit, pSkill, 0x0D, UNIT_GetType(pAttacker), !pAttacker ? -1 : pAttacker->dwUnitId, 0);
                }
            }
            return;
        }
        else if (pDamage->wResultFlags & 0x200)
        {
            D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, STATE_EVADE);
            if (pStatList)
            {
                const int nSkillId = STATLIST_GetStatValue(pStatList, STAT_MODIFIERLIST_SKILL, 0);

                if (SKILLS_GetHighestLevelSkillFromUnitAndId(pUnit, nSkillId))
                {
                    D2SkillsTxt* pSkillsTxtRecord = SCMD_GetSkillsTxtRecord(nSkillId);
                    if (pSkillsTxtRecord && pSkillsTxtRecord->wStSound > 0)
                    {
                        SUNIT_AttachSound(pUnit, 0x0C, pUnit);
                    }
                }
            }
            return;
        }
        else if (pDamage->wResultFlags & (0x10 | 0x8000))
        {
            if (pDamage->wResultFlags & 0x4000)
            {
                return;
            }

            const int nLastBlockFrame = STATLIST_UnitGetStatValue(pUnit, STAT_LASTBLOCKFRAME, 0);
            const int nBlockRate = STATLIST_UnitGetStatValue(pUnit, STAT_ITEM_FASTERBLOCKRATE, 0);
            if ((int)(pGame->dwGameFrame - nLastBlockFrame) > nBlockRate / 0x08 + 0x0F)
            {
                PLRMODE_ChangeModeToCoords(pGame, pUnit, 0, 0x09, 0, 0, 0);
                STATLIST_SetUnitStat(pUnit, STAT_LASTBLOCKFRAME, pGame->dwGameFrame, 0);
            }
            return;
        }
        else if (pDamage->wResultFlags & 0x02)
        {
            if (pUnit && pUnit->dwAnimMode != 0 && pUnit->dwAnimMode != 0x11)
            {
                StartModeID(pGame, pUnit, 0, 0, UNIT_GetType(pAttacker), !pAttacker ? -1 : pAttacker->dwUnitId, 0);
            }
            return;
        }
        else if (pDamage->wResultFlags & 0x08)
        {
            StartModeID(pGame, pUnit, 0, 0x13, UNIT_GetType(pAttacker), !pAttacker ? -1 : pAttacker->dwUnitId, 0);
            return;
        }
        else
        {
            if (pDamage->wResultFlags & 0x04)
            {
                if (STATLIST_GetStatListFromUnitAndState(pUnit, STATE_STUNNED) || !SUNITDMG_ShouldSkipHitRecovery(pUnit, pDamage, pDamage->dwHitClass))
                {
                    PLRMODE_ChangeModeToCoords(pGame, pUnit, 0, 0x04, pDamage->dwDmgTotal, 0, 0);
                    return;
                }
            }
            else
            {
                if (!(pDamage->wResultFlags & 0x4000))
                {
                    return;
                }
            }

            UNITROOM_RefreshUnit(pUnit);
            if (pUnit)
            {
                pUnit->dwFlags |= 0x8000;
            }
            return;
        }
    }
    case 1:
    {
        if (!pUnit || pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 0x0C)
        {
            return;
        }

        const unsigned short wResultFlags = pDamage->wResultFlags;
        if (wResultFlags & 0x08)
        {
            if (!MONSTERUNIQUE_TestMonModeFlag(pUnit->dwClassId, 0x0D))
            {
                pDamage->wResultFlags = wResultFlags & (unsigned short)(~0x08) | 0x04;
            }
        }

        MONSTERMODE_AddSandLeaperKnockback(pGame, pAttacker, pUnit, pDamage);

        if (pDamage->wResultFlags & 0x02)
        {
            SUNITDMG_KillMonster(pGame, pUnit, pAttacker, 1);
            return;
        }

        D2ModeChangeStrc modeChange;
        if (pDamage->wResultFlags & 0x08)
        {
            MONSTERMODE_GetModeChangeInfo(pUnit, 0x0D, &modeChange);
            modeChange.pTargetUnit = pAttacker;
            D2GAME_ModeChange(pGame, &modeChange, 1);
            return;
        }

        if (pDamage->wResultFlags & 0x10)
        {
            if (pDamage->wResultFlags & 0x4000) goto Blocked;
            if (pUnit->dwClassId == 0xF3) goto Blocked;
            if (pUnit->dwClassId == 0x14D) goto Blocked;
            if (pUnit->dwClassId == 0x2C1) goto Blocked;
            if (!MONSTERUNIQUE_TestMonModeFlag(pUnit->dwClassId, 6))
            {
            Blocked:
                MONSTER_SetAiState(pUnit, 0x13);
                return;
            }
            MONSTERMODE_GetModeChangeInfo(pUnit, 6, &modeChange);
            D2GAME_ModeChange(pGame, &modeChange, 1);
            return;
        }

        if (pDamage->wResultFlags & 0x04)
        {
            if (STATLIST_GetStatListFromUnitAndState(pUnit, STATE_STUNNED) || !SUNITDMG_ShouldSkipHitRecovery(pUnit, pDamage, pDamage->dwHitClass))
            {
                MONSTERMODE_GetModeChangeInfo(pUnit, 0x03, &modeChange);
                D2GAME_ModeChange(pGame, &modeChange, 1);
                MONSTERUNIQUE_ExecuteUModDamagedCallbacks(pGame, pUnit);
                return;
            }

            UNITROOM_RefreshUnit(pUnit);
            pUnit->dwFlags |= 0x8000;
            MONSTER_SetAiState(pUnit, 0x13);
            MONSTERUNIQUE_ExecuteUModDamagedCallbacks(pGame, pUnit);
            return;
        }

        if (pDamage->wResultFlags & 0x4000)
        {
            UNITROOM_RefreshUnit(pUnit);
            pUnit->dwFlags |= 0x8000;
            MONSTER_SetAiState(pUnit, 0x13);
            MONSTERUNIQUE_ExecuteUModDamagedCallbacks(pGame, pUnit);
            return;
        }

        if (pDamage->wResultFlags & 1 && pDamage->dwDmgTotal > 0)
        {
            const unsigned char nLastHpPct = (unsigned char)STATLIST_UnitGetStatValue(pUnit, STAT_LAST_SENT_HP_PCT, 0);
            int nHpDiff = nLastHpPct - MONSTERMODE_GetHpPercent128(pUnit);
            if (nHpDiff < 0)
            {
                nHpDiff = -nHpDiff;
            }

            if (nHpDiff > 0x04)
            {
                UNITROOM_RefreshUnit(pUnit);
                pUnit->dwFlags |= 0x8000;
            }
        }
        return;
    }
    }
}

// 0x0057D3D0
static void __stdcall SUNITDMG_DamageItems(D2UnitStrc* pAttacker, D2GameStrc* pGame, D2UnitStrc* pDefender)
{
    if (pAttacker && pAttacker->dwUnitType == UNIT_PLAYER)
    {
        D2UnitStrc* pItem = PLAYER_GetWeaponForSkill(pAttacker);
        if (pItem)
        {
            ITEMS_UpdateDurability(pGame, pAttacker, pItem);
        }
    }

    D2InventoryStrc* pInventory;
    if (pDefender && pDefender->dwUnitType == UNIT_PLAYER && (pInventory = pDefender->pInventory) != 0)
    {
        D2UnitStrc* pItems[7] = {};
        int nTotalWeight = 0;
        for (int i = 0; i < gnBodyLocWeightCount; ++i)
        {
            D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc(pInventory, gaBodyLocWeights[i].nBodyLoc);
            if (pItem && ITEMSIsA(pItem, 0x32))
            {
                pItems[i] = pItem;
                nTotalWeight += gaBodyLocWeights[i].nWeight;
            }
        }

        if (nTotalWeight > 0)
        {
            int nIndex = ITEMS_RollLimitedRandomNumber(&pDefender->pSeed, gnBodyLocWeightCount);
            int nWeight = ITEMS_RollLimitedRandomNumber(&pDefender->pSeed, nTotalWeight);
            do
            {
                if (pItems[nIndex])
                {
                    if (nWeight < gaBodyLocWeights[nIndex].nWeight)
                    {
                        ITEMS_UpdateDurability(pGame, pDefender, pItems[nIndex]);
                        break;
                    }
                    nWeight -= gaBodyLocWeights[nIndex].nWeight;
                }
                _ReadWriteBarrier();
                nIndex = (nIndex + 1) % gnBodyLocWeightCount;
            }
            while (nWeight >= 0);
        }
    }
}

static __forceinline int SUNITDMG_IsInDeathMode(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != UNIT_OBJECT)
    {
        switch (pUnit->dwUnitType)
        {
        case UNIT_PLAYER:
            if (pUnit->dwAnimMode == 0)
            {
                return 1;
            }
            break;
        case UNIT_MONSTER:
            if (pUnit->dwAnimMode == 0)
            {
                return 1;
            }
            break;
        }
    }
    return 0;
}

// 0x0057D4F0
void __fastcall SUNITDMG_DrainItemDurability(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nUnused)
{
    if (!pAttacker || !pDefender)
    {
        return;
    }

    D2CombatStrc* pCombat = pAttacker->pCombat;
    while (pCombat)
    {
        if (pCombat->dwAttackerType == GAME_GetUnitTypeOrInvalid(pAttacker) && pCombat->dwAttackerId == GAME_GetUnitGUID(pAttacker)
            && pCombat->dwDefenderType == GAME_GetUnitTypeOrInvalid(pDefender) && pCombat->dwDefenderId == GAME_GetUnitGUID(pDefender))
        {
            break;
        }
        pCombat = pCombat->pNext;
    }

    if (!pCombat)
    {
        return;
    }

    const int nUnitType = pAttacker->dwUnitType;
    D2DamageStrc tDamage = pCombat->tDamage;
    if (UNITS_IsInMeleeRange(pAttacker, pDefender, nUnitType == UNIT_MONSTER ? 3 : 1))
    {
        if (tDamage.wResultFlags & 1)
        {
            if (SUNITDMG_IsInDeathMode(pAttacker))
            {
                return;
            }

            tDamage.dwHitFlags = 0x20;
            SUNITDMG_ExecuteEvents(pGame, pAttacker, pDefender, 0, &tDamage);
            if (tDamage.nOverlay > 0)
            {
                UNITS_SetOverlay(pDefender, tDamage.nOverlay, 0);
            }

            SUNITDMG_ApplyHitClass(&tDamage, pAttacker);

            SUNITDMG_DamageItems(pAttacker, pGame, pDefender);
        }

        SUNITEVENT_Trigger(pGame, 7, pAttacker, pDefender, &tDamage);
        SUNITEVENT_Trigger(pGame, 3, pDefender, pAttacker, &tDamage);
        if (tDamage.wResultFlags & 1)
        {
            if (SUNITDMG_IsInDeathMode(pAttacker))
            {
                return;
            }

            SKILLS_ApplyThornsDamage(pGame, pAttacker, pDefender, &tDamage);
        }

        SUNITDMG_ExecuteMissileDamage(pGame, pAttacker, pDefender, &tDamage);
    }

    SUNITDMG_FreeAttackerDefenderCombatList(pGame, pAttacker, pDefender);
}

// 0x0057D690
D2DamageStrc* __fastcall SUNITDMG_GetDamageFromUnits(D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    if (!pAttacker || !pDefender)
    {
        return 0;
    }

    for (D2CombatStrc* pCombat = pAttacker->pCombat; pCombat; pCombat = pCombat->pNext)
    {
        if (pCombat->dwAttackerType == GAME_GetUnitTypeOrInvalid(pAttacker) && pCombat->dwAttackerId == GAME_GetUnitGUID(pAttacker)
            && pCombat->dwDefenderType == GAME_GetUnitTypeOrInvalid(pDefender) && pCombat->dwDefenderId == GAME_GetUnitGUID(pDefender))
        {
            return &pCombat->tDamage;
        }
    }

    return 0;
}

// 0x0057D700
unsigned short __fastcall SUNITDMG_GetCombatResultFlags(D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    if (!pDefender || !pAttacker)
    {
        return 0;
    }

    D2CombatStrc* pCombat = pAttacker->pCombat;
    if (!pCombat)
    {
        return 0;
    }

    for (; pCombat; pCombat = pCombat->pNext)
    {
        if (pCombat->dwAttackerType == pAttacker->dwUnitType && pCombat->dwAttackerId == pAttacker->dwUnitId
            && pCombat->dwDefenderType == pDefender->dwUnitType && pCombat->dwDefenderId == pDefender->dwUnitId)
        {
            return (unsigned char)pCombat->tDamage.wResultFlags;
        }
    }

    return 0;
}

static inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = (unsigned __int64)pSeed->nHighSeed + (unsigned __int64)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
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

// 0x0057D760
int __stdcall SUNITDMG_RollAndCompareValues(D2UnitStrc* pUnit, int* pFirstValue, int* pSecondValue)
{
    *pFirstValue = SEED_RollLimitedRandomNumberInline(&pUnit->pSeed, *pFirstValue);
    *pSecondValue = SEED_RollLimitedRandomNumberInline(&pUnit->pSeed, *pSecondValue);

    return *pFirstValue >= *pSecondValue;
}

// 0x0057D810
static void SUNITDMG_PreventMonsterHeal(D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    if (pAttacker && pAttacker->dwUnitType == UNIT_PLAYER && (pDefender ? pDefender->dwUnitType : UNIT_INVALID) == 1 && STATLIST_UnitGetItemStatOrSkillStatValue(pAttacker, STAT_ITEM_PREVENTHEAL, 0))
    {
        if (pDefender->dwClassId >= 704 && pDefender->dwClassId <= 709)
        {
            return;
        }

        D2CurseStrc curse = {};
        curse.pUnit = pAttacker;
        curse.pTarget = pDefender;
        curse.nSkill = 0;
        curse.nSkillLevel = 1;
        curse.nDuration = 120000;
        curse.nStat = 31;
        curse.nStatValue = 0;
        curse.nState = 52;
        SKILLS_ApplyStateEffect(&curse);
    }
}

// 0x0057D8A0
static void __stdcall SUNITDMG_ApplyTargetDefenseModifiers(int* pAttackRate, int* pDefense, D2UnitStrc* pDefender, D2UnitStrc* pAttacker)
{
    if (STATLIST_UnitGetItemStatOrSkillStatValue(pAttacker, STAT_ITEM_IGNORETARGETAC, 0) && pDefender && pDefender->dwUnitType == UNIT_MONSTER
        && !MONSTERUNIQUE_CheckMonTypeFlag(pDefender, 10) && !MONSTERS_IsBoss(0, pDefender) && !MONSTERS_GetHirelingTypeId(pDefender))
    {
        *pDefense = 0;
    }

    int nFractionalTargetAc = STATLIST_UnitGetItemStatOrSkillStatValue(pAttacker, STAT_ITEM_FRACTIONALTARGETAC, 0);
    if (nFractionalTargetAc > 0)
    {
        if (pDefender && (pDefender->dwUnitType == UNIT_PLAYER || pDefender->dwUnitType == UNIT_MONSTER
            && (MONSTERS_IsBoss(0, pDefender) || MONSTERUNIQUE_CheckMonTypeFlag(pDefender, 2) || MONSTERS_GetHirelingTypeId(pDefender))))
        {
            nFractionalTargetAc /= 2;
        }

        nFractionalTargetAc = D2MIN(D2MAX(nFractionalTargetAc, 0), 100);

        const int nDefense = *pDefense;
        *pDefense = nDefense - DATATBLS_ApplyRatio(nDefense, nFractionalTargetAc, 100);
    }

    const int nDemonToHit = STATLIST_UnitGetItemStatOrSkillStatValue(pAttacker, STAT_ITEM_DEMON_TOHIT, 0);
    if (nDemonToHit && MONSTERS_IsDemon(pDefender))
    {
        *pAttackRate += nDemonToHit;
    }

    const int nUndeadToHit = STATLIST_UnitGetItemStatOrSkillStatValue(pAttacker, STAT_ITEM_UNDEAD_TOHIT, 0);
    if (nUndeadToHit && MONSTERS_IsUndead(pDefender))
    {
        *pAttackRate += nUndeadToHit;
    }
}

static inline int I13_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : UNIT_INVALID;
}

static inline D2MonStatsTxt* I13_GetMonStatsTxtRecord(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
    {
        return DATATBLS_GetMonStatsTxtRecord(pUnit->dwClassId);
    }

    return 0;
}

// 0x0057D9B0
int __fastcall SUNITDMG_IsHitSuccessful(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, int bMissile)
{
    if (!pDefender || !pAttacker)
    {
        return 0;
    }

    const int nDefenderLevel = STATLIST_UnitGetStatValue(pDefender, STAT_LEVEL, 0);
    int nTotalDefense = UNITS_GetDefense(pDefender);
    if (bMissile)
    {
        nTotalDefense += STATLIST_UnitGetStatValue(pDefender, STAT_ARMORCLASS_VS_MISSILE, 0);
    }
    else
    {
        nTotalDefense += STATLIST_UnitGetStatValue(pDefender, STAT_ARMORCLASS_VS_HTH, 0);
    }
    const int nAttackerLevel = STATLIST_UnitGetStatValue(pAttacker, STAT_LEVEL, 0);

    int nAttackRate = 0;
    int nToHitPercent = 0;
    const int nAttackerType = I13_GetUnitType(pAttacker);
    if (nAttackerType == 0)
    {
        nAttackRate = UNITS_GetAttackRate(pAttacker);
        SUNITDMG_ApplyTargetDefenseModifiers(&nAttackRate, &nTotalDefense, pDefender, pAttacker);

        if (!bMissile)
        {
            D2UnitStrc* pWeapon = PLAYER_GetWeaponForSkill(pAttacker);
            if (pWeapon)
            {
                nToHitPercent = SKILLS_GetWeaponMasteryBonus(pAttacker, pWeapon, 0, 0);
            }
        }

        nToHitPercent += nStatValue + STATLIST_UnitGetItemStatOrSkillStatValue(pAttacker, STAT_ITEM_TOHIT_PERCENT, 0);

        {
            D2MonStatsTxt* pMonStatsTxtRecord = I13_GetMonStatsTxtRecord(pDefender);
            if (pMonStatsTxtRecord && pMonStatsTxtRecord->wMonType > 0)
            {
                const int nMonType = pMonStatsTxtRecord->wMonType;
                D2StatStrc stats[128];
                const int nStats = STATLIST_CopyStats(pAttacker, STAT_ATTACK_VS_MONTYPE, stats, 128);
                for (int i = 0; i < nStats; ++i)
                {
                    if (SUNITDMG_CheckMonType(stats[i].nLayer, nMonType))
                    {
                        nToHitPercent += stats[i].nValue;
                    }
                }
            }
        }
    }

    else
    {
        nAttackRate = STATLIST_UnitGetStatValue(pAttacker, STAT_TOHIT, 0);
        nAttackRate += nStatValue + 5 * STATLIST_UnitGetStatValue(pAttacker, STAT_DEXTERITY, 0);
        nToHitPercent = STATLIST_UnitGetItemStatOrSkillStatValue(pAttacker, STAT_ITEM_TOHIT_PERCENT, 0);
    }

    nAttackRate += DATATBLS_ApplyRatio(nAttackRate, nToHitPercent, 100);
    if (nTotalDefense < 0)
    {
        nAttackRate -= nTotalDefense;
        nTotalDefense = 0;
    }

    if (nAttackRate < 0)
    {
        nTotalDefense -= nAttackRate;
        nAttackRate = 0;
    }

    if (nTotalDefense < 0)
    {
        nTotalDefense = 0;
    }

    const int nDivisor = nAttackRate + nTotalDefense;
    int nToHitFactor = 100;
    if (nDivisor)
    {
        nToHitFactor = 100 * nAttackRate / nDivisor;
    }

    int nChanceToHit = 2 * nAttackerLevel * nToHitFactor / (nDefenderLevel + nAttackerLevel);
    nChanceToHit = D2MIN(D2MAX(nChanceToHit, 5), 95);

    D2SeedStrc* pSeed = &pAttacker->pSeed;
    const unsigned __int64 lSeed = (unsigned __int64)pSeed->nHighSeed + (unsigned __int64)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    const int nRand = (unsigned int)lSeed % 100;

    DEBUG_ReportHitChance(SUNIT_GetGameFromUnit(pAttacker), pAttacker, pDefender, nChanceToHit, nRand);
    if (nRand < nChanceToHit)
    {
        SUNITDMG_PreventMonsterHeal(pAttacker, pDefender);
        return 1;
    }

    return 0;
}

// 0x0057ED50
void __fastcall SUNITDMG_SetPlayerDataMode(D2UnitStrc* pUnit, int nValue)
{
    if (pUnit && pUnit->dwUnitType == UNIT_PLAYER && pUnit->pPlayerData)
    {
        pUnit->pPlayerData->nMode = nValue;
    }
}




static inline int GetReferenceX(D2UnitStrc* unit)
{
    switch (unit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return unit->pStaticPath->nXPos;
    }
    return unit->pDynamicPath ? PATH_GetXPosition(unit->pDynamicPath) : 0;
}

static inline int GetReferenceY(D2UnitStrc* unit)
{
    switch (unit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return unit->pStaticPath->nYPos;
    }
    return unit->pDynamicPath ? PATH_GetYPosition(unit->pDynamicPath) : 0;
}


// 0x0057DBF0
void __fastcall SUNITDMG_AllocCombat(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam)
{
    if (!pAttacker || !pDefender)
    {
        return;
    }

    const unsigned int nAttackerType = pAttacker->dwUnitType;
    if (!(pDamage->wResultFlags & 0x8380) && pDamage->wResultFlags & DAMAGERESULTFLAG_SUCCESSFULHIT)
    {
        if (!(pDamage->dwHitFlags & DAMAGEHITFLAG_2))
        {
            SUNITDMG_FillDamageValues(pGame, pAttacker, pDefender, pDamage, 0, nSrcDam);
        }

        SUNITDMG_CalculateTotalDamage(pGame, pAttacker, pDefender, pDamage);

        int nTotalDamage = pDamage->dwPhysDamage + pDamage->dwFireDamage + pDamage->dwLtngDamage + pDamage->dwMagDamage + pDamage->dwColdDamage + pDamage->dwPoisDamage;
        if (nAttackerType == UNIT_MONSTER)
        {
            nTotalDamage += pDamage->dwLifeLeech;
        }

        const int nHitpoints = STATLIST_UnitGetStatValue(pDefender, STAT_HITPOINTS, 0);
        if ((nTotalDamage & ~0xFF) > (nHitpoints & ~0xFF))
        {
            pDamage->wResultFlags |= DAMAGERESULTFLAG_WILLDIE;
        }
    }

    SUNITDMG_AddCombatRecord(pGame, pAttacker, pDefender, pDamage);
}

// 0x0057DCA0
static int SUNITDMG_GetWieldedTypeStatMax(D2UnitStrc* pUnit)
{
    int i;
    if (!pUnit)
    {
        return 0;
    }

    D2InventoryStrc* pInventory = pUnit->pInventory;
    D2UnitStrc* pRightItem = 0;
    D2UnitStrc* pLeftItem = 0;
    if (pInventory)
    {
        pRightItem = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
        pLeftItem = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
    }

    D2StatStrc aStats[0x20];
    const int nCount = STATLIST_CopyStats(pUnit, STAT_PASSIVE_WEAPONBLOCK, aStats, 0x20);
    int nBest = 0;
    for (i = 0; i < nCount; ++i)
    {
        const int nItemType = aStats[i].nLayer;
        const int nValue = aStats[i].nValue;
        if (nItemType <= 0)
        {
            nBest = nValue;
        }
        else if (pLeftItem && ITEMSIsA(pLeftItem, nItemType))
        {
            if (nValue > nBest)
            {
                nBest = nValue;
            }
        }
        else if (pRightItem && ITEMSIsA(pRightItem, nItemType))
        {
            if (nValue > nBest)
            {
                nBest = nValue;
            }
        }
    }

    return nBest;
}

// 0x0057DD60
static int __stdcall SUNITDMG_ApplyDodge(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bAvoid)
{
    int nResult = 0;
    if (pDefender && pDefender->dwUnitType == UNIT_PLAYER)
    {
        if (pDefender->dwAnimMode == PLRMODE_RUN || pDefender->dwAnimMode == PLRMODE_WALK)
        {
            const int nEvade = STATLIST_UnitGetStatValue(pDefender, STAT_PASSIVE_EVADE, 0);
            if (nEvade > 0)
            {
                const int nRand = (unsigned int)SEED_RollRandomNumber(&pDefender->pSeed) % 100;
                DEBUG_Stub6(SUNIT_GetGameFromUnit(pAttacker), pAttacker, pDefender, nEvade, nRand, "evades");
                if (nRand < nEvade)
                {
                    nResult = 8;
                }
            }
            return nResult;
        }

        const int nWeaponBlock = SUNITDMG_GetWieldedTypeStatMax(pDefender);
        if (nWeaponBlock > 0)
        {
            int nWeaponClassId;
            COMPOSIT_GetWeaponClassId(pDefender, pDefender->pInventory, &nWeaponClassId, -1, 1);
            if (nWeaponClassId == 13)
            {
                const int nRand = SEED_RollLimitedRandomNumber(&pDefender->pSeed, 100);
                DEBUG_Stub6(SUNIT_GetGameFromUnit(pAttacker), pAttacker, pDefender, nWeaponBlock, nRand, "block");
                if (nRand < nWeaponBlock)
                {
                    return 16;
                }
            }
        }
        if (!bAvoid)
        {
            const int nDodge = STATLIST_UnitGetStatValue(pDefender, STAT_PASSIVE_DODGE, 0);
            if (nDodge > 0)
            {
                const int nRand = SEED_RollLimitedRandomNumber(&pDefender->pSeed, 100);
                DEBUG_Stub6(SUNIT_GetGameFromUnit(pAttacker), pAttacker, pDefender, nDodge, nRand, "dodges");
                if (nRand < nDodge)
                {
                    return 4;
                }
            }
        }
        else
        {
            const int nAvoid = STATLIST_UnitGetStatValue(pDefender, STAT_PASSIVE_AVOID, 0);
            if (nAvoid > 0)
            {
                const int nRand = SEED_RollLimitedRandomNumber(&pDefender->pSeed, 100);
                DEBUG_Stub6(SUNIT_GetGameFromUnit(pAttacker), pAttacker, pDefender, nAvoid, nRand, "avoids");
                if (nRand < nAvoid)
                {
                    return 2;
                }
            }
        }
    }
    else
    {
        const int bMoving = pDefender && (pDefender->dwAnimMode == 15 || pDefender->dwAnimMode == 2);
        if (!bMoving)
        {
            const int nWeaponBlock = SUNITDMG_GetWieldedTypeStatMax(pDefender);
            if (nWeaponBlock > 0)
            {
                int nWeaponClassId;
                COMPOSIT_GetWeaponClassId(pDefender, pDefender->pInventory, &nWeaponClassId, -1, 1);
                if (nWeaponClassId == 13)
                {
                    const int nRand = SEED_RollLimitedRandomNumber(&pDefender->pSeed, 100);
                    DEBUG_Stub6(SUNIT_GetGameFromUnit(pAttacker), pAttacker, pDefender, nWeaponBlock, nRand, "block");
                    if (nRand < nWeaponBlock)
                    {
                        return 16;
                    }
                }
            }
            if (!bAvoid)
            {
                const int nDodge = STATLIST_UnitGetStatValue(pDefender, STAT_PASSIVE_DODGE, 0);
                if (nDodge > 0)
                {
                    const int nRand = SEED_RollLimitedRandomNumber(&pDefender->pSeed, 100);
                    DEBUG_Stub6(SUNIT_GetGameFromUnit(pAttacker), pAttacker, pDefender, nDodge, nRand, "dodges");
                    if (nRand < nDodge)
                    {
                        return 4;
                    }
                }
            }
            else
            {
                const int nAvoid = STATLIST_UnitGetStatValue(pDefender, STAT_PASSIVE_AVOID, 0);
                if (nAvoid > 0)
                {
                    const int nRand = SEED_RollLimitedRandomNumber(&pDefender->pSeed, 100);
                    DEBUG_Stub6(SUNIT_GetGameFromUnit(pAttacker), pAttacker, pDefender, nAvoid, nRand, "avoids");
                    if (nRand < nAvoid)
                    {
                        return 2;
                    }
                }
            }
        }
        else
        {
            const int nEvade = STATLIST_UnitGetStatValue(pDefender, STAT_PASSIVE_EVADE, 0);
            if (nEvade > 0)
            {
                const int nRand = (unsigned int)SEED_RollRandomNumber(&pDefender->pSeed) % 100;
                DEBUG_Stub6(SUNIT_GetGameFromUnit(pAttacker), pAttacker, pDefender, nEvade, nRand, "evades");
                if (nRand < nEvade)
                {
                    nResult = 8;
                }
            }
            return nResult;
        }
    }

    return 0;
}

// 0x0057E090
int __fastcall SUNITDMG_SetMissileDamageFlagsForNearbyUnits(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nSize, D2DamageStrc* pDamage, int bIncludeOwner, int bIncludeOwnersOwner, DAMAGECALLBACK pfCallback, int nUnitFindFlags)
{
    D2DamageStrc damage;
    D2UnitFindArgStrc unitFindArg;
    D2UnitFindDataStrc unitFindData;
    D2ActiveRoomStrc* pRoom;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOwnerOwner;
    int nFlags;
    int i;
    int bResult;

    bResult = 0;
    pRoom = UNITS_GetRoom(pUnit);
    pRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);

    nFlags = nUnitFindFlags;
    if (!nUnitFindFlags)
    {
        nFlags = 0x583;
    }

    memset(&unitFindArg, 0, sizeof(unitFindArg));
    unitFindArg.nFlags = nFlags;
    unitFindArg.nSize = nSize;
    unitFindArg.nY = nY;
    unitFindArg.nX = nX;

    UNITFINDS_InitializeUnitFindData(pGame->pMemoryPool, &unitFindData, pRoom, nX, nY, nSize, 0, &unitFindArg);
    UNITFINDS_FindAllMatchingUnitsInNeighboredRooms(&unitFindData);

    pOwner = SUNIT_GetOwner(pGame, pUnit);
    pOwnerOwner = pOwner ? SUNIT_GetOwner(pGame, pOwner) : 0;
    if (!pOwner)
    {
        UNITFINDS_FreeUnitFindData(&unitFindData);
        return 0;
    }

    for (i = 0; i < unitFindData.nIndex; ++i)
    {
        if ((pOwnerOwner != unitFindData.pUnitsArray[i] || bIncludeOwnersOwner) && (pOwner != unitFindData.pUnitsArray[i] || bIncludeOwner)
            && SUNIT_AreUnitsHostile(pGame, pOwner, unitFindData.pUnitsArray[i])
            && SKILLS_TestLineToUnit(nX, nY, unitFindData.pUnitsArray[i], 0x805))
        {
            damage = *pDamage;
            if (pfCallback)
            {
                D2_ASSERT(!IsBadCodePtr(pfCallback), 0xDA6);

                if (pfCallback(pGame, pUnit, unitFindData.pUnitsArray[i]))
                {
                    MISSMODE_SetDamageFlags(pGame, pUnit, unitFindData.pUnitsArray[i], &damage);
                    bResult = 1;
                }
            }
            else
            {
                MISSMODE_SetDamageFlags(pGame, pUnit, unitFindData.pUnitsArray[i], &damage);
                bResult = 1;
            }
        }
    }

    UNITFINDS_FreeUnitFindData(&unitFindData);
    return bResult;
}

static inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 6;
    }
    return pUnit->dwUnitType;
}

// 0x0057EC10
unsigned short __fastcall SUNITDMG_GetResultFlags(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, int nRangeOffset)
{
    int nFlags = 0;

    if (!pAttacker || !pDefender)
    {
        return 0;
    }

    if (pAttacker->dwUnitType != UNIT_PLAYER && pAttacker->dwUnitType != UNIT_MONSTER)
    {
        return 0;
    }

    if (pDefender->dwUnitType != UNIT_PLAYER && pDefender->dwUnitType != UNIT_MONSTER)
    {
        return 0;
    }

    if (!SUNIT_AreUnitsHostile(pGame, pAttacker, pDefender))
    {
        return 0;
    }

    switch (pDefender->dwUnitType)
    {
    case UNIT_PLAYER:
        if (pDefender->dwAnimMode == PLRMODE_RUN)
        {
            nFlags = 1;
        }
        break;

    case UNIT_MONSTER:
        if (!MONSTERMODE_IsMonster(pDefender))
        {
            return 0;
        }
        break;
    }

    int nRange = UNITS_GetUnitType(pAttacker) == UNIT_MONSTER ? 3 : 1;
    if (nRangeOffset)
    {
        nRange -= UNITS_GetMeleeRange(pAttacker) + nRangeOffset;
    }

    if (!UNITS_IsInMeleeRange(pAttacker, pDefender, nRange))
    {
        return 0;
    }

    if (!(nFlags & 1))
    {
        if (SUNITDMG_IsHitSuccessful(pAttacker, pDefender, nStatValue, 0))
        {
            nFlags |= 1;
        }
    }

    if (nFlags & 1)
    {
        const int nBlock = SUNITDMG_ApplyBlockOrDodge(pGame, pAttacker, pDefender, 0, 1);
        if (nBlock & 2)
        {
            nFlags |= 0x100;
        }
        if (nBlock & 4)
        {
            nFlags |= 0x80;
        }
        if (nBlock & 0x10)
        {
            nFlags |= 0x8000;
        }
        if (nBlock & 1)
        {
            nFlags |= 0x10;
        }
        if (nBlock)
        {
            nFlags &= 0xFFFE;
        }
    }

    if (nFlags & 0x10)
    {
        nFlags &= 0xFFFE;
    }

    if (nFlags & 1)
    {
        if (!STATES_CheckState(pDefender, STATE_UNINTERRUPTABLE))
        {
            nFlags |= 4;
        }
    }

    return nFlags;
}

// 0x0057DFB0
int __fastcall SUNITDMG_ApplyBlockOrDodge(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bAvoid, int bBlock)
{
    if (!bBlock)
    {
        return SUNITDMG_ApplyDodge(pAttacker, pDefender, bAvoid);
    }

    int nBlockChance = UNITS_GetBlockRate(pDefender, pGame->bExpansion);
    if (nBlockChance <= 0)
    {
        return SUNITDMG_ApplyDodge(pAttacker, pDefender, bAvoid);
    }

    if (pDefender && pDefender->dwUnitType == UNIT_PLAYER && UNITS_IsInMovingMode(pDefender) && pDefender->dwAnimMode != PLRMODE_WALK)
    {
        nBlockChance /= 3;
    }

    const int nRand = (unsigned int)SEED_RollRandomNumber(&pDefender->pSeed) % 100;
    DEBUG_Stub6(SUNIT_GetGameFromUnit(pAttacker), pAttacker, pDefender, nBlockChance, nRand, "blocks");
    if (nRand >= nBlockChance)
    {
        return SUNITDMG_ApplyDodge(pAttacker, pDefender, bAvoid);
    }

    return 1;
}

// 0x0057E240
void __fastcall SUNITDMG_RollDamage(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, D2DamageStrc* pDamage)
{
    D2GAME_RollPhysicalDamage(pUnit, pDamage, nSkillId, nSkillLevel);
    D2GAME_RollElementalDamage(pUnit, pDamage, nSkillId, nSkillLevel);
}


inline D2SkillsTxt* SKILLS_GetSkillsTxtRecord(int nSkillId)
{
    if (nSkillId >= 0 && nSkillId < sgptDataTables->nSkillsTxtRecordCount)
    {
        return &sgptDataTables->pSkillsTxt[nSkillId];
    }

    return 0;
}

// 0x0057E270
void __fastcall SUNITDMG_RollSuckBloodDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nSkillId, int nSkillLevel, D2DamageStrc* pDamage)
{
    D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nSkillId);
    if (pSkillsTxtRecord)
    {
        const int nMinDamage = SKILLS_GetMinPhysDamage(pAttacker, nSkillId, nSkillLevel, 0);
        const int nMaxDamage = SKILLS_GetMaxPhysDamage(pAttacker, nSkillId, nSkillLevel, 0);
        pDamage->dwPhysDamage = SUNITDMG_ApplyDamageBonuses(pAttacker, 0, 0, nMinDamage, nMaxDamage, 0, 0, 128);
        D2GAME_RollElementalDamage(pAttacker, pDamage, nSkillId, nSkillLevel);
    }
}

// 0x0057E2F0
static int SUNITDMG_ApplyLevelDifferenceFactor(int nAttackerLevel, int nExperience, int nDefenderLevel)
{
    if (nDefenderLevel <= nAttackerLevel)
    {
        int nIndex = nAttackerLevel - nDefenderLevel;
        if (nIndex >= 11)
        {
            nIndex = 10;
        }

        const int nFactor = gnExpFactorLowerLevel[nIndex];
        if (nFactor != 256)
        {
            return DATATBLS_ApplyRatio(nExperience, nFactor, 256);
        }
    }
    else
    {
        if (nAttackerLevel >= 25 && nDefenderLevel > 0)
        {
            return DATATBLS_ApplyRatio(nExperience, nAttackerLevel, nDefenderLevel);
        }

        int nIndex = nDefenderLevel - nAttackerLevel;
        if (nIndex >= 11)
        {
            nIndex = 10;
        }

        const int nFactor = gnExpFactorHigherLevel[nIndex];
        if (nFactor != 256)
        {
            return DATATBLS_ApplyRatio(nExperience, nFactor, 256);
        }
    }

    return nExperience;
}

// 0x0057E350
int __fastcall SUNITDMG_ApplyExpRatioShift(int nValue, int nRatio, int nShift)
{
    if (nShift > 0 && nShift < 32)
    {
        if (nValue > (0x7FFFFFFF >> (nShift + (nRatio >> nShift))))
        {
            return (nValue >> nShift) * nRatio;
        }

        return nValue * nRatio >> nShift;
    }

    return nValue;
}

// 0x0057E390
static int __stdcall SUNITDMG_ApplyLevelExpRatio(int nLevel, int nResult)
{
    if (nResult <= 0)
    {
        return nResult;
    }

    const int nRatio1 = DATATBLS_GetExpRatio(nLevel);
    const int nRatio2 = DATATBLS_GetExpRatio(0);
    if (nRatio2 > 0 && nRatio2 < 32)
    {
        if (nResult > (0x7FFFFFFF >> (nRatio2 + (nRatio1 >> nRatio2))))
        {
            nResult = nRatio1 * (nResult >> nRatio2);
        }
        else
        {
            nResult = nResult * nRatio1 >> nRatio2;
        }
    }

    return nResult;
}

// 0x0057E3F0
static unsigned int __stdcall SUNITDMG_CapHirelingExperience(D2GameStrc* pGame, D2UnitStrc* pAttacker, int nAttackerLevel, unsigned int nResult)
{
    if (pAttacker && pAttacker->dwUnitType == UNIT_PLAYER)
    {
        return nResult;
    }

    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pAttacker);
    if (!pOwner || pOwner->dwUnitType != UNIT_PLAYER)
    {
        return 0;
    }

    D2PetInfoStrc* pPetInfo = PLAYERPETS_GetPetInfoFromPetGUID(pOwner, !pAttacker ? -1 : pAttacker->dwUnitId);
    if (!pPetInfo)
    {
        return 0;
    }

    D2HirelingTxt* pHirelingTxtRecord = DATATBLS_GetHirelingTxtRecordFromIdAndLevel(pGame->bExpansion, pPetInfo->nHirelingId, nAttackerLevel);
    if (!pHirelingTxtRecord)
    {
        return 0;
    }

    const int nCurrentLevelExp = MONSTERS_GetHirelingExpForNextLevel(nAttackerLevel, pHirelingTxtRecord->dwExpPerLvl);
    const int nNextLevelExp = MONSTERS_GetHirelingExpForNextLevel(nAttackerLevel + 1, pHirelingTxtRecord->dwExpPerLvl);
    const unsigned int nMaxExp = (unsigned int)(nNextLevelExp - nCurrentLevelExp) >> 6;
    if (nResult > nMaxExp)
    {
        nResult = nMaxExp;
    }

    return nResult;
}

// 0x0057E480
static int __stdcall SUNITDMG_ComputeExperienceGain(D2GameStrc* pGame, D2UnitStrc* pAttacker, int nAttackerLevel, int nDefenderLevel, int nDefenderExperience)
{
    if (nDefenderExperience > 0x7FFFFF)
    {
        nDefenderExperience = 0x7FFFFF;
    }

    if (nDefenderExperience <= 0)
    {
        return 1;
    }

    const int nClassId = (pAttacker && pAttacker->dwUnitType == UNIT_PLAYER) ? pAttacker->dwClassId : 0;
    if (nAttackerLevel >= DATATBLS_GetMaxLevel(nClassId))
    {
        return 0;
    }

    int nResult = SUNITDMG_ApplyLevelDifferenceFactor(nAttackerLevel, nDefenderExperience, nDefenderLevel);
    nResult = SUNITDMG_ApplyLevelExpRatio(nAttackerLevel, nResult);

    const int nAddExpPct = STATLIST_UnitGetStatValue(pAttacker, STAT_ITEM_ADDEXPERIENCE, 0);
    if (nAddExpPct)
    {
        nResult += DATATBLS_ApplyRatio(nResult, nAddExpPct, 100);
    }

    return SUNITDMG_CapHirelingExperience(pGame, pAttacker, nAttackerLevel, nResult);
}

// 0x0057E510
static void __stdcall SUNITDMG_AddExperienceForPlayer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOldLevel, unsigned int nExperienceGained)
{
    if (!pUnit || pUnit->dwUnitType != UNIT_PLAYER)
    {
        return;
    }

    const unsigned int nExperience = STATLIST_GetUnitBaseStat(pUnit, STAT_EXPERIENCE, 0);
    const int nClassId = pUnit->dwClassId;
    unsigned int nNewExperience = nExperienceGained + nExperience;
    const unsigned int nMaxExperience = DATATBLS_GetLevelThreshold(nClassId, DATATBLS_GetMaxLevel(nClassId) - 1);
    if (nNewExperience > nMaxExperience)
    {
        nNewExperience = nMaxExperience;
    }

    STATLIST_SetUnitStat(pUnit, STAT_LASTEXP, nNewExperience - nExperience, 0);
    STATLIST_SetUnitStat(pUnit, STAT_EXPERIENCE, nNewExperience, 0);

    if (nOldLevel != DATATBLS_GetCurrentLevelFromExp(nClassId, nNewExperience))
    {
        PLAYERSTATS_LevelUp(pGame, pUnit);
        SUNITEVENT_Trigger(pGame, UNITEVENT_LEVELUP, pUnit, 0, 0);
    }
}

// 0x0057E990
void __fastcall SUNITDMG_DistributeExperience(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    if (!pAttacker || !pDefender || pAttacker->dwUnitType != UNIT_PLAYER && pAttacker->dwUnitType != UNIT_MONSTER)
    {
        return;
    }

    const int nDefenderExperience = STATLIST_GetUnitBaseStat(pDefender, STAT_EXPERIENCE, 0);
    if (nDefenderExperience <= 0)
    {
        return;
    }

    D2UnitStrc* pPlayer = SUNITDMG_GetExperienceOwner(pGame, pAttacker, pDefender);
    if (!pPlayer)
    {
        return;
    }

    const int nDefenderLevel = STATLIST_GetUnitBaseStat(pDefender, STAT_LEVEL, 0);
    D2UnitStrc* pPet = PLAYERPETS_GetFirstPetByType(pGame, pPlayer, PETTYPE_HIREABLE, 0);
    if (pPet)
    {
        const int nPetLevel = STATLIST_GetUnitBaseStat(pPet, STAT_LEVEL, 0);
        int nExperienceBonus = SUNITDMG_ComputeExperienceGain(pGame, pPet, nPetLevel, nDefenderLevel, nDefenderExperience);
        if (pAttacker != pPet)
        {
            nExperienceBonus = 86 * nExperienceBonus / 256;
        }

        SUNITDMG_AddExperienceForHireling(pGame, pPlayer, pPet, nPetLevel, nExperienceBonus);
    }

    const int nPlayerLevel = STATLIST_GetUnitBaseStat(pPlayer, STAT_LEVEL, 0);
    if (SUNIT_GetPartyId(pPlayer) != -1)
    {
        SUNITDMG_DistributePartyExperience(pGame, pPlayer, pDefender, nPlayerLevel, nDefenderLevel, nDefenderExperience);
    }
    else
    {
        SUNITDMG_AddExperienceForPlayer(pGame, pPlayer, nPlayerLevel, SUNITDMG_ComputeExperienceGain(pGame, pPlayer, nPlayerLevel, nDefenderLevel, nDefenderExperience));
    }
}

// 0x0057EAB0
void __fastcall SUNITDMG_AddExperience(D2GameStrc* pGame, D2UnitStrc* pUnit, int nExperienceBonus)
{
    if (!pUnit || (pUnit->dwUnitType != UNIT_PLAYER && pUnit->dwUnitType != UNIT_MONSTER))
    {
        return;
    }

    const int nLevel = STATLIST_GetUnitBaseStat(pUnit, STAT_LEVEL, 0);
    if (pUnit->dwUnitType == UNIT_PLAYER)
    {
        SUNITDMG_AddExperienceForPlayer(pGame, pUnit, nLevel, nExperienceBonus);
    }
    else
    {
        D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
        if (pOwner && pOwner->dwUnitType == UNIT_PLAYER)
        {
            SUNITDMG_AddExperienceForHireling(pGame, pOwner, pUnit, nLevel, nExperienceBonus);
        }
    }
}

// 0x0057EB10
void __fastcall SUNITDMG_SetExperienceForTargetLevel(D2GameStrc* pGame, D2UnitStrc* pUnit, int nTargetLevel)
{
    if (!pUnit || (pUnit->dwUnitType != UNIT_PLAYER && pUnit->dwUnitType != UNIT_MONSTER))
    {
        return;
    }

    const int nLevel = STATLIST_GetUnitBaseStat(pUnit, STAT_LEVEL, 0);
    if (nTargetLevel <= nLevel)
    {
        return;
    }

    if ((!pUnit ? 6 : pUnit->dwUnitType) == UNIT_PLAYER)
    {
        const int nClassId = pUnit->dwClassId;
        const unsigned int nExperience = STATLIST_GetUnitBaseStat(pUnit, STAT_EXPERIENCE, 0);
        const unsigned int nThreshold = DATATBLS_GetLevelThreshold(nClassId, nTargetLevel);
        if (nThreshold > nExperience)
        {
            SUNITDMG_AddExperienceForPlayer(pGame, pUnit, nLevel, nThreshold - nExperience);
        }
        return;
    }

    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (!pOwner || (!pOwner ? 6 : pOwner->dwUnitType) != UNIT_PLAYER || nLevel >= DATATBLS_GetMaxLevel(0))
    {
        return;
    }

    D2PetInfoStrc* pPetInfo = PLAYERPETS_GetPetInfoFromPetGUID(pOwner, !pUnit ? -1 : pUnit->dwUnitId);
    if (!pPetInfo)
    {
        return;
    }

    D2HirelingTxt* pHirelingTxtRecord = DATATBLS_GetHirelingTxtRecordFromIdAndLevel(pGame->bExpansion, pPetInfo->nHirelingId, nLevel);
    if (!pHirelingTxtRecord)
    {
        return;
    }

    const int nExperience = STATLIST_GetUnitBaseStat(pUnit, STAT_EXPERIENCE, 0);
    SUNITDMG_AddExperienceForHireling(pGame, pOwner, pUnit, nLevel, MONSTERS_GetHirelingExpForNextLevel(nTargetLevel, pHirelingTxtRecord->dwExpPerLvl) - nExperience);
}

// 0x0057E5A0
void __fastcall SUNITDMG_PartyCallback_ComputePartyExperience(D2GameStrc* game, D2UnitStrc* unit, D2PartyExperienceStrc* data)
{
    if (SUNIT_IsDead(unit))
        return;
    D2UnitStrc* reference = data->pReference;
    if (reference)
    {
        int x = GetReferenceX(reference);
        int y = GetReferenceY(reference);
        if (!x)
            return;
        int unitX = CLIENTS_GetUnitX(unit);
        int unitY = CLIENTS_GetUnitY(unit);
        if (!unitX)
            return;
        int dx = x - unitX;
        int dy = y - unitY;
        unsigned int distance = dx * dx + dy * dy;
        if (distance > 6400)
            return;
    }
    if (data->count >= 8)
    {
        FOG_DisplayHalt("", FOG_GetReturnAddress(), 3877);
        exit(-1);
    }
    data->players[data->count] = unit;
    data->levels[data->count] = STATLIST_UnitGetStatValue(unit, STAT_LEVEL, 0);
    data->totalLevel += data->levels[data->count];
    ++data->count;
}

// 0x0057E6C0
static void __stdcall SUNITDMG_DistributePartyExperience(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pDefender, int nPlayerLevel, int nDefenderLevel, int nDefenderExperience)
{
    D2PartyExpStrc partyExp;
    memset(&partyExp, 0, sizeof(partyExp));
    partyExp.pDefenderUnit = pDefender;
    PARTY_IteratePartyMembersInSameLevel(pGame, pPlayer, SUNITDMG_PartyCallback_ComputePartyExperience, &partyExp);

    if (partyExp.nMembers <= 0 || partyExp.nLevelSum <= 0)
    {
        return;
    }

    if (partyExp.nMembers == 1)
    {
        SUNITDMG_AddExperienceForPlayer(pGame, pPlayer, nPlayerLevel, SUNITDMG_ComputeExperienceGain(pGame, pPlayer, nPlayerLevel, nDefenderLevel, nDefenderExperience));
        return;
    }

    const int nExperience = nDefenderExperience + 89 * nDefenderExperience * (partyExp.nMembers - 1) / 256;
    const float multiplier = (float)nExperience / (float)partyExp.nLevelSum;
    for (int i = 0; i < partyExp.nMembers; ++i)
    {
        const int nMemberLevel = partyExp.nMemberLevels[i];
        D2UnitStrc* pMember = partyExp.pMembers[i];
        const int nExperienceGained = SUNITDMG_ComputeExperienceGain(pGame, pMember, nMemberLevel, nDefenderLevel, (int)((float)nMemberLevel * multiplier));
        SUNITDMG_AddExperienceForPlayer(pGame, pMember, nMemberLevel, nExperienceGained);
    }
}

// 0x0057E7B0
static D2UnitStrc* __stdcall SUNITDMG_GetExperienceOwner(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    int nType = UNIT_INVALID;
    if (pAttacker)
    {
        nType = pAttacker->dwUnitType;
    }

    switch (nType)
    {
    case UNIT_MONSTER:
    {
        D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pAttacker);
        D2StatListStrc* pStatList = 0;
        if (STATES_CheckStateMaskExpOnUnit(pAttacker))
        {
            pStatList = STATLIST_GetStatListFromUnitAndFlag(pAttacker, STATLIST_FLAG_EXP);
        }

        if (pDefender && STATES_CheckStateMaskExpOnUnit(pDefender))
        {
            pStatList = STATLIST_GetStatListFromUnitAndFlag(pDefender, STATLIST_FLAG_EXP);
        }

        if (pStatList)
        {
            const int nOwnerType = STATLIST_GetOwnerType(pStatList);
            const int nOwnerGUID = STATLIST_GetOwnerGUID(pStatList);
            pOwner = SUNIT_GetServerUnit(pGame, nOwnerType, nOwnerGUID);
        }

        if (pOwner && pOwner->dwUnitType == UNIT_PLAYER)
        {
            return pOwner;
        }

        return 0;
    }
    case UNIT_PLAYER:
        return pAttacker;
    }

    return 0;
}

// 0x0057E860
static void __stdcall SUNITDMG_AddExperienceForHireling(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pHireling, int nLevel, int nExperienceBonus)
{
    if (nExperienceBonus <= 0)
    {
        return;
    }

    D2PetInfoStrc* pPetInfo = PLAYERPETS_GetPetInfoFromPetGUID(pPlayer, !pHireling ? -1 : pHireling->dwUnitId);
    if (!pPetInfo)
    {
        return;
    }

    D2HirelingTxt* pHirelingTxtRecord = DATATBLS_GetHirelingTxtRecordFromIdAndLevel(pGame->bExpansion, pPetInfo->nHirelingId, nLevel);
    if (!pHirelingTxtRecord || nLevel >= STATLIST_UnitGetStatValue(pPlayer, STAT_LEVEL, 0))
    {
        return;
    }

    const unsigned int nCurrentExp = STATLIST_GetUnitBaseStat(pHireling, STAT_EXPERIENCE, 0);
    const unsigned int nNewExp = nCurrentExp + 2 * nExperienceBonus;
    const int nMaxLevel = DATATBLS_GetMaxLevel(0) - 1;
    if (nLevel >= nMaxLevel)
    {
        return;
    }

    STATLIST_SetUnitStat(pHireling, STAT_EXPERIENCE, nNewExp, 0);
    D2GAME_PACKETS_SendPacket0xA0_A1_A2(UnitGetClient(pPlayer, ".\\UNIT\\SUnitDmg.cpp", 4029), pHireling, STAT_EXPERIENCE, nCurrentExp, nNewExp);

    int nNewLevel = nLevel;
    do
    {
        if ((unsigned int)MONSTERS_GetHirelingExpForNextLevel(nNewLevel + 1, pHirelingTxtRecord->dwExpPerLvl) > nNewExp)
        {
            break;
        }

        nNewLevel += 1;
    }
    while (nNewLevel < nMaxLevel);

    if (nNewLevel > nLevel)
    {
        MONSTERAI_UpdateMercStatsAndSkills(pGame, pPlayer, pHireling, nNewLevel);
        MONSTERAI_SendMercStats(pGame, pPlayer, 0);
        SUNIT_AttachSound(pHireling, 0x5B, pPlayer);
        SUNITEVENT_Trigger(pGame, UNITEVENT_LEVELUP, pHireling, 0, 0);
    }
}

struct D2StatListStrc;

#pragma pack(push, 1)
struct d2data_00732940_t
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
    unsigned char b15[4];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct d2data_00732BCC_t
{
    unsigned char b0[4];
};
#pragma pack(pop)

extern "C" struct d2data_00732940_t gData_00732940; // 0x00732940
extern "C" struct d2data_00732BCC_t gData_00732BCC; // 0x00732BCC

extern "C" struct d2data_00732940_t gData_00732940 = {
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
    (const void*)"14",
    { 0x00 }
}; // 0x00732940

extern Record gVar_00732980_Records[12] = {
    { 8, 36, -1, -1, -1, -1, 1, 0, 1, (const char *)"Dam", 8 },
    { 16, 39, 40, 333, 142, 143, 2, 0, 1, (const char *)"Fire", 8 },
    { 28, 41, 42, 334, 144, 145, 2, 0, 1, (const char *)"Ligt", 8 },
    { 36, 43, 44, 335, 148, 149, 2, 0, 1, (const char *)"Cold", 8 },
    { 32, 37, 38, -1, 146, 147, 2, 0, 1, (const char *)"Magc", 8 },
    { 48, 43, 44, 335, -1, -1, 0, 0, 0, (const char *)"CLen" },
    { 52, 43, 44, 335, -1, -1, 0, 0, 0, (const char *)"FLen" },
    { 44, 110, -1, 336, -1, -1, 0, 0, 0, (const char *)"PLen" },
    { 40, 45, 46, 336, -1, -1, 0, 0, 1, (const char *)"Pois" },
    { 56, -1, -1, -1, -1, -1, 0, 1, 1, (const char *)"Life", 8 },
    { 60, -1, -1, -1, -1, -1, 0, 1, 1, (const char *)"Mana", 8 },
    { 64, -1, -1, -1, -1, -1, 0, 1, 1, (const char *)"Stam", 8 }
}; // 0x00732980

extern "C" const D2DamageHitClassMappingStrc gaDamageHitClassMapping[8] = {
    { 36, 0x30 },
    { 16, 0x20 },
    { 28, 0x40 },
    { 40, 0x50 },
    { 36, 0x30 },
    { 16, 0x20 },
    { 28, 0x40 },
    { 40, 0x50 }
}; // 0x006E16D8

extern D2BodyLocWeightStrc gaBodyLocWeights[7] = {
    { 1, 3 },
    { 3, 5 },
    { 4, 4 },
    { 5, 4 },
    { 8, 2 },
    { 9, 2 },
    { 10, 2 }
}; // 0x00732B90

extern int gnBodyLocWeightCount = 7; // 0x00732BC8

extern "C" struct d2data_00732BCC_t gData_00732BCC = {
    { 0x00 }
}; // 0x00732BCC

extern const int gnExpFactorLowerLevel[11] = { 256, 256, 256, 256, 256, 256, 207, 159, 110, 61, 13 }; // 0x006E1668

extern const int gnExpFactorHigherLevel[11] = { 256, 256, 256, 256, 256, 256, 225, 174, 92, 38, 5 }; // 0x006E1694
