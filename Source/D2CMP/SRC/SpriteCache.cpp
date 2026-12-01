#include "D2CMP.h"

#include "D2CmpTiles.h"

#include "D2CmpCelFile.h"

#include "D2GameTypes.h"

#include "D2WinTypes.h"

#include "D2CmpTypes.h"
#include "D2CmpSpriteFile.h"
#include "D2DrlgMaps.h"
#include "D2CmpTileLib.h"

#include "D2CmpCache.h"

#include "D2SpriteCache.h"
#include "D2CelDataHash.h"

#include "D2FogSystemInfo.h"
#include "FogApi.h"
#include "FogApi.h"
#include "FogApi2.h"
#include "D2HellApi.h"
#include "D2BNClientApi.h"


#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

#define D2CMP_BITCOUNT_BX(x) ((x) - (((x) >> 1) & 0x77777777) - (((x) >> 2) & 0x33333333) - (((x) >> 3) & 0x11111111))

#define D2CMP_BITCOUNT(x) (((D2CMP_BITCOUNT_BX(x) + (D2CMP_BITCOUNT_BX(x) >> 4)) & 0x0F0F0F0F) % 255)

struct D2PoolSystemStrc;
#define APPEND_CODE(q, dw) \
    if ((char)(dw) != 0x20) { *q++ = (char)(dw); \
        if ((char)((dw) >> 8) != 0x20) { *q++ = (char)((dw) >> 8); \
            if ((char)((dw) >> 16) != 0x20) { *q++ = (char)((dw) >> 16); } } }

struct D2SpriteCacheNodeStrc;


struct D2CriticalSectionStrc;

struct D2SpriteCacheStrc;

struct D2CmpCacheKeyStrc;

struct D2CmpCacheListEntryStrc;

struct D2TileListHeaderStrc;

struct D2CmpTileStrc;


struct D2CmpValueObjStrc;

struct D2SpriteCacheLockStrc;




struct D2FogSystemInfoStrc;

struct D2CelBlockStrc;

struct AsyncData;

struct D2CmpSpriteFileStrc;

struct D2CmpSpriteEntryStrc;


extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(D2CriticalSectionStrc* pLock); // 0x006CC218

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(D2CriticalSectionStrc* pLock); // 0x006CC214

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(D2CriticalSectionStrc* pLock); // 0x006CC1FC


D2LRUCacheStrc gCmpPool; // 0x0088CAE0

extern void* gpfnTileFreeCallback; // 0x0088CB1C

D2SpriteCacheStrc gCmpTileCache;                                                                            // 0x0089DB60

D2SpriteCacheNodeStrc* __fastcall D2CMPSpriteCacheEvict(D2SpriteCacheStrc* pCache, D2SpriteCacheNodeStrc* pNode, int bLocked); // 0x005FF4A0





struct D2CmpValueObjStrc
{
    char unk0x00[0x2C];
    int nValue;
};

D2CelDataHashStrc gCmpBlockTableA; // 0x0088CB20

D2CmpGfxHashStrc gCmpBlockTableB; // 0x0088DB58

extern "C" void* __cdecl memset(void* pDst, int nValue, size_t nSize); // 0x00681EF0

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned int nSize); // 0x006829C0


int __fastcall CodecDecodeDccData(unsigned char* pData, D2PoolSystemStrc* pMemPool, int nSize, unsigned int dwFile, D2CmpDC6HeaderStrc* pTable, int nFirstDir, int nDirs, int* pnOutSize, const char* szFile); // 0x0060BFF0

void __fastcall D2CMPSpriteCacheResize(D2SpriteCacheStrc* pCache, D2SpriteCacheNodeStrc* pNode, int nDelta, int nArg); // 0x005FF630

D2LRUCacheStrc gCmpTilePool; // 0x0088DB20

extern int gnCmpTilePoolBlocks; // 0x00741EF8

void __cdecl CodecInitLock(); // 0x0060CD30


void __fastcall GfxHashInit(D2CmpGfxHashStrc* pHash); // 0x0060AAF0

void __fastcall D2CMPTileFreePoolEntry(D2LRUNodeStrc* pNode); // 0x005FE1D0

void __fastcall D2CMPSpriteCacheFreeAll(D2SpriteCacheStrc* pCache); // 0x005FFBE0

void __fastcall D2CMPSpriteCacheCreate(D2SpriteCacheStrc* pCache, D2PoolSystemStrc* pMemPool, unsigned int nMaxSize, int nArg); // 0x005FEE90

void __fastcall SPRITECACHE_SpriteCacheFreeCallback(void* pNode); // 0x005FE170

extern const int gaDirectionIndex64A[8][64]; // 0x006E4DA0

extern const int gaDirectionIndex64B[8][64]; // 0x006E55A0


typedef void(__fastcall* CELFILECELLOPFN)(D2CelStrc* pCel, int nArg);

extern const CELFILECELLOPFN gpfnCelFileCellOp[]; // 0x006E3698

typedef void(__fastcall* CELDRAWFN)(D2CelStrc* pCel, unsigned char* pDst, int nX, int nArg4, int nArg5, int nPitch, int nSkipRows, int nRows, int nArg9, int nArg10, int nArg13);

extern const CELDRAWFN gpfnCelDraw[]; // 0x006E3688

typedef void(__fastcall* PixelDataFreeCallback)(void* pData);


extern "C" char* __cdecl strcpy(char* szDst, const char* szSrc);

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char* szOut, const char* szFormat, ...); // 0x006CC468

int __stdcall SStrCmpI(const char* szString1, const char* szString2, unsigned int nMaxChars); // 0x00413590


extern "C" const char gszFmtDcc4[];

extern "C" const char gszFmtDc64[];

extern "C" const char gszOverlaysDir[];

extern "C" const char gszFmtDc62[];

extern "C" const char gszFmtItemsDc6[]; // 0x006E35D4

extern "C" const char gszMissilesDir[];

extern "C" const char gszFmtDcc2[];

extern "C" const char gszObjectsDir[];

extern "C" const char gszNoCompressName[];

extern "C" const char gszDataGlobal[]; // 0x006D4118


int gnCelDataCacheUsedMemory; // 0x0088DB28

int gnCelDataCacheMaxMemory; // 0x0088DB24


static D2SpriteCacheNodeStrc* __stdcall D2CMPSpriteCacheTakeNode(unsigned int nSize, int bLocked, D2SpriteCacheStrc* pCache);

struct D2CmpGfxHashEntryStrc;





extern "C" const char gszMonstersDir[];                                                            // 0x006D6CAC

extern "C" const char gszCharsDir[];                                                               // 0x006DCC34


static int D2CMPSpriteBuildName(D2GfxDataStrc* pContext, char* szOut); // 0x005FE2B0

void __stdcall D2CMPSpriteInitFrames(D2CmpSpriteFileStrc* pFile, D2GfxDataStrc* pContext, D2CmpSpriteEntryStrc* pEntry);

D2SpriteCacheNodeStrc* __fastcall D2CMPSpriteCacheAlloc(D2SpriteCacheStrc* pCache, unsigned int nSize, unsigned int nKey, int bLocked); // 0x005FFC40

AsyncData* __fastcall FOG_AsyncDataLoadFileEx(D2PoolSystemStrc* pMemPool, const char* szFileName, int bAllowAsync, long nFileOffset, int nFileSize, void* pBuffer, D2CmpLoadDescStrc* pAsyncOpDesc, int nPriority, const char* szFile, int nLine); // 0x0040A620

int __stdcall D2CMPSpriteAsyncLoadCallback(unsigned char* hArg, int nArg, D2CmpLoadDescStrc* pRequest);    // 0x005FF6E0

int __stdcall CelGameDirToFileDir(int nDirection, unsigned int nDirections);                   // 0x00600C90

D2CmpGfxHashEntryStrc* __fastcall GfxHashAdd(D2PoolSystemStrc* pMemPool, D2CmpGfxHashStrc* pHash, D2CmpSpriteEntryStrc* pEntry, D2GfxDataStrc* pContext, D2CmpSpriteFileStrc* pFile); // 0x0060ADC0

static D2CelStrc* SPRITECACHE_GetCachedDC6Frame(D2GfxDataStrc* pContext, D2CmpSpriteEntryStrc* pEntry); // 0x005FEC50

static int __stdcall D2CMPSpriteReadFrames(D2GfxDataStrc* pContext, int nDirection, int nFrames, const char* szName, D2CmpSpriteFileStrc* pFile, D2CmpSpriteEntryStrc* pEntry);

struct D2CmpGfxHashStrc;

int __stdcall D2CMPSpriteCanConvertDirections(int nDirections, int nNewDirections); // 0x00600D30

D2CmpGfxHashEntryStrc* __fastcall GfxHashFind(D2CmpGfxHashStrc* pHash, D2GfxDataStrc* pContext, int* pDirection, unsigned int* pFrames, D2CmpSpriteFileStrc* pFile); // 0x0060ACE0

extern int gbCmpSmallCelCache;                                                                    // 0x0089DB58

static int __stdcall D2CMPSpriteReadFramesAsync(D2CmpSpriteFileStrc* pFile, int nDirection, const char* szName, int nFrames, D2CmpSpriteEntryStrc* pEntry, D2GfxDataStrc* pContext);

