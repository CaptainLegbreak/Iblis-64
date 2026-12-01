#include "D2Structs.h"
#include "D2DataTbls.h"
#include "D2Txt.h"
#include "D2Drlg.h"
#include "D2LevelTxt.h"
#include "D2GameStrc.h"
#include "D2ItemsWorld.h"
#include "FogApi.h"
#include "D2CommonApi2.h"
#include "D2ClientApi.h"
#include "D2CommonApi.h"
extern "C" const char gszEmptyAssertText; // 0x006CC837
extern "C" __declspec(noreturn) void __cdecl exit(int); // 0x00681E09
#define D2_ASSERT(expr,line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }
#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memcpy(void*, const void*, D2_SIZE_T);
extern "C" int __cdecl memcmp(const void*, const void*, D2_SIZE_T);
static inline unsigned int RollRandom(D2SeedStrc* pSeed)
{
 unsigned __int64 nSeed = pSeed->nHighSeed + 0x6AC690C5i64 * pSeed->nLowSeed;
 pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
 pSeed->nLowSeed = (unsigned int)nSeed;
 return (unsigned int)nSeed;
}
static inline unsigned int RollLimited(D2SeedStrc* pSeed, int nMax)
{
 if (nMax <= 0) return 0;
 if ((nMax - 1) & nMax) return RollRandom(pSeed) % nMax;
 return RollRandom(pSeed) & (nMax - 1);
}
// 0x005BDB20
void __stdcall MONSTERCHOOSE_GenerateComponentVariants(D2SeedStrc* pSeed, D2MonRegDataStrc* pMonRegData, int nCount)
{
 D2_ASSERT(pSeed, 0xa0);
 D2_ASSERT(pMonRegData, 0xa1);
 D2MonStats2Txt* pMonStats2Txt = UNITS_GetMonStats2TxtRecordFromMonsterId(pMonRegData->nMonHcIdx);
 if (!pMonStats2Txt) return;
 const int nRemaining = (1 << pMonStats2Txt->nExtraComponentChoices) - pMonRegData->nComponentVariantsMax;
 if (nCount > nRemaining) nCount = nRemaining;
 if (nCount <= 0) return;
 if (pMonRegData->nComponentVariantsMax + nCount > 3) nCount = 3 - pMonRegData->nComponentVariantsMax;
 if (nCount <= 0) return;
 unsigned char* pComponentCount = pMonStats2Txt->nComponentChoiceCounts;
 unsigned char* pNewComponents = pMonRegData->nComponentVariants[pMonRegData->nComponentVariantsMax];
 unsigned char* pBaseComponents = pMonRegData->nComponentVariants[0];
 if (!pMonRegData->nComponentVariantsMax)
 {
  for (int i=0; i<16; ++i)
  {
   if (pComponentCount[i] <= 1) pBaseComponents[i] = 0;
   else pBaseComponents[i] = (unsigned char)SEED_RollLimitedRandomNumber(pSeed, pComponentCount[i]);
  }
  ++pMonRegData->nComponentVariantsMax;
  --nCount;
  pNewComponents += 16;
 }
 if (!nCount) return;
 unsigned char nIndices[16];
 int nParts = 0;
 for (unsigned char i = 0; i<16; ++i)
 {
  if (pComponentCount[i] > 1) nIndices[nParts++] = i;
 }
 unsigned char nFirst, nSecond;
 if (nParts == 1) nFirst = nSecond = nIndices[0];
 else if (nParts > 1)
 {
  int nIndex = SEED_RollLimitedRandomNumber(pSeed, nParts);
  nFirst = nIndices[nIndex];
  nIndices[nIndex] = nIndices[--nParts];
  nSecond = nIndices[SEED_RollLimitedRandomNumber(pSeed, nParts)];
 }
 else return;
 if (nCount > 0)
 {
 const int nFirstIndex = nFirst;
 int nLeft = nCount;
 do
 {
  memcpy(pNewComponents, pBaseComponents, 16);
  int nTries=3;
  int bDuplicate;
  do
  {
   pNewComponents[nFirstIndex] = (unsigned char)RollLimited(pSeed, pComponentCount[nFirstIndex]);
   if (nFirst != nSecond) pNewComponents[nSecond] = (unsigned char)RollLimited(pSeed, pComponentCount[nSecond]);
   bDuplicate=0;
   for (int j=0; j<pMonRegData->nComponentVariantsMax; ++j)
   {
    if (!memcmp(pNewComponents, pMonRegData->nComponentVariants[j], 16))
    {
     --nTries;
     bDuplicate=1;
    }
   }
  } while (bDuplicate && nTries);
  ++pMonRegData->nComponentVariantsMax;
  pNewComponents += 16;
 } while (--nLeft);
 }
}

#define MONSTATSFLAGINDEX_PLACESPAWN 23

struct D2MonRegDataStrc;

struct D2LevelsTxt;

struct D2MonStatsTxt;

