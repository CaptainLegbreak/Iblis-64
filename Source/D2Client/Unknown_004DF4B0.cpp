#include "D2Client.h"

#include "D2Constants.h"

#include "D2Structs.h"

#include "D2Path.h"

#include "D2Structs.h"

#include "D2DataTbls.h"

#include "D2GameTypes.h"

#include "D2ClientUi.h"

#include "D2Txt.h"
#include "D2CommonApi.h"
#include "D2CommonApi2.h"
#include "D2CommonApi3.h"
#include "D2ClientSound.h"
#include "D2DrlgMaps.h"
#include "D2ClientView.h"
#include "D2ClientWardenModule.h"
#include "FogApi.h"
#include "D2GfxApi.h"
#include "D2WardenRC4.h"

int __cdecl UI_GetPanelSlideMode(); // 0x0045AE90

void __fastcall SCMD_ReadGridCell(int nA, int nB, unsigned char* pByte0, unsigned char* pByte1, unsigned char* pByte2, unsigned char* pByte3); // 0x00475AA0

void __stdcall DWALL_DrawCellTiles(D2ViewCellStrc* pCell, int nArg, D2ViewStrc* pView); // 0x004DEF80

int __stdcall TILE_ShadowTileDraw(D2TileLibraryEntryStrc* pTile, int nXPos, int nYPos, int eDrawMode, int nScreenPanels); // 0x004F6980

extern int gnEnvironLevelId; // 0x007C8C7C

extern int gnEnvironSoundHandle; // 0x007C8C80

extern int gnWeatherSoundHandle; // 0x007C8C84

extern int gnEnvironSoundId; // 0x007C8C88

extern int gnWeatherSoundId; // 0x007C8C8C

extern int gnEnvironAmbientId; // 0x007C8C90

extern int gnAmbientDelay; // 0x007C8C94

extern int gnAmbientTick; // 0x007C8C98

void __fastcall SOUNDINST_StopSound(int nHandle); // 0x004BA840






D2UnitStrc* __fastcall CUNIT_GetPathTargetUnit(D2UnitStrc* pUnit); // 0x004648F0




enum { SUCCESS_VALUE = 1 };

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize); // 0x00681EF0


D2UnitStrc* __fastcall MISSILE_CreateClientMissile(D2MissileStrc* pMissileParams); // 0x004CD540

int __fastcall ITEM_GetTargetPosition(D2UnitStrc* pUnit, int* pX, int* pY); // 0x004C52E0

void __fastcall SKILLS_SetInfernoFrames(D2SkillsTxt* pSkillsTxtRecord, D2UnitStrc* pUnit); // 0x004E1970

extern const int gaMissileVelocityPair[]; // 0x006DBAA0

extern const int gaMissileVelocityCharged[]; // 0x006DBB38

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

#define SKILLS_GetSkillsTxtRecord_E1120(nSkillId) \
    ((nSkillId) >= 0 && (nSkillId) < sgptDataTables->nSkillsTxtRecordCount ? &sgptDataTables->pSkillsTxt[nSkillId] : 0)

#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))

#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))

int __cdecl DLIGHTMAP_GetRenderMode(); // 0x00477730
int __fastcall CLIENTS_GetUnitX(D2UnitStrc* pUnit); // 0x0045ADF0
int __fastcall CLIENTS_GetUnitY(D2UnitStrc* pUnit); // 0x0045AE20

extern "C" const char gszEmptyAssertText; // 0x006CC837



extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09


extern D2LightOffsetsStrc gaLightOffsetsA[]; // 0x0072ABC8

extern D2LightOffsetsStrc gaLightOffsetsB[]; // 0x0072A9E8



extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(); // 0x006CC260



extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* pAddress, unsigned long nSize, unsigned long nType, unsigned long nProtect); // 0x006CC21C

extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* pAddress, unsigned long nSize, unsigned long nFreeType); // 0x006CC220

extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void* pAddress, unsigned long nSize, unsigned long nNewProtect, unsigned long* pOldProtect); // 0x006CC360

extern "C" __declspec(dllimport) void* __stdcall LoadLibraryA(const char* szLibFileName); // 0x006CC144

extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* szProcName); // 0x006CC148

extern "C" __declspec(dllimport) int __stdcall FlushInstructionCache(void* hProcess, const void* pBaseAddress, unsigned long nSize); // 0x006CC35C

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, size_t nSize); // 0x006829C0

extern const unsigned char gaDirection64To4[64]; // 0x006DBA60

extern const unsigned char gaDirection4[4]; // 0x006DBA58




static inline D2LightOffsetsStrc* __stdcall WALL2_GetLightOffsets(D2TileLibraryEntryStrc* pTile, unsigned int* pCount, int bAlternate)
{
    *pCount = gaLightSampleCounts[pTile->nLightDirection];
    if (bAlternate)
        return &gaLightOffsetsA[pTile->nLightDirection];
    return &gaLightOffsetsB[pTile->nLightDirection];
}











static inline int CLT_Abs(int nValue)
{
    return nValue < 0 ? -nValue : nValue;
}







static inline D2MissilesTxt* sub_004E1400_GetMissilesTxtRecordFromUnit(D2UnitStrc* pMissile)
{
    if (pMissile)
    {
        const int nMissileId = pMissile->dwClassId;
        if (nMissileId >= 0 && nMissileId < sgptDataTables->nMissilesTxtRecordCount)
        {
            return &sgptDataTables->pMissilesTxt[nMissileId];
        }
    }

    return 0;
}

