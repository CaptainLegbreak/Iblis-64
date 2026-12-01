#include "D2LevelIds.h"
#include "D2Win32Base.h"
#include "D2StormLink.h"
#include "D2CmpCache.h"
#include "D2Unicode.h"
#include "D2DrlgTiles.h"
#include "D2Path.h"
#include "D2Win32Types.h"
#include "D2Skills.h"
#include "D2TxtTables.h"

#include "D2Common.h"
#include "D2CommonInternal.h"

#include "D2Drlg.h"

#include "D2Structs.h"

#include "D2DrlgRooms.h"
#include "FogApi.h"
#include "D2LanguageNames.h"

struct D2PoolSystemStrc;
struct D2DrlgStrc;

void __fastcall DRLGACTIVATE_RoomExPropagateUnsetStatus(D2DrlgRoomStrc* pDrlgRoom, unsigned char nStatus); // 0x0061B5B0

void __fastcall DRLGROOM_InitNearRooms(D2PoolSystemStrc* pMemPool, D2DrlgRoomStrc* pDrlgRoom); // 0x0066C370


static void DRLGACTIVATE_ForceRoomExStatusImpl(D2DrlgRoomStrc* pDrlgRoom, unsigned char nStatus); // 0x0061B210

#define DRLGROOMFLAG_HAS_ROOM 0x100000

#define DRLGROOMFLAG_HASPORTAL 0x400000

#define DRLGROOMFLAG_TILELIB_LOADED 0x1000000

#define DRLGROOMFLAG_PRESET_UNITS_ADDED 0x2000000

#define DRLGTYPE_PRESET 2

struct D2DrlgEnvironmentStrc;

struct D2DrlgActStrc;

enum D2C_J07DungeonConstants
{
    UNITFLAGINDEX_ISCLIENTUNIT = 22,
    UNITFLAG_J07_PATHUPDATE = 0x800000,
    UNITFLAGEX_J07_REMOVED = 0x20,
};


extern "C" const char gszEmptyAssertText; // 0x006CC837


extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern const int gnTownLevelIdsByAct[5]; // 0x006E7D1C

int __fastcall FOG_FreePool(D2PoolSystemStrc* pMemPool, void* pFree, const char* szFile, int nLine, int n0); // 0x0040B480

static int DRLGACTIVATE_RoomEx_EnsureHasRoom(D2PoolSystemStrc* pMemPool, D2DrlgRoomStrc* pDrlgRoom);

static inline D2DrlgRoomStrc* DRLGACTIVATE_RoomExStatusList_GetFirst(D2DrlgStrc* pDrlg, unsigned char nStatus);

static int gStatsClientFreedRooms; // 0x0096C8BC

static int gStatsClientAllocatedRooms; // 0x0096C8B8

static int gStatsFreedRooms; // 0x0096C8C0

static int gStatsAllocatedRooms; // 0x0096C8C4


static void DRLGACTIVATE_RoomSetAndPropagateStatus(D2DrlgRoomStrc* pDrlgRoom, unsigned char nStatus);

void __fastcall DRLGACTIVATE_SetClientIsInSight(D2DrlgStrc* pDrlg, int nLevelId, int nX, int nY, D2DrlgRoomStrc* pDrlgRoomHint);


static void DRLGACTIVATE_RoomExStatusUnlink(D2DrlgRoomStrc* pDrlgRoom);

static void DRLGACTIVATE_ForceRoomExStatus_ClientInRoom(D2DrlgRoomStrc* pDrlgRoom);

static void DRLGACTIVATE_ForceRoomExStatus_ClientInSight(D2DrlgRoomStrc* pDrlgRoom);

static void DRLGACTIVATE_ForceRoomExStatus_Untile(D2DrlgRoomStrc* pDrlgRoom);

void __fastcall DRLGACTIVATE_RoomExSetStatus_ClientInRoom(D2DrlgRoomStrc* pDrlgRoom);

void __fastcall DRLGACTIVATE_RoomExSetStatus_ClientInSight(D2DrlgRoomStrc* pDrlgRoom);

void __fastcall DRLGACTIVATE_RoomExSetStatus_Untile(D2DrlgRoomStrc* pDrlgRoom);

static void DRLGACTIVATE_RoomExIdentifyRealStatus(D2DrlgRoomStrc* pDrlgRoom);

