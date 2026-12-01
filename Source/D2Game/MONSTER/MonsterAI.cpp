#include "D2StatIds.h"
#include "D2Game.h"
#include "D2Structs.h"
#include "D2UnitData.h"
#include "D2DataTbls.h"
#include "D2GameStrc.h"
#include "D2Txt.h"
#include "D2LevelTxt.h"
#include "D2ItemsWorld.h"
#include "D2GameRecords.h"
#include "D2GameAux.h"
#include "D2LanguageNames.h"
#include "FogApi.h"
#include "D2CommonApi.h"

#define STAT_DEXTERITY 2

#define STAT_HITPOINTS 6

#define STAT_MAXHP 7

#define STAT_LEVEL 12

#define STAT_ARMORCLASS 31

#define STAT_MINDAMAGE 21

#define STAT_MAXDAMAGE 22

#define STAT_SECONDARY_MINDAMAGE 23

#define STAT_SECONDARY_MAXDAMAGE 24

#define STAT_FIRERESIST 39

#define STAT_LIGHTRESIST 41

#define STAT_COLDRESIST 43

#define STAT_POISONRESIST 45

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

#define UNIT_MONSTER 1

#define UNIT_INVALID 6

#define MONSTATSFLAGINDEX_SWITCHAI 16


struct D2PoolSystemStrc;
struct D2PetInfoStrc;

struct D2SkillsTxt;

struct D2MonsterDataStrc;

struct D2PackedGuidStrc;

struct D2MessageStrc;

struct D2MessageListStrc;

struct D2GSPacketSrv27;

struct D2MonStatsTxt;

struct D2MercDataStrc;

struct D2HirelingInitStrc;

struct D2GameStrc;


struct D2UnitStrc;

struct D2DataTablesStrc;

struct D2HirelingTxt;


void* __fastcall FOG_AllocPool(D2PoolSystemStrc* pMemPool, int nSize, const char* szFile, int nLine, int n0); // 0x0040B430

#include "D2GameFuncs.h"
#include "D2CommonApi2.h"
#include "D2GameDecls.h"


extern "C" const char gszEmptyAssertText; // 0x006CC837


extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern D2DataTablesStrc* sgptDataTables; // 0x00744304

D2SkillsTxt* __fastcall SCMD_GetSkillsTxtRecord(int nSkillId); // 0x0045C4B0

int __fastcall FOG_FreePool(D2PoolSystemStrc* pMemPool, void* pFree, const char* szFile, int nLine, int n0); // 0x0040B480

int __fastcall GAME_GetUnitGUID(D2UnitStrc* pUnit); // 0x00451F50



int __fastcall FOG_FreePool(D2PoolSystemStrc* pMemPool, void* pFree, const char* szFile, int nLine, int n0); // 0x0040B480

#include "D2GSPacketSrv27.h"

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, D2_SIZE_T nSize); // 0x00681CE0


extern const unsigned int gdwBitMasks[]; // 0x006CE268

extern "C" const char gszMonsterAISourceFile[]; // 0x006E1560

static int __stdcall MONSTERAI_TryStartNpcInteraction(D2GameStrc* pGame, D2MonsterInteractStrc* pMonInteract, char nQuestFlags, D2UnitStrc* pTarget, D2UnitStrc* pUnit);

#include "D2HirelingInit.h"




int __fastcall MONSTERS_GetActFromHirelingTxt(int bExpansion, int nClassId, unsigned short nNameId); // 0x00663750

static int MONSTERAI_CanSwitchAi(D2UnitStrc* pUnit);

int __fastcall MONSTERAI_SetTargetOverride(D2UnitStrc* pUnit, int nState, int nValue);

