#include "D2LevelIds.h"
#include "D2Common.h"
#include "D2CommonInternal.h"
#include "D2Structs.h"
#include "D2Path.h"
#include "D2Drlg.h"
#include "D2DrlgMaps.h"
#include "D2DrlgRooms.h"
#include "D2DrlgTiles.h"
#include "D2DrlgPresets.h"
#include "D2CommonApi.h"
#include "D2LanguageNames.h"

struct D2PoolSystemStrc;
#include "D2DrlgOutdoor.h"

void* __fastcall FOG_AllocPool(D2PoolSystemStrc* pMemPool, int nSize, const char* szFile, int nLine, int n0);    // 0x0040B430

int __fastcall FOG_FreePool(D2PoolSystemStrc* pMemPool, void* pFree, const char* szFile, int nLine, int n0); // 0x0040B480

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize);













void __fastcall DRLG_OUTDOORS_GenerateDirtPath(D2DrlgLevelStrc* pLevel, D2DrlgRoomStrc* pRoom);                                // 0x00680C80

void __fastcall DRLGTILESUB_SubstWaypointShrine(D2UnkOutdoorStrc2* pOutdoor);                                                // 0x006707A0



int __fastcall DRLGTILESUB_PickSubThemes(D2DrlgRoomStrc* pRoom, int nSubType, int nSubTheme); // 0x006706A0

void __fastcall DRLGOUTROOM_InitOutdoorRoomGrids(D2DrlgRoomStrc* pRoom)
{
    D2DrlgLevelStrc* pLevel = pRoom->ptDrlgLevel;
    D2PoolSystemStrc* pMemPool = pLevel->pDrlg->pMempool;
    int nLevelId = pLevel->eLevelId;
    unsigned char bSkip = DRLG_GetActNoFromLevelId(nLevelId);
    D2DrlgOutdoorRoomStrc* pOutdoor = pRoom->pOutdoor;
    D2LevelDefBin* pLevelDef = DATATBLS_GetLevelDefRecord(nLevelId);
    int nWidth = pRoom->pDrlgCoord.nWidth + 1;
    int nHeight = pRoom->pDrlgCoord.nHeight + 1;
    int nSubType1 = (pRoom->dwFlags >> 16) & 3;
    int nSubType2 = (pRoom->dwFlags >> 12) & 0xF;
    int nMask = 0;

    DRLGGRID_InitializeGridCells(pMemPool, &pOutdoor->pTileTypeGrid, nWidth, nHeight);
    DRLGGRID_InitializeGridCells(pMemPool, &pOutdoor->tGrid14, nWidth, nHeight);
    DRLGGRID_InitializeGridCells(pMemPool, &pOutdoor->tGrid28, nWidth, nHeight);

    for (int nY = 0; nY < 8; ++nY)
    {
        for (int nX = 0; nX < 8; ++nX)
        {
            DRLGGRID_AlterGridFlag(&pOutdoor->tGrid28, nX, nY, 0x40002, 3);
        }
    }

    if (!bSkip)
    {
        DRLG_OUTDOORS_GenerateDirtPath(pLevel, pRoom);
    }

    DRLGROOMTILE_AllocTileGrid(pRoom);

    D2UnkOutdoorStrc2 tCtx;
    memset(&tCtx, 0, sizeof(tCtx));
    tCtx.pDrlgRoom = pRoom;
    tCtx.pOutdoorRooms[0] = pOutdoor;
    tCtx.pWallsGrids[0] = &pOutdoor->tGrid14;
    tCtx.pFloorGrid = &pOutdoor->tGrid28;
    tCtx.field_28 = 0;
    tCtx.nLayers = 1;

    if (nSubType1)
    {
        tCtx.nSubWaypoint_Shrine = pLevelDef->dwSubWaypoint;
        tCtx.nSubTheme = 0;
        tCtx.nSubThemePicked = nSubType1;
        DRLGTILESUB_SubstWaypointShrine(&tCtx);
    }

    if (nSubType2)
    {
        tCtx.nSubWaypoint_Shrine = pLevelDef->dwSubShrine;
        tCtx.nSubTheme = 0;
        tCtx.nSubThemePicked = nSubType2;
        DRLGTILESUB_SubstWaypointShrine(&tCtx);
    }

    tCtx.nSubWaypoint_Shrine = pOutdoor->nTileInfo64;
    tCtx.nSubTheme = pOutdoor->nTileInfo68;
    tCtx.nSubThemePicked = pOutdoor->nTileInfo6C;
    DRLGTILESUB_SubstWaypointShrine(&tCtx);

    switch (pLevel->nLevelType)
    {
    case 0x10:
        nMask = 0x100;
        break;
    case 0x15:
        nMask = 0x120000;
        break;
    case 0x16:
        nMask = 0x100000;
        break;
    case 0x1B:
        nMask = 0xA00000;
        break;
    case 0x1C:
        nMask = 0x1600000;
        break;
    case 0x1F:
        nMask = (pLevel->eLevelId == LEVEL_TUNDRAWASTELANDS) ? 0x600000 : 0;
        break;
    }

    for (int nY = 0; nY < nHeight; ++nY)
    {
        for (int nX = 0; nX < nWidth; ++nX)
        {
            if (!(DRLGGRID_GetGridEntry(&pOutdoor->tGrid28, nX, nY) & 0x3F0FF80))
            {
                DRLGGRID_AlterGridFlag(&pOutdoor->tGrid28, nX, nY, nMask, 0);
            }
        }
    }

    DRLGGRID_AlterEdgeGridFlags(&pOutdoor->tGrid14, 4, 0);
    DRLGGRID_AlterEdgeGridFlags(&pOutdoor->tGrid28, 4, 0);
}