void __fastcall DRLGACTIVATE_RoomExStatusUnset_ClientInRoom(D2DrlgRoomStrc* pDrlgRoom);

void __fastcall DRLGACTIVATE_RoomExStatusUnset_ClientInSight(D2DrlgRoomStrc* pDrlgRoom);

void __fastcall DRLGACTIVATE_RoomExStatusUnset_ClientOutOfSight(D2DrlgRoomStrc* pDrlgRoom);

void __fastcall DRLGACTIVATE_RoomExStatusUnset_Untile(D2DrlgRoomStrc* pDrlgRoom);

static void DRLGACTIVATE_ForceRoomExStatus_ClientOutOfSight(D2DrlgRoomStrc* pDrlgRoom);

void __fastcall DRLGACTIVATE_RoomExSetStatus_ClientOutOfSight(D2DrlgRoomStrc* pDrlgRoom);

// 0x0061B170
static inline void DRLGACTIVATE_InitRoomsInitTimeout(D2DrlgStrc* pDrlg)
{
    pDrlg->nRoomsInitTimeout = DRLG_IsOnClient(pDrlg) ? 5 : 7;
}

// 0x0061B190
static int DRLGACTIVATE_RoomEx_EnsureHasRoom(D2PoolSystemStrc* pMemPool, D2DrlgRoomStrc* pDrlgRoom)
{
    D2DrlgStrc* pDrlg = pDrlgRoom->ptDrlgLevel->pDrlg;
    if (!pDrlgRoom->nRoomsNear)
        DRLGROOM_InitNearRooms(pMemPool, pDrlgRoom);
    DRLGROOMTILE_InitRoomGrids(pDrlgRoom);
    DRLGROOMTILE_AddRoomMapTiles(pDrlgRoom);
    DRLG_CreateRoomForRoomEx(pDrlg, pDrlgRoom);
    ++pDrlg->nRoomsInitSinceLastUpdate;
    ++pDrlg->nAllocatedRooms;
    return 1;
}

// 0x0061B1D0
static inline void DRLGACTIVATE_RoomExStatusUnlink(D2DrlgRoomStrc* pDrlgRoom)
{
    if (pDrlgRoom->pStatusPrev && pDrlgRoom->pStatusNext)
    {
        pDrlgRoom->pStatusPrev->pStatusNext = pDrlgRoom->pStatusNext;
        pDrlgRoom->pStatusNext->pStatusPrev = pDrlgRoom->pStatusPrev;
        pDrlgRoom->pStatusPrev = 0;
        pDrlgRoom->pStatusNext = 0;
    }
}

// 0x0061B210
static void DRLGACTIVATE_ForceRoomExStatusImpl(D2DrlgRoomStrc* pDrlgRoom, unsigned char nStatus)
{
    if (pDrlgRoom->fRoomStatus == nStatus)
        return;

    DRLGACTIVATE_RoomExStatusUnlink(pDrlgRoom);
    if (nStatus < 4)
    {
        D2DrlgRoomStrc* pHead = &pDrlgRoom->ptDrlgLevel->pDrlg->tStatusRoomsLists[nStatus];
        pDrlgRoom->pStatusNext = pHead;
        pDrlgRoom->pStatusPrev = pHead->pStatusPrev;
        pHead->pStatusPrev->pStatusNext = pDrlgRoom;
        pHead->pStatusPrev = pDrlgRoom;
        pDrlgRoom->fRoomStatus = nStatus;
    }
}

// 0x0061B290
static inline void DRLGACTIVATE_ForceRoomExStatus_ClientInRoom(D2DrlgRoomStrc* pDrlgRoom)
{
    DRLGACTIVATE_ForceRoomExStatusImpl(pDrlgRoom, 0);
}

// 0x0061B2A0
static inline void DRLGACTIVATE_ForceRoomExStatus_ClientInSight(D2DrlgRoomStrc* pDrlgRoom)
{
    DRLGACTIVATE_ForceRoomExStatusImpl(pDrlgRoom, 1);
}

// 0x0061B2B0
static inline void DRLGACTIVATE_ForceRoomExStatus_Untile(D2DrlgRoomStrc* pDrlgRoom)
{
    DRLGACTIVATE_ForceRoomExStatusImpl(pDrlgRoom, 3);
}

// 0x0061B2C0
void __fastcall DRLGACTIVATE_RoomExSetStatus_ClientInRoom(D2DrlgRoomStrc* pDrlgRoom)
{
    DRLGACTIVATE_ForceRoomExStatus_ClientInRoom(pDrlgRoom);
}