int gnWarn; // 0x008ADBB0

D2CelStrc* __stdcall CelGetHandle(D2GfxDataStrc* pCelContext); // 0x00601840

void __fastcall D2CMPSpriteCacheTouch(D2SpriteCacheStrc* pCache, D2SpriteCacheNodeStrc* pNode); // 0x005FF5B0

int __stdcall CelConvertDir(unsigned int nDirection, unsigned int nDirections, int nNewDirections, int bAlt); // 0x00600CB0

#define SPRITE_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

unsigned int gaFileOffsets[0x4000]; // 0x0089DBB0

int __fastcall CodecLoadTileHeader(const char*, D2CmpSpriteFileStrc*); // 0x0060BF20

int __fastcall FOG_FOpenFile(const char*, char**); // 0x004068E0



static D2CmpSpriteFileStrc* __stdcall D2CMPSpriteLoadFile(D2GfxDataStrc*, char*, char*); // 0x005FE990

static D2SpriteCacheNodeStrc* __stdcall D2CMPSpriteCachePopHead(int bLocked, D2SpriteCacheStrc* pCache); // 0x005FF0F0

static void D2CMPSpriteCacheUnlink(D2SpriteCacheStrc* pCache, D2SpriteCacheNodeStrc* pNode); // 0x005FF1B0

int gbCmpSmallCelCache; // 0x0089DB58

static int __stdcall D2CMPSpriteLoadDc6CacheEntry(D2CmpSpriteFileStrc* pFile, int nDirection, int nFrames, const char* szName, D2GfxDataStrc* pContext); // 0x005FFFA0

int __stdcall D2CMPSpriteBuildPath(const char* szName, D2GfxDataStrc* pContext, char* szOut); // 0x005FE610

static int __stdcall D2CMPSpriteBuildPath(const char* szName, D2GfxDataStrc* pContext, char* szOut); // 0x005FE610

static void __stdcall D2CMPSpriteInitFrames(D2CmpSpriteFileStrc* pFile, D2GfxDataStrc* pContext, D2CmpSpriteEntryStrc* pEntry);

static int __stdcall D2CMPSpriteLoadDc6Entry(D2CmpSpriteFileStrc* pFile, int nArg2, int nArg3, const char* szName, D2GfxDataStrc* pContext); // 0x005FFE90

static void __stdcall D2CMPSpriteLoadConvertedEntry(int nDirection, unsigned int nFrames, char* szName, int bDC6, D2GfxDataStrc* pContext, D2CmpSpriteFileStrc* pFile, char* szPath); // 0x006000B0

// 0x005FE000
void __fastcall D2CMPTileCacheSetFreeCallback(void* pfnCallback)
{
    gpfnTileFreeCallback = pfnCallback;
}

typedef char check_int_width[(sizeof(int) == 4) ? 1 : -1];

typedef char check_long_width[(sizeof(long) == 4) ? 1 : -1];

typedef char check_uchar_width[(sizeof(unsigned char) == 1) ? 1 : -1];

extern "C" long gnPendingCount;

extern "C" int gnFlag_00882528;

extern "C" int ganSlotArrayA[94]; // 0x00882128

extern "C" int ganSlotArrayB[94];

extern "C" int gpGidFileData;

extern "C" int gpKeyFile3Data; // 0x0088274C

extern "C" { int gnValue_0088CB0C; } // 0x0088CB0C

extern "C" { int gnValue_0088CB10; } // 0x0088CB10

static int gnCmpPoolArg;                                                                           // 0x0088CB18

// 0x005FE010
void __stdcall D2CMPGetTileCacheHits(int* pnArg, int* pnCountB, int* pnCountA, int* pnHitPercent)
{
    *pnArg = gnCmpPoolArg;
    *pnCountA = gnValue_0088CB10;
    *pnCountB = gnValue_0088CB0C;
    if (gCmpPool.nCostLimit)
    {
        *pnHitPercent = gCmpPool.nCostInUse * 100 / gCmpPool.nCostLimit;
    }
    else
    {
        *pnHitPercent = -1;
    }
}

// 0x005FE060
extern "C" void __cdecl D2CMPResetTileCacheHits()
{
    gnValue_0088CB10 = 0;
    gnValue_0088CB0C = 0;
}

// 0x005FE070
void __cdecl D2CMPTileFreeAsyncLoads()
{
    LRUCacheDestroy(&gCmpPool);
}

// 0x005FE0E0
void __cdecl D2CMPTileCacheGroupTileLoads()
{
}

// 0x005FE0F0
void __cdecl D2CMPTileCacheIndividualTileLoads()
{
}

// 0x005FE100
void __stdcall D2CMPTileCacheMarkTileForPreLoad(int nUnused1, int nUnused2)
{
}

// 0x005FE110
void __cdecl D2CMPTileCachePreLoadMarkedTiles()
{
}

static __forceinline int SpriteCache_FlatPath(char* szOut, const char* szDir, const char* szName, D2GfxDataStrc* pContext)
{
    if (gbCmpCompressedDataMode)
    {
        wsprintfA(szOut, "%s\\%s.dcc", szDir, szName);
        pContext->dwFlags |= 1;
    }
    else
    {
        wsprintfA(szOut, "%s\\%s.dc6", szDir, szName);
    }
    return 1;
}

struct D2SpriteKeyStrc
{
    int nKeyA;
    int nKeyB;
    int nKeyC;
};
struct D2SpriteFreeNodeStrc
{
    char unk0x00[0x20];
    D2SpriteKeyStrc* pKey;
};
void (__fastcall* gpfnCmpFreeCallback)(int nKeyA, int nKeyC, int nKeyB);                           // 0x0089DB5C
void __fastcall GfxHashRemove(D2PoolSystemStrc* pMemPool, D2CmpGfxHashStrc* pHash, D2CmpGfxHashEntryStrc* pEntry); // 0x0060AB10

// 0x005FE170
void __fastcall SPRITECACHE_SpriteCacheFreeCallback(void* pNode)
{
    D2SpriteFreeNodeStrc* pFreeNode = (D2SpriteFreeNodeStrc*)pNode;
    if (gpfnCmpFreeCallback)
    {
        D2SpriteKeyStrc* pKey = pFreeNode->pKey;
        D2_ASSERT(pKey, 0xB5);
        gpfnCmpFreeCallback(pKey->nKeyA, pKey->nKeyC, pKey->nKeyB);
    }
    GfxHashRemove(gCmpTileCache.pMemPool, &gCmpBlockTableB, (D2CmpGfxHashEntryStrc*)pNode);
}

// 0x005FE1D0
void __fastcall D2CMPTileFreePoolEntry(D2LRUNodeStrc* pNode)
{
    D2CelDataHashEntryStrc* pCelData = (D2CelDataHashEntryStrc*)pNode->pOwner;
    pCelData->pNode = 0;
    CelDataHashRemove(gCmpTilePool.pMemPool, &gCmpBlockTableA, pCelData);
}

// 0x005FE610
static int __stdcall D2CMPSpriteBuildPath(const char* szName, D2GfxDataStrc* pContext, char* szOut)
{
    if (!*szName)
    {
        *szOut = 0;
        return 0;
    }

    switch (pContext->nUnitType)
    {
    case 3:
        if (!pContext->szName)
        {
            break;
        }
        return SpriteCache_FlatPath(szOut, "DATA\\GLOBAL\\MISSILES", pContext->szName, pContext);

    case 4:
    {
        if (!pContext->szName)
        {
            break;
        }
        const int nMode = pContext->nMode;
        if (nMode == 4)
        {

            if (pContext->nFlags & 2)
            {
                wsprintfA(szOut, gszFmtItemsDc6, "DATA\\GLOBAL", szName);
                return 1;
            }
            wsprintfA(szOut, gszFmtItemsDc6, "DATA\\GLOBAL", szName);
            return 1;
        }
        if (nMode == 3)
        {
            wsprintfA(szOut, "%s\\items\\%s.dc6", "DATA\\GLOBAL", szName);
            return 1;
        }
        break;
    }

    case 6:
        if (!(pContext->nFlags & 2))
        {
            break;
        }
        if (pContext->nOverlay == 0x7A)
        {
            wsprintfA(szOut, "%s\\%s.dc6", "DATA\\GLOBAL\\OVERLAYS", szName);
            return 1;
        }
        return SpriteCache_FlatPath(szOut, "DATA\\GLOBAL\\OVERLAYS", szName, pContext);

    default:
    {
        int bDcc = gbCmpCompressedDataMode;
        if (bDcc && !SStrCmpI(szName, "OYTRlitTNhth", 0x7FFFFFFF))
        {
            bDcc = 0;
            pContext->dwFlags &= ~1;
        }

        const char* szDir;
        switch (pContext->nUnitType)
        {
        case 0:
            szDir = "DATA\\GLOBAL\\CHARS";
            break;

        case 1:
            szDir = "DATA\\GLOBAL\\MONSTERS";
            switch (pContext->nUnitIndex)
            {
            case 0xF3: case 0x11C: case 0x14D: case 0x220: case 0x22F: case 0x23A: case 0x2C1: case 0x2C5:
                if (!pContext->nMode)
                {
                    bDcc = 0;
                }
                break;

            case 0xF2: case 0xFB: case 0x16F: case 0x209: case 0x2C0:
                bDcc = 0;
                break;
            }
            break;

        case 2:
            if (pContext->nUnitIndex == 0x156 || pContext->nUnitIndex == 0x233)
            {
                bDcc = 0;
            }
            szDir = "DATA\\GLOBAL\\OBJECTS";
            break;

        default:
            goto Fail;
        }

        char szToken[4];
        char szComponent[4];
        szToken[3] = 0;
        szComponent[3] = 0;
        const char* szUnitToken = (const char*)&pContext->dwUnitToken;
        const char* szComponentToken = (const char*)&pContext->dwComponentToken;
        szToken[0] = szUnitToken[0] == ' ' ? 0 : szUnitToken[0];
        szToken[1] = szUnitToken[1] == ' ' ? 0 : szUnitToken[1];
        szToken[2] = szUnitToken[2] == ' ' ? 0 : szUnitToken[2];
        szComponent[0] = szComponentToken[0] == ' ' ? 0 : szComponentToken[0];
        szComponent[1] = szComponentToken[1] == ' ' ? 0 : szComponentToken[1];
        szComponent[2] = szComponentToken[2] == ' ' ? 0 : szComponentToken[2];

        if (bDcc)
        {
            wsprintfA(szOut, "%s\\%s\\%s\\%s.dcc", szDir, szToken, szComponent, szName);
            pContext->dwFlags |= 1;
        }
        else
        {
            wsprintfA(szOut, "%s\\%s\\%s\\%s.dc6", szDir, szToken, szComponent, szName);
        }
        return 1;
    }
    }

Fail:
    *szOut = 0;
    return 0;
}