// 0x004DF1C0
void __fastcall WALL2_UpdateFadingTileLights(D2ViewStrc* pCtx)
{
    int nCount = pCtx->tGrid.nSize * pCtx->tGrid.nSize;
    D2ViewCellStrc* pEntry = pCtx->tGrid.pCells;
    while (nCount--)
    {
        if (pEntry->pWallList)
        {
            const int nScreenPanels = UI_GetPanelSlideMode();
            const int bPerspective = D2GFX_CheckPerspective();
            const int nLightDetail = DLIGHTMAP_GetRenderMode();
            const unsigned int nTick = GetTickCount();
            const int bFade = nLightDetail >= 4;
            for (D2ViewNodeStrc* pNode = pEntry->pWallList; pNode; pNode = pNode->pNext)
            {
                D2DrlgTileDataStrc* pTileData = pNode->pTileData;
                D2_ASSERT(pTileData->nTileType != 15, 0xF9);

                const unsigned int dwLightFlags = pTileData->dwPopFlags;
                if (dwLightFlags & 2)
                {
                    if (bFade)
                    {
                        if (nTick < pTileData->nPopTick)
                        {
                            pTileData->nRed = pTileData->nGreen + (pTileData->nBlue - pTileData->nGreen) * (int)(nTick - pTileData->nPopTick + 500) / 500;
                        }
                        else
                        {
                            unsigned char* pAlpha = &pTileData->nRed;
                            *pAlpha = pTileData->nBlue;
                            pTileData->dwPopFlags = dwLightFlags & ~2;
                        }
                    }
                    else
                    {
                        unsigned char* pAlpha = &pTileData->nRed;
                        *pAlpha = pTileData->nBlue;
                        pTileData->dwPopFlags = dwLightFlags & ~2;
                    }

                    if (!pTileData->nRed)
                        pTileData->dwFlags |= 0x400;
                    else
                        pTileData->dwFlags &= ~0x400;
                }

                if ((pTileData->dwPopFlags & 4) && nTick >= pTileData->nPopTick)
                {
                    pTileData->dwPopFlags &= ~4;
                    pTileData->dwFlags |= 8;
                }

                if (pTileData->dwFlags & 0x408)
                    continue;

                if (!(pTileData->dwFlags & 0x1C000))
                    continue;

                unsigned int nLights;
                D2LightOffsetsStrc* pOffsets = WALL2_GetLightOffsets(pTileData->pTile, &nLights, pTileData->dwPopFlags & 1);
                D2GfxLightStrc tLight;
                for (unsigned int i = 0; i < nLights; ++i)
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

        for (D2ViewNodeStrc* pUnitNode = pEntry->pUnitList; pUnitNode; pUnitNode = pUnitNode->pNext)
        {
            unsigned char nValue0;
            unsigned char nValue1;
            unsigned char nValue2;
            unsigned char nValue3;
            SCMD_ReadGridCell(pUnitNode->nX, pUnitNode->nY, &nValue0, &nValue1, &nValue2, &nValue3);
            sub_004DC7B0(pUnitNode->pUnit, (nValue3 << 24) | (nValue2 << 16) | (nValue1 << 8) | nValue0, 0);
        }

        ++pEntry;
    }
}

// 0x004DF4B0
static inline void SKILLS_DrawCellNode(D2ViewStrc* pView, D2ViewNodeStrc* pNode, int nArg)
{
    const int bMode = D2GFX_CheckPerspective();
    if (pNode->nType & 1)
    {
        if (bMode)
        {
            TILE_ShadowTileDraw(pNode->pTileData->pTile, pNode->nX, pNode->nY, 4, nArg);
        }
        else
        {
            TILE_ShadowTileDraw(pNode->pTileData->pTile, pView->tViewRect.left - pView->nPosX + pNode->pTileData->nWidth, pNode->pTileData->nHeight - pView->nPosY + pView->tViewRect.top, 4, nArg);
        }
    }
    else if (pNode->nType & 2)
    {
        GFX_DrawUnitShadow(pNode->pUnit);
    }
}

// 0x004DF510
void __thiscall D2ViewStrc::SKILLS_DrawCellNodes()
{
    const int nCells = tGrid.nSize;
    int nCount = nCells * nCells;
    D2ViewCellStrc* pCell = tGrid.pCells;
    const int nArg = UI_GetPanelSlideMode();
    while (nCount--)
    {
        for (D2ViewNodeStrc* pNode = pCell->pFloorList; pNode; pNode = pNode->pNext)
        {
            if (!(pNode->nType & 3))
            {
                unsigned char nByte0;
                unsigned char nByte1;
                unsigned char nByte2;
                unsigned char nByte3;
                SCMD_ReadGridCell(pNode->nX, pNode->nY, &nByte0, &nByte1, &nByte2, &nByte3);
                sub_004DC7B0(pNode->pUnit, (((nByte3 << 8 | nByte2) << 8 | nByte1) << 8) | nByte0, 0);
            }
            else
            {
                SKILLS_DrawCellNode(this, pNode, nArg);
            }
        }

        if (pCell->pWallList)
        {
            DWALL_DrawCellTiles(pCell, 1, this);
        }
        ++pCell;
    }
}

// 0x00405A50
void __cdecl sub_00405A50_Nop()
{
}

// 0x00405A60
void __cdecl sub_00405A60_Nop()
{
}

// 0x0063A800
void __cdecl ITEMS_Nop()
{
}

// 0x00587830
void __cdecl OBJECTS_InitFunction70_Unused()
{
}

static inline D2MissilesTxt* DATATBLS_GetMissilesTxtRecord_Inline(int nMissileId)
{
    if (nMissileId >= 0 && nMissileId < sgptDataTables->nMissilesTxtRecordCount)
    {
        return &sgptDataTables->pMissilesTxt[nMissileId];
    }

    return 0;
}

// 0x004E3170
void __fastcall SKILLS_SetMissileFrames(D2UnitStrc* pMissile, int nDivisor)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && nDivisor)
    {
        D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord_Inline(pMissile->dwClassId);
        if (pMissilesTxtRecord)
        {
            UNITS_SetAnimationSpeed(pMissile, (pMissilesTxtRecord->nAnimLen << 8) / nDivisor);
        }
    }
}