void DRLGOUTROOM_FreeOutdoorRoomGrids(D2PoolSystemStrc* pMemPool, D2DrlgOutdoorRoomStrc* pOutdoor);













struct D2DrlgCoordStrc;

union D2SeedStrc;

struct D2CoordStrc;

struct D2DrlgLinkStrc;

struct D2DrlgLevelLinkDataStrc;

extern const D2CoordStrc gOutdoorOrthOffsets[4]; // 0x006F1F7C

void __fastcall DRLGOUTROOM_InitOutdoorRoomGrids(D2DrlgRoomStrc* pRoom);

// 0x0067D540
D2DrlgRoomStrc* __fastcall DRLGOUTPLACE_CreateOutdoorRoomEx(D2DrlgLevelStrc* pLevel, int nX, int nY, int nWidth, int nHeight, unsigned int dwRoomFlags, unsigned int dwOutdoorFlags, int nOutdoor58, int nRoom50)
{
    D2DrlgRoomStrc* pRoom = DRLGROOM_AllocRoomEx(pLevel, 1);
    pRoom->pDrlgCoord.nPosX = nX;
    pRoom->pDrlgCoord.nPosY = nY;
    pRoom->pDrlgCoord.nWidth = nWidth;
    pRoom->pDrlgCoord.nHeight = nHeight;
    DRLGROOM_AddRoomExToLevel(pLevel, pRoom);

    pRoom->dwFlags |= dwRoomFlags | 0x80000;
    pRoom->dwDT1Mask = nRoom50;

    D2DrlgOutdoorRoomStrc* pOutdoor = pRoom->pOutdoor;
    pOutdoor->dwFlags = dwOutdoorFlags;
    pOutdoor->dwFlagsEx = nOutdoor58;

    D2LevelDefBin* pLevelDef = DATATBLS_GetLevelDefRecord(pLevel->eLevelId);
    pOutdoor->nTileInfo64 = pLevelDef->dwSubType;
    pOutdoor->nTileInfo68 = pLevelDef->dwSubTheme;
    pOutdoor->nTileInfo6C = DRLGTILESUB_PickSubThemes(pRoom, pLevelDef->dwSubType, pLevelDef->dwSubTheme);
    return pRoom;
}

// 0x0067D5D0
static inline void DRLGOUTROOM_FreeOutdoorRoomGrids(D2PoolSystemStrc* pMemPool, D2DrlgOutdoorRoomStrc* pOutdoor)
{
    DRLGGRID_FreeGrid(pMemPool, &pOutdoor->pTileTypeGrid);
    DRLGGRID_FreeGrid(pMemPool, &pOutdoor->tGrid14);
    DRLGGRID_FreeGrid(pMemPool, &pOutdoor->tGrid28);
    DRLGGRID_FreeGrid(pMemPool, &pOutdoor->tGrid3C);
    DRLGVER_FreeVertices(pMemPool, &pOutdoor->pVertex);
}