static __forceinline int SpriteCache_IsCompressible(D2GfxDataStrc* pContext)
{
    switch (pContext->nUnitType)
    {
    case 1:
        switch (pContext->nUnitIndex)
        {
        case 0xF3: case 0x11C: case 0x14D: case 0x220: case 0x22F: case 0x23A: case 0x2C1: case 0x2C5:
            if (!pContext->nMode)
            {
                return 0;
            }
            break;

        case 0xF2: case 0xFB: case 0x16F: case 0x209: case 0x2C0:
            return 0;
        }
        break;

    case 2:
        if (pContext->nUnitIndex == 0x156 || pContext->nUnitIndex == 0x233)
        {
            return 0;
        }
        break;
    }

    return 1;
}

// 0x005FE2B0
static int D2CMPSpriteBuildName(D2GfxDataStrc* pContext, char* szOut)
{
    switch (pContext->nUnitType)
    {
    case 4:
    {
        if (!pContext->szName)
        {
            *szOut = 0;
            return 0;
        }
        strcpy(szOut, pContext->szName);
        return 1;
    }

    case 3:
    {
        if (!pContext->szName)
        {
            *szOut = 0;
            return 0;
        }
        if (gbCmpCompressedDataMode)
        {
            pContext->dwFlags |= 1;
        }
        strcpy(szOut, pContext->szName);
        return 1;
    }

    case 6:
    {
        if (!(pContext->nFlags & 2))
        {
            *szOut = 0;
            return 0;
        }
        if (!pContext->szName)
        {
            *szOut = 0;
            return 0;
        }
        if (pContext->nOverlay != 0x7A && gbCmpCompressedDataMode)
        {
            pContext->dwFlags |= 1;
        }
        strcpy(szOut, pContext->szName);
        return 1;
    }

    case 0:
    case 1:
    case 2:
    {
        char* p = szOut;
        unsigned int dw;
        dw = pContext->dwUnitToken; APPEND_CODE(p, dw);
        dw = pContext->dwComponentToken; APPEND_CODE(p, dw);
        dw = pContext->dwArmorType; APPEND_CODE(p, dw);
        dw = pContext->dwModeToken; APPEND_CODE(p, dw);
        dw = pContext->dwWClassToken; APPEND_CODE(p, dw);
        *p = 0;

        if (SpriteCache_IsCompressible(pContext) && gbCmpCompressedDataMode)
        {
            pContext->dwFlags |= 1;
        }
        return 1;
    }
    }

    *szOut = 0;
    return 0;
}

// 0x005FEC90
static void __stdcall D2CMPSpriteInitFrames(D2CmpSpriteFileStrc* pFile, D2GfxDataStrc* pContext, D2CmpSpriteEntryStrc* pEntry)
{
    char szName[0x104];
    char szPath[0x104];

    D2_ASSERT(pContext, 0x50D);
    D2_ASSERT(pEntry, 0x50E);
    D2_ASSERT(!(pFile->dwFlags & 1), 0x50F);
    D2_ASSERT(!pEntry->tHeader.bFramesInitialized, 0x512);

    const int nSize = pEntry->tHeader.nFrames * pEntry->tHeader.nFramesPerDirection * sizeof(D2CelBlockStrc);
    D2CelBlockStrc* pCels = (D2CelBlockStrc*)FOG_AllocPool(gCmpTileCache.pMemPool, nSize, ".\\SRC\\SpriteCache.cpp", 0x517, 0);
    memset(pCels, 0, nSize);

    char* pData = (char*)FOG_AsyncDataGetBuffer(pEntry->tHeader.pAsync);
    D2_ASSERT(pData, 0x524);

    int nOffset = pEntry->tHeader.aOffsets[pEntry->tHeader.nFirstFrame];
    D2CelStrc* pFrame;
    for (unsigned int i = 0; i < (unsigned int)(pEntry->tHeader.nFrames * pEntry->tHeader.nFramesPerDirection); ++i, nOffset += pFrame->nLength + pFrame->nDataSize + 0x23)
    {
        pFrame = (D2CelStrc*)(pData + nOffset);
        if (pFrame->bFlip != 0 || (unsigned int)pFrame->nWidth > 0x100 || (unsigned int)pFrame->nHeight > 0x100)
        {
            D2CMPSpriteBuildName(pContext, szName);
            D2CMPSpriteBuildPath(szName, pContext, szPath);
            D2_ASSERT(0, 0x58C);
        }

        pFrame->pBlockPixelData = &pCels[i];
    }

    pEntry->tHeader.bFramesInitialized = 1;
}

// 0x005FEE00
void __cdecl D2CMPSpriteCacheDumpHashTableStats()
{
    gCmpBlockTableB.GfxHashDumpStats();
}

// 0x005FEE10
unsigned int __cdecl D2CMPSpriteCacheGetUsedMemory()
{
    EnterCriticalSection(&gCmpTileCache.tLock);
    const unsigned int nTotalSize = gCmpTileCache.nTotalSize;
    LeaveCriticalSection(&gCmpTileCache.tLock);
    return nTotalSize;
}

// 0x005FEE40
int __cdecl D2CMPSpriteCacheGetMaxMemory()
{
    return gCmpTileCache.nMaxSize;
}

// 0x005FEE50
void __cdecl D2CMPCelDataCacheDumpHashTableStats()
{
    gCmpBlockTableA.sub_0060B130_Destroy();
}

// 0x005FEE60
int __cdecl D2CMPCelDataCacheGetUsedMemory()
{
    return gnCelDataCacheUsedMemory;
}

// 0x005FEE70
int __cdecl D2CMPCelDataCacheGetMaxMemory()
{
    return gnCelDataCacheMaxMemory;
}

// 0x005FEE80
int __fastcall D2CMPSpriteCacheIsInitialized(D2CmpValueObjStrc* pObject)
{
    return pObject->nValue != 0;
}

// 0x005FEE90
void __fastcall D2CMPSpriteCacheCreate(D2SpriteCacheStrc* pCache, D2PoolSystemStrc* pMemPool, unsigned int nMaxSize, int nArg)
{
    pCache->nMaxSize = nMaxSize;
    pCache->nArg = nArg;
    pCache->pMemPool = pMemPool;
    pCache->nTotalSize = 0;
    pCache->pNodes = (D2SpriteCacheNodeStrc*)FOG_AllocPool(pMemPool, sizeof(D2SpriteCacheNodeStrc) * 0x1400, ".\\SRC\\SpriteCache.cpp", 2273, 0);
    memset(pCache->pNodes, 0, sizeof(D2SpriteCacheNodeStrc) * 0x1400);

    for (int i = 0; i < 0x1400; ++i)
    {
        D2SpriteCacheNodeStrc* pNode = &pCache->pNodes[i];
        if (i < 0x1400 - 1)
        {
            pNode->pNext = &pCache->pNodes[i + 1];
        }

        if (i > 0)
        {
            pNode->pPrev = &pCache->pNodes[i - 1];
        }

        pNode->pData = 0;
        pNode->nSize = 0;
        pNode->nKey = 0;
    }

    pCache->pFreeHead = pCache->pNodes;
    pCache->nCount = 0;
    pCache->pHeadA = 0;
    pCache->pTailA = 0;
    pCache->pHeadB = 0;
    pCache->pTailB = 0;
    pCache->pFreeTail = &pCache->pNodes[0x1400 - 1];
    pCache->nHits = 0;
    pCache->nRequests = 0;
    InitializeCriticalSection(&pCache->tLock);
}