extern const unsigned int gdwBitMasks[32]; // 0x006CE268

static inline D2MonStatsTxt* MONSTERMODE_GetMonStatsTxtRecord(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        return &sgptDataTables->pMonStatsTxt[nMonsterId];
    }
    return 0;
}

// 0x005BDE80
int __fastcall MONSTERCHOOSE_GetPresetMonsterId(D2GameStrc* pGame, D2MonsterRegionStrc* pMonsterRegion, D2ActiveRoomStrc* pRoom, D2MonStatsTxt** ppMonStatsTxtRecord, unsigned char nChance, int bSpawnUMon)
{
    D2SeedStrc* pSeed = pRoom ? &pRoom->pSeed : 0;

    if (bSpawnUMon && pGame->nDifficulty == 0)
    {
        D2LevelsTxt* pLevelsTxtRecord = DATATBLS_GetLevelsTxtRecord(pMonsterRegion->dwlevel);
        if (pLevelsTxtRecord->nNumUniqueMonsters)
        {
            const int nMonsterId = pLevelsTxtRecord->wUniqueMonsters[ITEMS_RollLimitedRandomNumber(pSeed, pLevelsTxtRecord->nNumUniqueMonsters)];
            *ppMonStatsTxtRecord = MONSTERMODE_GetMonStatsTxtRecord(nMonsterId);
            return nMonsterId;
        }

        *ppMonStatsTxtRecord = 0;
        return 0;
    }

    if (!pMonsterRegion->nMonCount)
    {
        *ppMonStatsTxtRecord = 0;
        return 0;
    }

    int nRarityRoll = ITEMS_RollLimitedRandomNumber(pSeed, pMonsterRegion->nTotalRarity) + 1;
    D2MonRegDataStrc* pMonRegData = pMonsterRegion->pMonData;
    for (int i = 0; i < pMonsterRegion->nMonCount; ++i)
    {
        nRarityRoll -= pMonRegData->nRarity;
        if (nRarityRoll <= 0)
        {
            break;
        }

        ++pMonRegData;
    }

    short nMonsterId = pMonRegData->nMonHcIdx;
    D2MonStatsTxt* pMonStatsTxtRecord = MONSTERMODE_GetMonStatsTxtRecord(nMonsterId);
    if (pMonStatsTxtRecord && pMonStatsTxtRecord->wSpawn >= 0 && pMonStatsTxtRecord->nMonStatsFlags[MONSTATSFLAGINDEX_PLACESPAWN >> 3] & gdwBitMasks[MONSTATSFLAGINDEX_PLACESPAWN & 7])
    {
        const unsigned __int64 lSeed = (unsigned __int64)pSeed->nHighSeed + (unsigned __int64)pSeed->nLowSeed * 0x6AC690C5;
        pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
        pSeed->nLowSeed = (unsigned int)lSeed;
        if ((int)((unsigned int)lSeed % 100) > nChance)
        {
            nMonsterId = pMonStatsTxtRecord->wSpawn;
        }
    }

    *ppMonStatsTxtRecord = MONSTERMODE_GetMonStatsTxtRecord(nMonsterId);
    return nMonsterId;
}


extern void* gpDiamondMonsterFormation; // 0x007415F0

static inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = (unsigned __int64)pSeed->nHighSeed + (unsigned __int64)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

// 0x005BDFF0
void* __fastcall MONSTERCHOOSE_RollFormation(D2ActiveRoomStrc* pRoom)
{
    D2SeedStrc* pSeed = pRoom ? &pRoom->pSeed : 0;
    SEED_RollRandomNumber(pSeed);
    return gpDiamondMonsterFormation;
}

static inline unsigned int ITEMS_RollRandomNumber(D2SeedStrc* pSeed)
{
    return (unsigned int)SEED_RollRandomNumber(pSeed);
}

static inline D2SeedStrc* DUNGEON_GetRoomSeed(D2ActiveRoomStrc* pRoom)
{
    return pRoom ? &pRoom->pSeed : 0;
}

// 0x005BE020
int __fastcall MONSTERCHOOSE_GetBossSpawnType(D2MonsterRegionStrc* pMonsterRegion, D2ActiveRoomStrc* pRoom)
{
    const unsigned char nBossMax = pMonsterRegion->nBossMax;
    const unsigned char nUniqueCount = pMonsterRegion->dwUniqueCount;
    if (nUniqueCount < pMonsterRegion->nBossMin)
    {
        const int nDivisor = pMonsterRegion->nMonsterRegionLevel;
        if (nDivisor)
        {
            const int nFactor = pMonsterRegion->nCount;
            if ((int)(ITEMS_RollRandomNumber(DUNGEON_GetRoomSeed(pRoom)) % 100) < 100 * nFactor / nDivisor)
            {
                return 0;
            }
        }
    }

    if (nUniqueCount < nBossMax && (int)(ITEMS_RollRandomNumber(DUNGEON_GetRoomSeed(pRoom)) % 100) <= 5)
    {
        return 0;
    }

    if ((int)(ITEMS_RollRandomNumber(DUNGEON_GetRoomSeed(pRoom)) % 100) > 35)
    {
        return 2;
    }

    return 1;
}