// 0x004E4020
void __fastcall sub_004E4020_Nop(D2UnitStrc* pUnit)
{
}

// 0x004E4050
void __fastcall sub_004E4050_Nothing(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
}

extern const unsigned char gaDirection4[4] = { 0x31, 0x1F, 0x11 }; // 0x006DBA58

extern const unsigned char gaDirection64To4[64] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3,
    3, 3, 3, 3, 3, 3, 3, 3, 3
}; // 0x006DBA60

extern const int gaMissileVelocityPair[6] = { -2, -1, 0, 1, 2 }; // 0x006DBAA0

extern const int gaMissileVelocityCharged[5] = { -1, -3, -2, -1 }; // 0x006DBB38

extern const int gaSkillRingOffsetY[16] = { 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1, 0, 1, 2, 2 }; // 0x006DBAB8

extern const int gaSkillRingOffsetX[16] = { 0, 1, 2, 2, 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1 }; // 0x006DBAF8

// 0x004E06A0
WardenModule::~WardenModule()
{
    if (!pImage)
        return;
    WardenImportStrc* pImports = (WardenImportStrc*)((unsigned char*)pImage + ((WardenHeaderStrc*)pImage)->dwImportOffset);
    void* (__stdcall *pGetModuleHandleA)(const char*) = GetModuleHandleA;
    while (nImports > 0)
    {
        nImports--;
        const char* szName = (const char*)pImage + pImports[nImports].dwNameOffset;
        FreeLibrary(pGetModuleHandleA(szName));
    }
    VirtualFree(pImage, 0, 0x8000);
    pImage = 0;
    dwImageSize = 0;
}