// 0x005FF060
static void __stdcall D2CMPSpriteCacheLinkTail(int bLocked, D2SpriteCacheStrc* pCache, D2SpriteCacheNodeStrc* pNode)
{
    if (bLocked)
    {
        if (!pCache->pTailB)
        {
            pCache->pHeadB = pNode;
            pCache->pTailB = pNode;
        }
        else
        {
            pCache->pTailB->pNext = pNode;
            pNode->pPrev = pCache->pTailB;
            pCache->pTailB = pNode;
        }
    }
    else
    {
        if (!pCache->pTailA)
        {
            pCache->pHeadA = pNode;
            pCache->pTailA = pNode;
        }
        else
        {
            pCache->pTailA->pNext = pNode;
            pNode->pPrev = pCache->pTailA;
            pCache->pTailA = pNode;
        }
    }
    pNode->dwTick = GetTickCount();
}

// 0x005FF0D0
static inline void D2CMPSpriteCachePushFree(D2SpriteCacheStrc* pCache, D2SpriteCacheNodeStrc* pNode)
{
    if (!pCache->pFreeTail)
    {
        pCache->pFreeHead = pNode;
        pCache->pFreeTail = pNode;
    }
    else
    {
        pCache->pFreeTail->pNext = pNode;
        pNode->pPrev = pCache->pFreeTail;
        pCache->pFreeTail = pNode;
    }
}

// 0x005FF0F0
static inline D2SpriteCacheNodeStrc* __stdcall D2CMPSpriteCachePopHead(int bLocked, D2SpriteCacheStrc* pCache)
{
    D2SpriteCacheNodeStrc* pNode = 0;
    if (bLocked)
    {
        if (!pCache->pHeadB)
            return 0;
        pNode = pCache->pHeadB;
        if (pNode->dwFlags & 2)
            return 0;
        pCache->pHeadB = pCache->pHeadB->pNext;
        if (pCache->pHeadB)
            pCache->pHeadB->pPrev = 0;
        else
            pCache->pTailB = 0;
    }
    else
    {
        if (!pCache->pHeadA)
            return 0;
        pNode = pCache->pHeadA;
        if (pNode->dwFlags & 2)
            return 0;
        pCache->pHeadA = pCache->pHeadA->pNext;
        if (pCache->pHeadA)
            pCache->pHeadA->pPrev = 0;
        else
            pCache->pTailA = 0;
    }
    pNode->pNext = 0;
    pNode->pPrev = 0;
    return pNode;
}

// 0x005FF170
static inline D2SpriteCacheNodeStrc* D2CMPSpriteCachePopFree(D2SpriteCacheStrc* pCache)
{
    D2SpriteCacheNodeStrc* pNode = pCache->pFreeHead;
    if (!pNode)
        return 0;
    if (pNode->dwFlags & 2)
        return 0;
    D2SpriteCacheNodeStrc* pNext = pNode->pNext;
    pCache->pFreeHead = pNext;
    if (pNext)
        pNext->pPrev = 0;
    else
        pCache->pFreeTail = 0;
    pNode->pNext = 0;
    pNode->pPrev = 0;
    return pNode;
}

// 0x005FF1B0
static void D2CMPSpriteCacheUnlink(D2SpriteCacheStrc* pCache, D2SpriteCacheNodeStrc* ptBlock)
{
    D2_ASSERT(ptBlock, 0xAFC);
    if (ptBlock->dwFlags & 1)
    {
        if (!pCache->pHeadB)
        {
            return;
        }
        if (ptBlock == pCache->pHeadB)
        {
            D2CMPSpriteCachePopHead(1, pCache);
            return;
        }
        if (ptBlock == pCache->pTailB)
        {
            pCache->pTailB = pCache->pTailB->pPrev;
            pCache->pTailB->pNext = 0;
        }
        else
        {
            if (!ptBlock->pPrev && !ptBlock->pNext)
            {
                return;
            }
            ptBlock->pPrev->pNext = ptBlock->pNext;
            ptBlock->pNext->pPrev = ptBlock->pPrev;
        }
    }
    else
    {
        if (!pCache->pHeadA)
        {
            return;
        }
        if (ptBlock == pCache->pHeadA)
        {
            D2CMPSpriteCachePopHead(0, pCache);
            return;
        }
        if (ptBlock == pCache->pTailA)
        {
            pCache->pTailA = pCache->pTailA->pPrev;
            pCache->pTailA->pNext = 0;
        }
        else
        {
            if (!ptBlock->pPrev && !ptBlock->pNext)
            {
                return;
            }
            ptBlock->pPrev->pNext = ptBlock->pNext;
            ptBlock->pNext->pPrev = ptBlock->pPrev;
        }
    }
    ptBlock->pNext = 0;
    ptBlock->pPrev = 0;
}

// 0x005FF2A0
unsigned int __cdecl D2CMPSpriteNumAsyncLoads()
{
    int nCount = 0;
    for (D2SpriteCacheNodeStrc* pNode = gCmpTileCache.pHeadB; pNode; pNode = pNode->pNext)
    {
        D2CmpSpriteEntryStrc* pKey = pNode->pEntry;
        if (pKey && !(pKey->tHeader.nFlags & 1))
        {
            D2_ASSERT(pKey->tHeader.pAsync, 0xB5B);
            if (!FOG_AsyncDataTestLoaded(pKey->tHeader.pAsync))
            {
                nCount += 1;
            }
        }
    }

    return nCount;
}

// 0x005FF300
int __stdcall D2CMPSpriteFindAsynchSiblings(int nKeyA, int nKeyB, int nKeyC)
{
    for (D2SpriteCacheNodeStrc* pNode = gCmpTileCache.pHeadB; pNode; pNode = pNode->pNext)
    {
        D2CmpSpriteEntryStrc* pKey = pNode->pEntry;
        if (pKey && !(pKey->tHeader.nFlags & 1) && pKey->nArg08 == nKeyC && pKey->nArg04 == nKeyB && pKey->nType == nKeyA)
        {
            D2_ASSERT(pKey->tHeader.pAsync, 0xB7B);
            if (!FOG_AsyncDataTestLoaded(pKey->tHeader.pAsync))
            {
                return 1;
            }
        }
    }

    return 0;
}

// 0x005FF390
void __cdecl sub_005FF390_Nop()
{
}

// 0x005FF3A0
void __cdecl D2CMPSpriteFreeAsyncLoads()
{
    for (D2SpriteCacheNodeStrc* pNode = gCmpTileCache.pHeadB; pNode; pNode = pNode->pNext)
    {
        D2CmpSpriteEntryStrc* pKey = pNode->pEntry;
        if (pKey)
        {
            AsyncData* pAsyncData = pKey->tHeader.pAsync;
            if (pAsyncData && !FOG_AsyncDataTestLoaded(pAsyncData))
            {
                FOG_AsyncDataFree(pAsyncData);
                pKey->tHeader.pAsync = 0;
            }
        }
    }
}

// 0x005FF3F0
static D2SpriteCacheNodeStrc* __stdcall D2CMPSpriteCacheTakeNode(unsigned int nSize, int bLocked, D2SpriteCacheStrc* pCache)
{
    D2SpriteCacheNodeStrc* pNode = 0;
    EnterCriticalSection(&pCache->tLock);
    if (pCache->nCount != 0x1400 && pCache->nTotalSize + nSize <= pCache->nMaxSize)
    {
        pNode = D2CMPSpriteCachePopFree(pCache);
        D2CMPSpriteCacheLinkTail(bLocked, pCache, pNode);
        D2_ASSERT(pNode, 0x993);
        pCache->nCount += 1;
        pCache->nTotalSize += nSize;
    }
    LeaveCriticalSection(&pCache->tLock);
    return pNode;
}

// 0x005FF4A0
D2SpriteCacheNodeStrc* __fastcall D2CMPSpriteCacheEvict(D2SpriteCacheStrc* pCache, D2SpriteCacheNodeStrc* pNode, int bLocked)
{
    if (!pCache->nCount)
    {
        return 0;
    }
    if (!pNode)
    {
        if (!pCache->pHeadB)
        {
            pNode = D2CMPSpriteCachePopHead(0, pCache);
        }
        else
        {
            if (!pCache->pHeadA)
            {
                pNode = D2CMPSpriteCachePopHead(bLocked, pCache);
            }
            else if (bLocked)
            {
                pNode = D2CMPSpriteCachePopHead(pCache->pHeadB->dwTick < pCache->pHeadA->dwTick, pCache);
            }
            else
            {
                pNode = D2CMPSpriteCachePopHead(0, pCache);
            }
        }
        if (!pNode)
        {
            return 0;
        }
        if (pNode->dwFlags & 2)
        {
            return 0;
        }
    }
    else
    {
        if (pNode->dwFlags & 2)
        {
            return 0;
        }
        D2CMPSpriteCacheUnlink(pCache, pNode);
    }
    EnterCriticalSection(&pCache->tLock);
    pCache->nTotalSize -= pNode->nSize;
    LeaveCriticalSection(&pCache->tLock);
    if (pNode->nKey)
    {
        ((D2SpriteCacheFreeFn)pCache->nArg)(pNode->nKey);
        pNode->nKey = 0;
    }
    if (pNode->pData)
    {
        FOG_FreePool(pCache->pMemPool, pNode->pData, ".\\SRC\\SpriteCache.cpp", 0x9E8, 0);
        pNode->pData = 0;
    }
    D2CMPSpriteCachePushFree(pCache, pNode);
    pCache->nCount -= 1;
    return pNode;
}

