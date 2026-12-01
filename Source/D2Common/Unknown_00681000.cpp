#include "D2Common.h"
#include "D2CommonInternal.h"
#include "D2Drlg.h"
#include "D2DrlgMaps.h"
#include "D2Structs.h"
#include "D2Path.h"
#include "D2DrlgRooms.h"
#include "D2LanguageNames.h"

struct D2PoolSystemStrc;
struct D2DrlgVertexStrc;

struct D2DrlgOrthStrc;

struct D2DrlgOutdoorInfoStrc;


int __fastcall DRLGOUTDOORS_TestGridCellSpawnValid(D2DrlgLevelStrc* pLevel, int nX, int nY); // 0x00674200


extern const int gnOutdoorScanXOffsets[4]; // 0x006F2810

extern const int gnOutdoorScanYOffsets[4]; // 0x006F2800

struct D2DrlgGridStrc;

void __stdcall DRLGOUTDOORS_SetRoadEnds(D2DrlgLevelStrc* pLevel); // 0x00681000

extern const int gnAct1PathOffsetX[4]; // 0x006F2820

extern const int gnAct1PathOffsetY[4]; // 0x006F2830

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

// 0x00681000
void __stdcall DRLGOUTDOORS_SetRoadEnds(D2DrlgLevelStrc* pLevel)
{
    D2DrlgOutdoorInfoStrc* pOutdoors = pLevel->pOutdoors;
    int nX = -1;
    int nY = -1;

    if (pOutdoors->dwFlags & 0x10 && (DRLGOUTWILD_GetBridgeCoords(pLevel, &nX, &nY), nX != -1))
    {
        const int nPosX = pLevel->nPosX + 8 * nX + 3;
        const int nPosY = pLevel->nPosY + 8 * nY + 3;

        for (int i = 0; i < pOutdoors->nVertices; ++i)
        {
            if (pOutdoors->pVertices[i].nPosX > nPosX)
            {
                pOutdoors->pVertices[18 + i].nPosX = nPosX + 8;
                pOutdoors->pVertices[18 + i].nDirection = 0;
                pOutdoors->pVertices[18 + i].nPosY = nPosY;
            }
            else
            {
                pOutdoors->pVertices[18 + i].nPosX = nPosX;
                pOutdoors->pVertices[18 + i].nDirection = 2;
                pOutdoors->pVertices[18 + i].nPosY = nPosY;
            }
        }
    }
    else
    {
        const int* pnCount = &pOutdoors->nVertices;
        for (int i = 0; i < *pnCount; ++i)
        {
            if (!i)
            {
                int nPosX = 0;
                int nPosY = 0;
                int j = 0;
                if (*pnCount == 1)
                {
                    nPosX = pOutdoors->nGridWidth / 2;
                    nPosY = pOutdoors->nGridHeight / 2;
                }
                else
                {
                    for (int m = 0; m < *pnCount; ++m)
                    {
                        nPosX += pOutdoors->pVertices[m].nPosX - pLevel->nPosX;
                        nPosY += pOutdoors->pVertices[m].nPosY - pLevel->nPosY;
                    }
                    nPosX /= 8 * pOutdoors->nVertices;
                    nPosY /= 8 * pOutdoors->nVertices;
                }
                int bBreak = 0;
                for (; j < 8; ++j)
                {
                    if (bBreak)
                    {
                        break;
                    }

                    for (int k = 0; k < 4; ++k)
                    {
                        nX = nPosX + j * gnOutdoorScanXOffsets[k];
                        nY = nPosY + j * gnOutdoorScanYOffsets[k];

                        if (nX >= 0 && nX < pOutdoors->nGridWidth && nY >= 0 && nY < pOutdoors->nGridHeight)
                        {
                            if (DRLGOUTDOORS_TestGridCellSpawnValid(pLevel, nX, nY))
                            {
                                bBreak = 1;
                                break;
                            }
                        }
                    }
                }

                pOutdoors->pVertices[18].nPosX = pLevel->nPosX + 8 * nX + 3;
                pOutdoors->pVertices[18].nPosY = pLevel->nPosY + 8 * nY + 3;
                pOutdoors->pVertices[18].nDirection = 4;
            }
            else
            {
                pOutdoors->pVertices[18 + i].nPosX = pOutdoors->pVertices[18].nPosX;
                pOutdoors->pVertices[18 + i].nPosY = pOutdoors->pVertices[18].nPosY;
                pOutdoors->pVertices[18 + i].nDirection = 4;
            }
        }
    }

    for (int i = 0; i < pOutdoors->nVertices; ++i)
    {
        DRLGOUTDOORS_CalculatePathCoordinates(pLevel, &pOutdoors->pVertices[18 + i], &pOutdoors->pVertices[12 + i]);
    }
}

static inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = (unsigned __int64)pSeed->nLowSeed * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

// 0x00681240
static void __stdcall DRLGOUTDOORS_PlaceRoadVertices(D2DrlgLevelStrc* pLevel, int nRoad)
{
    D2PoolSystemStrc* pMemPool = pLevel->pDrlg->pMempool;
    D2DrlgOutdoorInfoStrc* pOutdoors = pLevel->pOutdoors;
    D2DrlgVertexStrc* pVertex = pOutdoors->pRoads[nRoad];
    int nRand = SEED_RollRandomNumber(&pLevel->pSeed) & 3;
    if (!pVertex)
    {
        return;
    }

    if (pOutdoors->pVertices[18 + nRoad].nDirection != 4)
    {
        D2DrlgVertexStrc* pNew = DRLGVER_AllocVertex(pMemPool, 0);
        pNew->nPosX = pOutdoors->pVertices[18 + nRoad].nPosX;
        pNew->nPosY = pOutdoors->pVertices[18 + nRoad].nPosY;
        pNew->pNext = pVertex;
        pOutdoors->pRoads[nRoad] = pNew;
    }

    pVertex->nPosX = pOutdoors->pVertices[12 + nRoad].nPosX;
    pVertex->nPosY = pOutdoors->pVertices[12 + nRoad].nPosY;

    for (pVertex = pVertex->pNext; pVertex; pVertex = pVertex->pNext)
    {
        if (!pVertex->pNext)
        {
            pVertex->nPosX = pOutdoors->pVertices[6 + nRoad].nPosX;
            pVertex->nPosY = pOutdoors->pVertices[6 + nRoad].nPosY;
            D2DrlgVertexStrc* pNew = DRLGVER_AllocVertex(pMemPool, 0);
            pNew->nPosX = pOutdoors->pVertices[nRoad].nPosX;
            pNew->nPosY = pOutdoors->pVertices[nRoad].nPosY;
            pVertex->pNext = pNew;
            return;
        }

        int nOffsetX = ((SEED_RollRandomNumber(&pLevel->pSeed) & 1) + 2) * gnAct1PathOffsetX[nRand];
        int nOffsetY = ((SEED_RollRandomNumber(&pLevel->pSeed) & 1) + 2) * gnAct1PathOffsetY[nRand];
        nRand = (nRand + 1) % 4;
        pVertex->nPosX *= 8;
        pVertex->nPosY *= 8;
        pVertex->nPosX = pLevel->nPosX + pVertex->nPosX + nOffsetX + 3;
        pVertex->nPosY = pLevel->nPosY + pVertex->nPosY + nOffsetY + 3;
    }
}

// 0x00681420
void __fastcall DRLGOUTDOORS_SpawnAct1DirtPaths(D2DrlgLevelStrc* pLevel)
{
    D2DrlgOutdoorInfoStrc* pOutdoors = pLevel->pOutdoors;
    DRLGOUTDOORS_CollectRoadStarts(pLevel);
    DRLGOUTDOORS_SetRoadEnds(pLevel);

    for (int nPath = 0; nPath < pOutdoors->nVertices; ++nPath)
    {
        if (DRLGOUTDOORS_BuildRoad(pLevel, nPath))
        {
            DRLGGRID_SetVertexGridFlags(&pOutdoors->pGrid[2], pOutdoors->pRoads[nPath], 0x80);
            DRLGOUTDOORS_PlaceRoadVertices(pLevel, nPath);
        }
    }
}

extern const int gnOutdoorScanYOffsets[4] = { 0, 1, -1 }; // 0x006F2800

extern const int gnOutdoorScanXOffsets[4] = { -1, 0, 0, 1 }; // 0x006F2810

extern const int gnAct1PathOffsetX[4] = { 1, 0, -1 }; // 0x006F2820

extern const int gnAct1PathOffsetY[4] = { 0, 1, 0, -1 }; // 0x006F2830
