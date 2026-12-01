#include "D2Game.h"
#include "D2GameTypes.h"
#include "D2Structs.h"
#include "D2UnitData.h"
#include "D2QuestData.h"
#include "D2MonsterIds.h"
#include "D2LanguageNames.h"

#include "D2GameFuncs.h"


unsigned int gdwAct5Q2RuneCodes[3] = { 0x20373072, 0x20383072, 0x20393072 }; // 0x00732FEC

D2NPCMessageTableStrc gaAct5IntroNpcMessages[4] = { // 0x00732FF8
    {
        {
            { MONSTER_DREHYA, 20014, 0, 0 },
            { MONSTER_MALAH, 20037, 0, 0 },
            { MONSTER_NIHLATHAK, 20053, 0, 0 },
            { MONSTER_QUAL_KEHK, 20065, 0, 0 },
            { MONSTER_CAIN6, 20003, 0, 0 }
        },
        5
    },
    {
        {
            { MONSTER_DREHYA, 20014, 0, 0 },
            { MONSTER_MALAH, 20039, 0, 0 },
            { MONSTER_NIHLATHAK, 20054, 0, 0 },
            { MONSTER_QUAL_KEHK, 20067, 0, 0 },
            { MONSTER_CAIN6, 20003, 0, 0 }
        },
        5
    },
    {
        {
            { MONSTER_DREHYA, 20014, 0, 0 },
            { MONSTER_MALAH, 20038, 0, 0 },
            { MONSTER_NIHLATHAK, 20055, 0, 0 },
            { MONSTER_QUAL_KEHK, 20066, 0, 0 },
            { MONSTER_CAIN6, 20003, 0, 0 }
        },
        5
    },
    {
        {
            { -1, 0, 0, 2 }
        },
        0
    }
};

// 0x00586B50
void __fastcall ACT5Intro_Callback00_NpcActivate(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    int nNpcId = !pQuestArg->pTarget ? -1 : pQuestArg->pTarget->dwClassId;
    int nPlayerClass = !pQuestArg->pPlayer ? -1 : pQuestArg->pPlayer->dwClassId;

    int nSpecialIntroClass1 = 7;
    int nSpecialIntroClass2 = 7;
    switch (nNpcId)
    {
    case 513:
        nSpecialIntroClass1 = 4;
        nSpecialIntroClass2 = 1;
        break;
    case 514:
        nSpecialIntroClass1 = 6;
        nSpecialIntroClass2 = 2;
        break;
    case 515:
        nSpecialIntroClass1 = 5;
        nSpecialIntroClass2 = 3;
        break;
    case 512:
    case 520:
        break;
    default:
        return;
    }

    if (PLRINTRO_GetQuestIntroFlag(pQuestArg->pPlayer, pQuestArg->pGame, nNpcId))
    {
        return;
    }

    if (nPlayerClass == nSpecialIntroClass1)
    {
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 1);
    }
    else if (nPlayerClass == nSpecialIntroClass2)
    {
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 2);
    }
    else
    {
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 0);
    }
}

// 0x00586C40
bool __fastcall ACT5Intro_StatusFilterCallback(D2QuestDataStrc* quest, D2UnitStrc* player, D2BitBufferStrc* globalFlags, D2BitBufferStrc* flags, unsigned char* status)
{
    *status = 0;
    return false;
}

// 0x00586C50
bool __fastcall ACT5Intro_ActiveFilterCallback(D2QuestDataStrc* pQuest, int nNpcId, D2UnitStrc* pPlayer, D2BitBufferStrc* pQuestFlags, D2UnitStrc* pNPC)
{
    if (nNpcId == MONSTER_MALAH && !PLRINTRO_GetQuestIntroFlag(pPlayer, pQuest->pGame, MONSTER_MALAH))
    {
        return true;
    }

    return false;
}


D2QuestDataStrc* __fastcall QUESTS_GetQuestData(D2GameStrc* pGame, int nId); // 0x00543640

void __fastcall ACT5Intro_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg); // 0x0058E990

// 0x0058E990
void __fastcall ACT5Intro_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const short nMessageIndex = pQuestArg->nMessageIndex;

    switch (pQuestArg->nOldLevel)
    {
    case 520:
    {
        if (nMessageIndex == 20003)
        {
            PLRINTRO_SetQuestIntroFlag(pQuestArg->pPlayer, pQuestArg->pGame, pQuestArg->nOldLevel);
        }
        return;
    }
    case 512:
    {
        if (nMessageIndex == 20014)
        {
            PLRINTRO_SetQuestIntroFlag(pQuestArg->pPlayer, pQuestArg->pGame, pQuestArg->nOldLevel);
        }
        return;
    }
    case 513:
    {
        if (nMessageIndex == 20039 || nMessageIndex == 20038 || nMessageIndex == 20037)
        {
            PLRINTRO_SetQuestIntroFlag(pQuestArg->pPlayer, pQuestArg->pGame, pQuestArg->nOldLevel);

            D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pQuestArg->pGame, 31);
            if (!pQuest || pQuest->fState)
            {
                return;
            }

            if (!pQuest->bNotIntro)
            {
                return;
            }

            pQuest->fState = 1;
        }
        return;
    }
    case 514:
    {
        if (nMessageIndex == 20054 || nMessageIndex == 20053 || nMessageIndex == 20055)
        {
            PLRINTRO_SetQuestIntroFlag(pQuestArg->pPlayer, pQuestArg->pGame, pQuestArg->nOldLevel);
        }
        return;
    }
    case 515:
    {
        if (nMessageIndex == 20067 || nMessageIndex == 20066 || nMessageIndex == 20065)
        {
            PLRINTRO_SetQuestIntroFlag(pQuestArg->pPlayer, pQuestArg->pGame, pQuestArg->nOldLevel);
        }
        return;
    }
    default:
        break;
    }
}

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize);


// 0x0058EA50
void __fastcall ACT5Intro_InitQuestData(D2QuestDataStrc* pQuestData)
{
    memset(pQuestData->pCallback, 0x00, sizeof(pQuestData->pCallback));
    pQuestData->pCallback[0] = ACT5Intro_Callback00_NpcActivate;
    pQuestData->pCallback[11] = ACT5Intro_Callback11_ScrollMessage;
    pQuestData->pNPCMessages = gaAct5IntroNpcMessages;
    pQuestData->bActive = 1;
    pQuestData->fState = 0;
    pQuestData->fLastState = 0;
    pQuestData->pQuestDataEx = 0;
    pQuestData->eFilter = 42;
    pQuestData->pfStatusFilter = ACT5Intro_StatusFilterCallback;
    pQuestData->pfActiveFilter = ACT5Intro_ActiveFilterCallback;
}