// 0x0061B2D0
void __fastcall DRLGACTIVATE_RoomExSetStatus_ClientInSight(D2DrlgRoomStrc* pDrlgRoom)
{
    if (!pDrlgRoom->pRoom && !(pDrlgRoom->dwFlags & 0x100000))
    {
        D2DrlgStrc* pDrlg = pDrlgRoom->ptDrlgLevel->pDrlg;
        DRLGACTIVATE_RoomEx_EnsureHasRoom(pDrlg->pMempool, pDrlgRoom);
        DRLGACTIVATE_InitRoomsInitTimeout(pDrlg);
    }
    if (pDrlgRoom->fRoomStatus > 1)
        DRLGACTIVATE_ForceRoomExStatus_ClientInSight(pDrlgRoom);
}

// 0x0061B320
void __fastcall DRLGACTIVATE_RoomExSetStatus_Untile(D2DrlgRoomStrc* pDrlgRoom)
{
    if (!(pDrlgRoom->dwFlags & 0x1000000))
        DRLGROOMTILE_LoadDT1FilesForRoom(pDrlgRoom);
    if (pDrlgRoom->nType == 2 && !(pDrlgRoom->dwFlags & 0x2000000))
        DRLGPRESET_SpawnHardcodedPresetUnits(pDrlgRoom);
    if (pDrlgRoom->fRoomStatus > 3)
        DRLGACTIVATE_ForceRoomExStatus_Untile(pDrlgRoom);
}

// 0x0061B360
static inline void DRLGACTIVATE_SetStatusIfUnreferenced(D2DrlgRoomStrc* pDrlgRoom, int nStatus)
{
    if (pDrlgRoom->fRoomStatus >= nStatus)
    {
        for (int i = 0; i <= nStatus; ++i)
        {
            if (pDrlgRoom->wRoomsInList[i])
            {
                return;
            }
        }
        gRoomExSetStatus[nStatus](pDrlgRoom);
    }
}

typedef void (__fastcall* ROOMEXSTATUSFN)(D2DrlgRoomStrc* pDrlgRoom);
static inline void sub_F45_VisitChild(D2DrlgRoomStrc* pNear, int nLevel)
{
    DRLGACTIVATE_SetStatusIfUnreferenced(pNear, nLevel);
    ++pNear->wRoomsInList[nLevel];
}

// 0x0061B390
void __fastcall DRLGACTIVATE_RoomExPropagateSetStatus(D2PoolSystemStrc* pMemPool, D2DrlgRoomStrc* pDrlgRoom, unsigned char nStatus)
{
    if (!pDrlgRoom->nRoomsNear)
        DRLGROOM_InitNearRooms(pMemPool, pDrlgRoom);
    if (nStatus < 3)
    {
        for (int i = 0; i < pDrlgRoom->nRoomsNear; ++i)
        {
            D2DrlgRoomStrc* pNear = pDrlgRoom->ppRoomsNear[i];
            DRLGACTIVATE_RoomExPropagateSetStatus(pMemPool, pNear, nStatus + 1);
            sub_F45_VisitChild(pNear, nStatus);
        }
    }
    else
    {
        for (int i = 0; i < pDrlgRoom->nRoomsNear; ++i)
            sub_F45_VisitChild(pDrlgRoom->ppRoomsNear[i], nStatus);
    }
}

// 0x0061B490
static void DRLGACTIVATE_RoomSetAndPropagateStatus(D2DrlgRoomStrc* pDrlgRoom, unsigned char nStatus)
{
    DRLGACTIVATE_RoomExPropagateSetStatus(pDrlgRoom->ptDrlgLevel->pDrlg->pMempool, pDrlgRoom, nStatus + 1);
    const int nIndex = nStatus;
    DRLGACTIVATE_SetStatusIfUnreferenced(pDrlgRoom, nIndex);
    ++pDrlgRoom->wRoomsInList[nIndex];
}

// 0x0061B4F0
static void DRLGACTIVATE_RoomExIdentifyRealStatus(D2DrlgRoomStrc* pDrlgRoom)
{
    if (pDrlgRoom->fRoomStatus < 4 && pDrlgRoom->wRoomsInList[pDrlgRoom->fRoomStatus])
        return;

    unsigned char nStatus;
    for (nStatus = 0; nStatus < 4; ++nStatus)
    {
        if (pDrlgRoom->wRoomsInList[nStatus])
            break;
    }
    DRLGACTIVATE_ForceRoomExStatusImpl(pDrlgRoom, nStatus);
    pDrlgRoom->fRoomStatus = nStatus;
}