// 0x004E0730
bool WardenModule::sub_004E0730_Load(void* pData, int nSize)
{
    int bFailed = 1;
    __try
    {
        WardenRawModuleStrc* pRaw = (WardenRawModuleStrc*)pData;
        dwImageSize = pRaw->tHeader.dwImageSize;
        pImage = VirtualAlloc(0, dwImageSize, 0x1000, 4);
        if (!pImage)
        {
            __leave;
        }

        *(WardenHeaderStrc*)pImage = pRaw->tHeader;

        unsigned char* pChunk = (unsigned char*)&pRaw->aSections[((WardenHeaderStrc*)pImage)->nSections];
        unsigned char* pDest = (unsigned char*)pImage + pRaw->aSections[0].dwRva;
        unsigned char* pEnd = (unsigned char*)pImage + ((WardenHeaderStrc*)pImage)->dwImageSize;
        bool bCopy = true;
        while (pDest < pEnd)
        {
            unsigned short nLength = *(unsigned short*)pChunk;
            pChunk += 2;
            if (bCopy)
            {
                memcpy(pDest, pChunk, nLength);
                pChunk += nLength;
            }
            pDest += nLength;
            if (pDest >= pEnd)
            {
                break;
            }
            bCopy = !bCopy;
        }

        unsigned char* pReloc = (unsigned char*)pImage + ((WardenHeaderStrc*)pImage)->dwRelocOffset;
        unsigned int nOffset = 0;
        for (unsigned int i = 0; i < ((WardenHeaderStrc*)pImage)->nRelocCount; ++i)
        {
            if (pReloc[0] & 0x80)
            {
                nOffset = (((((pReloc[0] & 0x7F) << 8) + pReloc[1]) << 8) + pReloc[2] << 8) + pReloc[3];
                pReloc += 4;
            }
            else
            {
                nOffset += (pReloc[0] << 8) + pReloc[1];
                pReloc += 2;
            }
            *(unsigned int*)((unsigned char*)pImage + nOffset) += (unsigned int)pImage;
        }

        WardenImportStrc* pImports = (WardenImportStrc*)((unsigned char*)pImage + ((WardenHeaderStrc*)pImage)->dwImportOffset);
        for (unsigned int j = 0; j < ((WardenHeaderStrc*)pImage)->nImportCount; ++j)
        {
            const char* const szLibrary = (const char*)pImage + pImports[j].dwNameOffset;
            void* hLibrary = LoadLibraryA(szLibrary);
            if (!hLibrary)
            {
                __leave;
            }
            for (unsigned int* pThunk = (unsigned int*)((unsigned char*)pImage + pImports[j].dwThunkOffset); *pThunk; ++pThunk)
            {
                if (*pThunk & 0x80000000)
                {
                    *pThunk = (unsigned int)GetProcAddress(hLibrary, (const char*)(*pThunk & 0x7FFFFFFF));
                }
                else
                {
                    *pThunk = (unsigned int)GetProcAddress(hLibrary, (const char*)pImage + *pThunk);
                }
            }
            ++nImports;
        }

        for (unsigned int k = 0; k < ((WardenHeaderStrc*)pImage)->nSections; ++k)
        {
            WardenSectionStrc* pSection = &pRaw->aSections[k];
            void* pAddress = (unsigned char*)pImage + pSection->dwRva;
            unsigned long nLength = pSection->dwSize;
            unsigned long dwOldProtect;
            VirtualProtect(pAddress, nLength, pSection->dwProtect, &dwOldProtect);
            if (pSection->dwProtect & 0xF0)
            {
                FlushInstructionCache(GetCurrentProcess(), pAddress, nLength);
            }
        }

        if (((WardenHeaderStrc*)pImage)->dwRelocOffset < ((WardenHeaderStrc*)pImage)->dwImageSize)
        {
            const unsigned int nRelocStart = ((WardenHeaderStrc*)pImage)->dwRelocOffset;
            const unsigned int nPage = (nRelocStart + 0xFFF) & 0xFFFFF000;
            if (nPage >= nRelocStart && nPage < ((WardenHeaderStrc*)pImage)->dwImageSize)
            {
                VirtualFree((unsigned char*)pImage + nPage, ((WardenHeaderStrc*)pImage)->dwImageSize - nPage, 0x4000);
            }
        }
        bFailed = 0;
    }
    __except (1)
    {
    }

    if (bFailed)
    {
        this->~WardenModule();
    }
    return !bFailed;
}

// 0x004E09B0
void D2RC4Strc::sub_004E09B0_Init(const unsigned char* pKey, unsigned int nKeySize)
{
    for (unsigned int n = 0; n < 0x100; ++n)
    {
        S[n] = (unsigned char)n;
    }
    i = 0;
    j = 0;
    unsigned char k = 0;
    unsigned char b = 0;
    unsigned int n = 0;
    do
    {
        b += pKey[k] + S[n];
        unsigned char* pA = &S[n];
        unsigned char* pB = &S[b];
        unsigned char t = *pA;
        *pA = *pB;
        *pB = t;
        k = (unsigned char)((k + 1) % nKeySize);
        ++n;
    } while (n < 0x100);
}

// 0x004E0A30
int __fastcall SKILLS_CltDoClearSeqSpeed(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    pUnit->dwSeqSpeed = 0;
    return 1;
}

static inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = (unsigned __int64)pSeed->nHighSeed + (unsigned __int64)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

static inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
    {
        return 0;
    }

    if ((nMax - 1) & nMax)
    {
        return SEED_RollRandomNumber(pSeed) % nMax;
    }

    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

static inline D2SkillsTxt* SKILLS_GetSkillsTxtRecord(int nSkillId)
{
    return (nSkillId >= 0 && nSkillId < sgptDataTables->nSkillsTxtRecordCount) ? &sgptDataTables->pSkillsTxt[nSkillId] : 0;
}

static inline D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(int nMissileId)
{
    return (nMissileId >= 0 && nMissileId < sgptDataTables->nMissilesTxtRecordCount) ? &sgptDataTables->pMissilesTxt[nMissileId] : 0;
}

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

