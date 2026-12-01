#include "D2StateIds.h"
#include "D2SkillIds.h"
#include "D2StatIds.h"
#include "D2MonModes.h"
#include "D2PlayerModes.h"
#include "D2Game.h"
#include "D2Structs.h"
#include "D2LevelTxt.h"
#include "D2Path.h"
#include "D2DataTbls.h"
#include "D2GameStrc.h"
#include "D2GameAux.h"
#include "D2Txt.h"
#include "D2GameTypes.h"
#include "D2MonsterIds.h"
#include "D2UnitData.h"
#include "D2GameCallbackArgs.h"
#include "D2AiCallbackArgs.h"
#include "FogApi.h"
#include "D2CommonApi.h"

struct D2MonStatsTxt;

struct D2LevelsTxt;

#include "D2GameFuncs.h"
#include "D2CommonApi2.h"
#include "D2ClientApi.h"
#include "D2GameDecls.h"


typedef D2UnitStrc* (__fastcall* AITARGETCALLBACK)(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, void*);


int __fastcall AITHINK_TryBossTauntOnSight(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005B1140

int __fastcall AITHINK_TryTeleportAway(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005B11F0


D2UnitStrc* __fastcall AIUTIL_FindTargetWithCallback(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg, AITARGETCALLBACK pfnCallback, int nCallbackId); // 0x005DD0B0


#define ASSERT(expr,line) if (!(expr)) { FOG_DisplayHalt("",FOG_GetReturnAddress(),line); exit(-1); }

#define AI_PARAM(n) (pMonStatsTxt->wAiParam[n][pGame->nDifficulty])

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }


struct D2AiTableStrc;

struct D2StaticPathStrc;

struct D2AiCmdStrc;

struct D2SkillsTxt;

union D2SeedStrc;

struct D2UnitStrc;

struct D2AiControlStrc;

struct D2DataTablesStrc;

struct D2GameStrc;

struct D2AiTickParamStrc;

struct D2CoordStrc;

struct D2SuperUniquesTxt;

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void*,int,D2_SIZE_T);

typedef void (__fastcall* AiFn)(D2GameStrc*,D2UnitStrc*,D2AiTickParamStrc*);

struct D2AiTableStrc
{
    int unk00;
    AiFn init;
    AiFn function;
    AiFn alternate;
};

extern const char gszEmptyString[]; // 0x006CC837


__declspec(noreturn) void __cdecl exit(int); // 0x00681E09

extern "C" __declspec(dllimport) int __stdcall IsBadCodePtr(void*);


const D2AiTableStrc* __fastcall AITHINK_GetAiTableRecord(D2UnitStrc*,int); // 0x005B15D0


void __fastcall AITHINK_Fn001_100_Idle_Buffy(D2GameStrc*,D2UnitStrc*,D2AiTickParamStrc*); // 0x005B0CD0

extern "C" const char gszEmptyAssertText; // 0x006CC837

#define PATHTYPE_TOWARD 2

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

// 0x005B0BD0
int __fastcall AITHINK_GetSquaredDistance(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2)
{
    const int nXDiff = CLIENTS_GetUnitXInline(pUnit1) - CLIENTS_GetUnitXInline(pUnit2);
    const int nYDiff = CLIENTS_GetUnitYInline(pUnit1) - CLIENTS_GetUnitYInline(pUnit2);
    return nXDiff * nXDiff + nYDiff * nYDiff;
}

// 0x005B0CC0
void __stdcall AITHINK_Fn000(int nUnused1)
{
}

// 0x005B0CD0
void __fastcall AITHINK_Fn001_100_Idle_Buffy(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    if (UNITS_GetRoom(pUnit))
    {
        AITACTICS_IdleInNeutralMode(pGame, pUnit, 200);
    }
}


// 0x005B0D00
D2UnitStrc* __fastcall AITHINK_TargetCallback_Panther(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, void* pCallbackArg)
{
    D2PantherAiCallbackArgStrc* pArg = (D2PantherAiCallbackArgStrc*)pCallbackArg;

    if (!pTarget || pTarget->dwUnitType != UNIT_MONSTER || pUnit == pTarget)
    {
        return 0;
    }

    if (CUNIT_GetMonsterBaseId(pUnit) != CUNIT_GetMonsterBaseId(pTarget) || MONSTERS_IsDead(pTarget))
    {
        return 0;
    }

    const int nDistance = AITHINK_GetSquaredDistance(pUnit, pTarget);
    if (nDistance >= pArg->nDistance)
    {
        return 0;
    }

    pArg->pTarget = pTarget;
    pArg->nDistance = nDistance;
    return 0;
}

// 0x005B0D60
int __fastcall AITHINK_GetSpecialStateFromAiControl(D2AiControlStrc* pAiControl)
{
    return pAiControl->nAiSpecialState;
}

// 0x005B0D70
void __fastcall AITHINK_SetAiControlParams(D2AiControlStrc* pAiControl, int nParam0, int nParam1, int nParam2)
{
    if (!pAiControl)
    {
        return;
    }
    if (nParam0 != -666)
    {
        pAiControl->dwAiParam[0] = nParam0;
    }
    if (nParam1 != -666)
    {
        pAiControl->dwAiParam[1] = nParam1;
    }
    if (nParam2 != -666)
    {
        pAiControl->dwAiParam[2] = nParam2;
    }
}

// 0x005B0DA0
int __fastcall AITHINK_CanUnitSwitchAi(D2UnitStrc* pUnit, D2MonStatsTxt* pMonStatsTxtRecord, int nAiSpecialState, int bCheckIfSuperUnique)
{
    if (nAiSpecialState == 0)
    {
        return 1;
    }

    if (nAiSpecialState != 10 && nAiSpecialState != 11 && nAiSpecialState != 12)
    {
        return 1;
    }

    if (bCheckIfSuperUnique && MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 2))
    {
        return 0;
    }

    if (!pUnit)
    {
        return UNITS_CanSwitchAI(-1);
    }

    return UNITS_CanSwitchAI(pUnit->dwClassId);
}