// 0x005726C0
void __fastcall MONSTERAI_SendMercStats(D2GameStrc* pGame, D2UnitStrc* pPlayer, int dwZero)
{
    D2UnitStrc* pMerc = PLAYERPETS_GetFirstPetByType(pGame, pPlayer, PETTYPE_HIREABLE, 0);
    if (!pMerc)
    {
        return;
    }

    D2GAME_MERCS_SendStat(pMerc, STAT_LEVEL, STATLIST_UnitGetStatValue(pMerc, STAT_LEVEL, 0));
    D2GAME_MERCS_SendStat(pMerc, STAT_STRENGTH, STATLIST_GetUnitBaseStat(pMerc, STAT_STRENGTH, 0));
    D2GAME_MERCS_SendStat(pMerc, STAT_DEXTERITY, STATLIST_GetUnitBaseStat(pMerc, STAT_DEXTERITY, 0));
    D2GAME_MERCS_SendStat(pMerc, STAT_MAXHP, STATLIST_GetUnitBaseStat(pMerc, STAT_MAXHP, 0));
    D2GAME_MERCS_SendStat(pMerc, STAT_HITPOINTS, STATLIST_UnitGetStatValue(pMerc, STAT_HITPOINTS, 0));
    D2GAME_MERCS_SendStat(pMerc, STAT_ARMORCLASS, STATLIST_GetUnitBaseStat(pMerc, STAT_ARMORCLASS, 0));
    D2GAME_MERCS_SendStat(pMerc, STAT_EXPERIENCE, STATLIST_UnitGetStatValue(pMerc, STAT_EXPERIENCE, 0));
    D2GAME_MERCS_SendStat(pMerc, STAT_NEXTEXP, STATLIST_UnitGetStatValue(pMerc, STAT_NEXTEXP, 0));
    D2GAME_MERCS_SendStat(pMerc, STAT_MINDAMAGE, STATLIST_GetUnitBaseStat(pMerc, STAT_SECONDARY_MINDAMAGE, 0) + STATLIST_GetUnitBaseStat(pMerc, STAT_MINDAMAGE, 0));
    D2GAME_MERCS_SendStat(pMerc, STAT_MAXDAMAGE, STATLIST_GetUnitBaseStat(pMerc, STAT_SECONDARY_MAXDAMAGE, 0) + STATLIST_GetUnitBaseStat(pMerc, STAT_MAXDAMAGE, 0));
    D2GAME_MERCS_SendStat(pMerc, STAT_FIRERESIST, STATLIST_GetUnitBaseStat(pMerc, STAT_FIRERESIST, 0));
    D2GAME_MERCS_SendStat(pMerc, STAT_LIGHTRESIST, STATLIST_GetUnitBaseStat(pMerc, STAT_LIGHTRESIST, 0));
    D2GAME_MERCS_SendStat(pMerc, STAT_COLDRESIST, STATLIST_GetUnitBaseStat(pMerc, STAT_COLDRESIST, 0));
    D2GAME_MERCS_SendStat(pMerc, STAT_POISONRESIST, STATLIST_GetUnitBaseStat(pMerc, STAT_POISONRESIST, 0));
}

