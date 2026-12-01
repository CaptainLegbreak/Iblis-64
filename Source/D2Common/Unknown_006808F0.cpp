#include "D2Common.h"
#include "D2Drlg.h"
#include "D2DrlgMaps.h"
#include "D2DrlgRooms.h"
#include "D2LanguageNames.h"

struct D2DrlgCoordStrc;
struct D2DrlgVertexStrc;
struct D2DrlgOutdoorInfoStrc;
struct D2DrlgStrc;
struct D2DrlgOutdoorRoomStrc;
struct D2DrlgOrthStrc;









void __fastcall DRLGGRID_AlterFlagsAlongVertexLine(D2DrlgGridStrc* pGrid, D2DrlgVertexStrc* pVertex, D2DrlgCoordStrc* pCoords, int nFlag, int eOperation, int nSize); // 0x0067C8E0
extern const unsigned char gRoadPatternCodes[256]; // 0x006F2700


int __fastcall DRLGOUTDOORS_TestGridCellSpawnValid(D2DrlgLevelStrc* pLevel, int nX, int nY); // 0x00674200
void __stdcall DRLGOUTDOORS_SetRoadEnds(D2DrlgLevelStrc* pLevel); // 0x00681000

// 0x006808F0
static inline int DRLGOUTDOORS_GetPatternCode(int pFlags[3][3])
{
    if (!pFlags[1][1])
    {
        return 0;
    }

    int nCode = 0;
    if (pFlags[2][2]) ++nCode;
    nCode <<= 1;
    if (pFlags[2][1]) ++nCode;
    nCode <<= 1;
    if (pFlags[2][0]) ++nCode;
    nCode <<= 1;
    if (pFlags[1][2]) ++nCode;
    nCode <<= 1;
    if (pFlags[1][0]) ++nCode;
    nCode <<= 1;
    if (pFlags[0][2]) ++nCode;
    nCode <<= 1;
    if (pFlags[0][1]) ++nCode;
    nCode <<= 1;
    if (pFlags[0][0]) ++nCode;
    return nCode;
}

// 0x00680950
static inline void __stdcall DRLGOUTDOORS_ShiftNeighbours(D2DrlgGridStrc* pGrid, int pFlags[3][3], int nX, int nY)
{
    pFlags[0][0] = pFlags[0][1];
    pFlags[0][1] = pFlags[0][2];
    pFlags[0][2] = pFlags[1][0];
    pFlags[1][0] = pFlags[1][1];
    pFlags[1][1] = pFlags[1][2];
    pFlags[1][2] = pFlags[2][0];
    pFlags[2][0] = pFlags[2][1];
    pFlags[2][1] = pFlags[2][2];
    pFlags[0][2] = DRLGGRID_GetGridEntry(pGrid, nX - 1, nY - 1);
    pFlags[1][2] = DRLGGRID_GetGridEntry(pGrid, nX, nY - 1);
    pFlags[2][2] = DRLGGRID_GetGridEntry(pGrid, nX + 1, nY - 1);
}

// 0x006809C0
static void __stdcall DRLGOUTDOORS_ReadNeighbours(D2DrlgGridStrc* pGrid, int pFlags[3][3], int nX, int nY)
{
    pFlags[0][2] = DRLGGRID_GetGridEntry(pGrid, nX - 1, nY - 1);
    pFlags[0][1] = DRLGGRID_GetGridEntry(pGrid, nX - 1, nY);
    pFlags[0][0] = DRLGGRID_GetGridEntry(pGrid, nX - 1, nY + 1);
    pFlags[1][2] = DRLGGRID_GetGridEntry(pGrid, nX, nY - 1);
    pFlags[2][2] = DRLGGRID_GetGridEntry(pGrid, nX + 1, nY - 1);
    pFlags[1][1] = DRLGGRID_GetGridEntry(pGrid, nX, nY);
    pFlags[2][1] = DRLGGRID_GetGridEntry(pGrid, nX + 1, nY);
    pFlags[1][0] = DRLGGRID_GetGridEntry(pGrid, nX, nY + 1);
    pFlags[2][0] = DRLGGRID_GetGridEntry(pGrid, nX + 1, nY + 1);
}

// 0x00680A70
static void DRLGOUTDOORS_MarkRoads(D2DrlgLevelStrc* pLevel, D2DrlgRoomStrc* pRoom)
{
    D2DrlgOutdoorInfoStrc* pInfo = pLevel->pOutdoors;
    D2DrlgOutdoorRoomStrc* pOutdoor = pRoom->pOutdoor;
    D2DrlgCoordStrc tCoords = pRoom->pDrlgCoord;
    tCoords.nPosX -= 1;
    tCoords.nPosY -= 1;
    tCoords.nWidth += 3;
    tCoords.nHeight += 3;

    for (int i = 0; i < pInfo->nVertices; ++i)
    {
        for (D2DrlgVertexStrc* pVertex = pInfo->pRoads[i]; pVertex; pVertex = pVertex->pNext)
        {
            if (pVertex->pNext)
            {
                DRLGGRID_AlterFlagsAlongVertexLine(&pOutdoor->tGrid3C, pVertex, &tCoords, 1, 0, 2);
            }
        }
    }
}