// 0x005B0E00
void __fastcall AITHINK_ExecuteAiFn(D2GameStrc* pGame, D2UnitStrc* hUnit, D2AiControlStrc* pAiControl, int nAiSpecialState)
{
    ASSERT(!STATES_CheckState(hUnit, STATE_UNINTERRUPTABLE), 422);

    if (!pGame || !hUnit || !pAiControl || nAiSpecialState >= 18 || (!hUnit ? 6 : hUnit->dwUnitType) != 1)
    {
        return;
    }

    const int nClassId = hUnit->dwClassId;
    if (nClassId >= sgptDataTables->nMonStatsTxtRecordCount)
    {
        nAiSpecialState = 1;
    }

    if (pAiControl->pAiParamFn)
    {
        const D2AiTableStrc* pAiTableRecord = AITHINK_GetAiTableRecord(hUnit, pAiControl->nAiSpecialState);
        if ((AiFn)pAiControl->pAiParamFn == pAiTableRecord->function && pAiTableRecord->alternate)
        {
            pAiControl->nAiSpecialState = nAiSpecialState;
            pAiControl->pAiParamFn = (void*)pAiTableRecord->alternate;
            return;
        }
    }

    memset(pAiControl->dwAiParam, 0, 3 * sizeof(int));

    AIGENERAL_FreeAllAiCommands(pGame, hUnit);

    const D2AiTableStrc* __restrict pAiTableRecord = AITHINK_GetAiTableRecord(hUnit, nAiSpecialState);
    if (!pAiTableRecord)
    {
        return;
    }

    if (pAiTableRecord->init)
    {
        D2AiTickParamStrc aiTickParam = {};
        aiTickParam.pAiControl = pAiControl;
        aiTickParam.pMonstatsTxt = DATATBLS_GetMonStatsTxtRecord(nClassId);
        aiTickParam.pMonstats2Txt = UNITS_GetMonStats2TxtRecordFromMonsterId(nClassId);
        if (!aiTickParam.pMonstatsTxt || !aiTickParam.pMonstats2Txt)
        {
            return;
        }

        pAiTableRecord->init(pGame, hUnit, &aiTickParam);
    }

    AiFn pAiParamFn = pAiTableRecord->function;
    if (!pAiParamFn)
    {
        pAiParamFn = AITHINK_Fn001_100_Idle_Buffy;
    }

    pAiControl->nAiSpecialState = nAiSpecialState;
    pAiControl->pAiParamFn = (void*)pAiParamFn;

    ASSERT(!IsBadCodePtr((void*)pAiParamFn), 498);
}


struct D2DoorObjectAiCallbackArgStrc;


#define MONSTATSFLAGINDEX_OPENDOORS 3

int __fastcall AITHINK_TryOpenNearbyDoor(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005B0F50

extern const unsigned int gdwBitMasks[]; // 0x006CE268

// 0x005B0F50
int __fastcall AITHINK_TryOpenNearbyDoor(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    if (BITARRAY_CHECK(pAiTickParam->pMonstatsTxt->nMonStatsFlags, MONSTATSFLAGINDEX_OPENDOORS) && PATH_GetCollidedWithMask(pUnit->pDynamicPath) & 0x800)
    {
        D2DoorObjectAiCallbackArgStrc arg;
        arg.pDoor = 0;
        arg.nDistance = 9;

        AIUTIL_FindTargetWithCallback(pGame, pUnit, &arg, 0, 8);

        D2UnitStrc* pDoor = arg.pDoor;
        if (pDoor)
        {
            const int nClassId = (pDoor ? pDoor->dwClassId : -1);
            if (DATATBLS_GetObjectsTxtRecord(nClassId)->nMonsterOK)
            {
                const int nDoorId = (pDoor ? pDoor->dwUnitId : -1);
                OBJMODE_OperateObjectInRange(pGame, pUnit, 2, nDoorId);
                AITACTICS_IdleInNeutralMode(pGame, pUnit, 5);
                return 1;
            }
        }
    }

    return 0;
}


int __fastcall D2GAME_AICORE_MinionLeash(D2GameStrc* pGame, D2UnitStrc* pMonster, D2AiTickParamStrc* pAiTickParam); // 0x005B0FF0


static inline int CanWalk(D2UnitStrc* pMonster)
{
    return MONSTERUNIQUE_TestMonModeFlag(!pMonster ? -1 : pMonster->dwClassId, 2);
}

// 0x005B0FF0
int __fastcall D2GAME_AICORE_MinionLeash(D2GameStrc* pGame, D2UnitStrc* pMonster, D2AiTickParamStrc* pAiTickParam)
{
    int nOwnerGUID = 0;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    // volatile below only makes pAiControl live in memory (the original spills it, keeping pGame in a register).
    // Reading (c2force, plain form 198/237): pAiControl takes edi in round 1 (priority 43, pGame 22); below pGame
    // (--prio 1:pAiControl:-22) it is 232/237, with the held -1 constant left (the game compares with an immediate).
    nOwnerGUID = *(volatile int*)&pAiControl->dwOwnerGUID;
    if (nOwnerGUID == -1)
        return 0;
    if (!CanWalk(pMonster))
    {
        pAiControl->dwOwnerGUID = -1;
        return 0;
    }
    nOwnerGUID = pAiControl->dwOwnerGUID;
    D2UnitStrc* pOwner = SUNIT_GetServerUnit(pGame, !pAiControl ? 6 : pAiControl->dwOwnerType, nOwnerGUID);
    if (!pOwner)
    {
        (*(D2AiControlStrc* volatile*)&pAiControl)->dwOwnerGUID = -1;
        return 0;
    }
    if (SUNIT_IsDead(pOwner))
    {
        (*(D2AiControlStrc* volatile*)&pAiControl)->dwOwnerGUID = -1;
        return 0;
    }
    const int nDistance = AIUTIL_GetDistanceToCoordinates_FullUnitSize(pMonster, pOwner);
    if (nDistance <= 1 && (*(D2AiControlStrc* volatile*)&pAiControl)->dwOwnerType == 0)
    {
        if (AITACTICS_WalkAwayFromTarget(pGame, pMonster, pOwner, 19, 1))
            return 1;
    }
    else
    {
        if (nDistance <= 20)
            return 0;
        AITACTICS_SetAiParam(pMonster, 7, 0, 40);
    }
    D2GAME_AICORE_WalkToOwner(pGame, pMonster, pOwner, 19);
    return 1;
}

int __fastcall AITHINK_CheckAiTickPreconditions(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005B10E0

// 0x005B10E0
int __fastcall AITHINK_CheckAiTickPreconditions(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    if (STATES_CheckState(pUnit, STATE_STUNNED))
    {
        AITACTICS_IdleInNeutralMode(pGame, pUnit, 3);
        return 1;
    }

    if (AITHINK_TryOpenNearbyDoor(pGame, pUnit, pAiTickParam))
    {
        return 1;
    }

    return D2GAME_AICORE_MinionLeash(pGame, pUnit, pAiTickParam) != 0;
}

// 0x005B1140
int __fastcall AITHINK_TryBossTauntOnSight(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int bBoss = MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 8) || MONSTERS_IsBoss(0, pUnit);
    if (pUnit && pUnit->dwClassId >= 0 && pUnit->dwClassId < sgptDataTables->nMonStatsTxtRecordCount && pUnit->dwClassId == 250 || bBoss)
    {
        if (pAiTickParam->nTargetDistance < 20u && pAiTickParam->pTarget && pAiTickParam->pTarget->dwUnitType == UNIT_PLAYER && !AIUTIL_CheckAiControlFlag(pAiTickParam->pAiControl, 0x10))
        {
            SUNIT_AttachSound(pUnit, 16, 0);
            AIUTIL_ToggleAiControlFlag(pAiTickParam->pAiControl, 0x10, 1);
            AITACTICS_IdleInNeutralMode(pGame, pUnit, 20);
            return 1;
        }
    }
    return 0;
}



static inline unsigned int SEED_RollRandomNumberInline(D2SeedStrc* pSeed)
{
    const unsigned __int64 lSeed = pSeed->nHighSeed + 0x6AC690C5i64 * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

// 0x005B11F0
int __fastcall AITHINK_TryTeleportAway(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    if (SUNIT_IsDead(pUnit))
    {
        return 0;
    }

    if (!AIUTIL_CheckAiControlFlag(pAiTickParam->pAiControl, 0x20))
    {
        return 0;
    }

    if ((int)(SEED_RollRandomNumberInline(&pUnit->pSeed) % 100) >= 40)
    {
        return 0;
    }

    const int nId = CUNIT_GetMonsterBaseId(pUnit);
    const int nBaseId = (nId >= 0 && nId < sgptDataTables->nMonStatsTxtRecordCount) ? nId : -1;

    int bNoHeal = MONSTERUNIQUE_CheckMonStatsFlag(!pUnit ? -1 : pUnit->dwClassId, 1);
    if (nBaseId == MONSTER_BIGHEAD1 || nBaseId == MONSTER_COUNCILMEMBER1 || nBaseId == MONSTER_BAALHIGHPRIEST)
    {
        bNoHeal = 1;
    }

    const int nLifePct = UNITS_GetCurrentLifePercentage(pUnit);
    if (nLifePct >= 30)
    {
        if (bNoHeal)
        {
            return 0;
        }

        if ((unsigned int)pAiTickParam->nTargetDistance >= 10)
        {
            return 0;
        }
    }

    if ((int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100) < 15)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        D2RoomCoordListStrc* pCoordList = DUNGEON_GetRoomCoordListAtSubtile(pRoom, CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit));
        int nX;
        int nY;
        if (MONSTERREGION_FindSpawnLocation(pGame, pRoom, pCoordList, nBaseId, &nX, &nY, 0))
        {
            D2ActiveRoomStrc* pTargetRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
            if (pTargetRoom && !DUNGEON_IsRoomInTown(pTargetRoom))
            {
                if (nLifePct < 30 && (int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100) < 25 && !STATES_CheckState(pUnit, STATE_PREVENTHEAL))
                {
                    int nHeal = STATLIST_UnitGetStatValue(pUnit, 12, 0) << 8;
                    const int nLife = STATLIST_UnitGetStatValue(pUnit, STAT_HITPOINTS, 0);
                    const int nMaxLife = STATLIST_GetMaxLifeFromUnit(pUnit);
                    if (nLife + nHeal > nMaxLife)
                    {
                        nHeal = nMaxLife - nLife;
                    }
                    STATLIST_AddUnitStat(pUnit, STAT_HITPOINTS, nHeal, 0);
                }

                AITACTICS_UseSkill(pGame, pUnit, 4, SKILL_MONTELEPORT, 0, nX, nY);
                return 1;
            }
        }
    }

    return 0;
}