// 0x005FF5B0
void __fastcall D2CMPSpriteCacheTouch(D2SpriteCacheStrc* pCache, D2SpriteCacheNodeStrc* pNode)
{
    if (!pCache->nCount)
    {
        return;
    }
    pCache->nRequests += 1;
    EnterCriticalSection(&pCache->tLock);
    D2_ASSERT(pNode, 0xA10);
    D2CMPSpriteCacheUnlink(pCache, pNode);
    pNode->dwFlags &= ~1;
    if (!pCache->pTailA)
    {
        pCache->pHeadA = pNode;
    }
    else
    {
        pCache->pTailA->pNext = pNode;
        pNode->pPrev = pCache->pTailA;
    }
    pCache->pTailA = pNode;
    pNode->dwTick = GetTickCount();
    LeaveCriticalSection(&pCache->tLock);
}

// 0x005FFD40
void __stdcall D2CMPSpriteCacheInit(D2PoolSystemStrc* pMemPool, unsigned int nMaxSize, int nArg, unsigned int nCacheSize)
{
    CodecInitLock();
    if (!nCacheSize)
    {
        D2FogSystemInfoStrc* pInfo = FOG_GetSystemInfo();
        D2_ASSERT(pInfo, 0x10B);
        nCacheSize = pInfo->dwTotalPhys - 0xB00000;
    }
    gbCmpSmallCelCache = nCacheSize < 0x4000000;
    CelDataHashInit(&gCmpBlockTableA);
    LRUCacheDestroy(&gCmpTilePool);
    memset(&gCmpTilePool, 0, sizeof(gCmpTilePool));
    LRUCacheInit(&gCmpTilePool, pMemPool, nArg, D2CMPTileFreePoolEntry, gnCmpTilePoolBlocks);
    memset(&gCmpBlockTableB, 0, sizeof(gCmpBlockTableB));
    GfxHashInit(&gCmpBlockTableB);
    if (gCmpTileCache.nArg)
    {
        D2CMPSpriteCacheFreeAll(&gCmpTileCache);
        memset(&gCmpTileCache, 0, sizeof(gCmpTileCache));
    }
    D2CMPSpriteCacheCreate(&gCmpTileCache, pMemPool, nMaxSize, (int)SPRITECACHE_SpriteCacheFreeCallback);
}

// 0x005FEB80
static D2CelStrc* __stdcall SPRITECACHE_FindDC6Frame(void* pData, D2GfxDataStrc* pContext, D2CmpDC6HeaderStrc* pHeader)
{
    if (!pData)
        return 0;
    if (!pHeader)
        return 0;
    if ((unsigned int)pContext->nFrame >= pHeader->nFramesPerDirection)
        return 0;

    int nIndex;
    D2CelStrc* pFrame = (D2CelStrc*)pData;
    if (pContext->nUnitType == 6 && (pContext->nFlags & 2))
        nIndex = CelGameDirToFileDir(pContext->nDirection, pHeader->nDirections - 1);
    else if (pContext->nUnitType == 2)
        nIndex = 0;
    else if (pContext->nUnitType == 4)
        nIndex = pContext->nDirection;
    else
        nIndex = CelGameDirToFileDir(pContext->nDirection, pHeader->nDirections - 1);

    if (nIndex >= pHeader->nDirections - 1)
        return 0;

    int nOffset = pHeader->aOffsets[nIndex];
    if (nOffset < 0)
        return 0;

    const int nFrame = pContext->nFrame;
    for (int i = 0; i <= nFrame; ++i)
    {
        pFrame = (D2CelStrc*)((char*)pData + nOffset);
        if (pFrame->bFlip != 0)
            return 0;
        if ((unsigned int)pFrame->nWidth > 0x100)
            return 0;
        if ((unsigned int)pFrame->nHeight > 0x100)
            return 0;
        nOffset += pFrame->nLength + pFrame->nDataSize + 0x23;
        if (nOffset < 0)
            return 0;
    }

    return pFrame;
}

// 0x005FEC50
static D2CelStrc* SPRITECACHE_GetCachedDC6Frame(D2GfxDataStrc* pContext, D2CmpSpriteEntryStrc* pEntry)
{
    if (pEntry && pEntry->tHeader.pAsync)
    {
        D2CmpDC6HeaderStrc* pHeader = &pEntry->tHeader;
        void* pData = FOG_AsyncDataGetBuffer(pHeader->pAsync);
        if (pData)
        {
            pContext->nFrames = pHeader->nFramesPerDirection;
            return SPRITECACHE_FindDC6Frame(pData, pContext, pHeader);
        }

        return 0;
    }

    return 0;
}

// 0x005FFE90
static int __stdcall D2CMPSpriteLoadDc6Entry(D2CmpSpriteFileStrc* pFile, int nArg2, int nArg3, const char* szName, D2GfxDataStrc* pContext)
{
    if (!pFile)
        return 0;

    D2SpriteCacheNodeStrc* pHolder = D2CMPSpriteCacheAlloc(&gCmpTileCache, sizeof(D2CmpSpriteEntryStrc), 0, 0);
    if (!pHolder)
        return 0;

    D2CmpSpriteEntryStrc* pEntry = pHolder->pEntry;
    memset(pEntry, 0, sizeof(D2CmpSpriteEntryStrc));
    pEntry->nType = pContext->nUnitType;
    pEntry->nArg0C = pContext->dwUnitToken;
    pEntry->nArg18 = pContext->dwModeToken;
    pEntry->nArg10 = pContext->dwComponentToken;
    pEntry->nArg14 = pContext->dwArmorType;
    pEntry->nArg1C = pContext->dwWClassToken;
    pEntry->tHeader.pHolder = pHolder;
    if (!(pFile->dwFlags & 1))
    {
        pEntry->nArg08 = pContext->nUnitIndex;
        pEntry->nArg04 = pContext->nMode;
        D2CMPSpriteReadFrames(pContext, nArg2, nArg3, szName, pFile, pEntry);
    }

    D2CmpGfxHashEntryStrc* pRecord = GfxHashAdd(gCmpTileCache.pMemPool, &gCmpBlockTableB, pHolder->pEntry, pContext, pFile);
    D2_ASSERT(pRecord, 0x5D1);
    pHolder->pRecord = pRecord;
    pRecord->pHolder = pHolder;
    if (pFile->dwFlags & 1)
    {
        pEntry->tHeader.nFlags |= 1;
        return 0;
    }

    if (!pEntry->tHeader.bFramesInitialized)
        D2CMPSpriteInitFrames(pFile, pContext, pEntry);

    pContext->pCel = SPRITECACHE_GetCachedDC6Frame(pContext, pEntry);
    return pContext->pCel != 0;
}

// 0x005FFFA0
static int __stdcall D2CMPSpriteLoadDc6CacheEntry(D2CmpSpriteFileStrc* pFile, int nDirection, int nFrames, const char* szName, D2GfxDataStrc* pContext)
{
    D2SpriteCacheNodeStrc* pHolder = D2CMPSpriteCacheAlloc(&gCmpTileCache, sizeof(D2CmpSpriteEntryStrc), 0, 1);
    if (pHolder)
    {
        D2CmpSpriteEntryStrc* pEntry = pHolder->pEntry;
        memset(pEntry, 0, sizeof(D2CmpSpriteEntryStrc));
        pEntry->nArg0C = pContext->dwUnitToken;
        pEntry->nArg18 = pContext->dwModeToken;
        pEntry->nArg10 = pContext->dwComponentToken;
        pEntry->nArg14 = pContext->dwArmorType;
        pEntry->nArg1C = pContext->dwWClassToken;
        pEntry->tHeader.pHolder = pHolder;
        int nSize = 0;
        if (!(pFile->dwFlags & 1))
        {
            pEntry->nArg08 = pContext->nUnitIndex;
            pEntry->nArg04 = pContext->nMode;
            nSize = D2CMPSpriteReadFramesAsync(pFile, nDirection, szName, nFrames, pEntry, pContext);
            if (nSize != -1)
            {
                D2CMPSpriteCacheResize(&gCmpTileCache, pHolder, nSize, 1);
            }
        }

        if (nSize != -1)
        {
            D2CmpGfxHashEntryStrc* pRecord = GfxHashAdd(gCmpTileCache.pMemPool, &gCmpBlockTableB, pHolder->pEntry, pContext, pFile);
            D2_ASSERT(pRecord, 0x630);
            pHolder->pRecord = pRecord;
            pRecord->pHolder = pHolder;
            if (pFile->dwFlags & 1)
            {
                pEntry->tHeader.nFlags |= 1;
                return 0;
            }

            pEntry->tHeader.nFlags |= 2;
            return 1;
        }

        D2CMPSpriteCacheEvict(&gCmpTileCache, pHolder, 1);
        return 0;
    }

    return 0;
}