// 0x0061B530
void __fastcall DRLGACTIVATE_RoomExStatusUnset_ClientInRoom(D2DrlgRoomStrc* pDrlgRoom)
{
    DRLGACTIVATE_RoomExIdentifyRealStatus(pDrlgRoom);
}

// 0x0061B540
void __fastcall DRLGACTIVATE_RoomExStatusUnset_ClientInSight(D2DrlgRoomStrc* pDrlgRoom)
{
    DRLGACTIVATE_RoomExIdentifyRealStatus(pDrlgRoom);
}

// 0x0061B550
void __fastcall DRLGACTIVATE_RoomExStatusUnset_ClientOutOfSight(D2DrlgRoomStrc* pDrlgRoom)
{
    DRLGACTIVATE_RoomExIdentifyRealStatus(pDrlgRoom);
}

// 0x0061B560
void __fastcall DRLGACTIVATE_RoomExStatusUnset_Untile(D2DrlgRoomStrc* pDrlgRoom)
{
    if (pDrlgRoom->fRoomStatus != 4)
    {
        DRLGACTIVATE_RoomExIdentifyRealStatus(pDrlgRoom);
        if (pDrlgRoom->fRoomStatus == 4 && DRLG_IsOnClient(pDrlgRoom->ptDrlgLevel->pDrlg))
            DRLGROOMTILE_FreeRoom(pDrlgRoom, 0);
    }
}


// 0x0061B5A0
static inline void DRLGACTIVATE_CallRoomExUnsetStatus(D2DrlgRoomStrc* pDrlgRoom, unsigned char nStatus)
{
    gRoomExUnsetStatus[nStatus](pDrlgRoom);
}

// 0x0061B5B0
void __fastcall DRLGACTIVATE_RoomExPropagateUnsetStatus(D2DrlgRoomStrc* pDrlgRoom, unsigned char nStatus)
{
    for (int i = 0; i < pDrlgRoom->nRoomsNear; ++i)
    {
        D2DrlgRoomStrc* pNearRoom = pDrlgRoom->ppRoomsNear[i];
        if (pNearRoom)
        {
            --pNearRoom->wRoomsInList[nStatus];
            DRLGACTIVATE_CallRoomExUnsetStatus(pNearRoom, nStatus);
            if (nStatus < 3)
            {
                DRLGACTIVATE_RoomExPropagateUnsetStatus(pNearRoom, nStatus + 1);
            }
        }
    }
}

// 0x0061B610
static inline void DRLGACTIVATE_RoomUnsetAndPropagateStatus(D2DrlgRoomStrc* pDrlgRoom, unsigned char nStatus)
{
    if (pDrlgRoom->wRoomsInList[nStatus])
    {
        --pDrlgRoom->wRoomsInList[nStatus];
        DRLGACTIVATE_CallRoomExUnsetStatus(pDrlgRoom, nStatus);
        DRLGACTIVATE_RoomExPropagateUnsetStatus(pDrlgRoom, nStatus + 1);
    }
}

// 0x0061B640
void __fastcall DRLGACTIVATE_SetClientIsInSight(D2DrlgStrc* pDrlg, int nLevelId, int nX, int nY, D2DrlgRoomStrc* pDrlgRoomHint)
{
    D2DrlgLevelStrc* pLevel = DRLG_GetLevel(pDrlg, nLevelId);
    if (pDrlgRoomHint && pDrlgRoomHint->ptDrlgLevel->eLevelId != nLevelId)
    {
        pDrlgRoomHint = 0;
    }
    D2DrlgRoomStrc* pDrlgRoom = DRLG_GetRoomExFromCoordinates(nX, nY, pDrlg, pDrlgRoomHint, pLevel);
    if (!pDrlgRoom->wRoomsInList[1])
    {
        DRLGACTIVATE_RoomSetAndPropagateStatus(pDrlgRoom, 1);
    }
}