// 0x004E1120
int __fastcall SKILLS_CltCreateTargetMissile(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord_E1120(nSkillId);
    if (!pSkillsTxt)
    {
        return 0;
    }

    const int nMissile = pSkillsTxt->wCltMissileA;
    if (nMissile < 0 || nMissile >= sgptDataTables->nMissilesTxtRecordCount)
    {
        return 0;
    }

    if (pUnit)
    {
        pUnit->dwFlags |= 0x40;
    }

    D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
    if (!pTarget)
    {
        return 0;
    }

    const int nTargetX = CLIENTS_GetUnitX(pTarget);
    const int nTargetY = CLIENTS_GetUnitY(pTarget);
    const int nX = CLIENTS_GetUnitX(pUnit);
    const int nY = CLIENTS_GetUnitY(pUnit);
    int nEndX = nTargetX;
    int nEndY = nTargetY;
    int nSteps = 4;
    if (CLT_Abs(nTargetX - nX) < CLT_Abs(nTargetY - nY))
    {
        nEndX = nX;
        do
        {
            if (nEndX > nTargetX)
            {
                --nEndX;
            }
            else if (nEndX < nTargetX)
            {
                ++nEndX;
            }
        }
        while (--nSteps > 0);
    }
    else
    {
        nEndY = nY;
        do
        {
            if (nEndY > nTargetY)
            {
                --nEndY;
            }
            else if (nEndY < nTargetY)
            {
                ++nEndY;
            }
        }
        while (--nSteps > 0);
    }

    D2MissileStrc tMissile;
    memset(&tMissile, 0, sizeof(tMissile));
    tMissile.dwFlags = 3;
    tMissile.pOwner = pUnit;
    tMissile.nTargetX = nEndX - nX;
    tMissile.nTargetY = nEndY - nY;
    tMissile.nX = nX + tMissile.nTargetX / 6 - 1;
    tMissile.nY = nY + tMissile.nTargetY / 6 - 1;
    tMissile.nSkill = nSkillId;
    tMissile.nSkillLevel = nSkillLevel;
    tMissile.nMissile = nMissile;
    PATH_SetDirection(pUnit->pDynamicPath, gaDirection4[gaDirection64To4[UNITS_GetDirectionToCoords(pUnit, nEndX, nEndY) & 0x3F] & 3]);
    MISSILE_CreateClientMissile(&tMissile);
    return 1;
}