// 0x00572840
void __fastcall MONSTERAI_UpdateMercStatsAndSkills(D2GameStrc* ptGame, D2UnitStrc* hPlayer, D2UnitStrc* pMerc, int nLevel)
{
    D2_ASSERT(ptGame, 0xE0);
    D2_ASSERT(hPlayer, 0xE1);
    D2_ASSERT(hPlayer->dwUnitType == UNIT_PLAYER, 0xE2);

    D2UnitStrc* pHireling = pMerc;
    if (!pHireling)
    {
        pHireling = PLAYERPETS_GetFirstPetByType(ptGame, hPlayer, 7, 0);
        if (!pHireling)
        {
            return;
        }
    }

    STATLIST_UnitGetStatValue(hPlayer, STAT_LEVEL, 0);
    const int nHirelingLevel = STATLIST_UnitGetStatValue(pHireling, STAT_LEVEL, 0);
    if (!nLevel)
    {
        nLevel = nHirelingLevel + 1;
    }

    AITACTICS_AddMessage(ptGame, pHireling, hPlayer, 0xD7C, 1);
    STATLIST_SetUnitStat(pHireling, STAT_LEVEL, nLevel, 0);

    D2PetInfoStrc* pPetInfo = PLAYERPETS_GetPetInfoFromPetGUID(hPlayer, pHireling->dwUnitId);
    D2HirelingTxt* pHirelingTxtRecord = DATATBLS_GetHirelingTxtRecordFromIdAndLevel(ptGame->bExpansion, pPetInfo->nHirelingId, nLevel);
    if (!pHirelingTxtRecord)
    {
        return;
    }

    const int nLevelUps = nLevel - pHirelingTxtRecord->nHirelingLevel;

    const int nNextExp = nLevel >= DATATBLS_GetMaxLevel(0) - 1 ? 0 : MONSTERS_GetHirelingExpForNextLevel(nLevel + 1, pHirelingTxtRecord->dwExpPerLvl);
    STATLIST_SetUnitStat(pHireling, STAT_NEXTEXP, nNextExp, 0);

    const int nExperience = MONSTERS_GetHirelingExpForNextLevel(nLevel, pHirelingTxtRecord->dwExpPerLvl);
    if (STATLIST_UnitGetStatValue(pHireling, STAT_EXPERIENCE, 0) < nExperience)
    {
        STATLIST_SetUnitStat(pHireling, STAT_EXPERIENCE, nExperience, 0);
    }

    int nStrength = pHirelingTxtRecord->nStr + nLevelUps * pHirelingTxtRecord->nStrPerLvl / 8;
    nStrength = nStrength < 10 ? 10 : nStrength;
    STATLIST_SetUnitStat(pHireling, STAT_STRENGTH, nStrength, 0);

    int nDexterity = pHirelingTxtRecord->nDex + nLevelUps * pHirelingTxtRecord->nDexPerLvl / 8;
    nDexterity = nDexterity < 10 ? 10 : nDexterity;
    STATLIST_SetUnitStat(pHireling, STAT_DEXTERITY, nDexterity, 0);

    int nHitpoints = (pHirelingTxtRecord->dwHitpoints << 8) + nLevelUps * (pHirelingTxtRecord->dwHitpointsPerLvl << 8);
    nHitpoints = nHitpoints < 0x2800 ? 0x2800 : nHitpoints;
    STATLIST_SetUnitStat(pHireling, STAT_MAXHP, nHitpoints, 0);
    STATLIST_SetUnitStat(pHireling, STAT_HITPOINTS, nHitpoints, 0);

    int nDefense = pHirelingTxtRecord->dwDefense + nLevelUps * pHirelingTxtRecord->dwDefensePerLvl;
    nDefense = nDefense < 0 ? 0 : nDefense;
    STATLIST_SetUnitStat(pHireling, STAT_ARMORCLASS, nDefense, 0);

    int nMinDamage = pHirelingTxtRecord->nDmgMin + nLevelUps * pHirelingTxtRecord->nDmgPerLvl / 8;
    nMinDamage = nMinDamage < 0 ? 0 : nMinDamage;
    STATLIST_SetUnitStat(pHireling, STAT_SECONDARY_MINDAMAGE, nMinDamage, 0);

    int nMaxDamage = pHirelingTxtRecord->nDmgMax + nLevelUps * pHirelingTxtRecord->nDmgPerLvl / 8;
    nMaxDamage = nMaxDamage < 1 ? 1 : nMaxDamage;
    STATLIST_SetUnitStat(pHireling, STAT_SECONDARY_MAXDAMAGE, nMaxDamage, 0);

    int nAttackRate = pHirelingTxtRecord->dwAttackRate + nLevelUps * pHirelingTxtRecord->dwAttackRatePerLvl;
    nAttackRate = nAttackRate < 0 ? 0 : nAttackRate;
    STATLIST_SetUnitStat(pHireling, STAT_TOHIT, nAttackRate, 0);

    int nResist = pHirelingTxtRecord->dwResist + nLevelUps * pHirelingTxtRecord->dwResistPerLvl / 4;
    nResist = nResist < 0 ? 0 : nResist;
    STATLIST_SetUnitStat(pHireling, STAT_FIRERESIST, nResist, 0);
    STATLIST_SetUnitStat(pHireling, STAT_LIGHTRESIST, nResist, 0);
    STATLIST_SetUnitStat(pHireling, STAT_COLDRESIST, nResist, 0);
    STATLIST_SetUnitStat(pHireling, STAT_POISONRESIST, nResist, 0);

    int nHpRegen = STATLIST_GetUnitBaseStat(pHireling, STAT_MAXHP, 0) / 2000;
    nHpRegen = nHpRegen < 0 ? 0 : nHpRegen;
    STATLIST_SetUnitStat(pHireling, STAT_HPREGEN, nHpRegen, 0);

    for (int i = 0; i < 6; ++i)
    {
        if (pHirelingTxtRecord->dwSkill[i] <= 0 || pHirelingTxtRecord->dwSkill[i] >= sgptDataTables->nSkillsTxtRecordCount || pHirelingTxtRecord->nMode[i] >= 16)
        {
            return;
        }

        D2SkillsTxt* pSkillsTxtRecord = SCMD_GetSkillsTxtRecord(pHirelingTxtRecord->dwSkill[i]);
        if (pSkillsTxtRecord && nLevel >= pSkillsTxtRecord->wReqLevel)
        {
            int nSkillLevel = pHirelingTxtRecord->nLevel[i] + (nLevelUps * pHirelingTxtRecord->nSLvlPerLvl[i] >> 5);
            nSkillLevel = nSkillLevel > 0 ? nSkillLevel : 0;
            nSkillLevel = nSkillLevel < 32 ? nSkillLevel : 32;
            if (nSkillLevel > 0)
            {
                D2GAME_SetSkills(pHireling, pHirelingTxtRecord->dwSkill[i], nSkillLevel, 0);
            }
        }
    }
}

