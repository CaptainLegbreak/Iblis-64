#include "D2Game.h"
#include "D2UnitData.h"
#include "D2GameStrc.h"
#include "D2MonsterIds.h"
#include "D2CommonApi.h"
#include "D2QuestData.h"

// 0x00596BB0
bool __fastcall ACT3Q7_StatusFilterCallback(D2QuestDataStrc* pQuest, D2UnitStrc* pPlayer, D2BitBufferStrc* pGlobalFlags, D2BitBufferStrc* pFlags, unsigned char* pStatus)
{
    return false;
}

#define QFLAG_REWARDGRANTED 0

#define QFLAG_REWARDPENDING 1

struct D2PlayerDataStrc;

D2QuestDataStrc* __fastcall QUESTS_GetQuestData(D2GameStrc* pGame, int nId); // 0x00543640


enum D2QuestConstants
{
    QUEST_A1Q1_DENOFEVIL = 1,
    QUESTSTATEFLAG_A1Q1 = 1,
    QFLAG_PRIMARYGOALDONE = 13,
};

#include "D2GameFuncs.h"

// 0x00596BC0
bool __fastcall ACT1Q7_ActiveFilterCallback(D2QuestDataStrc* pQuest, int nNpcId, D2UnitStrc* pPlayer, D2BitBufferStrc* pQuestFlags, D2UnitStrc* pNPC)
{
    if (nNpcId != MONSTER_NAVI || !QUESTS_GetQuestData(pQuest->pGame, QUEST_A1Q1_DENOFEVIL)->bNotIntro || QUESTS_GetGlobalState(pQuest->pGame, QUESTSTATEFLAG_A1Q1, QFLAG_PRIMARYGOALDONE))
    {
        return false;
    }

    D2GameStrc* pGame = pQuest->pGame;
    D2BitBufferStrc* pFlags = UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];

    if (!QUESTRECORD_GetQuestState(pFlags, QUESTSTATEFLAG_A1Q1, QFLAG_REWARDGRANTED)
        && !QUESTRECORD_GetQuestState(pFlags, QUESTSTATEFLAG_A1Q1, QFLAG_PRIMARYGOALDONE)
        && !QUESTRECORD_GetQuestState(pFlags, QUESTSTATEFLAG_A1Q1, QFLAG_REWARDPENDING))
    {
        return true;
    }

    return false;
}

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize);

D2NPCMessageTableStrc gaAct1Q7NpcMessages[6] = { // 0x00738778
    {
        {
            { MONSTER_NAVI, 59, 0, 1 }
        },
        1
    },
    {
        {
            { MONSTER_NAVI, 60, 0, 1 }
        },
        1
    },
    {
        {
            { MONSTER_NAVI, 61, 0, 1 }
        },
        1
    },
    {
        {
            { MONSTER_NAVI, 62, 0, 1 }
        },
        1
    },
    {
        {
            { MONSTER_NAVI, 63, 0, 1 }
        },
        1
    },
    {
        {
            { -1, 0, 0, 2 }
        },
        0
    }
};

// 0x00596C40
void __fastcall ACT1Q7_InitQuestData(D2QuestDataStrc* pQuestData)
{
    memset(pQuestData->pCallback, 0x00, sizeof(pQuestData->pCallback));
    pQuestData->pCallback[0] = ACT1Q7_Callback00_NpcActivate;
    pQuestData->pCallback[8] = ACT1Q6_EmptyCallback;
    pQuestData->pNPCMessages = gaAct1Q7NpcMessages;
    pQuestData->bActive = 1;
    pQuestData->fState = 0;
    pQuestData->fLastState = 0;
    pQuestData->eFilter = 29;
    pQuestData->pfStatusFilter = ACT3Q7_StatusFilterCallback;
    pQuestData->pfActiveFilter = ACT1Q7_ActiveFilterCallback;
}