// 0x005FF6E0
int __stdcall D2CMPSpriteAsyncLoadCallback(unsigned char* hArg, int nArg, D2CmpLoadDescStrc* pRequest)
{
    D2CmpSpriteFileStrc* pFile = pRequest->pFile;
    D2CmpDC6HeaderStrc* pEntry = pRequest->pEntry;
    D2SpriteCacheNodeStrc* pNode = pEntry->pHolder;
    pNode->dwFlags |= 2;
    pRequest->nResult = CodecDecodeDccData(hArg, gCmpTileCache.pMemPool, nArg, (unsigned int)pFile, pEntry, pRequest->nFirstFrame, pRequest->nFrames, &pRequest->nSize, pFile->szName);
    pNode->dwFlags &= ~2;
    pEntry->nFlags &= ~4;
    D2CMPSpriteCacheResize(&gCmpTileCache, pNode, pRequest->nSize, 0);
    if (!pRequest->nResult)
    {
        pFile->nFlags |= 1;
    }
    return 1;
}

// 0x005FF760
static int __stdcall D2CMPSpriteReadFrames(D2GfxDataStrc* pContext, int nDirection, int nFrames, const char* szName, D2CmpSpriteFileStrc* pFile, D2CmpSpriteEntryStrc* pEntry)
{
    char szGfxName[0x104];
    char szGfxPath[0x104];

    if (!pFile || !pEntry || !pContext)
    {
        return 0;
    }

    int nStart;
    int nEnd;
    if ((pContext->nUnitType == 6 && (pContext->nFlags & 2)) || pContext->nUnitType == 3)
    {
        if (nFrames != 1)
        {
            return 0;
        }

        nStart = CelGameDirToFileDir(pContext->nDirection, pFile->nDirections);
        nEnd = nStart + 1;
    }
    else if (pContext->nUnitType == 2)
    {
        nStart = 0;
        nEnd = 1;
    }
    else if (pContext->nUnitType == 4)
    {
        nStart = pContext->nDirection;
        nEnd = nStart + 1;
    }
    else
    {
        if (pContext->nUnitType == 1 && nFrames == 1)
        {
            nStart = CelGameDirToFileDir(pContext->nDirection, pFile->nDirections);
        }
        else
        {
            nStart = nDirection * nFrames;
        }
        nEnd = nStart + nFrames;
    }

    int nSize = pFile->aOffsets[nEnd] - pFile->aOffsets[nStart];
    if (!nSize)
    {
        D2CMPSpriteBuildName(pContext, szGfxName);
        D2CMPSpriteBuildPath(szGfxName, pContext, szGfxPath);
        return 0;
    }

    if (pEntry->tHeader.pAsync)
    {
        return 0;
    }

    unsigned char nFrameCount = (unsigned char)nFrames;
    unsigned char nFirstFrame = (unsigned char)nDirection;
    nFirstFrame *= nFrameCount;
    pEntry->tHeader.nFrames = nFrameCount;
    pEntry->tHeader.nFirstFrame = nFirstFrame;
    pEntry->tHeader.nFramesPerDirection = (unsigned char)pFile->nFramesPerDirection;
    pEntry->tHeader.nDirections = (unsigned char)pFile->nDirections + 1;

    const unsigned int nBase = pFile->aOffsets[nStart];
    for (unsigned int i = nStart; i <= (unsigned int)nEnd; ++i)
    {
        D2_ASSERT(i < 0x21, 0x34C);
        pEntry->tHeader.aOffsets[i] = pFile->aOffsets[i] - nBase;
        D2_ASSERT(pEntry->tHeader.aOffsets[i] >= 0, 0x34E);
    }

    if (pFile->dwFlags & 2)
    {
        D2CmpLoadDescStrc tDesc;
        memset(&tDesc, 0, sizeof(tDesc));
        tDesc.pfnCallback = (void*)D2CMPSpriteAsyncLoadCallback;
        tDesc.pFile = pFile;
        tDesc.pEntry = &pEntry->tHeader;
        tDesc.nFirstFrame = nDirection * nFrames;
        tDesc.nFrames = nFrames;
        pEntry->tHeader.nFlags |= 4;
        pEntry->tHeader.pAsync = FOG_AsyncDataLoadFileEx(gCmpTileCache.pMemPool, szName, 0, pFile->aOffsets[nStart], nSize, 0, &tDesc, -2, ".\\SRC\\SpriteCache.cpp", 0x369);
        nSize = FOG_AsyncDataGetBufferSize(pEntry->tHeader.pAsync);
    }
    else
    {
        pEntry->tHeader.pAsync = FOG_AsyncDataLoadFileEx(gCmpTileCache.pMemPool, szName, 0, pFile->aOffsets[nStart], nSize, 0, 0, -2, ".\\SRC\\SpriteCache.cpp", 0x379);
    }

    D2_ASSERT(pEntry->tHeader.pAsync, 0x37D);
    return nSize;
}

// 0x005FFA20

static int __stdcall D2CMPSpriteReadFramesAsync(D2CmpSpriteFileStrc* pFile, int nDirection, const char* szName, int nFrames, D2CmpSpriteEntryStrc* pEntry, D2GfxDataStrc* pContext)
{
    D2_ASSERT(pFile, 0x38F);
    D2_ASSERT(pEntry, 0x390);
    D2_ASSERT(pContext, 0x391);

    unsigned int nStart = 0;
    unsigned int nEnd = 0;
    if (pContext->nUnitType == 1 || pContext->nUnitType == 0)
    {
        if (pContext->nUnitType == 1 && nFrames == 1 && pFile->nDirections != 1)
        {
            return -1;
        }

        nStart = nDirection * nFrames;
        nEnd = nStart + nFrames;
    }

    const int nSize = pFile->aOffsets[nEnd] - pFile->aOffsets[nStart];
    D2_ASSERT(nSize, 0x3A9);
    D2_ASSERT(!pEntry->tHeader.pAsync, 0x3AA);

    pEntry->tHeader.nFrames = (unsigned char)nFrames;
    pEntry->tHeader.nFirstFrame = (unsigned char)(nDirection * nFrames);
    pEntry->tHeader.nFramesPerDirection = (unsigned char)pFile->nFramesPerDirection;
    pEntry->tHeader.nDirections = (unsigned char)pFile->nDirections + 1;

    const unsigned int nBase = pFile->aOffsets[nStart];
    for (unsigned int i = nStart; i <= nEnd; ++i)
    {
        D2_ASSERT(i < 0x21, 0x3C1);
        const int nOffset = pFile->aOffsets[i] - nBase;
        pEntry->tHeader.aOffsets[i] = nOffset;
        D2_ASSERT(nOffset >= 0, 0x3C3);
    }

    if (pFile->dwFlags & 2)
    {
        D2CmpLoadDescStrc tDesc;
        memset(&tDesc, 0, sizeof(tDesc));
        tDesc.pfnCallback = (void*)D2CMPSpriteAsyncLoadCallback;
        tDesc.pFile = pFile;
        tDesc.pEntry = &pEntry->tHeader;
        tDesc.nFirstFrame = nDirection * nFrames;
        tDesc.nFrames = nFrames;
        pEntry->tHeader.nFlags |= 4;
        pEntry->tHeader.pAsync = FOG_AsyncDataLoadFileEx(gCmpTileCache.pMemPool, szName, 1, pFile->aOffsets[nStart], nSize, 0, (int)&tDesc, -2, ".\\SRC\\SpriteCache.cpp", 0x3DA);
    }
    else
    {
        pEntry->tHeader.pAsync = FOG_AsyncDataLoadFileEx(gCmpTileCache.pMemPool, szName, 1, pFile->aOffsets[nStart], nSize, 0, 0, -2, ".\\SRC\\SpriteCache.cpp", 0x3E6);
    }

    if (!pEntry->tHeader.pAsync)
    {
        return -1;
    }

    return nSize;
}

// 0x005FFBE0
void __fastcall D2CMPSpriteCacheFreeAll(D2SpriteCacheStrc* pCache)
{
    while (pCache->nCount)
    {
        if (!D2CMPSpriteCacheEvict(pCache, 0, 1))
        {
            break;
        }
    }

    if (pCache->pNodes)
    {
        FOG_FreePool(pCache->pMemPool, pCache->pNodes, ".\\SRC\\SpriteCache.cpp", 0x921, 0);
        pCache->pNodes = 0;
    }

    DeleteCriticalSection(&pCache->tLock);
    pCache->nArg = 0;
}

// 0x005FFC40
D2SpriteCacheNodeStrc* __fastcall D2CMPSpriteCacheAlloc(D2SpriteCacheStrc* pCache, unsigned int nSize, unsigned int nKey, int bLocked)
{
    D2_ASSERT(nSize < pCache->nMaxSize, 0x941);
    unsigned int dwOldest = 0;
    if (bLocked)
    {
        if (pCache->pHeadA)
        {
            dwOldest = pCache->pHeadA->dwTick;
        }
        if (pCache->pHeadB && dwOldest >= pCache->pHeadB->dwTick)
        {
            dwOldest = pCache->pHeadB->dwTick;
        }
    }
    D2SpriteCacheNodeStrc* pNode = D2CMPSpriteCacheTakeNode(nSize, bLocked, pCache);
    while (!pNode)
    {
        if (bLocked && GetTickCount() - dwOldest < 15000)
        {
            return 0;
        }
        if (!D2CMPSpriteCacheEvict(pCache, 0, 1))
        {
            return 0;
        }
        pNode = D2CMPSpriteCacheTakeNode(nSize, bLocked, pCache);
    }
    if (bLocked)
    {
        pNode->dwFlags |= 1;
    }
    else
    {
        pNode->dwFlags &= ~1;
    }
    pNode->pData = FOG_AllocPool(pCache->pMemPool, nSize, ".\\SRC\\SpriteCache.cpp", 0x96D, 0);
    pNode->nSize = nSize;
    pNode->nKey = nKey;
    pCache->nHits += 1;
    pCache->nRequests += 1;
    return pNode;
}