// 0x00572BA0
D2MonsterInteractStrc* __fastcall MONSTERAI_AllocMonsterInteract(D2GameStrc* pGame)
{
    D2MonsterInteractStrc* pMonInteract = (D2MonsterInteractStrc*)FOG_AllocPool(pGame->pMemoryPool, sizeof(D2MonsterInteractStrc), ".\\MONSTER\\MonsterAI.cpp", 379, 0);
    pMonInteract->pInteractInfo = 0;
    return pMonInteract;
}

// 0x00572BC0
void __fastcall MONSTERAI_FreeMonsterInteract(D2GameStrc* pGame, D2MonsterInteractStrc* pMonInteract)
{
    D2InteractInfoStrc* pInteractInfo = pMonInteract->pInteractInfo;
    while (pInteractInfo)
    {
        D2InteractInfoStrc* pNext = pInteractInfo->pNext;
        FOG_FreePool(pGame->pMemoryPool, pInteractInfo, ".\\MONSTER\\MonsterAI.cpp", 392, 0);
        pInteractInfo = pNext;
    }

    FOG_FreePool(pGame->pMemoryPool, pMonInteract, ".\\MONSTER\\MonsterAI.cpp", 395, 0);
}

// 0x00572C10
static int __stdcall MONSTERAI_TryStartNpcInteraction(D2GameStrc* pGame, D2MonsterInteractStrc* pMonInteract, char nQuestFlags, D2UnitStrc* pTarget, D2UnitStrc* pUnit)
{
    D2InteractInfoStrc* pInteractInfo = pMonInteract->pInteractInfo;

    if (SUNIT_GetInteractUnit(pGame, pUnit))
    {
        return 0;
    }

    if (!pTarget || !pTarget->dwAnimMode || pTarget->dwAnimMode == 0xC || PLAYER_IsBusy(pUnit) == 1)
    {
        return 0;
    }

    if (!MONSTERUNIQUE_CheckMonStatsFlag(pTarget->dwClassId, 9))
    {
        return 1;
    }

    if (pTarget->dwClassId == 0x92 && ACT1Q4_IsCainInTristramDeactivated(pGame))
    {
        return 0;
    }

    for (; pInteractInfo; pInteractInfo = pInteractInfo->pNext)
    {
        if (pInteractInfo->pUnit == pUnit)
        {
            return 1;
        }
    }

    D2ClientStrc* pClient = UnitGetClient(pUnit, ".\\MONSTER\\MonsterAI.cpp", 0x1C4);
    D2InteractInfoStrc* pNewInteractInfo = (D2InteractInfoStrc*)FOG_AllocPool(pGame->pMemoryPool, sizeof(D2InteractInfoStrc), ".\\MONSTER\\MonsterAI.cpp", 0x1C7, 0);
    pNewInteractInfo->pUnit = pUnit;

    D2InteractInfoStrc* pFirstInteractInfo = pMonInteract->pInteractInfo;
    int bNoInteractInfo;
    if (!pFirstInteractInfo)
    {
        bNoInteractInfo = 1;
        pNewInteractInfo->pNext = pFirstInteractInfo;
    }
    else
    {
        bNoInteractInfo = 0;
        pNewInteractInfo->pNext = pFirstInteractInfo;
    }

    pMonInteract->pInteractInfo = pNewInteractInfo;

    D2GAME_NPC_BuildHirelingList(CLIENTS_GetGame(pClient), pClient, pTarget, bNoInteractInfo);
    SUNIT_SetInteractInfo(pUnit, 1, !pTarget ? -1 : pTarget->dwUnitId);
    pNewInteractInfo->nInteract = 0;

    const D2GameStrc* pGame_v157 = pGame;
    D2TextHeaderStrc* pTextHeader = TEXT_AllocTextHeader(pGame_v157->pMemoryPool);
    QUESTS_NPCActivate(pClient, pUnit, pTarget, pTextHeader);

    D2GSPacketSrv27 packet27;
    memcpy(&packet27.dwUnitGUID, &pTarget->dwUnitId, sizeof(pTarget->dwUnitId));
    packet27.nHeader = 0x27;
    int nValue;
    if (!pTarget)
        nValue = 6;
    else
        nValue = pTarget->dwUnitType;
    packet27.nUnitType = nValue;
    TEXT_CreateMessageListFromTextHeader(pTextHeader, &packet27.tMessageList);
    D2GAME_PACKETS_SendPacket0x27(pClient, &packet27);
    TEXT_FreeTextHeader(pTextHeader);

    QUESTS_SendCurrentFlags(pGame, pClient);
    const int nTargetGUID = !pTarget ? -1 : pTarget->dwUnitId;
    D2GAME_SendPacket0x28(pClient, 0x28, 1, nTargetGUID, QUESTS_GetPlayerQuestRecord(pGame, pUnit), nQuestFlags);
    return 0;
}