// 0x004E1400
static int __stdcall SKILLS_UpdateInfernoAnimation(D2UnitStrc* pUnit, D2UnitStrc* pMissile, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2MissilesTxt* pMissilesTxtRecord = sub_004E1400_GetMissilesTxtRecordFromUnit(pMissile);
    if (!pMissilesTxtRecord)
    {
        return 0;
    }

    int nFrame = SKILLS_EvaluateSkillFormula(pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    if (nFrame <= 0)
    {
        nFrame = pMissilesTxtRecord->dwParam[1] + nSkillLevel - 1;
    }

    nFrame = D2_MIN(D2_MAX(nFrame, 1), 255);

    PATH_SetNewDistance(pMissile->pDynamicPath, nFrame);
    UNITS_SetAnimationSpeed(pMissile, (pMissilesTxtRecord->nAnimLen << 8) / nFrame);
    MISSILE_SetTotalFrames(pMissile, nFrame);
    MISSILE_SetCurrentFrame(pMissile, nFrame);
    return 1;
}

// 0x004E14D0
static D2UnitStrc* __stdcall SKILLS_CltCreateSkillMissile(const int* pVelocityTable, int nTargetX, int nTargetY, int nSkillId, int nSkillLevel, D2UnitStrc* pUnit, int nMissileId)
{
    D2MissileStrc tMissile;
    memset(&tMissile, 0, sizeof(tMissile));
    tMissile.dwFlags = 0x25;
    tMissile.pOwner = pUnit;
    if (SEED_RollLimitedRandomNumber(&pUnit->pSeed, 4) > 0)
    {
        tMissile.dwFlags = 0x4025;
    }

    tMissile.nMissile = nMissileId;
    tMissile.nX = CLIENTS_GetUnitXInline(pUnit);
    tMissile.nY = CLIENTS_GetUnitYInline(pUnit);
    tMissile.nTargetX = nTargetX;
    tMissile.nTargetY = nTargetY;
    tMissile.nSkill = nSkillId;
    tMissile.nSkillLevel = nSkillLevel;

    D2MissilesTxt* pMissilesTxt = DATATBLS_GetMissilesTxtRecord(nMissileId);
    if (!pMissilesTxt)
    {
        return 0;
    }

    tMissile.nVelocity = pMissilesTxt->nVel + pVelocityTable[SEED_RollLimitedRandomNumber(&pUnit->pSeed, 5)];
    D2UnitStrc* pMissile = MISSILE_CreateClientMissile(&tMissile);
    if (!pMissile)
    {
        return 0;
    }

    SKILLS_UpdateInfernoAnimation(pUnit, pMissile, nSkillId, nSkillLevel);
    return pMissile;
}

// 0x004E1620
int __fastcall SKILLS_CltDoMissilePair(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(nSkillId);
    if (!pSkillsTxt)
    {
        return 0;
    }

    const int nMissileA = pSkillsTxt->wCltMissileA;
    if (nMissileA < 0 || nMissileA >= sgptDataTables->nMissilesTxtRecordCount)
    {
        return 0;
    }

    const int nMissileB = pSkillsTxt->wCltMissileB;
    int nX;
    int nY;
    if (!ITEM_GetTargetPosition(pUnit, &nX, &nY))
    {
        return 0;
    }

    PATH_SetDirectionToPoint(pUnit->pDynamicPath, nX, nY, 0);
    for (int nCount = 2; nCount; --nCount)
    {
        int nMissile = nMissileA;
        if (nMissileB > 0 && (SEED_RollRandomNumber(&pUnit->pSeed) & 1))
        {
            nMissile = nMissileB;
        }

        SKILLS_CltCreateSkillMissile(gaMissileVelocityPair, nX, nY, nSkillId, nSkillLevel, pUnit, nMissile);
    }

    return 1;
}

// 0x004E1A20
int __fastcall SKILLS_CltDoChargedMissile(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(nSkillId);
    if (!pSkillsTxt)
    {
        return 0;
    }

    const int nMissile = pSkillsTxt->wCltMissileA;
    if (nMissile < 0 || nMissile >= sgptDataTables->nMissilesTxtRecordCount)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    const int nMax = SKILLS_EvaluateSkillFormula(pUnit, pSkillsTxt->dwCltCalc[0], nSkillId, nSkillLevel);
    const int nParam = SKILLS_GetParam1(pSkill) + 1;
    if (nParam < nMax)
    {
        SKILLS_SetParam1(pSkill, nParam);
        return 0;
    }

    SKILLS_SetParam1(pSkill, 0);
    int nX;
    int nY;
    if (!ITEM_GetTargetPosition(pUnit, &nX, &nY))
    {
        return 0;
    }

    PATH_SetDirectionToPoint(pUnit->pDynamicPath, nX, nY, 0);
    SKILLS_CltCreateSkillMissile(gaMissileVelocityCharged, nX, nY, nSkillId, nSkillLevel, pUnit, nMissile);
    SKILLS_SetInfernoFrames(pSkillsTxt, pUnit);
    return 1;
}

static inline D2MonStats2Txt* UNITS_GetMonStats2TxtRecordFromMonsterId_J03(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        const int nMonStatsEx = sgptDataTables->pMonStatsTxt[nMonsterId].wMonStatsEx;
        if (nMonStatsEx >= 0 && nMonStatsEx < sgptDataTables->nMonStats2TxtRecordCount)
        {
            return &sgptDataTables->pMonStats2Txt[nMonStatsEx];
        }
    }

    return 0;
}