static __forceinline int SpriteCache_ShouldConvert(D2GfxDataStrc* pContext, int nDirection, unsigned int nFrames)
{
    unsigned int bConvert = 1;
    if (!(pContext->nUnitType == 6 && (pContext->nFlags & 2)))
    {
        if (!pContext->nUnitType
            && (!(pContext->nFlags & 8) || !pContext->nMode || pContext->nMode == 0x11 || gbCmpSmallCelCache))
        {
            bConvert = 0;
        }
    }

    if (nDirection || nFrames <= 1 || !bConvert)
    {
        return 0;
    }

    return 1;
}

// 0x005FE990
static D2CmpSpriteFileStrc* __stdcall D2CMPSpriteLoadFile(D2GfxDataStrc* context, char* name, char* path)
{
    D2CmpSpriteFileStrc* file = 0;
    *path = 0;
    if (!D2CMPSpriteBuildName(context, name))
        return 0;
    D2CelDataHashEntryStrc* node = CelDataHashFind(&gCmpBlockTableA, name);
    if (node)
    {
        LRUCacheTouch(&gCmpTilePool, node->pNode);
        file = (D2CmpSpriteFileStrc*)node->pNode->pData;
    }
    else
    {
        if (!D2CMPSpriteBuildPath(name, context, path))
            return 0;
        node = CelDataHashAdd(gCmpTilePool.pMemPool, &gCmpBlockTableA, 0, name);
        SPRITE_ASSERT(node, 0x413);
        node->pNode = LRUCacheAlloc(&gCmpTilePool, 0xC0, node);
        SPRITE_ASSERT(node->pNode, 0x418);
        file = (D2CmpSpriteFileStrc*)node->pNode->pData;
        memset(file, 0, 0xC0);
        strcpy(file->szName, name);
        if (context->dwFlags & 1)
        {
            if (!CodecLoadTileHeader(path, file))
                file->nFlags |= 1;
        }
        else
        {
            FOG_FOpenFile(path, &path);
            if (path)
            {
                unsigned int header[7];
                memset(header, 0, sizeof(header));
                FOG_FReadFile(path, header, 0x18, 0, 0, 0, 0);
                unsigned int fileSize = FOG_FGetFileSize(path, 0);
                file->nDirections = header[4];
                file->nFramesPerDirection = header[5];
                file->dwCompression = header[1];
                file->dwVersion = header[0];
                file->dwFormat = header[2];
                unsigned int dwTotalCels = file->nFramesPerDirection * file->nDirections;
                SPRITE_ASSERT(dwTotalCels < 0x4000, 0x444);
                unsigned int nBytes = dwTotalCels * 4;
                FOG_FReadFile(path, gaFileOffsets, nBytes, 0, 0, 0, 0);
                FOG_FCloseFile(path);
                SPRITE_ASSERT(file->nDirections < 0x21, 0x449);
                for (unsigned int i = 0; i < file->nDirections; ++i)
                {
                    unsigned int nIndex = i * file->nFramesPerDirection;
                    file->aOffsets[i] = gaFileOffsets[nIndex];
                }
                file->aOffsets[file->nDirections] = fileSize;
            }
            else
                file->nFlags |= 1;
        }
    }
    SPRITE_ASSERT(file, 0x45C);
    return file;
}

// 0x006000B0
static void __stdcall D2CMPSpriteLoadConvertedEntry(int nDirection, unsigned int nFrames, char* szName, int bDC6, D2GfxDataStrc* pContext, D2CmpSpriteFileStrc* pFile, char* szPath)
{
    if (!pFile || !pContext)
    {
        return;
    }

    if (!SpriteCache_ShouldConvert(pContext, nDirection, nFrames))
    {
        return;
    }

    unsigned int const tArg1 = nFrames * 2;
    const unsigned int nConverted = D2CMPSpriteCanConvertDirections(nFrames, tArg1);
    pContext->nDirection = (unsigned int)pFile->nDirections > 1 ? (nConverted << 6) / (unsigned int)pFile->nDirections : 1;

    if (GfxHashFind(&gCmpBlockTableB, pContext, &nDirection, &nFrames, pFile))
    {
        return;
    }

    D2_ASSERT(nDirection == 1, 0x686);
    D2_ASSERT(nFrames > 1, 0x687);

    if (!*szName && !D2CMPSpriteBuildName(pContext, szName))
    {
        return;
    }

    if (!*szPath && !D2CMPSpriteBuildPath(szName, pContext, szPath))
    {
        return;
    }

    if (bDC6)
    {
        D2CMPSpriteLoadDc6CacheEntry(pFile, nDirection, nFrames, szPath, pContext);
    }
    else
    {
        D2CMPSpriteLoadDc6Entry(pFile, nDirection, nFrames, szPath, pContext);
    }
}

// 0x006001F0
int __stdcall D2CMPSpriteValidate(D2GfxDataStrc* context, int async, int flags)
{
    if (!context)
        return 0;
    context->pCel = 0;
    if (context->pCelFile)
    {
        context->pCel = CelGetHandle(context);
        return 1;
    }
    char name[0x104];
    char path[0x104];
    D2CmpSpriteFileStrc* file = D2CMPSpriteLoadFile(context, name, path);
    unsigned int index = 0;
    unsigned int count = 0;
    D2CmpGfxHashEntryStrc* node = GfxHashFind(&gCmpBlockTableB, context, (int*)&index, &count, file);
    int result = 1;
    int loaded = 0;
    if (count > 1 && index > 0)
    {
        if (node)
        {
            if (!node->pInfo->tHeader.pAsync)
                return 0;
            loaded = FOG_AsyncDataTestLoaded(node->pInfo->tHeader.pAsync);
        }
        if (!node || !loaded)
        {
            if (!(file->dwFlags & 1))
            {
                const unsigned int directions = file->nDirections;
                unsigned int frameDirection = (unsigned int)context->nDirection * directions;
                const int directionFlags = context->nFlags & 4;
                frameDirection >>= 6;
                unsigned int direction = CelConvertDir(frameDirection, directions, count, directionFlags);
                if (file->nDirections > 1)
                    direction = (direction << 6) / file->nDirections;
                else
                    direction = 1;
                context->nDirection = direction;
                node = GfxHashFind(&gCmpBlockTableB, context, (int*)&index, &count, file);
            }
        }
    }
    if (node)
    {
        D2CmpSpriteEntryStrc* entry = node->pInfo;
        if (!entry || (entry->tHeader.nFlags & 1) || !entry->tHeader.pAsync)
            return 0;
        if (async)
            return FOG_AsyncDataTestLoaded(entry->tHeader.pAsync) != 0;
        D2CMPSpriteCacheTouch(&gCmpTileCache, node->pHolder);
        if (entry->tHeader.bFramesInitialized == 0)
            D2CMPSpriteInitFrames(file, context, entry);
        context->pCel = SPRITECACHE_GetCachedDC6Frame(context, entry);
        if (!context->pCel)
        {
            if (!gnWarn)
                gnWarn = 1;
            return 0;
        }
        if (!loaded && !index && count > 1)
        {
            if (!path[0] && !D2CMPSpriteBuildPath(name, context, path))
                return 0;
            D2CMPSpriteLoadConvertedEntry(index, count, name, flags, context, file, path);
        }
    }
    else
    {
        if (async)
            return 0;
        if (!path[0] && !D2CMPSpriteBuildPath(name, context, path))
            return 0;
        result = D2CMPSpriteLoadDc6Entry(file, index, count, path, context);
        if (result)
            D2CMPSpriteLoadConvertedEntry(index, count, name, flags, context, file, path);
    }
    return result;
}

// 0x006004E0
int __stdcall D2CMPSpriteRequest(D2GfxDataStrc* context)
{
    SPRITE_ASSERT(context, 0x770);
    if (context->pCelFile)
    {
        context->pCel = CelGetHandle(context);
        return 1;
    }
    char name[0x104];
    char path[0x104];
    D2CmpSpriteFileStrc* file = D2CMPSpriteLoadFile(context, name, path);
    if (!file)
        return 0;
    unsigned int index = 0;
    unsigned int count = 0;
    D2CmpGfxHashEntryStrc* node = GfxHashFind(&gCmpBlockTableB, context, (int*)&index, &count, file);
    if (node)
    {
        if (*(unsigned char*)&node->pInfo->tHeader.nFlags & 1)
            context->dwFlags |= 4;
        return 1;
    }
    if (count > 1 && index > 0 && !(file->dwFlags & 1))
    {
        const unsigned int directions = file->nDirections;
        unsigned int frameDirection = (unsigned int)context->nDirection * directions;
        const int directionFlags = context->nFlags & 4;
        frameDirection >>= 6;
        unsigned int direction = CelConvertDir(frameDirection, directions, count, directionFlags);
        if (file->nDirections > 1)
            direction = (direction << 6) / file->nDirections;
        else
            direction = 1;
        context->nDirection = direction;
        SPRITE_ASSERT(GfxHashFind(&gCmpBlockTableB, context, (int*)&index, &count, file), 0x7AB);
        SPRITE_ASSERT(!index, 0x7AC);
    }
    if (!path[0] && !D2CMPSpriteBuildPath(name, context, path))
        return 0;
    return D2CMPSpriteLoadDc6CacheEntry(file, index, count, path, context);
}