// 0x00572DA0
int __fastcall MONSTERAI_GetInteractUnitCount(D2MonsterInteractStrc* pMonInteract)
{
    int nCount = 0;
    for (D2InteractInfoStrc* pInteractInfo = pMonInteract->pInteractInfo; pInteractInfo; pInteractInfo = pInteractInfo->pNext)
    {
        if (pInteractInfo->pUnit)
        {
            ++nCount;
        }
    }
    return nCount;
}

// 0x00572DC0
int __fastcall MONSTERAI_HasInteractUnit(D2MonsterInteractStrc* pMonInteract)
{
    for (D2InteractInfoStrc* pInteractInfo = pMonInteract->pInteractInfo; pInteractInfo; pInteractInfo = pInteractInfo->pNext)
    {
        if (pInteractInfo->pUnit)
        {
            return 1;
        }
    }
    return 0;
}

// 0x00572DE0
int __fastcall MONSTERAI_IsInteractingWith(D2MonsterInteractStrc* pMonInteract, D2UnitStrc* pUnit)
{
    for (D2InteractInfoStrc* pInteractInfo = pMonInteract->pInteractInfo; pInteractInfo; pInteractInfo = pInteractInfo->pNext)
    {
        if (pInteractInfo->pUnit == pUnit)
        {
            return 1;
        }
    }
    return 0;
}

// 0x00572E00
void __fastcall MONSTERAI_RemoveInteractInfoFor(D2GameStrc* pGame, D2UnitStrc* pMonster, D2MonsterInteractStrc* pMonInteract)
{
    if (!pMonInteract)
    {
        return;
    }

    D2InteractInfoStrc* pPrevious = 0;
    for (D2InteractInfoStrc* pInteractInfo = pMonInteract->pInteractInfo; pInteractInfo; pInteractInfo = pInteractInfo->pNext)
    {
        if (pInteractInfo->pUnit == pMonster)
        {
            if (pInteractInfo == pMonInteract->pInteractInfo)
            {
                pMonInteract->pInteractInfo = pInteractInfo->pNext;
            }
            else
            {
                pPrevious->pNext = pInteractInfo->pNext;
            }
            FOG_FreePool(pGame->pMemoryPool, pInteractInfo, ".\\MONSTER\\MonsterAI.cpp", 553, 0);
            return;
        }

        pPrevious = pInteractInfo;
    }
}

// 0x00572E60
void __fastcall MONSTERAI_ActivateNpcInteraction(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pNpc, D2MonsterInteractStrc* pMonInteract)
{
    for (D2InteractInfoStrc* pInteractInfo = pMonInteract->pInteractInfo; pInteractInfo; pInteractInfo = pInteractInfo->pNext)
    {
        if (pInteractInfo->pUnit == pUnit)
        {
            if (!pInteractInfo->nInteract)
            {
                pInteractInfo->nInteract = 1;
                D2GAME_NPC_Heal(pGame, pUnit, pNpc);
            }
            return;
        }
    }
}

static inline int GetUnitType(D2UnitStrc* pUnit) { return !pUnit ? 6 : pUnit->dwUnitType; }

inline D2MonsterInteractStrc* GetInteractions(D2UnitStrc* pUnit)
{
    if (GetUnitType(pUnit) == 1)
    {
        D2MonsterDataStrc* pData = pUnit->pMonsterData;
        return !pData ? 0 : pData->pMonInteract;
    }
    return 0;
}