#pragma pack(push, 1)
struct d2data_007415B4_t
{
    unsigned char b0[60];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct d2data_007415F4_t
{
    unsigned char b0[172];
    const void* p1;
    const void* p2;
    const void* p3;
    const void* p4;
    const void* p5;
    const void* p6;
    unsigned char b7[4];
    const void* p8;
    const void* p9;
    const void* p10;
    unsigned char b11[72];
    const void* p12;
    const void* p13;
    const void* p14;
    const void* p15;
    const void* p16;
    unsigned char b17[4];
    const void* p18;
    unsigned char b19[4];
    const void* p20;
    const void* p21;
    unsigned char b22[24];
};
#pragma pack(pop)

extern "C" struct d2data_007415B4_t gtDiamondMonsterFormation; // 0x007415B4
extern "C" struct d2data_007415F4_t gData_007415F4; // 0x007415F4

extern const char* gaszLanguageNames_00741578[15] = { "English", "Spanish", "German", "French", "Portuguese", "Italian", "Japanese", "Korean", "Simplified Chinese", "Traditional Chinese", "Polish", "Russian", "English with Korean Chat", "Unknown", "14" }; // 0x00741578

extern "C" struct d2data_007415B4_t gtDiamondMonsterFormation = {
    {
        0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00, 0x02
    }
}; // 0x007415B4

extern void* gpDiamondMonsterFormation = (void*)&gtDiamondMonsterFormation; // 0x007415F0

extern "C" struct d2data_007415F4_t gData_007415F4 = {
    {
        0x6C, 0x69, 0x74, 0x20, 0x6C, 0x69, 0x74, 0x20, 0x64, 0x65, 0x73, 0x20, 0x64, 0x65, 0x73, 0x20,
        0x68, 0x76, 0x79, 0x20, 0x68, 0x76, 0x79, 0x20, 0x68, 0x76, 0x79, 0x20, 0x6C, 0x69, 0x74, 0x20,
        0x64, 0x65, 0x73, 0x20, 0x68, 0x76, 0x79, 0x20, 0x61, 0x78, 0x65, 0x20, 0x61, 0x78, 0x65, 0x20,
        0x66, 0x6C, 0x61, 0x20, 0x66, 0x6C, 0x61, 0x20, 0x68, 0x61, 0x78, 0x20, 0x68, 0x61, 0x78, 0x20,
        0x6D, 0x61, 0x63, 0x20, 0x6D, 0x61, 0x63, 0x20, 0x73, 0x63, 0x6D, 0x20, 0x73, 0x63, 0x6D, 0x20,
        0x00, 0x00, 0x00, 0x00, 0x62, 0x75, 0x63, 0x20, 0x6C, 0x72, 0x67, 0x20, 0x6B, 0x69, 0x74, 0x20,
        0x73, 0x6D, 0x6C, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x6C, 0x69, 0x74, 0x20, 0x64, 0x65, 0x73, 0x20,
        0x68, 0x76, 0x79, 0x20, 0x6C, 0x69, 0x74, 0x20, 0x6D, 0x65, 0x64, 0x20, 0x68, 0x76, 0x79, 0x20,
        0x6C, 0x69, 0x74, 0x20, 0x64, 0x65, 0x73, 0x20, 0x68, 0x76, 0x79, 0x20
    },
    (const void*)&gData_007415F4,
    (const void*)((char*)&gData_007415F4 + 148),
    (const void*)((char*)&gData_007415F4 + 28),
    (const void*)((char*)&gData_007415F4 + 28),
    (const void*)((char*)&gData_007415F4 + 28),
    (const void*)((char*)&gData_007415F4 + 40),
    { 0x00 },
    (const void*)((char*)&gData_007415F4 + 80),
    (const void*)((char*)&gData_007415F4 + 100),
    (const void*)((char*)&gData_007415F4 + 100),
    {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x6C, 0x69, 0x74, 0x20, 0x64, 0x65, 0x73, 0x20,
        0x68, 0x76, 0x79, 0x20, 0x73, 0x62, 0x77, 0x20
    },
    (const void*)((char*)&gData_007415F4 + 160),
    (const void*)((char*)&gData_007415F4 + 148),
    (const void*)((char*)&gData_007415F4 + 160),
    (const void*)((char*)&gData_007415F4 + 160),
    (const void*)((char*)&gData_007415F4 + 160),
    { 0x00 },
    (const void*)((char*)&gData_007415F4 + 280),
    { 0x00 },
    (const void*)((char*)&gData_007415F4 + 236),
    (const void*)((char*)&gData_007415F4 + 236),
    { 0x00 }
}; // 0x007415F4