int __fastcall AITHINK_HandleMonsterAiPreActions(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005B13E0

struct D2AiCallback11ArgStrc;

// 0x005B13E0
int __fastcall AITHINK_HandleMonsterAiPreActions(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    if (!pAiTickParam->pTarget)
    {
        return 0;
    }

    if (AITHINK_TryBossTauntOnSight(pGame, pUnit, pAiTickParam))
    {
        return 1;
    }

    if (AITHINK_TryTeleportAway(pGame, pUnit, pAiTickParam))
    {
        return 1;
    }

    if (!MONSTERUNIQUE_CheckMonStatsFlag(!pUnit ? -1 : pUnit->dwClassId, 1))
    {
        return 0;
    }

    if (!MONSTERUNIQUE_TestMonModeFlag(!pUnit ? -1 : pUnit->dwClassId, 2))
    {
        return 0;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
    {
        return 0;
    }

    const int nMonSpcWalk = DATATBLS_GetLevelsTxtRecord(DUNGEON_GetLevelIdFromRoom(pRoom))->nMonSpcWalk;
    if (nMonSpcWalk <= 0 || (unsigned int)pAiTickParam->nTargetDistance <= nMonSpcWalk)
    {
        return 0;
    }

    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    if (AIUTIL_HasClearApproachToTarget(pUnit, pTarget))
    {
        return 0;
    }

    D2AiCallback11ArgStrc arg;
    arg.pTarget = 0;
    arg.nDistance = 0x7FFFFFFF;
    arg.pExcludedUnit = pTarget;
    AIUTIL_FindTargetWithCallback(pGame, pUnit, &arg, 0, 11);

    if (!arg.pTarget)
    {
        AITACTICS_WalkCloseToUnit(pGame, pUnit, 4);
        return 1;
    }

    pAiTickParam->pTarget = arg.pTarget;
    pAiTickParam->nTargetDistance = arg.nDistance;
    return 0;
}


static inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    const unsigned __int64 lSeed = pUnit->pSeed.nHighSeed + 0x6AC690C5i64 * pUnit->pSeed.nLowSeed;
    pUnit->pSeed.nHighSeed = (unsigned int)(lSeed >> 32);
    pUnit->pSeed.nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

// 0x005B14E0
void __fastcall D2GAME_AI_SpecialState02(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    int nDistance = pAiTickParam->nTargetDistance;
    if (AIUTIL_IsGettingHit(pUnit) || nDistance < 4)
    {
        AITHINK_ExecuteAiFn(pGame, pUnit, pAiTickParam->pAiControl, 0);
        AITACTICS_IdleInNeutralMode(pGame, pUnit, 10);
        return;
    }
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    if (nDistance > 10 && !pAiControl->dwAiParam[0])
    {
        pAiControl->dwAiParam[0] = 1;
        D2GAME_AICORE_WalkToOwner(pGame, pUnit, pTarget, 12);
        return;
    }
    if ((AI_RollUnitSeed(pUnit) & 0xFF) < 77)
    {
        AITACTICS_WalkCloseToUnit(pGame, pUnit, 4);
        return;
    }
    if ((AI_RollUnitSeed(pUnit) & 0xFF) < 26)
    {
        pAiControl->dwAiParam[0] = 0;
    }
    AITACTICS_IdleInNeutralMode(pGame, pUnit, 10);
}

extern D2AiTableStrc gaAiTable[148]; // 0x0073CA18
extern D2AiTableStrc gaSpecialAiStateTable[18]; // 0x0073D358

static inline D2MonStatsTxt* GetRec(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData) {
        return (D2MonStatsTxt*)pUnit->pMonsterData->pMonstatsTxt;
    }
    return 0;
}

static inline const D2AiTableStrc* GetByIndex(D2MonStatsTxt* pRecord)
{
    short nIndex = pRecord->wAI;
    if (nIndex >= 0 && (unsigned short)nIndex < 148) {
        return &gaAiTable[nIndex];
    }
    return &gaAiTable[0];
}

// 0x005B15D0
const D2AiTableStrc* __fastcall AITHINK_GetAiTableRecord(D2UnitStrc* pUnit, int nMode)
{
    D2MonStatsTxt* pRecord = GetRec(pUnit);
    if (nMode) {
        if (nMode == 10 || nMode == 11 || nMode == 12) {
            if (!UNITS_CanSwitchAI(!pUnit ? -1 : pUnit->dwClassId)) {
                return GetByIndex(pRecord);
            }
        }
        return &gaSpecialAiStateTable[nMode];
    }
    return GetByIndex(pRecord);
}

int __fastcall AITHINK_FindAiTickTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005B1650

struct D2AiStateStrc;

struct D2AiStateStrc
{
    int nTargetMode;
};

D2AiStateStrc* __fastcall sub_005B15D0_GetAiState(D2UnitStrc*, int); // 0x005B15D0


// 0x005B1650
int __fastcall AITHINK_FindAiTickTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const D2AiControlStrc* v_pAiControl_22 = pAiTickParam->pAiControl;
    D2AiStateStrc* pState = sub_005B15D0_GetAiState(pUnit, v_pAiControl_22->nAiSpecialState);
    switch (pState->nTargetMode)
    {
    case 0:
        return 0;
    case 1:
        pAiTickParam->pTarget = AITACTICS_FindTargetOrIdleInNeutralMode(pGame, pUnit, pAiTickParam->pAiControl, &pAiTickParam->nTargetDistance, &pAiTickParam->bCombat);
        return pAiTickParam->pTarget == 0;
    case 2:
        pAiTickParam->pTarget = AIUTIL_FindAiTarget(pGame, pUnit, pAiTickParam->pAiControl, &pAiTickParam->nTargetDistance, &pAiTickParam->bCombat);
        return 0;
    case 4:
        pAiTickParam->pTarget = AITACTICS_FindTargetOrIdle(pGame, pUnit, pAiTickParam->pAiControl, &pAiTickParam->nTargetDistance, &pAiTickParam->bCombat);
        return pAiTickParam->pTarget == 0;
    case 5:
        pAiTickParam->pTarget = AITACTICS_FindTargetOrIdle(pGame, pUnit, pAiTickParam->pAiControl, &pAiTickParam->nTargetDistance, &pAiTickParam->bCombat);
        return 0;
    default:
        return 1;
    }
}