// 0x00572EA0
void __fastcall MONSTERAI_SetInteractTrading(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    D2MonsterInteractStrc* pList = GetInteractions(pUnit);
    D2InteractInfoStrc* pEntry = pList->pInteractInfo;
    while (pEntry)
    {
        if (pEntry->pUnit == pTarget)
        {
            if (pEntry->nInteract == 1)
                pEntry->nInteract = 2;
            return;
        }
        pEntry = pEntry->pNext;
    }
}

// 0x00572EE0
int __fastcall MONSTERAI_IsTrading(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    D2MonsterInteractStrc* pList = GetInteractions(pUnit);
    D2InteractInfoStrc* pEntry = pList->pInteractInfo;
    while (pEntry)
    {
        if (pEntry->pUnit == pTarget)
            return pEntry->nInteract == 2;
        pEntry = pEntry->pNext;
    }
    return 0;
}

// 0x00572F20
void __fastcall MONSTERAI_EndNpcInteraction(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pNpc, D2MonsterInteractStrc* pMonInteract)
{
    QUESTS_NPCDeactivate(pGame, pPlayer, pNpc);

    D2InteractInfoStrc* pPrevious = 0;
    for (D2InteractInfoStrc* pInteractInfo = pMonInteract->pInteractInfo; pInteractInfo; pInteractInfo = pInteractInfo->pNext)
    {
        if (pInteractInfo->pUnit == pPlayer)
        {
            if (pInteractInfo->nInteract >= 1)
            {
                if (!pPrevious)
                {
                    pMonInteract->pInteractInfo = pInteractInfo->pNext;
                }
                else
                {
                    pPrevious->pNext = pInteractInfo->pNext;
                }

                int nUnitType;
                int nUnitGUID;
                if (SUNIT_GetInteractInfo(pPlayer, &nUnitType, &nUnitGUID) && nUnitType == 1)
                {
                    SUNIT_ResetInteractInfo(pPlayer);
                }

                FOG_FreePool(pGame->pMemoryPool, pInteractInfo, ".\\MONSTER\\MonsterAI.cpp", 651, 0);
                if (!pMonInteract->pInteractInfo)
                {
                    SUNITPROXY_FreeNpcGamble(pGame, pNpc, pPlayer);
                }
                return;
            }

            if (pInteractInfo->nInteract == 0)
            {
                if (!pPrevious)
                {
                    pMonInteract->pInteractInfo = pInteractInfo->pNext;
                }
                else
                {
                    pPrevious->pNext = pInteractInfo->pNext;
                }

                int nUnitType;
                int nUnitGUID;
                if (SUNIT_GetInteractInfo(pPlayer, &nUnitType, &nUnitGUID) && nUnitType == 1)
                {
                    SUNIT_ResetInteractInfo(pPlayer);
                }

                FOG_FreePool(pGame->pMemoryPool, pInteractInfo, ".\\MONSTER\\MonsterAI.cpp", 686, 0);
                return;
            }
        }

        pPrevious = pInteractInfo;
    }
}

// 0x00573020
void __fastcall MONSTERAI_StartNpcInteraction(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2MonsterInteractStrc* pMonInteract, char nQuestFlags)
{
    MONSTERAI_TryStartNpcInteraction(pGame, pMonInteract, nQuestFlags, pTarget, pUnit);
}

static inline D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        return &sgptDataTables->pMonStatsTxt[nMonsterId];
    }
    return 0;
}

static inline unsigned int MONSTERS_CheckMonStatsFlag(D2MonStatsTxt* pMonStatsTxtRecord, int nFlag)
{
    if (!pMonStatsTxtRecord)
    {
        return 0;
    }
    return pMonStatsTxtRecord->nMonStatsFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

static inline D2MonsterDataStrc* MONSTERS_GetMonsterData(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
    {
        return pUnit->pMonsterData;
    }
    return 0;
}

// 0x00573040
static int MONSTERAI_CanSwitchAi(D2UnitStrc* pUnit)
{
    const int nType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nType == UNIT_MONSTER)
    {
        if (MONSTERS_CheckMonStatsFlag(DATATBLS_GetMonStatsTxtRecord(pUnit->dwClassId), MONSTATSFLAGINDEX_SWITCHAI))
        {
            return 1;
        }
    }
    return 0;
}

