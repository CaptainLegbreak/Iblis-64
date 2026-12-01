#include "D2CMP.h"
#include "D2SysTypes.h"
#include "D2CmpTypes.h"
#include "D2CmpSpriteFile.h"
#include "D2CmpTiles.h"
#include "D2CelDataHash.h"
#include "FogApi.h"
#include "D2GameDecls.h"

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

struct D2PoolSystemStrc;

struct D2CmpGfxHashEntryStrc;

struct D2CmpGfxHashStrc;


extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern "C" const char szGfxHashFile[]; // 0x006E5F44

typedef void(__fastcall* PixelDataFreeCallback)(void* pData);

void* __fastcall FOG_AsyncDataGetBuffer(AsyncData* pAsync); // 0x0040A9E0

void __fastcall FOG_AsyncDataFree(AsyncData* pAsync); // 0x0040AB00

int __fastcall FOG_FreePool(D2PoolSystemStrc* pMemPool, void* pMemory, const char* szFile, int nLine, int n0); // 0x0040B480

PixelDataFreeCallback __fastcall CelGetHardwareFreeCallback(struct D2CmpGfxHashStrc* pHash); // 0x00601A40


int __stdcall CelGameDirToFileDir(int nDirection, unsigned int nDirections); // 0x00600C90

struct D2FindTileEntryStrc;

struct D2CelDataHashEntryStrc;

struct D2CelDataHashStrc;

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize); // 0x00681EF0

extern "C" int __cdecl strcmp(const char* szString1, const char* szString2);


extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile* pAddend); // 0x006CC208

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile* pAddend); // 0x006CC204

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(D2CriticalSectionStrc* pLock); // 0x006CC1FC

long gnTileLockRefCount; // 0x008F03E4

D2CriticalSectionStrc gtCodecLock; // 0x008F03CC

// 0x0060AB80
unsigned int __fastcall GfxHashGetDirectionKey(D2GfxDataStrc* pKey, unsigned int* pDivisor, D2CmpSpriteFileStrc* pCel)
{
    unsigned int nValue = 0;
    *pDivisor = 0;
    switch (pKey->nUnitType)
    {
    case 0:
        *pDivisor = 8;
        if (pKey->nMode == 0 || pKey->nMode == 0x11 || (pKey->dwFlags & 2))
        {
            *pDivisor = 1;
        }
        if (!(pCel->dwFlags & 1))
        {
            nValue = CelGameDirToFileDir(pKey->nDirection, pCel->nDirections);
        }
        break;

    case 1:
        if (!(pCel->dwFlags & 1))
        {
            *pDivisor = pCel->nDirections == 8 ? 4 : 1;
            nValue = CelGameDirToFileDir(pKey->nDirection, pCel->nDirections);
        }
        break;

    default:
        *pDivisor = 1;
        if (pKey->nUnitType == 2)
        {
            nValue = 0;
        }
        else if ((pKey->nUnitType == 6 && (pKey->nFlags & 2)) || pKey->nUnitType == 4 || pKey->nUnitType == 3)
        {
            if (pKey->nUnitType == 4)
            {
                nValue = pKey->nDirection;
            }
            else if (!(pCel->dwFlags & 1))
            {
                nValue = CelGameDirToFileDir(pKey->nDirection, pCel->nDirections);
            }
        }
        break;
    }

    if (!*pDivisor)
    {
        return 0;
    }

    return nValue / *pDivisor;
}

// 0x0060AC60
static unsigned int GfxHashGetIndex(D2GfxDataStrc* pKey, unsigned int* pAux, D2CmpSpriteFileStrc* pFile, int* pValue)
{
    const unsigned int nValue = GfxHashGetDirectionKey(pKey, pAux, pFile);
    *pValue = nValue;
    unsigned int nHash;
    if ((pKey->nUnitType == 6 && (pKey->nFlags & 2)) || pKey->nUnitType == 3 || pKey->nUnitType == 4)
    {
        D2_ASSERT(pKey->szName, 0x2C);
        nHash = SStrHash(pKey->szName, 1, 0) + *pValue;
    }
    else
    {
        nHash = pKey->dwWClassToken + pKey->dwModeToken + pKey->dwArmorType + pKey->dwComponentToken + pKey->dwUnitToken + nValue;
    }
    const unsigned int nShift = nHash >> 8;
    return ((nShift ^ nHash) >> 16 ^ nShift ^ nHash) & 0x1FFF;
}

// 0x0060ACE0
D2CmpGfxHashEntryStrc* __fastcall GfxHashFind(D2CmpGfxHashStrc* pHash, D2GfxDataStrc* pKey, int* pValue, unsigned int* pAux, D2CmpSpriteFileStrc* pFile)
{
    const unsigned int nIndex = GfxHashGetIndex(pKey, pAux, pFile, pValue);
    const int nKey1 = pKey->dwUnitToken;
    const int nKey2 = pKey->dwComponentToken;
    const int nKey3 = pKey->dwArmorType;
    for (D2CmpGfxHashEntryStrc* pEntry = pHash->pBuckets[nIndex]; pEntry; pEntry = pEntry->pNext)
    {
        if (pKey->nUnitType == 6 && (pKey->nFlags & 2))
        {
            if (nKey1 == pEntry->nKey1 && nKey2 == pEntry->nKey2 && nKey3 == pEntry->nKey3 && pKey->dwModeToken == pEntry->nKey4 && pKey->dwWClassToken == pEntry->nKey5
                && pKey->nOverlay == pEntry->nSub && *pValue == pEntry->nValue)
            {
                return pEntry;
            }
        }
        else if (pKey->nUnitType == 4 || pKey->nUnitType == 3)
        {
            if (nKey1 == pEntry->nKey1 && nKey2 == pEntry->nKey2 && nKey3 == pEntry->nKey3 && pKey->dwModeToken == pEntry->nKey4 && pKey->dwWClassToken == pEntry->nKey5
                && pKey->nUnitIndex == pEntry->nSub && *pValue == pEntry->nValue)
            {
                return pEntry;
            }
        }
        else
        {
            if (nKey1 == pEntry->nKey1 && nKey2 == pEntry->nKey2 && nKey3 == pEntry->nKey3 && pKey->dwModeToken == pEntry->nKey4 && pKey->dwWClassToken == pEntry->nKey5
                && *pValue == pEntry->nValue)
            {
                return pEntry;
            }
        }
    }
    return 0;
}