// 0x00680B10
static void __stdcall DRLGOUTDOORS_PlaceRoadTiles(D2DrlgRoomStrc* pRoom)
{
    D2DrlgOutdoorRoomStrc* pOutdoor = pRoom->pOutdoor;
    for (int nX = 1; nX <= pRoom->pDrlgCoord.nWidth + 1; ++nX)
    {
        int aFlags[3][3];
        int nY = pRoom->pDrlgCoord.nHeight + 1;
        DRLGOUTDOORS_ReadNeighbours(&pOutdoor->tGrid3C, aFlags, nX, nY);

        for (; nY >= 1; --nY)
        {
            int nCode = DRLGOUTDOORS_GetPatternCode(aFlags);
            if (nCode)
            {
                unsigned char nRoadCode = gRoadPatternCodes[nCode];
                if (nRoadCode)
                {
                    DRLGGRID_AlterGridFlag(&pOutdoor->tGrid28, nX - 1, nY - 1, (nRoadCode << 8) | 0x82, 3);
                }
            }

            if (nY > 1)
            {
                DRLGOUTDOORS_ShiftNeighbours(&pOutdoor->tGrid3C, aFlags, nX, nY - 1);
            }
        }
    }
}

// 0x00680C80
void __fastcall DRLG_OUTDOORS_GenerateDirtPath(D2DrlgLevelStrc* pLevel, D2DrlgRoomStrc* pRoom)
{
    DRLGGRID_InitializeGridCells(pLevel->pDrlg->pMempool, &pRoom->pOutdoor->tGrid3C, pRoom->pDrlgCoord.nWidth + 3, pRoom->pDrlgCoord.nHeight + 3);
    DRLGOUTDOORS_MarkRoads(pLevel, pRoom);
    DRLGOUTDOORS_PlaceRoadTiles(pRoom);
}

extern const unsigned char gRoadPatternCodes[256] = {
    0, 0, 0x10, 0x10, 0, 0, 0x10, 0x10, 0xE, 0xE, 6, 0x13, 0xE, 0xE, 6, 0x13,
    0xF, 0xF, 5, 5, 0xF, 0xF, 0x15, 0x15, 8, 8, 0xA, 0x26, 8, 8, 0x28, 0x14,
    0, 0, 0x10, 0x10, 0, 0, 0x10, 0x10, 0xE, 0xE, 6, 0x13, 0xE, 0xE, 6, 0x13,
    0xF, 0xF, 5, 5, 0xF, 0xF, 0x15, 0x15, 8, 8, 0xA, 0x26, 8, 8, 0x28, 0x14,
    0xD, 0xD, 7, 7, 0xD, 0xD, 0xD, 7, 4, 4, 0xB, 0x25, 4, 4, 0xB, 0x2B,
    3, 3, 0xC, 0xC, 3, 3, 0x27, 0x27, 9, 9, 2, 0x2B, 9, 9, 0x2C, 0x1A,
    0xD, 0xD, 7, 7, 0xD, 0xD, 0xD, 7, 0x17, 0x17, 0x29, 0x11, 0x17, 0x17, 0x29, 0x11,
    3, 3, 0xC, 0xC, 3, 3, 0x27, 0x27, 0x2A, 0x2A, 0x2E, 0x2A, 0x2A, 0x2A, 0x21, 0x1F,
    0, 0, 0x10, 0x10, 0, 0, 0x10, 0x10, 0xE, 0xE, 6, 0x13, 0xE, 0xE, 6, 0x13,
    0xF, 0xF, 5, 5, 0xF, 0xF, 0x15, 0x15, 8, 8, 0xA, 0x26, 8, 8, 0x23, 0x14,
    0, 0, 0x10, 0x10, 0, 0, 0x10, 0x10, 0xE, 0xE, 6, 0x13, 0xE, 0xE, 6, 0x13,
    0xF, 0xF, 5, 5, 0xF, 0xF, 0x15, 0x15, 8, 8, 0xA, 0x26, 8, 8, 0x28, 0x14,
    0xD, 0xD, 7, 7, 0xD, 0xD, 0xD, 7, 4, 4, 0xB, 0x25, 4, 4, 0xB, 0x25,
    0x12, 0x12, 0x23, 0x23, 0x12, 0x12, 0x16, 0x16, 0x24, 0x24, 0x2D, 0x22, 0x24, 0x24, 0x1C, 0x1D,
    0xD, 0xD, 7, 7, 0xD, 0xD, 0xD, 7, 0x17, 0x17, 0x29, 0x11, 0x17, 0x17, 0x29, 0x11,
    0x12, 0x12, 0x23, 0x23, 0x12, 0x12, 0x16, 0x16, 0x18, 0x18, 0x19, 0x20, 0x18, 0x18, 0x1E, 1
}; // 0x006F2700

