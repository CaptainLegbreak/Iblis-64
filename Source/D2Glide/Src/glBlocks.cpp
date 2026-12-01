#include "D2Glide.h"
#include "D2GfxTypes.h"
#include "D2GlideTypes.h"
#include "D2Win32Types.h"
#include "FogApi.h"
#include "D2SoundApi.h"
#include "StormApi2.h"
#include "D2DDrawApi.h"
#include "D2DrlgMaps.h"

unsigned char* gpGlideTileDecodeBuffer;                                                            // 0x00880BFC
unsigned char* gpGlideFloorDecodeBuffer;                                                           // 0x00880C00

extern D2GrTexInfoStrc gtGlideFloorTexInfo; // 0x0072F6BC

extern D2GrTexInfoStrc gtGlideTileTexInfo; // 0x0072F6A8

extern void (__stdcall* gpfnGrTexDownloadMipMap)(int nTmu, int nStartAddress, int nEvenOdd, D2GrTexInfoStrc* pInfo); // 0x0087EAB8
extern void (__stdcall* gpfnGrTexSource)(int nTmu, int nStartAddress, int nEvenOdd, D2GrTexInfoStrc* pInfo); // 0x0087EB98

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize); // 0x00681EF0

extern D2GlideTileCacheStrc gtGlideTileCache; // 0x0087EB48

extern int gnGlideTileTmu; // 0x00880BF8

extern unsigned char* gpGlideTileDecodeBuffer; // 0x00880BFC

extern unsigned char* gpGlideFloorDecodeBuffer; // 0x00880C00

// Kept noinline: a static whose callers here pass its arguments in registers (the #368 case).

extern D2GlideFloorCacheStrc gtGlideFloorCache; // 0x0087EB68

extern "C" __declspec(noreturn) void __cdecl exit(int nCode);
extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize);

void __fastcall GLFLOORCACHE_FloorCacheRemove(D2GlideFloorCacheStrc* pCache, int nIndex); // 0x0050F750

// 0x0050F8C0
void __cdecl GLBLOCKS_FreeBlockBuffers()
{
    if (gpGlideTileDecodeBuffer)
    {
        FOG_Free(gpGlideTileDecodeBuffer, ".\\Src\\glBlocks.cpp", 0x3F, 0);
        gpGlideTileDecodeBuffer = 0;
    }
    if (gpGlideFloorDecodeBuffer)
    {
        FOG_Free(gpGlideFloorDecodeBuffer, ".\\Src\\glBlocks.cpp", 0x45, 0);
        gpGlideFloorDecodeBuffer = 0;
    }
}

// 0x0050F870
void __cdecl GLBLOCKS_InitBlockBuffers()
{
    gpGlideTileDecodeBuffer = (unsigned char*)FOG_Alloc(0x400, ".\\Src\\glBlocks.cpp", 0x33, 0);
    gpGlideFloorDecodeBuffer = (unsigned char*)FOG_Alloc(0x8000, ".\\Src\\glBlocks.cpp", 0x34, 0);
    gtGlideTileTexInfo.pData = gpGlideTileDecodeBuffer;
    gtGlideFloorTexInfo.pData = gpGlideFloorDecodeBuffer;
}
// 0x0050F910
static void GLIDE_DecodeTileRuns(const unsigned char* pData, unsigned char* pDst)
{
    int nRows = 0x20;
    unsigned char* pRow = pDst;
    unsigned char* p = pDst;
    const unsigned char* pSrc = pData;
    memset(pDst, 0, 0x400);

    do
    {
        const unsigned char nGap = *pSrc++;
        unsigned char nCount = *pSrc++;
        if (!nGap && !nCount)
        {
            --nRows;
            pRow += 0x20;
            p = pRow;
        }
        else
        {
            p += nGap;
            while (nCount--)
            {
                *p++ = *pSrc++;
            }
        }
    }
    while (nRows);
}
// 0x0050F980
void __stdcall GLVERTEX_DecodeTileBlocks(D2TileLibraryEntryStrc* pTile, unsigned char* pDst)
{
    memset(pDst, 0, 0x8000);

    for (int i = 0; i < pTile->nBlocks; ++i)
    {
        const D2GlideTileStrc* pBlock = &pTile->pBlocks[i];
        unsigned char* p = pBlock->nPosX + ((pBlock->nPosY << 8) + pDst);
        const unsigned short nFormat = pBlock->nFormat;
        if (!(nFormat & 1))
        {
            continue;
        }

        if (nFormat & 4)
        {
            const unsigned char* pSrc = pBlock->pData;
            int nRows = 15;
            unsigned char* pRow = p;
            do
            {
                const unsigned char nGap = *pSrc++;
                unsigned char nCount = *pSrc++;
                if (!nGap && !nCount)
                {
                    --nRows;
                    pRow += 0x100;
                    p = pRow;
                }
                else
                {
                    p += nGap;
                    while (nCount--)
                    {
                        *p++ = *pSrc++;
                    }
                }
            }
            while (nRows);
        }
        else
        {
            const unsigned char* pSrc = pBlock->pData;
            p += 0x0E;
            int nLength = 4;
            D2_ASSERT(pSrc, 0xA8);
            D2_ASSERT(pDst, 0xA9);
            for (int nRow = 0; nRow < 15; ++nRow)
            {
                memcpy(p, pSrc, nLength);
                pSrc += nLength;
                if (nRow < 7)
                {
                    p += 0xFE;
                    nLength += 4;
                }
                else
                {
                    p += 0x102;
                    nLength -= 4;
                }
            }
        }
    }
}