// 0x0067D610
void __fastcall DRLGOUTROOM_FreeDrlgOutdoorRoom(D2DrlgRoomStrc* pRoom)
{
    D2PoolSystemStrc* pMemPool = pRoom->ptDrlgLevel->pDrlg->pMempool;
    D2DrlgOutdoorRoomStrc* pOutdoor = pRoom->pOutdoor;
    if (pOutdoor)
    {
        DRLGOUTROOM_FreeOutdoorRoomGrids(pMemPool, pOutdoor);
        FOG_FreePool(pMemPool, pOutdoor, ".\\DRLG\\OutRoom.cpp", 173, 0);
        pRoom->pOutdoor = 0;
    }
}

// 0x0067D680
void __fastcall DRLGOUTROOM_FreeDrlgOutdoorRoomData(D2DrlgRoomStrc* pRoom)
{
    D2DrlgOutdoorRoomStrc* pOutdoor = pRoom->pOutdoor;
    if (pOutdoor)
    {
        DRLGOUTROOM_FreeOutdoorRoomGrids(pRoom->ptDrlgLevel->pDrlg->pMempool, pOutdoor);
    }
}

// 0x0067D6D0
void __fastcall DRLGOUTROOM_AllocDrlgOutdoorRoom(D2DrlgRoomStrc* pRoom)
{
    D2DrlgOutdoorRoomStrc* pOutdoor = (D2DrlgOutdoorRoomStrc*)FOG_AllocPool(pRoom->ptDrlgLevel->pDrlg->pMempool, sizeof(D2DrlgOutdoorRoomStrc), ".\\DRLG\\OutRoom.cpp", 197, 0);
    memset(pOutdoor, 0, sizeof(D2DrlgOutdoorRoomStrc));
    pRoom->pOutdoor = pOutdoor;
}

// 0x0067D710
void __fastcall DRLGOUTROOM_InitializeDrlgOutdoorRoom(D2DrlgRoomStrc* pRoom)
{
    DRLGROOMTILE_AllocTileGrid(pRoom);

    D2DrlgOutdoorRoomStrc* pOutdoor = pRoom->pOutdoor;
    DRLGROOMTILE_CountWallWarpTiles(pRoom, &pOutdoor->tGrid14, &pOutdoor->pTileTypeGrid, 0, 0);
    DRLGROOMTILE_CountAllTileTypes(pRoom, &pOutdoor->tGrid14, 0, 0, 0);
    DRLGROOMTILE_CountAllTileTypes(pRoom, &pOutdoor->tGrid28, 0, 0, 0);
    DRLGROOMTILE_AllocTileData(pRoom);
    DRLGROOMTILE_LoadInitRoomTiles(pRoom, &pOutdoor->tGrid14, &pOutdoor->pTileTypeGrid, 0, 0, 0);
    DRLGROOMTILE_LoadInitRoomTiles(pRoom, &pOutdoor->tGrid28, 0, 0, 0, 0);

    D2DrlgTileGridStrc* pTileGrid = pRoom->ptDrlgTiles;
    D2DrlgRoomTilesStrc* pTiles = &pTileGrid->pTiles;
    pTiles->nWalls = pTileGrid->nWalls;
    pTiles->nFloors = pTileGrid->nFloors;
    pTiles->nRoofs = pTileGrid->nShadows;

    DRLGLOGIC_AllocCoordLists(pRoom);
}

// 0x0067D7A0
unsigned int __fastcall DRLGOUTROOM_CheckOutdoorRoomFlag(D2DrlgRoomStrc* pRoom)
{
    return pRoom->pOutdoor->dwFlags & 0x80;
}

// 0x0067D7B0
static inline void DRLGOUTROOM_SetCoordSize(D2DrlgCoordStrc* pCoords, int nType)
{
    switch (nType)
    {
    case 0:
        pCoords->nWidth = 0x40;
        pCoords->nHeight = 0xA0;
        break;

    case 1:
        pCoords->nWidth = 0xA0;
        pCoords->nHeight = 0x40;
        break;
    }
}

static inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = (unsigned __int64)pSeed->nHighSeed + (unsigned __int64)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