static void DRLGOUTDOORS_CalculatePathCoordinates(D2DrlgLevelStrc* pLevel, D2DrlgVertexStrc* pVertex1, D2DrlgVertexStrc* pVertex2)
{
    pVertex2->nPosX = pVertex1->nPosX - pLevel->nPosX;
    pVertex2->nPosY = pVertex1->nPosY - pLevel->nPosY;

    switch (pVertex1->nDirection)
    {
    case 0:
        pVertex2->nPosX = 8 * (pVertex2->nPosX / 8) + 11;
        break;

    case 1:
        pVertex2->nPosY = 8 * (pVertex2->nPosY / 8) + 11;
        break;

    case 2:
        pVertex2->nPosX = 8 * (pVertex2->nPosX / 8) - 5;
        break;

    case 3:
        pVertex2->nPosY = 8 * (pVertex2->nPosY / 8) - 5;
        break;

    default:
        break;
    }

    pVertex2->nPosX += pLevel->nPosX;
    pVertex2->nPosY += pLevel->nPosY;
}

// 0x00680D70
void __stdcall DRLGOUTDOORS_CollectRoadStarts(D2DrlgLevelStrc* pLevel)
{
    D2DrlgOutdoorInfoStrc* pOutdoors = pLevel->pOutdoors;
    pOutdoors->nVertices = 0;

    for (D2DrlgOrthStrc* pRoomData = pOutdoors->pRoomData; pRoomData; pRoomData = pRoomData->pNext)
    {
        D2DrlgLevelStrc* pRoomLevel = pRoomData->pLevel;
        D2DrlgVertexStrc* pVertex;
        switch (pRoomLevel->eLevelId)
        {
        case 1:
            pVertex = &pOutdoors->pVertices[pOutdoors->nVertices];
            pVertex->nDirection = pRoomData->nDirection;

            switch (pRoomData->nDirection)
            {
            case 0:
                pVertex->nPosX = pRoomLevel->nPosX + 59;
                pVertex->nPosY = pRoomLevel->nPosY + 19;
                break;

            case 1:
                pVertex->nPosX = pRoomLevel->nPosX + 29;
                pVertex->nPosY = pRoomLevel->nPosY + 35;
                break;

            case 2:
                pVertex->nPosX = pRoomLevel->nPosX + 4;
                pVertex->nPosY = pRoomLevel->nPosY + 22;
                break;

            case 3:
                pVertex->nPosX = pRoomLevel->nPosX + 29;
                pVertex->nPosY = pRoomLevel->nPosY + 3;
                break;

            default:
                break;
            }

            ++pOutdoors->nVertices;
            break;

        case 26:
            pVertex = &pOutdoors->pVertices[pOutdoors->nVertices];
            pVertex->nPosX = pRoomLevel->nPosX + 27;
            pVertex->nPosY = pRoomLevel->nPosY + 13;
            pVertex->nDirection = 1;
            ++pOutdoors->nVertices;
            break;
        }
    }

    for (int i = 0; i < pOutdoors->nGridWidth; ++i)
    {
        for (int j = 0; j < pOutdoors->nGridHeight; ++j)
        {
            const int nGrid0Entry = DRLGGRID_GetGridEntry(&pOutdoors->pGrid[0], i, j);
            const unsigned int nPacked = DRLGGRID_GetGridEntry(&pOutdoors->pGrid[2], i, j);

            D2DrlgVertexStrc* pVertex = &pOutdoors->pVertices[pOutdoors->nVertices];
            pVertex->nPosX = pLevel->nPosX + 8 * i + 3;
            pVertex->nPosY = pLevel->nPosY + 8 * j + 3;
            pVertex->nDirection = 4;

            const int nPickedFile = (nPacked >> 16) & 0xF;

            switch (nGrid0Entry)
            {
            case 4:
                if (nPickedFile == 3) pVertex->nDirection = 3;
                break;
            case 5:
                if (nPickedFile == 3) pVertex->nDirection = 0;
                break;
            case 6:
                if (nPickedFile == 3) pVertex->nDirection = 1;
                break;
            case 7:
                if (nPickedFile == 3) pVertex->nDirection = 2;
                break;
            case 24:
                pVertex->nDirection = 1;
                break;
            case 25:
                pVertex->nDirection = 0;
                break;
            case 51:
                pVertex->nDirection = nPickedFile != 0;
                break;
            case 52:
                pVertex->nDirection = nPickedFile != 0;
                break;
            case 28:
                if (nPickedFile == 1 && i == pOutdoors->nGridWidth - 2) pVertex->nDirection = 2;
                break;
            default:
                break;
            }

            if (pVertex->nDirection != 4)
            {
                ++pOutdoors->nVertices;
            }
        }
    }

    for (int i = 0; i < pOutdoors->nVertices; ++i)
    {
        DRLGOUTDOORS_CalculatePathCoordinates(pLevel, &pOutdoors->pVertices[i], &pOutdoors->pVertices[6 + i]);
    }
}