typedef void (__fastcall* AIPARAMFN)(D2GameStrc*, D2UnitStrc*, D2AiTickParamStrc*);

static inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit_Inline(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData)
    {
        return pUnit->pMonsterData->pAiControl;
    }
    return 0;
}

static inline D2MonStatsTxt* MONSTERMODE_GetMonStatsTxtRecordFromUnit_Inline(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        const int nMonsterId = pUnit->dwClassId;
        if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
        {
            return &sgptDataTables->pMonStatsTxt[nMonsterId];
        }
    }
    return 0;
}

static inline D2MonStats2Txt* MONSTERREGION_GetMonStats2TxtRecordFromUnit_Inline(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        const int nMonsterId = pUnit->dwClassId;
        if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
        {
            const int nMonStatsEx = sgptDataTables->pMonStatsTxt[nMonsterId].wMonStatsEx;
            if (nMonStatsEx >= 0 && nMonStatsEx < sgptDataTables->nMonStats2TxtRecordCount)
            {
                return &sgptDataTables->pMonStats2Txt[nMonStatsEx];
            }
        }
    }
    return 0;
}

// 0x005B1740
void __fastcall AITHINK_ExecuteMonsterAiTick(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused1, int nUnused2)
{
    D2AiTickParamStrc aiTickParam = {};
    aiTickParam.pAiControl = AIGENERAL_GetAiControlFromUnit_Inline(pUnit);
    aiTickParam.pMonstatsTxt = MONSTERMODE_GetMonStatsTxtRecordFromUnit_Inline(pUnit);
    aiTickParam.pMonstats2Txt = MONSTERREGION_GetMonStats2TxtRecordFromUnit_Inline(pUnit);
    if (!aiTickParam.pMonstatsTxt || !aiTickParam.pMonstats2Txt)
    {
        return;
    }
    if (AITHINK_CheckAiTickPreconditions(pGame, pUnit, &aiTickParam))
    {
        return;
    }
    if (AITHINK_FindAiTickTarget(pGame, pUnit, &aiTickParam))
    {
        return;
    }
    if (AITHINK_HandleMonsterAiPreActions(pGame, pUnit, &aiTickParam))
    {
        return;
    }
    D2_ASSERT(!IsBadCodePtr((int (__stdcall*)())aiTickParam.pAiControl->pAiParamFn), 0x39E);
    ((AIPARAMFN)aiTickParam.pAiControl->pAiParamFn)(pGame, pUnit, &aiTickParam);
}

struct D2MonStats2Txt;

struct D2StatListStrc;

static inline int GetX(D2UnitStrc* pUnit) {
    switch (pUnit->dwUnitType) { case UNIT_OBJECT: case UNIT_ITEM: case UNIT_TILE: return pUnit->pStaticPath->nXPos; }
    return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
}

static inline int GetY(D2UnitStrc* pUnit) {
    switch (pUnit->dwUnitType) { case UNIT_OBJECT: case UNIT_ITEM: case UNIT_TILE: return pUnit->pStaticPath->nYPos; }
    return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
}

inline D2SkillsTxt* GetSkill(int nId) {
    if (nId >= 0 && nId < sgptDataTables->nSkillsTxtRecordCount) return &sgptDataTables->pSkillsTxt[nId];
    return 0;
}