int __stdcall CelGameDirToFileDir(int nDirection, unsigned int nDirections);


// 0x00600D60
int __stdcall CelGameDirToShadowGameDir(unsigned int nIndex, unsigned int nDirections)
{
    D2_ASSERT(nIndex < 64, 0x1DD);
    D2_ASSERT(HELL_FindLowestSetBit(nDirections) < 8u, 0x1DE);
    D2_ASSERT(D2CMP_BITCOUNT(nDirections) == 1, 0x1DF);
    return gaDirectionIndex64A[HELL_FindLowestSetBit(nDirections)][nIndex];
}

// 0x00600E20
int __stdcall CelGameDirToNormalDir(unsigned int nIndex, unsigned int nDirections)
{
    D2_ASSERT(nIndex < 64, 0x1EC);
    D2_ASSERT(HELL_FindLowestSetBit(nDirections) < 8u, 0x1ED);
    D2_ASSERT(D2CMP_BITCOUNT(nDirections) == 1, 0x1EE);
    return gaDirectionIndex64B[HELL_FindLowestSetBit(nDirections)][nIndex];
}





const char* __fastcall CelSkipRleLines(const char* pData, int nLines)
{
    if (!nLines)
    {
        return pData;
    }

    for (;;)
    {
        const char nRun = *pData++;
        if (nRun < 0)
        {
            if (!(nRun & 0x7F) && !--nLines)
            {
                break;
            }
        }
        else
        {
            pData += nRun;
        }
    }

    return pData;
}

D2TileListHeaderStrc* __cdecl TileAllocSubTile()
{
    D2TileListHeaderStrc* pHeader = (D2TileListHeaderStrc*)FOG_Alloc(sizeof(D2TileListHeaderStrc), ".\\SRC\\Tilecmp.cpp", 0x23, 0);
    D2_ASSERT(pHeader, 0x24);
    memset(pHeader, 0, sizeof(D2TileListHeaderStrc));
    return pHeader;
}

D2CmpTileStrc* __cdecl TileAlloc()
{
    D2CmpTileStrc* pTile = (D2CmpTileStrc*)FOG_Alloc(sizeof(D2CmpTileStrc), ".\\SRC\\Tilecmp.cpp", 0x45, 0);
    D2_ASSERT(pTile, 0x46);
    memset(pTile, 0, sizeof(D2CmpTileStrc));
    return pTile;
}

D2TileLibraryHashStrc* __fastcall TileProjectBuildFindTable(D2TileLibraryHeaderStrc* pLibrary)
{
    D2TileLibraryHashStrc* pHash = sub_0060CDB0_AllocTileHash();
    D2_ASSERT(pHash, 0x3B9);
    D2_ASSERT(pLibrary, 0x3BA);

    for (int i = 0; i < pLibrary->nTiles; ++i)
    {
        FindTileAddTile(pHash, &pLibrary->pFirst[i]);
    }

    return pHash;
}

void __fastcall CelRemapRlePixels(D2CelStrc*, const unsigned char*); // 0x00606B00

extern const CELFILECELLOPFN gpfnCelFileCellOp[226] = { // 0x006E3698
    (CELFILECELLOPFN)&CelRemapRlePixels, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, (CELFILECELLOPFN)0x1,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, (CELFILECELLOPFN)0x2,
    (CELFILECELLOPFN)0x1, (CELFILECELLOPFN)0x3, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, (CELFILECELLOPFN)0x4,
    (CELFILECELLOPFN)0x2, (CELFILECELLOPFN)0x5, (CELFILECELLOPFN)0x1, (CELFILECELLOPFN)0x6,
    (CELFILECELLOPFN)0x3, (CELFILECELLOPFN)0x7, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, (CELFILECELLOPFN)0x8,
    (CELFILECELLOPFN)0x4, (CELFILECELLOPFN)0x9, (CELFILECELLOPFN)0x2, (CELFILECELLOPFN)0xA,
    (CELFILECELLOPFN)0x5, (CELFILECELLOPFN)0xB, (CELFILECELLOPFN)0x1, (CELFILECELLOPFN)0xC,
    (CELFILECELLOPFN)0x6, (CELFILECELLOPFN)0xD, (CELFILECELLOPFN)0x3, (CELFILECELLOPFN)0xE,
    (CELFILECELLOPFN)0x7, (CELFILECELLOPFN)0xF, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, (CELFILECELLOPFN)0x10,
    (CELFILECELLOPFN)0x8, (CELFILECELLOPFN)0x11, (CELFILECELLOPFN)0x4, (CELFILECELLOPFN)0x12,
    (CELFILECELLOPFN)0x9, (CELFILECELLOPFN)0x13, (CELFILECELLOPFN)0x2, (CELFILECELLOPFN)0x14,
    (CELFILECELLOPFN)0xA, (CELFILECELLOPFN)0x15, (CELFILECELLOPFN)0x5, (CELFILECELLOPFN)0x16,
    (CELFILECELLOPFN)0xB, (CELFILECELLOPFN)0x17, (CELFILECELLOPFN)0x1, (CELFILECELLOPFN)0x18,
    (CELFILECELLOPFN)0xC, (CELFILECELLOPFN)0x19, (CELFILECELLOPFN)0x6, (CELFILECELLOPFN)0x1A,
    (CELFILECELLOPFN)0xD, (CELFILECELLOPFN)0x1B, (CELFILECELLOPFN)0x3, (CELFILECELLOPFN)0x1C,
    (CELFILECELLOPFN)0xE, (CELFILECELLOPFN)0x1D, (CELFILECELLOPFN)0x7, (CELFILECELLOPFN)0x1E,
    (CELFILECELLOPFN)0xF, (CELFILECELLOPFN)0x1F
};

extern const int gaDirectionIndex64A[8][64] = { // 0x006E4DA0
    { 0 },
    { 0 },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32,
        32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 16, 16, 16, 16, 16, 16, 16, 16,
        16, 16, 16, 16, 16, 16, 16, 16, 32, 32, 32, 32, 32, 32, 32, 32,
        32, 32, 32, 32, 32, 32, 32, 32, 48, 48, 48, 48, 48, 48, 48, 48,
        48, 48, 48, 48, 48, 48, 48, 48
    },
    {
        0, 0, 0, 0, 8, 8, 8, 8, 8, 8, 8, 8, 16, 16, 16, 16,
        16, 16, 16, 16, 24, 24, 24, 24, 24, 24, 24, 24, 32, 32, 32, 32,
        32, 32, 32, 32, 40, 40, 40, 40, 40, 40, 40, 40, 48, 48, 48, 48,
        48, 48, 48, 48, 56, 56, 56, 56, 56, 56, 56, 56, 0, 0, 0, 0
    },
    {
        4, 4, 8, 8, 8, 8, 12, 12, 12, 12, 16, 16, 16, 16, 20, 20,
        20, 20, 24, 24, 24, 24, 28, 28, 28, 28, 32, 32, 32, 32, 36, 36,
        36, 36, 40, 40, 40, 40, 44, 44, 44, 44, 48, 48, 48, 48, 52, 52,
        52, 52, 56, 56, 56, 56, 60, 60, 60, 60, 0, 0, 0, 0, 4, 4
    },
    {
        2, 4, 4, 6, 6, 8, 8, 10, 10, 12, 12, 14, 14, 16, 16, 18,
        18, 20, 20, 22, 22, 24, 24, 26, 26, 28, 28, 30, 30, 32, 32, 34,
        34, 36, 36, 38, 38, 40, 40, 42, 42, 44, 44, 46, 46, 48, 48, 50,
        50, 52, 52, 54, 54, 56, 56, 58, 58, 60, 60, 62, 62, 0, 0, 2
    },
    { 0 }
};

extern const int gaDirectionIndex64B[8][64] = { // 0x006E55A0
    { 0 },
    { 0 },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2,
        2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3,
        3, 3, 3, 3, 3, 3, 3, 3
    },
    {
        0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2,
        2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4,
        4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6,
        6, 6, 6, 6, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0
    },
    {
        0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4,
        4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 7, 7, 7, 7, 8, 8,
        8, 8, 9, 9, 9, 9, 10, 10, 10, 10, 11, 11, 11, 11, 12, 12,
        12, 12, 13, 13, 13, 13, 14, 14, 14, 14, 15, 15, 15, 15, 0, 0
    },
    {
        0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8,
        8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13, 14, 14, 15, 15, 16,
        16, 17, 17, 18, 18, 19, 19, 20, 20, 21, 21, 22, 22, 23, 23, 24,
        24, 25, 25, 26, 26, 27, 27, 28, 28, 29, 29, 30, 30, 31, 31, 0
    },
    {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
        16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31,
        32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
        48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63
    }
};

int gnCmpTilePoolBlocks = 4096; // 0x00741EF8
