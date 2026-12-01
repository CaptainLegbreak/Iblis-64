#include "D2Client.h"
#include "D2ClientFuncs.h"

#include "D2DrlgMaps.h"

#include "D2ClientUi.h"

#include "D2ClientSound.h"
#include "FogApi.h"
#include "D2GfxApi.h"
#include "D2ClientView.h"

extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09
#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }



extern D2LightOffsetsStrc gaLightOffsetsA[]; // 0x0072ABC8

extern D2LightOffsetsStrc gaLightOffsetsB[]; // 0x0072A9E8


extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(); // 0x006CC260

// 0x004DEDB0
static inline D2LightOffsetsStrc* __stdcall WALL2_GetLightOffsets(D2TileLibraryEntryStrc* pTile, unsigned int* pCount, int bAlternate)
{
    *pCount = gaLightSampleCounts[pTile->nLightDirection];
    if (bAlternate)
        return &gaLightOffsetsA[pTile->nLightDirection];
    return &gaLightOffsetsB[pTile->nLightDirection];
}

// 0x004DEDF0
static void __stdcall WALL2_UpdateTileLights(D2ViewCellStrc* pEntry, D2ViewStrc* pCtx)
{
    if (!pEntry->pUpperList)
        return;

    const int nScreenPanels = UI_GetPanelSlideMode();
    const int bPerspective = sub_004F51D0_IsPerspective();
    const unsigned int nTick = GetTickCount();
    for (D2ViewNodeStrc* pNode = pEntry->pUpperList; pNode; pNode = pNode->pNext)
    {
        D2DrlgTileDataStrc* pTileData = pNode->pTileData;
        if ((pTileData->dwPopFlags & 4) && nTick >= pTileData->nPopTick)
        {
            pTileData->dwPopFlags &= ~4;
            pTileData->dwFlags |= 8;
        }

        if (pTileData->dwFlags & 0x408)
            continue;

        if (!(pTileData->dwFlags & 0x1C000))
            continue;

        unsigned int nCount;
        D2LightOffsetsStrc* pOffsets = WALL2_GetLightOffsets(pTileData->pTile, &nCount, pTileData->dwPopFlags & 1);
        D2GfxLightStrc tLight;
        for (unsigned int i = 0; i < nCount; ++i)
        {
            unsigned char nValue0;
            unsigned char nValue1;
            unsigned char nValue2;
            unsigned char nValue3;
            SCMD_ReadGridCell(pNode->nX + 8 * pOffsets->aOffset[i].nX, pNode->nY + 8 * pOffsets->aOffset[i].nY, &nValue0, &nValue1, &nValue2, &nValue3);
            nValue0 = nValue0 > 0 ? nValue0 : 0;
            tLight.aColor[i] = (nValue3 << 24) | (nValue2 << 16) | (nValue1 << 8) | nValue0;
        }

        const unsigned char nAlpha = pTileData->nRed;
        int nX;
        int nY;
        if (bPerspective)
        {
            nX = pNode->nX;
            nY = pNode->nY;
        }
        else
        {
            nX = pCtx->tViewRect.left - pCtx->nPosX + pTileData->nWidth;
            nY = pTileData->nHeight - pCtx->nPosY + pCtx->tViewRect.top;
        }

        int bDrawn;
        if (nAlpha != 0xFF)
            bDrawn = TILE_TileDrawTrans(pTileData->pTile, nX, nY, &tLight, nScreenPanels, nAlpha);
        else
            bDrawn = TILE_TileDrawLit(pTileData->pTile, nX, nY, &tLight, nScreenPanels);

        if (bDrawn)
            pTileData->dwFlags |= 0x20000;
    }
}

// 0x004DEF80
void __stdcall DWALL_DrawCellTiles(D2ViewCellStrc* pCell, int nPass, D2ViewStrc* pView)
{
    const int nGamma = UI_GetPanelSlideMode();
    const int bPerspective = D2GFX_CheckPerspective();
    const int nDetail = DLIGHTMAP_GetRenderMode();
    const unsigned int dwTick = GetTickCount();
    const int bFade = nDetail >= 4;
    D2_ASSERT(nPass == 0 || nPass == 1, 0xF3);

    for (D2ViewNodeStrc* pNode = pCell->pWallList; pNode; pNode = pNode->pNext)
    {
        D2DrlgTileDataStrc* ptTile = pNode->pTileData;
        D2_ASSERT(ptTile->nTileType != 0xF, 0xF9);

        const unsigned int dwFade = ptTile->dwPopFlags;
        if (dwFade & 2)
        {
            if (bFade)
            {
                if (dwTick < ptTile->nPopTick)
                {
                    ptTile->nRed = ptTile->nGreen + (ptTile->nBlue - ptTile->nGreen) * (int)(dwTick - ptTile->nPopTick + 500) / 500;
                }
                else
                {
                    unsigned char* pAlpha = &ptTile->nRed;
                    *pAlpha = ptTile->nBlue;
                    ptTile->dwPopFlags = dwFade & ~2;
                }
            }
            else
            {
                unsigned char* pAlpha = &ptTile->nRed;
                *pAlpha = ptTile->nBlue;
                ptTile->dwPopFlags = dwFade & ~2;
            }

            if (!ptTile->nRed)
                ptTile->dwFlags |= 0x400;
            else
                ptTile->dwFlags &= ~0x400;
        }

        if ((ptTile->dwPopFlags & 4) && dwTick >= ptTile->nPopTick)
        {
            ptTile->dwPopFlags &= ~4;
            ptTile->dwFlags |= 8;
        }

        if (!(ptTile->dwFlags & 0x408) && nPass != ((ptTile->dwFlags & 0x1C000) != 0))
        {
            unsigned int nCount;
            const D2LightOffsetsStrc* pOffsets = WALL2_GetLightOffsets(ptTile->pTile, &nCount, ptTile->dwPopFlags & 1);
            D2GfxLightStrc tLight;
            for (unsigned int i = 0; i < nCount; ++i)
            {
                unsigned char nC0, nC1, nC2, nC3;
                SCMD_ReadGridCell(pNode->nX + 8 * pOffsets->aOffset[i].nX, pNode->nY + 8 * pOffsets->aOffset[i].nY, &nC0, &nC1, &nC2, &nC3);
                nC0 = nC0 > 0 ? nC0 : 0;
                tLight.aColor[i] = (((((nC3 << 8) | nC2) << 8) | nC1) << 8) | nC0;
            }

            const unsigned char nAlpha = ptTile->nRed;
            int nX;
            int nY;
            if (bPerspective)
            {
                nX = pNode->nX;
                nY = pNode->nY;
            }
            else
            {
                nX = pView->tViewRect.left - pView->nPosX + ptTile->nWidth;
                nY = ptTile->nHeight - pView->nPosY + pView->tViewRect.top;
            }

            int bDrawn;
            if (nAlpha != 0xFF)
                bDrawn = TILE_TileDrawTrans(ptTile->pTile, nX, nY, &tLight, nGamma, nAlpha);
            else
                bDrawn = TILE_TileDrawLit(ptTile->pTile, nX, nY, &tLight, nGamma);

            if (bDrawn)
                ptTile->dwFlags |= 0x20000;
        }
    }
}