// 0x0067D830
int __fastcall DRLGOUTROOM_LinkLevelsByLevelCoords(D2DrlgLevelLinkDataStrc* pLevelLinkData)
{
    D2DrlgLinkStrc* const& pLinks = pLevelLinkData->pLink;
    int nRand = SEED_RollRandomNumber(&pLevelLinkData->pSeed) & 1;

    pLevelLinkData->nRand[0][pLevelLinkData->nIteration] = nRand;
    pLevelLinkData->nRand[1][pLevelLinkData->nIteration] = nRand;

    D2DrlgCoordStrc* pCoord = &pLevelLinkData->pLevelCoord[pLevelLinkData->nIteration];
    DRLGOUTROOM_SetCoordSize(pCoord, nRand);

    const int nIteration = pLevelLinkData->nIteration;
    D2DrlgCoordStrc* pLinkCoord = &pLevelLinkData->pLevelCoord[pLinks[nIteration].nLevelLink];
    pCoord->nPosX = pLinkCoord->nPosX - pCoord->nWidth;
    pCoord->nPosY = pLinkCoord->nHeight - pCoord->nHeight + pLinkCoord->nPosY - 16;

    return 1;
}

// 0x0067D7E0
static inline void __fastcall DRLGOUTROOM_GetOrthCoords(D2DrlgCoordStrc* pCoords, D2DrlgCoordStrc* pLinkCoords, int nRand, int nLinkRand)
{
    DRLGOUTROOM_SetCoordSize(pCoords, nRand);

    const int nIndex = nRand + 2 * nLinkRand;
    pCoords->nPosX = gOutdoorOrthOffsets[nIndex].nX + pLinkCoords->nPosX;
    pCoords->nPosY = gOutdoorOrthOffsets[nIndex].nY + pLinkCoords->nPosY;
}

// 0x0067D8E0
int __fastcall DRLGOUTROOM_LinkLevelsByLevelDef(D2DrlgLevelLinkDataStrc* pLevelLinkData)
{
    int nRand = SEED_RollRandomNumber(&pLevelLinkData->pSeed) & 1;

    pLevelLinkData->nRand[0][pLevelLinkData->nIteration] = nRand;
    pLevelLinkData->nRand[1][pLevelLinkData->nIteration] = nRand;

    D2DrlgCoordStrc* pCoord = &pLevelLinkData->pLevelCoord[pLevelLinkData->nIteration];
    switch (nRand)
    {
    case 0:
        pCoord->nWidth = 64;
        pCoord->nHeight = 160;
        break;

    case 1:
        pCoord->nWidth = 160;
        pCoord->nHeight = 64;
        break;
    }

    D2LevelDefBin* pLevelDefBin = DATATBLS_GetLevelDefRecord(pLevelLinkData->nCurrentLevel);

    pLevelLinkData->pLevelCoord[pLevelLinkData->nIteration].nPosX = pLevelDefBin->dwOffsetX;
    pLevelLinkData->pLevelCoord[pLevelLinkData->nIteration].nPosY = pLevelDefBin->dwOffsetY;

    return 1;
}

// 0x0067D980
int __fastcall DRLGOUTROOM_LinkLevelsByOffsetCoords(D2DrlgLevelLinkDataStrc* pLevelLinkData)
{
    if (pLevelLinkData->nRand[1][pLevelLinkData->nIteration] == -1)
    {
        pLevelLinkData->nRand[1][pLevelLinkData->nIteration] = SEED_RollRandomNumber(&pLevelLinkData->pSeed) & 1;
        pLevelLinkData->nRand[0][pLevelLinkData->nIteration] = pLevelLinkData->nRand[1][pLevelLinkData->nIteration];
    }
    else
    {
        const int bRand0IsNull = pLevelLinkData->nRand[0][pLevelLinkData->nIteration] == 0;
        if (bRand0IsNull == pLevelLinkData->nRand[1][pLevelLinkData->nIteration])
        {
            return 0;
        }

        pLevelLinkData->nRand[0][pLevelLinkData->nIteration] = bRand0IsNull;
    }

    const int nLevelLink = pLevelLinkData->pLink[pLevelLinkData->nIteration].nLevelLink;
    DRLGOUTROOM_GetOrthCoords(&pLevelLinkData->pLevelCoord[pLevelLinkData->nIteration], &pLevelLinkData->pLevelCoord[nLevelLink],
        pLevelLinkData->nRand[0][pLevelLinkData->nIteration], pLevelLinkData->nRand[0][nLevelLink]);

    return 1;
}

extern const D2CoordStrc gOutdoorOrthOffsets[4] = {
    { 0, -160 },
    { -96, -64 },
    { -64, -96 },
    { -160 }
}; // 0x006F1F7C