// 0x0061B690
void __fastcall DRLGACTIVATE_UnsetClientIsInSight(D2DrlgStrc* pDrlg, int nLevelId, int nX, int nY, D2DrlgRoomStrc* pDrlgRoomHint)
{
    D2DrlgLevelStrc* pLevel = DRLG_GetLevel(pDrlg, nLevelId);
    if (pDrlgRoomHint && pDrlgRoomHint->ptDrlgLevel->eLevelId != nLevelId)
    {
        pDrlgRoomHint = 0;
    }
    D2DrlgRoomStrc* pDrlgRoom = DRLG_GetRoomExFromCoordinates(nX, nY, pDrlg, pDrlgRoomHint, pLevel);
    if (pDrlgRoom)
    {
        DRLGACTIVATE_RoomUnsetAndPropagateStatus(pDrlgRoom, 1);
    }
}

// 0x0061B6F0
void __fastcall DRLGACTIVATE_ChangeClientRoom(D2DrlgRoomStrc* pPreviousRoom, D2DrlgRoomStrc* pNewRoom)
{
    if (pPreviousRoom == pNewRoom)
    {
        return;
    }
    if (pNewRoom)
    {
        DRLGACTIVATE_RoomSetAndPropagateStatus(pNewRoom, 0);
    }
    if (pPreviousRoom)
    {
        DRLGACTIVATE_RoomUnsetAndPropagateStatus(pPreviousRoom, 0);
    }
}

// 0x0061B730
D2ActiveRoomStrc* __fastcall DRLGACTIVATE_InitializeRoomEx(D2DrlgRoomStrc* pDrlgRoom)
{
    if (!(pDrlgRoom->dwFlags & DRLGROOMFLAG_TILELIB_LOADED))
        DRLGROOMTILE_LoadDT1FilesForRoom(pDrlgRoom);

    if (!(pDrlgRoom->dwFlags & DRLGROOMFLAG_PRESET_UNITS_ADDED) && pDrlgRoom->nType == DRLGTYPE_PRESET)
        DRLGPRESET_SpawnHardcodedPresetUnits(pDrlgRoom);

    if (!(pDrlgRoom->dwFlags & DRLGROOMFLAG_HAS_ROOM))
    {
        D2DrlgStrc* pDrlg = pDrlgRoom->ptDrlgLevel->pDrlg;
        if (!pDrlgRoom->nRoomsNear)
            DRLGROOM_InitNearRooms(pDrlg->pMempool, pDrlgRoom);

        DRLGROOMTILE_InitRoomGrids(pDrlgRoom);
        DRLGROOMTILE_AddRoomMapTiles(pDrlgRoom);
        DRLG_CreateRoomForRoomEx(pDrlg, pDrlgRoom);
        ++pDrlg->nRoomsInitSinceLastUpdate;
        ++pDrlg->nAllocatedRooms;
    }
    return pDrlgRoom->pRoom;
}

// 0x0061B7B0
D2ActiveRoomStrc* __fastcall DRLGACTIVATE_StreamRoomAtCoords(D2DrlgStrc* pDrlg, int nX, int nY)
{
    if (D2DrlgRoomStrc* pDrlgRoom = DRLG_GetRoomExFromCoordinates(nX, nY, pDrlg, 0, 0))
    {
        return DRLGACTIVATE_InitializeRoomEx(pDrlgRoom);
    }
    return 0;
}

// 0x0061B7E0
void __fastcall DRLGACTIVATE_InitializeRoomExStatusLists(D2DrlgStrc* pDrlg)
{
    unsigned int i;
    D2DrlgRoomStrc* pDrlgRoomStatusList;
    for (i = 0, pDrlgRoomStatusList = pDrlg->tStatusRoomsLists; i < 4; ++i, ++pDrlgRoomStatusList)
    {
        pDrlgRoomStatusList->fRoomStatus = (unsigned char)i;
        pDrlgRoomStatusList->pStatusNext = pDrlgRoomStatusList;
        pDrlgRoomStatusList->pStatusPrev = pDrlgRoomStatusList;
    }
}


// 0x0061B810
static inline D2DrlgRoomStrc* DRLGACTIVATE_RoomExStatusList_GetFirst(D2DrlgStrc* pDrlg, unsigned char nStatus)
{
    if (pDrlg->tStatusRoomsLists[nStatus].pStatusNext != &pDrlg->tStatusRoomsLists[nStatus])
    {
        return pDrlg->tStatusRoomsLists[nStatus].pStatusNext;
    }
    return 0;
}