// 0x0060ADC0
D2CmpGfxHashEntryStrc* __fastcall GfxHashAdd(D2PoolSystemStrc* pMemPool, D2CmpGfxHashStrc* pHash, D2CmpSpriteEntryStrc* pInfo, D2GfxDataStrc* pKey, D2CmpSpriteFileStrc* pFile)
{
    D2CmpGfxHashEntryStrc* pEntry = (D2CmpGfxHashEntryStrc*)FOG_AllocPool(pMemPool, sizeof(D2CmpGfxHashEntryStrc), ".\\SRC\\GfxHash.cpp", 0xEF, 0);
    pEntry->pInfo = pInfo;
    pInfo = 0;
    const unsigned int nIndex = GfxHashGetIndex(pKey, (unsigned int*)&pInfo, pFile, &pEntry->nValue);
    pEntry->nKey1 = pKey->dwUnitToken;
    pEntry->nKey2 = pKey->dwComponentToken;
    pEntry->nKey3 = pKey->dwArmorType;
    pEntry->nKey4 = pKey->dwModeToken;
    pEntry->nKey5 = pKey->dwWClassToken;
    if (pKey->nUnitType == 6 && (pKey->nFlags & 2))
    {
        pEntry->nSub = pKey->nOverlay;
    }
    else if (pKey->nUnitType == 4 || pKey->nUnitType == 3)
    {
        pEntry->nSub = pKey->nUnitIndex;
    }
    pEntry->pPrev = 0;
    pEntry->pNext = pHash->pBuckets[nIndex];
    if (pEntry->pNext)
    {
        pEntry->pNext->pPrev = pEntry;
    }
    pEntry->nIndex = nIndex;
    pHash->pBuckets[nIndex] = pEntry;
    return pEntry;
}

// 0x0060CD30
void __cdecl CodecInitLock()
{
    if (InterlockedIncrement(&gnTileLockRefCount) == 1)
        InitializeCriticalSection(&gtCodecLock);
}

// 0x0060CD50
void __cdecl CodecReleaseLock()
{
    if (InterlockedDecrement(&gnTileLockRefCount) == 0)
        DeleteCriticalSection(&gtCodecLock);
}

// 0x0060A9D0
void __fastcall GfxHashFreeEntry(D2CmpGfxHashStrc* pHash, int nUnused, D2PoolSystemStrc* pMemPool, D2CmpGfxHashEntryStrc* pEntry)
{
    void* pBlocks = 0;
    D2CmpGfxHashEntryStrc* pEntryCopy = pEntry;
    D2CmpGfxHashEntryStrc** ppBucket = &*(pEntryCopy->nIndex + pHash->pBuckets);
    if (*ppBucket == pEntry)
    {
        *ppBucket = pEntry->pNext;
    }

    D2CmpSpriteEntryStrc* pInfo = pEntry->pInfo;
    AsyncData* pAsync = pInfo->tHeader.pAsync;
    if (pAsync)
    {
        if (pInfo->tHeader.bFramesInitialized)
        {
            PixelDataFreeCallback pfnFree = CelGetHardwareFreeCallback(pHash);
            char* pData = (char*)FOG_AsyncDataGetBuffer(pAsync);
            D2_ASSERT(pData, 0x5F);
            unsigned int nOffset = 0;
            pBlocks = ((D2CelStrc*)pData)->pBlockPixelData;
            for (unsigned int i = 0; i < pInfo->tHeader.nFramesPerDirection * (int)pInfo->tHeader.nFrames;)
            {
                D2CelStrc* pFrame = (D2CelStrc*)(nOffset + pData);
                void* const tPPixelData = pFrame->pBlockPixelData;
                if (tPPixelData)
                {
                    if (pfnFree)
                    {
                        pfnFree(tPPixelData);
                    }
                    pFrame->pBlockPixelData = 0;
                }
                nOffset = nOffset + (pFrame->nLength + pFrame->nDataSize + 0x23);
                ++i;
            }

            if (pBlocks)
            {
                FOG_FreePool(pMemPool, pBlocks, ".\\SRC\\GfxHash.cpp", 0x82, 0);
            }
        }

        FOG_AsyncDataFree(pAsync);
        pInfo->tHeader.pAsync = 0;
    }

    FOG_FreePool(pMemPool, pEntry, ".\\SRC\\GfxHash.cpp", 0x8E, 0);
}

// 0x0060AAF0
void __fastcall GfxHashInit(D2CmpGfxHashStrc* pHash)
{
    memset(pHash, 0, sizeof(D2CmpGfxHashStrc));
}

// 0x0060AB70
void __stdcall GfxHashDumpStats()
{
}

// 0x0060AC50
void __stdcall sub_0060AC50_Nop()
{
}