// 0x004DF480
void __fastcall WALL2_UpdateAllTileLights(D2ViewStrc* pCtx)
{
    int nCount = pCtx->tGrid.nSize * pCtx->tGrid.nSize;
    D2ViewCellStrc* pEntry = pCtx->tGrid.pCells;
    while (nCount--)
    {
        WALL2_UpdateTileLights(pEntry, pCtx);
        ++pEntry;
    }
}

#pragma pack(push, 1)
struct d2data_0072A9A8_t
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

extern "C" struct d2data_0072A9A8_t gData_0072A9A8; // 0x0072A9A8

extern "C" struct d2data_0072A9A8_t gData_0072A9A8 = {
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
}; // 0x0072A9A8

extern const unsigned int gaLightSampleCounts[10] = { 0, 6, 6, 6, 6, 6, 6, 6, 6, 6 }; // 0x006DB9D8

extern D2LightOffsetsStrc gaLightOffsetsB[10] = {
    { { 0 } },
    { {
    { 2, 5 },
    { 2, 3 },
    { 2, 1 },
    { 2, -1 },
    { 2, -3 },
    { 2, -5 }
} },
    { {
    { -5, 2 },
    { -3, 2 },
    { -1, 2 },
    { 1, 2 },
    { 3, 2 },
    { 5, 2 }
} },
    { {
    { 2, 5 },
    { 2, 3 },
    { 2, 2 },
    { 2, 2 },
    { 3, 2 },
    { 5, 2 }
} },
    { {
    { -5, 2 },
    { -3, 2 },
    { -1, 2 },
    { 2, -1 },
    { 2, -3 },
    { 2, -5 }
} },
    { { 0 } },
    { {
    { 2, 5 },
    { 2, 3 },
    { 2, 1 },
    { 2, -1 },
    { 2, -3 },
    { 2, -5 }
} },
    { {
    { -5, 2 },
    { -3, 2 },
    { -1, 2 },
    { 1, 2 },
    { 3, 2 },
    { 5, 2 }
} },
    { {
    { 2, 5 },
    { 2, 3 },
    { 2, 2 },
    { 2, 2 },
    { 3, 2 },
    { 5, 2 }
} },
    { {
    { -5, 2 },
    { -3, 2 },
    { -1, 2 },
    { 2, -1 },
    { 2, -3 },
    { 2, -5 }
} }
}; // 0x0072A9E8

extern D2LightOffsetsStrc gaLightOffsetsA[10] = {
    { { 0 } },
    { {
    { -2, 5 },
    { -2, 3 },
    { -2, 1 },
    { -2, -1 },
    { -2, -3 },
    { -2, -5 }
} },
    { {
    { -5, -2 },
    { -3, -2 },
    { -1, -2 },
    { 1, -2 },
    { 3, -2 },
    { 5, -2 }
} },
    { {
    { -2, 5 },
    { -2, 3 },
    { -2, -2 },
    { -2, -2 },
    { 3, -2 },
    { 5, -2 }
} },
    { {
    { -5, -2 },
    { -3, -2 },
    { -1, -2 },
    { -2, -1 },
    { -2, -3 },
    { -2, -5 }
} },
    { { 0 } },
    { {
    { -2, 5 },
    { -2, 3 },
    { -2, 1 },
    { -2, -1 },
    { -2, -3 },
    { -2, -5 }
} },
    { {
    { -5, -2 },
    { -3, -2 },
    { -1, -2 },
    { 1, -2 },
    { 3, -2 },
    { 5, -2 }
} },
    { {
    { -2, 5 },
    { -2, 3 },
    { -2, -2 },
    { -2, -2 },
    { 3, -2 },
    { 5, -2 }
} },
    { {
    { -5, -2 },
    { -3, -2 },
    { -1, -2 },
    { -2, -1 },
    { -2, -3 },
    { -2, -5 }
} }
}; // 0x0072ABC8