// 0x0061B840
D2ActiveRoomStrc* __fastcall DRLGACTIVATE_GetARoomInClientSight(D2DrlgStrc* pDrlg)
{
    D2DrlgRoomStrc* pDrlgRoom = DRLGACTIVATE_RoomExStatusList_GetFirst(pDrlg, 0);
    if (!pDrlgRoom)
        pDrlgRoom = DRLGACTIVATE_RoomExStatusList_GetFirst(pDrlg, 1);
    if (pDrlgRoom)
        return pDrlgRoom->pRoom;
    return 0;
}


static inline int DRLGACTIVATE_RoomExHasStatus(D2DrlgRoomStrc* pDrlgRoom, int nStatus)
{
    if (pDrlgRoom->fRoomStatus == nStatus)
    {
        return 1;
    }
    return 0;
}

static inline int DRLGACTIVATE_IsStatusListHead(D2DrlgStrc* pDrlg, D2DrlgRoomStrc* pDrlgRoom, unsigned char nStatus)
{
    return pDrlgRoom == &pDrlg->tStatusRoomsLists[nStatus];
}

// 0x0061B870
D2ActiveRoomStrc* __fastcall DRLGACTIVATE_GetARoomInSightButWithoutClient(D2DrlgStrc* pDrlg, D2DrlgRoomStrc* pDrlgRoom)
{
    const unsigned char nStatus = pDrlgRoom->fRoomStatus;
    D2DrlgRoomStrc* pNextStatusRoom = pDrlgRoom->pStatusNext;
    if (DRLGACTIVATE_RoomExHasStatus(pDrlgRoom, 0) && DRLGACTIVATE_IsStatusListHead(pDrlg, pNextStatusRoom, nStatus))
    {
        pNextStatusRoom = DRLGACTIVATE_RoomExStatusList_GetFirst(pDrlg, 1);
    }

    return pNextStatusRoom ? pNextStatusRoom->pRoom : 0;
}

// 0x0061B8B0
static inline void DRLGACTIVATE_UpdateRoomsAllocationStats(D2DrlgStrc* pDrlg)
{
    if (DRLG_IsOnClient(pDrlg))
    {
        gStatsClientAllocatedRooms = pDrlg->nAllocatedRooms;
        gStatsClientFreedRooms = pDrlg->nFreedRooms;
    }
    else
    {
        gStatsAllocatedRooms = pDrlg->nAllocatedRooms;
        gStatsFreedRooms = pDrlg->nFreedRooms;
    }
}

// 0x0061B8F0
void __fastcall DRLGACTIVATE_GetRoomsAllocationStats(int* pOutStatsClientAllocatedRooms, int* pOutStatsClientFreedRooms, int* pOutStatsAllocatedRooms, int* pOutStatsFreedRooms)
{
    *pOutStatsClientAllocatedRooms = gStatsClientAllocatedRooms;
    *pOutStatsClientFreedRooms = gStatsClientFreedRooms;
    *pOutStatsAllocatedRooms = gStatsAllocatedRooms;
    *pOutStatsFreedRooms = gStatsFreedRooms;
}

// 0x0061B920
void __stdcall DRLGACTIVATE_Update(D2DrlgStrc* pDrlg)
{
    DRLGACTIVATE_UpdateRoomsAllocationStats(pDrlg);

    if (pDrlg->nRoomsInitSinceLastUpdate > 1)
    {
        pDrlg->nRoomsInitSinceLastUpdate = 0;
        return;
    }

    --pDrlg->nRoomsInitTimeout;
    if (pDrlg->nRoomsInitTimeout == 0)
    {
        DRLGACTIVATE_InitRoomsInitTimeout(pDrlg);
        if (!pDrlg->pDrlgRoom || pDrlg->pDrlgRoom->fRoomStatus != 2)
            pDrlg->pDrlgRoom = pDrlg->tStatusRoomsLists[2].pStatusNext;

        if (D2DrlgRoomStrc* pDrlgRoomExListHead = pDrlg->pDrlgRoom)
        {
            D2DrlgRoomStrc* pCurRoomEx = pDrlgRoomExListHead;
            do
            {
                if (!(pCurRoomEx->dwFlags & 0x100000) && pCurRoomEx != &pDrlg->tStatusRoomsLists[2] && !pCurRoomEx->pRoom)
                    DRLGACTIVATE_RoomEx_EnsureHasRoom(pDrlg->pMempool, pCurRoomEx);
                pCurRoomEx = pCurRoomEx->pStatusNext;
            }
            while (pCurRoomEx != pDrlgRoomExListHead && pDrlg->nRoomsInitSinceLastUpdate < 1);

            pDrlg->pDrlgRoom = pCurRoomEx;
            pDrlg->nRoomsInitSinceLastUpdate = 0;
        }
    }
}