// 0x00573090
int __fastcall MONSTERAI_SetTargetOverride(D2UnitStrc* pUnit, int nState, int nValue)
{
    const int nType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nType == UNIT_MONSTER && nState < 5 && MONSTERAI_CanSwitchAi(pUnit))
    {
        D2MonsterDataStrc* pMonsterData = MONSTERS_GetMonsterData(pUnit);
        if (pMonsterData)
        {
            pMonsterData->nAiState = nState;
            pMonsterData->nAiValue = nValue;
            return 1;
        }
    }
    return 0;
}

static inline D2MonsterDataStrc* MONSTERS_GetMonsterDataInline(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
    {
        return pUnit->pMonsterData;
    }

    return 0;
}

// 0x005730E0
int __fastcall MONSTERAI_GetTargetOverrideType(D2UnitStrc* pUnit)
{
    const int nUnitType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nUnitType == UNIT_MONSTER)
    {
        D2MonsterDataStrc* pMonsterData = MONSTERS_GetMonsterDataInline(pUnit);
        if (pMonsterData)
        {
            return pMonsterData->nAiState;
        }
    }

    return 0;
}

// 0x00573100
int __fastcall MONSTERAI_GetTargetOverrideGUID(D2UnitStrc* pUnit)
{
    const int nUnitType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nUnitType == UNIT_MONSTER)
    {
        D2MonsterDataStrc* pMonsterData = MONSTERS_GetMonsterDataInline(pUnit);
        if (pMonsterData)
        {
            return pMonsterData->nAiValue;
        }
    }

    return 0;
}

// 0x00573120
void __fastcall MONSTERAI_ClearTargetOverride(D2UnitStrc* pUnit)
{
    const int nUnitType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nUnitType == UNIT_MONSTER)
    {
        D2MonsterDataStrc* pMonsterData = MONSTERS_GetMonsterDataInline(pUnit);
        if (pMonsterData)
        {
            pMonsterData->nAiState = 0;
            pMonsterData->nAiValue = 0;
        }
    }
}

static inline D2MonStatsTxt* MONSTERS_GetMonStatsTxtRecordFromUnitInline(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData)
    {
        return (D2MonStatsTxt*)pUnit->pMonsterData->pMonstatsTxt;
    }

    return 0;
}

// 0x00573140
int __fastcall MONSTERAI_IsInteractionReady(D2UnitStrc* pNpc, D2UnitStrc* pPlayer)
{
    if (!pNpc)
    {
        return 0;
    }

    const int nUnitType = pNpc ? pNpc->dwUnitType : UNIT_INVALID;
    if (nUnitType != UNIT_MONSTER)
    {
        return 0;
    }

    D2MonsterDataStrc* pMonsterData = MONSTERS_GetMonsterDataInline(pNpc);
    if (!pMonsterData)
    {
        return 0;
    }

    if (!pMonsterData->pMonInteract)
    {
        return 0;
    }

    for (D2InteractInfoStrc* pInteractInfo = pMonsterData->pMonInteract->pInteractInfo; pInteractInfo; pInteractInfo = pInteractInfo->pNext)
    {
        if (pInteractInfo->pUnit == pPlayer)
        {
            return pInteractInfo->nInteract >= 1;
        }
    }

    return 1;
}

static inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return !pUnit ? 6 : pUnit->dwUnitType;
}

static inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    return !pUnit ? -1 : pUnit->dwUnitId;
}

static inline void MONSTER_SetComponent(D2UnitStrc* pUnit, int nComponent, unsigned char nValue)
{
    if (UNITS_GetUnitType(pUnit) == 1)
    {
        D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
        if (pMonsterData)
        {
            pMonsterData->nComponent[nComponent] = nValue;
        }
    }
}