extern const int gaSkillRingOffsetX[16]; // 0x006DBAF8
extern const int gaSkillRingOffsetY[16]; // 0x006DBAB8

static inline D2SkillsTxt* GetSkillsRecord(int nSkillId)
{
    if (nSkillId >= 0 && nSkillId < sgptDataTables->nSkillsTxtRecordCount)
        return &sgptDataTables->pSkillsTxt[nSkillId];
    return 0;
}

// 0x004E1770
int __fastcall SKILLS_SpawnSkillMissileRing(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2MissileStrc missileParams;
    D2SkillsTxt* pSkillsTxt = GetSkillsRecord(nSkillId);
    if (!pSkillsTxt)
        return 0;
    int nMissile = pSkillsTxt->wCltMissileA;
    D2MissilesTxt* pMissilesTxt = 0;
    if (nMissile >= 0 && nMissile < sgptDataTables->nMissilesTxtRecordCount)
        pMissilesTxt = &sgptDataTables->pMissilesTxt[nMissile];
    if (pMissilesTxt)
    {
    if (pUnit)
        pUnit->dwFlags |= 0x40;

    memset(&missileParams, 0, sizeof(missileParams));
    missileParams.dwFlags = 0x1F;
    missileParams.pOwner = pUnit;
    missileParams.pOrigin = pUnit;
    missileParams.nMissile = nMissile;
    missileParams.nX = CLIENTS_GetUnitX(pUnit);
    missileParams.nY = CLIENTS_GetUnitY(pUnit);
    missileParams.nSkillLevel = nSkillLevel;
    missileParams.nLoops = SKILLS_EvaluateSkillFormula(pUnit, pSkillsTxt->dwCalc[0], nSkillId, nSkillLevel);
    missileParams.nVelocity = pMissilesTxt->dwParam[0] << 6;
    int nStep = SKILLS_EvaluateSkillFormula(pUnit, pSkillsTxt->dwCalc[1], nSkillId, nSkillLevel);
    if (nStep < 1)
        nStep = 1;
    for (int i = 0; i < 16; i += 2)
    {
        missileParams.nTargetX = gaSkillRingOffsetX[i];
        missileParams.nTargetY = gaSkillRingOffsetY[i];
        MISSILE_CreateClientMissile(&missileParams);
    }
    missileParams.nVelocity = pMissilesTxt->dwParam[1] << 6;
    if (nStep > 1)
    {
        for (int i = 0; i < 15; i += nStep)
        {
            missileParams.nTargetX = gaSkillRingOffsetX[i + 1];
            missileParams.nTargetY = gaSkillRingOffsetY[i + 1];
            MISSILE_CreateClientMissile(&missileParams);
        }
    }
    return 1;
    }
    return 0;
}

// 0x004E1970
void __fastcall SKILLS_SetInfernoFrames(D2SkillsTxt* pSkillsTxtRecord, D2UnitStrc* pUnit)
{
    const int nType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nType == UNIT_MONSTER)
    {
        D2MonStats2Txt* pMonStats2TxtRecord = UNITS_GetMonStats2TxtRecordFromMonsterId_J03(pUnit->dwClassId);
        if (pMonStats2TxtRecord)
        {
            if (pSkillsTxtRecord->nMonAnim == 0xE)
            {
                UNITS_SetAnimationFrame(pUnit, pMonStats2TxtRecord->nInfernoAnim - 1);
                pUnit->dwFrameCountPrecise = (pMonStats2TxtRecord->nInfernoAnim + 1) << 8;
            }
            else
            {
                pUnit->nSeqCurrentFramePrecise = (pMonStats2TxtRecord->nInfernoAnim - 1) << 8;
            }
        }

        return;
    }

    UNITS_SetAnimationFrame(pUnit, 8);
    pUnit->dwFrameCountPrecise = 0x500;
}