// 0x0061BA10
static inline int DRLGACTIVATE_CanUntileLevel(int nLevelId)
{
    if (DRLG_IsTownLevel(nLevelId))
    {
        return 0;
    }
    if (nLevelId == LEVEL_ROCKYSUMMIT)
    {
        return 0;
    }
    return 1;
}

// 0x0061BA30
int __fastcall DRLGACTIVATE_TestRoomCanUnTile(D2DrlgRoomStrc* ptRoom)
{
    if (ptRoom->dwFlags & DRLGROOMFLAG_HASPORTAL)
        return 0;

    D2_ASSERT(!DRLG_IsOnClient(DRLGROOM_GetDrlgFromRoomEx(ptRoom)), 0x2E7);

    if (ptRoom->fRoomStatus <= 1)
        return 0;

    int nLevelId = ptRoom->ptDrlgLevel->eLevelId;
    if (!DRLGACTIVATE_CanUntileLevel(nLevelId))
    {
        for (D2DrlgRoomStrc* pCurrentRoomEx = ptRoom->ptDrlgLevel->ptRoomFirst; pCurrentRoomEx; pCurrentRoomEx = pCurrentRoomEx->pDrlgRoomNext)
        {
            if (pCurrentRoomEx->fRoomStatus <= 1)
                return 0;
        }
    }
    return 1;
}

// 0x0061BAC0
void __fastcall DRLGACTIVATE_ToggleHasPortalFlag(D2DrlgRoomStrc* pDrlgRoom, int bReset)
{
    if (bReset)
        pDrlgRoom->dwFlags &= ~0x400000;
    else
        pDrlgRoom->dwFlags |= 0x400000;
}

// 0x0061BAE0
unsigned char __fastcall DRLGACTIVATE_GetRoomStatusFlags(D2DrlgRoomStrc* pDrlgRoom)
{
    return pDrlgRoom->fRoomStatus;
}

// 0x0061BAF0
static inline void DRLGACTIVATE_ForceRoomExStatus_ClientOutOfSight(D2DrlgRoomStrc* pDrlgRoom)
{
    DRLGACTIVATE_ForceRoomExStatusImpl(pDrlgRoom, 2);
    if (pDrlgRoom->wRoomsInList[1])
        DRLGACTIVATE_RoomExSetStatus_ClientInSight(pDrlgRoom);
}

// 0x0061BB10
void __fastcall DRLGACTIVATE_RoomExSetStatus_ClientOutOfSight(D2DrlgRoomStrc* pDrlgRoom)
{
    if ((pDrlgRoom->dwFlags & 0x1000000) && (pDrlgRoom->nType != 2 || (pDrlgRoom->dwFlags & 0x2000000)))
    {
        if (pDrlgRoom->fRoomStatus > 2)
            DRLGACTIVATE_ForceRoomExStatus_ClientOutOfSight(pDrlgRoom);
    }
}


extern ROOMEXSTATUSFN gRoomExSetStatus[4] = { (ROOMEXSTATUSFN)&DRLGACTIVATE_RoomExSetStatus_ClientInRoom, (ROOMEXSTATUSFN)&DRLGACTIVATE_RoomExSetStatus_ClientInSight, (ROOMEXSTATUSFN)&DRLGACTIVATE_RoomExSetStatus_ClientOutOfSight, (ROOMEXSTATUSFN)&DRLGACTIVATE_RoomExSetStatus_Untile }; // 0x00744384

extern ROOMEXSTATUSFN gRoomExUnsetStatus[4] = { (ROOMEXSTATUSFN)&DRLGACTIVATE_RoomExStatusUnset_ClientInRoom, (ROOMEXSTATUSFN)&DRLGACTIVATE_RoomExStatusUnset_ClientInSight, (ROOMEXSTATUSFN)&DRLGACTIVATE_RoomExStatusUnset_ClientOutOfSight, (ROOMEXSTATUSFN)&DRLGACTIVATE_RoomExStatusUnset_Untile }; // 0x00744394
#include "D2CommonApi.h"