// 0x0050FAD0
int __fastcall GLTEXTURECACHE_BindFloorTexture(D2TileLibraryEntryStrc* pTile)
{
    int bResult = 0;
    if (D2CMPTileValidate(pTile, 1, 0))
    {
        D2_ASSERT(pTile->nCacheIndex >= 0, 0xD8);
        int nTexAddress;
        if (pTile->nCacheIndex == 0)
        {
            GLVERTEX_DecodeTileBlocks(pTile, gpGlideFloorDecodeBuffer);
            pTile->nCacheIndex = GLFLOORCACHE_FloorCacheAdd(&gtGlideFloorCache);
            const int nEntry = pTile->nCacheIndex - 1;
            D2_ASSERT(nEntry >= 0, 0xE5);
            D2_ASSERT(nEntry < gtGlideFloorCache.nCount, 0xE6);
            gtGlideFloorCache.pEntries[pTile->nCacheIndex - 1].pTile = pTile;
            nTexAddress = gtGlideFloorCache.pEntries[pTile->nCacheIndex - 1].nAddress;
            gpfnGrTexDownloadMipMap(gnGlideTileTmu, nTexAddress, 3, &gtGlideFloorTexInfo);
        }
        else
        {
            GLFLOORCACHE_FloorCacheTouch(&gtGlideFloorCache, pTile->nCacheIndex);
            nTexAddress = gtGlideFloorCache.pEntries[pTile->nCacheIndex - 1].nAddress;
        }
        gpfnGrTexSource(gnGlideTileTmu, nTexAddress, 3, &gtGlideFloorTexInfo);
        GLCORE_SetTextureCombineMode(gnGlideTileTmu);
        bResult = 1;
    }
    return bResult;
}

D2GlideTileCacheStrc gtGlideTileCache; // 0x0087EB48

int gnGlideTileTmu; // 0x00880BF8

// 0x0050FBD0
void __fastcall GLIDE_BindTileTexture(D2GlideTileStrc* pTile)
{
    D2_ASSERT(pTile->nCacheIndex >= 0, 0x105);

    int nTexAddress;
    if (pTile->nCacheIndex == 0)
    {
        GLIDE_DecodeTileRuns(pTile->pData, gpGlideTileDecodeBuffer);
        pTile->nCacheIndex = GLSUBTILECACHE_TileCacheAdd(&gtGlideTileCache);
        const int nEntry = pTile->nCacheIndex - 1;
        D2_ASSERT(nEntry >= 0, 0x112);
        D2_ASSERT(nEntry < gtGlideTileCache.nCount, 0x113);
        gtGlideTileCache.pEntries[pTile->nCacheIndex - 1].pTile = pTile;
        nTexAddress = gtGlideTileCache.pEntries[pTile->nCacheIndex - 1].nAddress;
        gpfnGrTexDownloadMipMap(gnGlideTileTmu, nTexAddress, 3, &gtGlideTileTexInfo);
    }
    else
    {
        GLSUBTILECACHE_TileCacheTouch(&gtGlideTileCache, pTile->nCacheIndex);
        nTexAddress = gtGlideTileCache.pEntries[pTile->nCacheIndex - 1].nAddress;
    }

    gpfnGrTexSource(gnGlideTileTmu, nTexAddress, 3, &gtGlideTileTexInfo);
    GLCORE_SetTextureCombineMode(gnGlideTileTmu);
}

// 0x0050FCB0
void __fastcall GLFLOORCACHE_ReleaseTileCache(D2TileLibraryEntryStrc* pTile)
{
    if (pTile->nCacheIndex > 0)
    {
        GLFLOORCACHE_FloorCacheRemove(&gtGlideFloorCache, (short)(pTile->nCacheIndex - 1));
    }

    for (int i = 0; i < pTile->nBlocks; ++i)
    {
        if (pTile->pBlocks[i].nCacheIndex > 0)
        {
            GLSUBTILECACHE_TileCacheRelease(&gtGlideTileCache, (short)(pTile->pBlocks[i].nCacheIndex - 1));
        }
    }
}

D2GrTexInfoStrc gtGlideTileTexInfo = { 5, 5, 0, 5 }; // 0x0072F6A8

D2GrTexInfoStrc gtGlideFloorTexInfo = { 8, 8, 1, 5 }; // 0x0072F6BC