// 0x00573270
void __fastcall MONSTERAI_AssignHireling(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pUnit, unsigned short nSaveVersion, D2MercDataStrc* pMercData, int bDead)
{
    if (!pPlayer || !pUnit || !pMercData || pPlayer->dwUnitType != UNIT_PLAYER)
    {
        return;
    }

    pUnit->dwFlags |= 0x4020200;

    SUNIT_SetAlignment(pUnit, 2, 0);

    if (!bDead)
    {
        D2GAME_UpdateSummonAI(pGame, pUnit, 0, pPlayer->dwNodeIndex);
    }

    D2UnitStrc* pPet = PLAYERPETS_GetFirstPetByType(pGame, pPlayer, 7, 1);
    if (pPet)
    {
        D2GAME_PACKETS_SendPacket0x9B(UnitGetClient(pPlayer, ".\\MONSTER\\MonsterAI.cpp", 0x52), 0xFFFF, 0);

        AIGENERAL_SetOwnerData(pGame, pPet, -1, 1, 0, 0);
        PLAYERPETS_RemovePet(pGame, pPlayer, UNITS_GetUnitId(pPet), 0);
        DUNGEON_AllocDrlgDelete(UNITS_GetRoom(pPet), 1, UNITS_GetUnitId(pPet));
        SUNIT_RemoveUnit(pGame, pPet);
    }

    D2HirelingInitStrc hirelingInit;
    D2PetInfoStrc petInfo;
    petInfo.nSeed = pMercData->dwSeed;
    petInfo.nName = pMercData->nMercName;
    const int nAct = MONSTERS_GetActFromHirelingTxt(pGame->bExpansion, 0, pMercData->nMercName);
    const int nDifficulty = pGame->nDifficulty;
    if (!MONSTERS_HirelingInit(pGame->bExpansion, pPlayer, pMercData->dwSeed, nAct, nDifficulty, &hirelingInit))
    {
        return;
    }

    petInfo.nHirelingId = hirelingInit.nId;
    PLAYERPETS_AddPetWithInfo(pGame, pPlayer, pUnit, 7, &petInfo);

    pUnit->dwFlags |= 0x80000000;
    AIGENERAL_SetOwnerData(pGame, pUnit, pPlayer->dwUnitId, UNITS_GetUnitType(pPlayer), 0, 0);

    if (nSaveVersion == 0xFFFF)
    {
        const int nLevel = hirelingInit.nLevel;
        const int nHirelingId = (unsigned short)hirelingInit.nId;
        if (!DATATBLS_GetHirelingTxtRecordFromIdAndLevel(pGame->bExpansion, nHirelingId, hirelingInit.nLevel))
        {
            return;
        }

        STATLIST_SetUnitStat(pUnit, STAT_EXPERIENCE, hirelingInit.nExperience, 0);
        MONSTERAI_UpdateMercStatsAndSkills(pGame, pPlayer, pUnit, nLevel);
        MONSTERAI_SendMercStats(pGame, pPlayer, 1);
    }

    D2GAME_BOSSES_AssignUMod(pGame, pUnit, 0x13, 0);

    MONSTER_SetComponent(pUnit, 0, 0);
    MONSTER_SetComponent(pUnit, 5, 0);
    MONSTER_SetComponent(pUnit, 6, 0);
    MONSTER_SetComponent(pUnit, 7, 0);
    MONSTER_SetComponent(pUnit, 1, 0);
}

// 0x00573180
void __fastcall MONSTERAI_CloseNpcInteractions(D2GameStrc* pGame, D2UnitStrc* pMonster, void(__fastcall* pCallback)(D2UnitStrc*), char bClientSide)
{
    if (!pMonster)
    {
        return;
    }

    const int nType = pMonster ? pMonster->dwUnitType : UNIT_INVALID;
    if (nType != UNIT_MONSTER)
    {
        return;
    }

    if (!pMonster->pMonsterData)
    {
        return;
    }

    D2MonsterInteractStrc* pMonInteract = pMonster->pMonsterData->pMonInteract;
    if (!pMonInteract)
    {
        return;
    }

    D2InteractInfoStrc* pInteractInfo = pMonInteract->pInteractInfo;
    while (pInteractInfo)
    {
        D2InteractInfoStrc* pNext = pInteractInfo->pNext;
        SCMD_SendInteractionTarget(UnitGetClient(pInteractInfo->pUnit, ".\\MONSTER\\MonsterAI.cpp", 860), 0x62, UNIT_MONSTER, GAME_GetUnitGUID(pMonster), 0);

        int nInteractType;
        int nInteractGUID;
        if (!bClientSide || (SUNIT_GetInteractInfo(pInteractInfo->pUnit, &nInteractType, &nInteractGUID) && nInteractType == UNIT_MONSTER && nInteractGUID == GAME_GetUnitGUID(pMonster)))
        {
            SUNIT_ResetInteractInfo(pInteractInfo->pUnit);
        }

        if (pCallback)
        {
            pCallback(pInteractInfo->pUnit);
        }

        FOG_FreePool(pGame->pMemoryPool, pInteractInfo, ".\\MONSTER\\MonsterAI.cpp", 875, 0);
        pInteractInfo = pNext;
    }

    pMonInteract->pInteractInfo = 0;
}