void __fastcall AITHINK_Fn002_Skeleton(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EFCF0
void __fastcall AITHINK_Fn003_Zombie(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EFE20
void __fastcall AITHINK_Fn004_Bighead(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EFF50
void __fastcall AITHINK_Fn005_BloodHawk(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F00E0
void __fastcall AITHINK_Fn006_Fallen(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F02C0
void __fastcall AITHINK_Fn007_Brute(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EFB80
void __fastcall AITHINK_Fn008_SandRaider(D2GameStrc* pGame,D2UnitStrc* pUnit,D2AiTickParamStrc* pAiTickParam); // 0x005F0700
void __fastcall AITHINK_Fn009_Wraith(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F0A20
void __fastcall AITHINK_Fn010_CorruptRogue(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F0B00
void __fastcall AITHINK_Fn011_Baboon(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F0CD0
void __fastcall AITHINK_Fn012_019_Goatman_Swarm(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F12A0
void __fastcall AITHINK_Fn013_FallenShaman(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F1440
void __fastcall AITHINK_Fn014_QuillRat(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F1140
void __fastcall AITHINK_Fn015_SandMaggot(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F1800
void __fastcall AITHINK_SpecialFn015_SandMaggot(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F1750
void __fastcall AITHINK_Fn016_ClawViper(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F1B60
void __fastcall AITHINK_Fn017_SandLeaper(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F20A0
void __fastcall AITHINK_Fn018_PantherWoman(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F22B0
void __fastcall AITHINK_Fn019_Swarm(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F2460
void __fastcall AITHINK_Fn020_Scarab(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F2540
void __fastcall AITHINK_Fn021_Mummy(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F2850
void __fastcall AITHINK_Fn022_GreaterMummy(D2GameStrc* pGame,D2UnitStrc* pUnit,D2AiTickParamStrc* pAiTickParam); // 0x005F2B10
void __fastcall AITHINK_Fn023_Vulture(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F3170
void __fastcall AITHINK_Fn024_Mosquito(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F3730
void __fastcall AITHINK_Fn025_Willowisp(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F39B0
void __fastcall AITHINK_Fn026_Arach(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F4510
void __fastcall AITHINK_Fn027_ThornHulk(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F4850
void __fastcall AITHINK_Fn028_Vampire(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pTick); // 0x005F4A70
void __fastcall AITHINK_Fn029_BatDemon(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F5040
void __fastcall AITHINK_BatDemon_HandleSpecialAiState(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F4FD0
void __fastcall AITHINK_Fn030_Fetish(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pTick); // 0x005F53E0
void __fastcall AITHINK_Fn031_NpcOutOfTown(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E7880
void __fastcall AITHINK_Fn032_Npc(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E7130
void __fastcall AITHINK_Fn033_HellMeteor(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F56D0
void __fastcall AITHINK_Fn034_Andariel(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F5830
void __fastcall AITHINK_Fn035_CorruptArcher(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F5A20
void __fastcall AITHINK_Fn036_CorruptLancer(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F5D50
void __fastcall AITHINK_Fn037_SkeletonBow(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F6070
void __fastcall AITHINK_Fn038_MaggotLarva(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F6220
void __fastcall AITHINK_Fn039_PinHead(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F6340
void __fastcall AITHINK_Fn040_MaggotEgg(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F6530
void __fastcall AITHINK_Fn041_Towner(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E7540
void __fastcall AITHINK_Fn042_Vendor(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E9E00
void __fastcall AITHINK_InitializeSpawnTimerAndCount(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F6630
void __fastcall AITHINK_Fn043_FoulCrowNest(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F6650
void __fastcall AITHINK_Fn044_Duriel(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F67B0
void __fastcall AITHINK_Fn045_Sarcophagus(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F6A10
void __fastcall AITHINK_Fn046_ElementalBeast(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F6B70
void __fastcall AITHINK_Fn047_FlyingScimitar(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F6CA0
void __fastcall AITHINK_Fn048_ZakarumZealot(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F6E60
void __fastcall AITHINK_Fn049_ZakarumPriest(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F72D0
void __fastcall AITHINK_Fn050_Mephisto(D2GameStrc* game,D2UnitStrc* unit,D2AiTickParamStrc* tick); // 0x005F78B0
void __fastcall AITHINK_ResetAiAndPreserveHomeCommand(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E8480
void __fastcall AITHINK_Fn052_FrogDemon(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F8260
void __fastcall AITHINK_SpecialFn052_FrogDemon(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F81D0
void __fastcall AITHINK_Fn053_Summoner(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F85C0
void __fastcall AITHINK_Fn054_NpcStationary(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E73A0
void __fastcall AITHINK_Fn055_Izual(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F89B0
void __fastcall AITHINK_Fn056_Tentacle(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F8F80
void __fastcall AITHINK_Fn057_TentacleHead(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F9270
void __fastcall AITHINK_Fn058_Navi(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E7E20
void __fastcall AITHINK_ResetBloodRavenReturnState(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E6300
void __fastcall AITHINK_Fn059_BloodRaven(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E6320
void __fastcall AITHINK_Fn060_GoodNpcRanged(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E7AC0
void __fastcall AITHINK_Fn061_Hireable(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pTick); // 0x005E52D0
void __fastcall AITHINK_ClearInfernoAndResetAi(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E5280
void __fastcall AITHINK_Fn062_TownRogue(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E7D60
void __fastcall AITHINK_Fn063_GargoyleTrap(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F9490
void __fastcall AITHINK_Fn064_SkeletonMage(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F96C0
void __fastcall AITHINK_Fn065_FetishShaman(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F9A80
void __fastcall AITHINK_FetishShamanClearInfernoAndResetAi(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F9950
void __fastcall AITHINK_Fn066_SandMaggotQueen(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F9CF0
void __fastcall AITHINK_Fn067_NecroPet(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E4CF0
void __fastcall AITHINK_Fn068_VileMother(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FA010
void __fastcall AITHINK_Fn069_VileDog(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FA280
void __fastcall AITHINK_Fn070_FingerMage(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FA380
void __fastcall AITHINK_Fn071_Regurgitator(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FA710
void __fastcall AITHINK_Fn072_DoomKnight(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FAA90
void __fastcall AITHINK_Fn073_AbyssKnight(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FAB80
void __fastcall AITHINK_Fn074_OblivionKnight(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FAF00
void __fastcall AITHINK_Fn075_QuillMother(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FB2A0
void __fastcall AITHINK_Fn076_EvilHole(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FB410
void __fastcall AITHINK_Fn077_TrapMissile(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FB5B0
void __fastcall AITHINK_Fn078_TrapRightArrow(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FB6C0
void __fastcall AITHINK_Fn079_TrapLeftArrow(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FB7E0
void __fastcall AITHINK_Fn080_092_TrapPoison_TrapNova(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FB900
void __fastcall AITHINK_Fn081_JarJar(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E7590
void __fastcall AITHINK_Fn082_InvisoSpawner(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E0160
void __fastcall AITHINK_Fn083_MosquitoNest(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E0260
void __fastcall AITHINK_InitializeBoneWallLifetime(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E0390
void __fastcall AITHINK_Fn084_BoneWall(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E0400
void __fastcall AITHINK_Fn085_HighPriest(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E0490
void __fastcall AITHINK_Fn086_Hydra(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E9E60
void __fastcall AITHINK_Fn087_TrapMelee(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FBA60
void __fastcall AITHINK_Fn088_7TIllusion(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EA080
void __fastcall AITHINK_Fn089_Megademon(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E0C80
void __fastcall AITHINK_Fn090_Griswold(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E5AC0
void __fastcall AITHINK_Fn091_DarkWanderer(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EA130
void __fastcall AITHINK_Fn092_TrapNova(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FB9B0
void __fastcall AITHINK_Fn093_ArcaneTower(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E0F60
void __fastcall AITHINK_Fn094_DesertTurret(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E0980
void __fastcall AITHINK_Fn095_PantherJavelin(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E1080
void __fastcall AITHINK_Fn096_FetishBlowgun(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E1250
void __fastcall AITHINK_Fn097_Spirit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E3840
void __fastcall AITHINK_Fn098_Smith(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E3890
void __fastcall AITHINK_Fn099_TrappedSoul(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E9F10
void __fastcall AITHINK_Fn100_Idle_Buffy(D2GameStrc*, D2UnitStrc*, D2AiTickParamStrc*); // 0x005E7F50
void __fastcall AITHINK_InitializeAssassinSentry(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EA290
void __fastcall AITHINK_Fn101_AssassinSentry(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EA3D0
void __fastcall AITHINK_InitializeBladeCreeper(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EA510
void __fastcall AITHINK_Fn102_BladeCreeper(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EA540
void __fastcall AITHINK_Fn103_InvisoPet(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EA7A0
void __fastcall AITHINK_Fn104_DeathSentry(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EA980
void __fastcall AITHINK_InitializeShadowWarrior(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EAF50
void __fastcall AITHINK_Fn105_ShadowWarrior(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EAFA0
void __fastcall AITHINK_InitializeShadowMaster(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EB490
void __fastcall AITHINK_Fn106_143_ShadowMaster(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EB970
void __fastcall AITHINK_InitializeRaven(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005ECB70
void __fastcall AITHINK_Fn107_Raven(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005ECC10
void __fastcall AITHINK_Fn108_DruidWolf(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005ED710
void __fastcall AITHINK_Fn109_Totem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005ED9E0
void __fastcall AITHINK_InitializeVineState(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EC6A0
void __fastcall AITHINK_Fn110_Vines(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EC6C0
void __fastcall AITHINK_Fn111_CycleOfLife(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EC8C0
void __fastcall AITHINK_Fn112_DruidBear(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005ED730
void __fastcall AITHINK_Fn113_SiegeTower(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E1860
void __fastcall AITHINK_Fn114_ReanimatedHorde(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E1540
void __fastcall AITHINK_Fn115_SiegeBeast(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E1900
void __fastcall AITHINK_Fn116_Minion(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E1B60
void __fastcall AITHINK_Fn117_SuicideMinion(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E1D30
void __fastcall AITHINK_Fn118_Succubus(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E1E00
void __fastcall AITHINK_Fn119_SuccubusWitch(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E2120
void __fastcall AITHINK_Fn120_Overseer(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E27A0
void __fastcall AITHINK_Fn121_MinionSpawner(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E2BD0
void __fastcall AITHINK_InitializeImpMountTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E2FD0
void __fastcall AITHINK_Fn122_Imp(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E2FF0
void __fastcall AITHINK_Fn123_Catapult(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E34C0
void __fastcall AITHINK_Fn124_FrozenHorror(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E3530
void __fastcall AITHINK_Fn125_BloodLord(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E36F0
void __fastcall AITHINK_Fn128_Nihlathak(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EE5D0
void __fastcall AITHINK_InitializeGenericSpawner(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E6190
void __fastcall AITHINK_Fn129_GenericSpawner(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E61B0
void __fastcall AITHINK_Fn131_Wussie(D2GameStrc* pGame,D2UnitStrc* pUnit,D2AiTickParamStrc* pAiTickParam); // 0x005EE3C0
void __fastcall AITHINK_Fn133_Ancient(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EF1A0
void __fastcall AITHINK_Fn135_BaalCrab(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FCFE0
void __fastcall AIBAAL_RunSpecialAiState(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FCF30
void __fastcall AITHINK_Fn136_BaalTaunt(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EF710
void __fastcall AITHINK_Fn137_PutridDefiler(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EFA90
void __fastcall AITHINK_Fn138_BaalToStairs(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EF620
void __fastcall AITHINK_Fn139_BaalTentacle(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EF820
void __fastcall AITHINK_Fn140_BaalCrabClone(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FD210
void __fastcall AITHINK_Fn141_BaalMinion(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EF910
void __fastcall AITHINK_Fn142_ClawViperEx(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F1DE0
void __fastcall AITHINK_InitializeShadowMasterAttackSkills(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EB5C0
void __fastcall AITHINK_Fn144_UberIzual(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F8C80
void __fastcall AITHINK_Fn145_UberBaal(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005FD200
void __fastcall AITHINK_Fn146_UberMephisto(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005F81C0
void __fastcall AITHINK_Fn147_UberDiablo(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E9DF0
void __fastcall AITHINK_InitializeFormationOffsets(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E5730
void __fastcall AITHINK_Formation(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E5870
void __fastcall AITHINK_SpecialState06_HireableNonPlayerOwner(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E7C10
void __fastcall AITHINK_SpecialState08_TownRogue(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E7DC0
void __fastcall D2GAME_AI_SpecialState09(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E7F80
void __fastcall AITHINK_SpecialState10_17_DimVision(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E8020
void __fastcall D2GAME_AI_SpecialState11_SetTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E80E0
void __fastcall D2GAME_AI_SpecialState11(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E8140
void __fastcall D2GAME_AI_SpecialState12(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E8340
void __fastcall AITHINK_SpecialState13_Countess(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E5C50
void __fastcall AITHINK_SpecialState14_AttackOrApproach(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E2610
void __fastcall AITHINK_InitializeMountedImpSkills(D2GameStrc*, D2UnitStrc*, D2AiTickParamStrc*); // 0x005E2CD0
void __fastcall AITHINK_SpecialState16_MountedImp(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005E2D80
void __fastcall AITHINK_Fn130_DeathMauler(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EE260
void __fastcall AITHINK_Fn127_NpcBarb(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam); // 0x005EDC50
void __stdcall AITHINK_InitializeNpcBarb(int nUnused); // 0x005EDC40
void __stdcall AITHINK_InitializeNihlathak(int nUnused); // 0x005EE5C0
void __stdcall AITHINK_InitializeBaalThrone(int nUnused); // 0x005EF310

#pragma pack(push, 1)
struct d2data_0073C9DC_t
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
};
#pragma pack(pop)

extern "C" struct d2data_0073C9DC_t gData_0073C9DC; // 0x0073C9DC

extern "C" struct d2data_0073C9DC_t gData_0073C9DC = {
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
    (const void*)"14"
}; // 0x0073C9DC

extern D2AiTableStrc gaAiTable[148] = {
    { 0, 0, (AiFn)&AITHINK_Fn000 },
    { 0, 0, (AiFn)&AITHINK_Fn001_100_Idle_Buffy },
    { 1, 0, (AiFn)&AITHINK_Fn002_Skeleton },
    { 1, 0, (AiFn)&AITHINK_Fn003_Zombie },
    { 1, 0, (AiFn)&AITHINK_Fn004_Bighead },
    { 1, 0, (AiFn)&AITHINK_Fn005_BloodHawk },
    { 1, 0, (AiFn)&AITHINK_Fn006_Fallen },
    { 1, 0, (AiFn)&AITHINK_Fn007_Brute },
    { 1, 0, (AiFn)&AITHINK_Fn008_SandRaider },
    { 1, 0, (AiFn)&AITHINK_Fn009_Wraith },
    { 1, 0, (AiFn)&AITHINK_Fn010_CorruptRogue },
    { 1, 0, (AiFn)&AITHINK_Fn011_Baboon },
    { 1, 0, (AiFn)&AITHINK_Fn012_019_Goatman_Swarm },
    { 1, 0, (AiFn)&AITHINK_Fn013_FallenShaman },
    { 1, 0, (AiFn)&AITHINK_Fn014_QuillRat },
    { 4, 0, (AiFn)&AITHINK_Fn015_SandMaggot, (AiFn)&AITHINK_SpecialFn015_SandMaggot },
    { 1, 0, (AiFn)&AITHINK_Fn016_ClawViper },
    { 1, 0, (AiFn)&AITHINK_Fn017_SandLeaper },
    { 1, 0, (AiFn)&AITHINK_Fn018_PantherWoman },
    { 1, 0, (AiFn)&AITHINK_Fn019_Swarm },
    { 1, 0, (AiFn)&AITHINK_Fn020_Scarab },
    { 1, 0, (AiFn)&AITHINK_Fn021_Mummy },
    { 1, 0, (AiFn)&AITHINK_Fn022_GreaterMummy },
    { 1, 0, (AiFn)&AITHINK_Fn023_Vulture },
    { 1, 0, (AiFn)&AITHINK_Fn024_Mosquito },
    { 1, 0, (AiFn)&AITHINK_Fn025_Willowisp },
    { 1, 0, (AiFn)&AITHINK_Fn026_Arach },
    { 1, 0, (AiFn)&AITHINK_Fn027_ThornHulk },
    { 1, 0, (AiFn)&AITHINK_Fn028_Vampire },
    { 1, 0, (AiFn)&AITHINK_Fn029_BatDemon, (AiFn)&AITHINK_BatDemon_HandleSpecialAiState },
    { 1, 0, (AiFn)&AITHINK_Fn030_Fetish },
    { 0, 0, (AiFn)&AITHINK_Fn031_NpcOutOfTown },
    { 0, 0, (AiFn)&AITHINK_Fn032_Npc },
    { 1, 0, (AiFn)&AITHINK_Fn033_HellMeteor },
    { 1, 0, (AiFn)&AITHINK_Fn034_Andariel },
    { 1, 0, (AiFn)&AITHINK_Fn035_CorruptArcher },
    { 1, 0, (AiFn)&AITHINK_Fn036_CorruptLancer },
    { 1, 0, (AiFn)&AITHINK_Fn037_SkeletonBow },
    { 1, 0, (AiFn)&AITHINK_Fn038_MaggotLarva },
    { 1, 0, (AiFn)&AITHINK_Fn039_PinHead },
    { 1, 0, (AiFn)&AITHINK_Fn040_MaggotEgg },
    { 0, 0, (AiFn)&AITHINK_Fn041_Towner },
    { 0, 0, (AiFn)&AITHINK_Fn042_Vendor },
    { 1, (AiFn)&AITHINK_InitializeSpawnTimerAndCount, (AiFn)&AITHINK_Fn043_FoulCrowNest },
    { 1, 0, (AiFn)&AITHINK_Fn044_Duriel },
    { 1, (AiFn)&AITHINK_InitializeSpawnTimerAndCount, (AiFn)&AITHINK_Fn045_Sarcophagus },
    { 1, 0, (AiFn)&AITHINK_Fn046_ElementalBeast },
    { 1, 0, (AiFn)&AITHINK_Fn047_FlyingScimitar },
    { 1, 0, (AiFn)&AITHINK_Fn048_ZakarumZealot },
    { 1, 0, (AiFn)&AITHINK_Fn049_ZakarumPriest },
    { 1, 0, (AiFn)&AITHINK_Fn050_Mephisto },
    { 1, 0, (AiFn)&AITHINK_Fn051_Diablo, (AiFn)&AITHINK_ResetAiAndPreserveHomeCommand },
    { 5, 0, (AiFn)&AITHINK_Fn052_FrogDemon, (AiFn)&AITHINK_SpecialFn052_FrogDemon },
    { 1, 0, (AiFn)&AITHINK_Fn053_Summoner },
    { 0, 0, (AiFn)&AITHINK_Fn054_NpcStationary },
    { 1, 0, (AiFn)&AITHINK_Fn055_Izual },
    { 2, 0, (AiFn)&AITHINK_Fn056_Tentacle },
    { 2, 0, (AiFn)&AITHINK_Fn057_TentacleHead },
    { 0, 0, (AiFn)&AITHINK_Fn058_Navi },
    { 1, (AiFn)&AITHINK_ResetBloodRavenReturnState, (AiFn)&AITHINK_Fn059_BloodRaven },
    { 0, 0, (AiFn)&AITHINK_Fn060_GoodNpcRanged },
    { 0, 0, (AiFn)&AITHINK_Fn061_Hireable, (AiFn)&AITHINK_ClearInfernoAndResetAi },
    { 1, 0, (AiFn)&AITHINK_Fn062_TownRogue },
    { 1, 0, (AiFn)&AITHINK_Fn063_GargoyleTrap },
    { 1, 0, (AiFn)&AITHINK_Fn064_SkeletonMage },
    { 1, 0, (AiFn)&AITHINK_Fn065_FetishShaman, (AiFn)&AITHINK_FetishShamanClearInfernoAndResetAi },
    { 0, 0, (AiFn)&AITHINK_Fn066_SandMaggotQueen },
    { 0, 0, (AiFn)&AITHINK_Fn067_NecroPet },
    { 1, 0, (AiFn)&AITHINK_Fn068_VileMother },
    { 1, 0, (AiFn)&AITHINK_Fn069_VileDog },
    { 1, 0, (AiFn)&AITHINK_Fn070_FingerMage },
    { 1, 0, (AiFn)&AITHINK_Fn071_Regurgitator },
    { 1, 0, (AiFn)&AITHINK_Fn072_DoomKnight },
    { 1, 0, (AiFn)&AITHINK_Fn073_AbyssKnight },
    { 1, 0, (AiFn)&AITHINK_Fn074_OblivionKnight },
    { 1, 0, (AiFn)&AITHINK_Fn075_QuillMother },
    { 1, 0, (AiFn)&AITHINK_Fn076_EvilHole },
    { 2, 0, (AiFn)&AITHINK_Fn077_TrapMissile },
    { 1, 0, (AiFn)&AITHINK_Fn078_TrapRightArrow },
    { 1, 0, (AiFn)&AITHINK_Fn079_TrapLeftArrow },
    { 2, 0, (AiFn)&AITHINK_Fn080_092_TrapPoison_TrapNova },
    { 0, 0, (AiFn)&AITHINK_Fn081_JarJar },
    { 1, 0, (AiFn)&AITHINK_Fn082_InvisoSpawner },
    { 0, 0, (AiFn)&AITHINK_Fn083_MosquitoNest },
    { 0, (AiFn)&AITHINK_InitializeBoneWallLifetime, (AiFn)&AITHINK_Fn084_BoneWall },
    { 1, 0, (AiFn)&AITHINK_Fn085_HighPriest },
    { 2, 0, (AiFn)&AITHINK_Fn086_Hydra },
    { 1, 0, (AiFn)&AITHINK_Fn087_TrapMelee },
    { 1, 0, (AiFn)&AITHINK_Fn088_7TIllusion },
    { 1, 0, (AiFn)&AITHINK_Fn089_Megademon },
    { 1, 0, (AiFn)&AITHINK_Fn090_Griswold },
    { 1, 0, (AiFn)&AITHINK_Fn091_DarkWanderer },
    { 1, 0, (AiFn)&AITHINK_Fn092_TrapNova },
    { 1, 0, (AiFn)&AITHINK_Fn093_ArcaneTower },
    { 1, 0, (AiFn)&AITHINK_Fn094_DesertTurret },
    { 1, 0, (AiFn)&AITHINK_Fn095_PantherJavelin },
    { 1, 0, (AiFn)&AITHINK_Fn096_FetishBlowgun },
    { 1, 0, (AiFn)&AITHINK_Fn097_Spirit },
    { 1, 0, (AiFn)&AITHINK_Fn098_Smith },
    { 1, 0, (AiFn)&AITHINK_Fn099_TrappedSoul },
    { 0, 0, (AiFn)&AITHINK_Fn100_Idle_Buffy },
    { 0, (AiFn)&AITHINK_InitializeAssassinSentry, (AiFn)&AITHINK_Fn101_AssassinSentry },
    { 0, (AiFn)&AITHINK_InitializeBladeCreeper, (AiFn)&AITHINK_Fn102_BladeCreeper },
    { 0, 0, (AiFn)&AITHINK_Fn103_InvisoPet },
    { 0, (AiFn)&AITHINK_InitializeAssassinSentry, (AiFn)&AITHINK_Fn104_DeathSentry },
    { 2, (AiFn)&AITHINK_InitializeShadowWarrior, (AiFn)&AITHINK_Fn105_ShadowWarrior },
    { 2, (AiFn)&AITHINK_InitializeShadowMaster, (AiFn)&AITHINK_Fn106_143_ShadowMaster },
    { 2, (AiFn)&AITHINK_InitializeRaven, (AiFn)&AITHINK_Fn107_Raven },
    { 0, 0, (AiFn)&AITHINK_Fn108_DruidWolf },
    { 0, 0, (AiFn)&AITHINK_Fn109_Totem },
    { 2, (AiFn)&AITHINK_InitializeVineState, (AiFn)&AITHINK_Fn110_Vines },
    { 2, (AiFn)&AITHINK_InitializeVineState, (AiFn)&AITHINK_Fn111_CycleOfLife },
    { 0, 0, (AiFn)&AITHINK_Fn112_DruidBear },
    { 1, 0, (AiFn)&AITHINK_Fn113_SiegeTower },
    { 1, 0, (AiFn)&AITHINK_Fn114_ReanimatedHorde },
    { 1, 0, (AiFn)&AITHINK_Fn115_SiegeBeast },
    { 1, 0, (AiFn)&AITHINK_Fn116_Minion },
    { 1, 0, (AiFn)&AITHINK_Fn117_SuicideMinion },
    { 1, 0, (AiFn)&AITHINK_Fn118_Succubus },
    { 1, 0, (AiFn)&AITHINK_Fn119_SuccubusWitch },
    { 1, 0, (AiFn)&AITHINK_Fn120_Overseer },
    { 1, (AiFn)&AITHINK_InitializeSpawnTimerAndCount, (AiFn)&AITHINK_Fn121_MinionSpawner },
    { 1, (AiFn)&AITHINK_InitializeImpMountTarget, (AiFn)&AITHINK_Fn122_Imp },
    { 1, 0, (AiFn)&AITHINK_Fn123_Catapult },
    { 1, 0, (AiFn)&AITHINK_Fn124_FrozenHorror },
    { 1, 0, (AiFn)&AITHINK_Fn125_BloodLord },
    { 1, 0, (AiFn)&AITHINK_Fn126_CatapultSpotter },
    { 2, (AiFn)&AITHINK_InitializeNpcBarb, (AiFn)&AITHINK_Fn127_NpcBarb },
    { 2, (AiFn)&AITHINK_InitializeNihlathak, (AiFn)&AITHINK_Fn128_Nihlathak, (AiFn)&AITHINK_ClearInfernoAndResetAi },
    { 1, (AiFn)&AITHINK_InitializeGenericSpawner, (AiFn)&AITHINK_Fn129_GenericSpawner },
    { 1, 0, (AiFn)&AITHINK_Fn130_DeathMauler },
    { 2, 0, (AiFn)&AITHINK_Fn131_Wussie },
    { 0, 0, (AiFn)&AITHINK_Fn132_AncientStatue },
    { 2, 0, (AiFn)&AITHINK_Fn133_Ancient },
    { 2, (AiFn)&AITHINK_InitializeBaalThrone, (AiFn)&AITHINK_Fn134_BaalThrone },
    { 0, 0, (AiFn)&AITHINK_Fn135_BaalCrab, (AiFn)&AIBAAL_RunSpecialAiState },
    { 1, 0, (AiFn)&AITHINK_Fn136_BaalTaunt },
    { 1, 0, (AiFn)&AITHINK_Fn137_PutridDefiler },
    { 1, 0, (AiFn)&AITHINK_Fn138_BaalToStairs },
    { 1, 0, (AiFn)&AITHINK_Fn139_BaalTentacle },
    { 0, 0, (AiFn)&AITHINK_Fn140_BaalCrabClone, (AiFn)&AIBAAL_RunSpecialAiState },
    { 1, 0, (AiFn)&AITHINK_Fn141_BaalMinion },
    { 1, 0, (AiFn)&AITHINK_Fn142_ClawViperEx },
    { 2, (AiFn)&AITHINK_InitializeShadowMasterAttackSkills, (AiFn)&AITHINK_Fn106_143_ShadowMaster },
    { 1, 0, (AiFn)&AITHINK_Fn144_UberIzual },
    { 1, 0, (AiFn)&AITHINK_Fn145_UberBaal, (AiFn)&AIBAAL_RunSpecialAiState },
    { 1, 0, (AiFn)&AITHINK_Fn146_UberMephisto },
    { 1, 0, (AiFn)&AITHINK_Fn147_UberDiablo, (AiFn)&AITHINK_ResetAiAndPreserveHomeCommand }
}; // 0x0073CA18

extern D2AiTableStrc gaSpecialAiStateTable[18] = {
    { 0 },
    { 0, 0, (AiFn)&AITHINK_Fn001_100_Idle_Buffy },
    { 1, 0, (AiFn)&D2GAME_AI_SpecialState02 },
    { 1, (AiFn)&AITHINK_InitializeFormationOffsets, (AiFn)&AITHINK_Formation },
    { 0, 0, (AiFn)&AITHINK_Fn061_Hireable, (AiFn)&AITHINK_ClearInfernoAndResetAi },
    { 0, 0, (AiFn)&AITHINK_Fn060_GoodNpcRanged },
    { 0, 0, (AiFn)&AITHINK_SpecialState06_HireableNonPlayerOwner },
    { 0, 0, (AiFn)&AITHINK_Fn067_NecroPet },
    { 1, 0, (AiFn)&AITHINK_SpecialState08_TownRogue },
    { 1, 0, (AiFn)&D2GAME_AI_SpecialState09 },
    { 1, 0, (AiFn)&AITHINK_SpecialState10_17_DimVision },
    { 1, (AiFn)&D2GAME_AI_SpecialState11_SetTarget, (AiFn)&D2GAME_AI_SpecialState11 },
    { 0, 0, (AiFn)&D2GAME_AI_SpecialState12 },
    { 1, 0, (AiFn)&AITHINK_SpecialState13_Countess },
    { 1, 0, (AiFn)&AITHINK_SpecialState14_AttackOrApproach },
    { 1, 0, (AiFn)&AITHINK_Fn117_SuicideMinion },
    { 1, (AiFn)&AITHINK_InitializeMountedImpSkills, (AiFn)&AITHINK_SpecialState16_MountedImp },
    { 2, 0, (AiFn)&AITHINK_SpecialState10_17_DimVision }
}; // 0x0073D358

extern const char* gaszLanguageNames_0073D478[15] = { "English", "Spanish", "German", "French", "Portuguese", "Italian", "Japanese", "Korean", "Simplified Chinese", "Traditional Chinese", "Polish", "Russian", "English with Korean Chat", "Unknown", "14" }; // 0x0073D478
