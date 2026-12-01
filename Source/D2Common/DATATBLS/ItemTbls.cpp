#include "D2Common.h"
#include "D2CommonInternal.h"
#include "D2DataTbls.h"
#include "D2Txt.h"
#include "D2Records.h"
#include "D2LevelTxt.h"
#include "D2TxtItems.h"
#include "D2TxtTables.h"
#include "D2GameRecords.h"
#include "FogApi2.h"

#define NULL 0

struct D2PoolSystemStrc;
struct D2ItemRatioTxt;

struct D2RunesTxt;

struct D2BinFieldStrc;

struct D2ItemsTxt;

struct D2MagicAffixTxt;

struct D2RareAffixTxt;

struct D2QualityItemsTxt;

struct D2GemsTxt;

struct D2BooksTxt;

struct D2LowQualityItemsTxt;

struct D2ItemStatCostDescStrc;

struct D2ItemDataTbl;

struct D2MagicAffixDataTbl;

struct D2RareAffixDataTbl;

struct D2QualityItemDataTbl;

struct D2GemDataTbl;

struct D2BookDataTbl;

struct D2LowQualityItemDataTbl;

struct D2ItemRatioDataTbl;

struct D2GambleDataTbl;

struct D2RuneDataTbl;

struct D2UniqueItemsTxt;

struct D2GambleTxt;

struct D2TxtLinkStrc;

struct Unicode;


struct D2DataTablesStrc;


void* __fastcall FOG_AllocPool(D2PoolSystemStrc* pMemPool, int nSize, const char* szFile, int nLine, int n0); // 0x0040B430

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned int nSize); // 0x006829C0

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize); // 0x00681EF0

void __fastcall DATATBLS_GetBinFileHandle(void* hArchive, const char* szFile, char** ppFileHandle, int* pSize, int* pSizeEx); // 0x00613E90

void __stdcall FOG_AddLinkCode(D2TxtLinkStrc* pLinker, unsigned int dwCode); // 0x006BD230

struct D2RareAffixTxt
{
    char unk0x00[0x0C];
    unsigned short wStringId;
    unsigned short wVersion;
    unsigned short wIType[7];
    unsigned short wEType[4];
    char szName[32];
    char unk0x46[2];
};

struct D2QualityItemsTxt
{
    char unk0x00[0x2C];
    char szEffect1[32];
    char szEffect2[32];
    unsigned short wEffect1TblId;
    unsigned short wEffect2TblId;
};


struct D2ItemStatCostDescStrc
{
    unsigned short wStatId;
    short nDescPriority;
};

// These seven headers add 12 names ahead of DATATBLS_LoadRareSuffix_PrefixTxt (0x633F40), whose string
// literals follow the count (docs/declaration-order.md); four prototypes of functions defined before their
// first use and an unused forward declaration went to keep it.
#include "D2ItemDataTbl.h"
#include "D2RareAffixDataTbl.h"
#include "D2QualityItemDataTbl.h"
#include "D2GemDataTbl.h"
#include "D2BookDataTbl.h"
#include "D2LowQualityItemDataTbl.h"
#include "D2ItemRatioDataTbl.h"


D2ItemDataTbl gItemDataTables; // 0x0096CA58

unsigned short* gpIndexOldToCurrent; // 0x0096CA78

D2GemDataTbl gGemDataTables; // 0x0096CA90

extern D2RuneDataTbl sgtRuneWordsTblDesc; // 0x0096CA98

D2ItemRatioDataTbl gItemRatioDataTables; // 0x0096CC48

D2QualityItemDataTbl gQualityItemDataTables; // 0x0096CC50

D2LowQualityItemDataTbl gLowQualityItemDataTables; // 0x0096CC58

D2BookDataTbl gBookDataTables; // 0x0096CC60

extern "C" const char gszEmptyAssertText; // 0x006CC837

// This unit's table loaders depend on their own string-literal count (docs/declaration-order.md, TokTbls/ItemTbls rows),
// so its asserts keep naming the pooled "" at 0x006CC837 instead of adding a literal of their own.
#undef D2_ASSERT
#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt(&gszEmptyAssertText, FOG_GetReturnAddress(), line); exit(-1); }
#undef ITEM_ASSERT
#define ITEM_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt(&gszEmptyAssertText, FOG_GetReturnAddress(), line); exit(-1); }
#undef TBL_ASSERT
#define TBL_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt(&gszEmptyAssertText, FOG_GetReturnAddress(), line); exit(-1); }

extern "C" int __stdcall FOG_GetLinkIndexByCode(D2TxtLinkStrc* pLink, unsigned int nCode, int bLogError); // 0x006BD130

int __fastcall FOG_FreePool(D2PoolSystemStrc* pMemPool, void* pFree, const char* szFile, int nLine, int n0); // 0x0040B480

extern "C" const char* __cdecl FOG_GetReturnAddress(); // 0x00408090

extern "C" void __cdecl FOG_DisplayHalt(const char* szText, const char* szFile, int nLine); // 0x00408A60

extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09


extern "C" const char gszTxtField_index[]; // 0x006E9CCC


unsigned short __stdcall STRTABLE_FindString(const char* szReference, void** ppUnicode); // 0x00524D30

struct D2ItemRatioTxt
{
    int dwUnique;
    int dwUniqueDivisor;
    int dwUniqueMin;
    int dwRare;
    int dwRareDivisor;
    int dwRareMin;
    int dwSet;
    int dwSetDivisor;
    int dwSetMin;
    int dwMagic;
    int dwMagicDivisor;
    int dwMagicMin;
    int dwHiQuality;
    int dwHiQualityDivisor;
    int dwNormal;
    int dwNormalDivisor;
    unsigned short wVersion;
    unsigned char nUber;
    unsigned char nClassSpecific;
};

int __stdcall ITEMS_IsClassValidByItemId(int nItemId); // 0x00629F70

int __stdcall ITEMS_GetQuestFromItemId(int nItemId); // 0x0062B4D0


struct D2GambleTxt
{
    unsigned int dwItemCode;
    int nLevel;
    int nItemId;
};

extern "C" const char gszGambleTxtName[]; // 0x006EA750

extern "C" const char gszItemsTblsSourceFile[]; // 0x006E90E4

D2GambleDataTbl gGambleDataTables; // 0x0096CAB0

typedef void* HD2ARCHIVE;

typedef void* HSFILE;

enum D2C_TxtFieldTypes
{
    TXTFIELD_NONE = 0,
    TXTFIELD_ASCII = 1,
    TXTFIELD_DWORD = 2,
    TXTFIELD_WORD = 3,
    TXTFIELD_BYTE = 4,
    TXTFIELD_ASCIITOCODE = 10,
    TXTFIELD_UNKNOWN3 = 11,
    TXTFIELD_CODETOBYTE = 13,
    TXTFIELD_CODETOWORD = 15,
    TXTFIELD_NAMETODWORD = 19,
    TXTFIELD_CALCTODWORD = 25,
};

extern int DATATBLS_LoadFromBin; // 0x00744308

extern "C" unsigned int __security_cookie; // 0x00749DE0

extern "C" void __fastcall __security_check_cookie(unsigned int nCookie); // 0x00681A48

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char* szBuffer, const char* szFormat, ...); // 0x006CC468

int __fastcall ARCHIVE_OpenFile(HD2ARCHIVE hArchive, const char* szFilePath, HSFILE* phFile, int bQuiet); // 0x00516E46

void __fastcall ARCHIVE_CloseFile(HD2ARCHIVE hArchive, HSFILE hFile); // 0x00516E84

short __stdcall STRTABLE_FindString(const char* szReference, const Unicode** ppUnicode); // 0x00524D30

extern D2DataTablesStrc sgtDataTables; // 0x0096BC30

extern int gbCompileTxt; // 0x0096C8B4


int __fastcall DATATBLS_AppendMemoryBuffer(char** ppCodes, int* pSize, int* pSizeEx, void* pBuffer, int nBufferSize); // 0x006118B0
int __stdcall DATATBLS_CompileExpression(const char* szFormulaString, char* pOutBuffer, int nOutBufferSize, int (__fastcall* pfnKeywordToNumber)(char*), int (__cdecl* pfnGetParameterCount)(), int (__fastcall* pfnLinkParse)(char*, int*, int, int)); // 0x006C1AE0

D2ItemsTxt* gpWeaponsTxt; // 0x0096CA60

int gnWeaponsTxtRecordCount; // 0x0096CA64

D2ItemsTxt* gpArmorTxt; // 0x0096CA68

int gnArmorTxtRecordCount; // 0x0096CA6C

D2ItemsTxt* gpMiscTxt; // 0x0096CA70

int gnMiscTxtRecordCount; // 0x0096CA74

struct D2OpStatDataStrc;

struct D2ItemStatCostTxt;


D2MagicAffixDataTbl sgtMagicItemModsDataTblDesc; // 0x0096CA7C

D2RareAffixDataTbl sgtRareItemModsDataTblDesc; // 0x0096CAA0


// 0x00631430
int __fastcall DATATBLS_MapItemsTxtKeywordToNumber(char* szKey)
{
    if (!SStrCmpI(szKey, "min", 32))
    {
        return 0;
    }
    else if (!SStrCmpI(szKey, "max", 32))
    {
        return 1;
    }
    else if (!SStrCmpI(szKey, "rand", 32))
    {
        return 2;
    }
    else if (!SStrCmpI(szKey, "stat", 32))
    {
        return 3;
    }
    else
    {
        return -1;
    }
}

// 0x00631490
int __cdecl DATATBLS_Return2()
{
    return 2;
}

// 0x006314A0
int __fastcall ITEMS_ResolveItemCalcKeyword(char* szText, int* a2, int a3, int nKeywordNumber)
{
    int nRow = 0;

    if (a3 == 1 && nKeywordNumber == 3)
    {
        if (sgtDataTables.pItemStatCostLinker)
        {
            nRow = FOG_GetLinkIndex(sgtDataTables.pItemStatCostLinker, szText, 0);
            if (nRow >= 0)
            {
                *a2 = 1;
                return nRow;
            }
        }

        if (!SStrCmpI(szText, "base", 32))
        {
            *a2 = 0;
            return 1;
        }

        if (!SStrCmpI(szText, "mod", 32))
        {
            *a2 = 0;
            return 2;
        }

        SStrCmpI(szText, "accr", 32);
        *a2 = 0;
    }

    return 0;
}

// 0x00631530
void __fastcall DATATBLS_ItemCalcLinker(char* pSrc, void* pRecord, int nOffset, int nPosition, int nTxtRow, int nTxtColumn)
{
    char szBuffer[0x400];

    if (!pRecord)
    {
        return;
    }

    if (!pSrc)
    {
        *(int*)((char*)pRecord + nOffset) = -1;
        return;
    }

    const int nBufferSize = DATATBLS_CompileExpression(pSrc, szBuffer, sizeof(szBuffer), DATATBLS_MapItemsTxtKeywordToNumber, DATATBLS_Return2, ITEMS_ResolveItemCalcKeyword);
    if (nBufferSize <= 0)
    {
        *(int*)((char*)pRecord + nOffset) = -1;
        return;
    }

    *(int*)((char*)pRecord + nOffset) = DATATBLS_AppendMemoryBuffer(&sgtDataTables.pItemsCode, &sgtDataTables.nItemsCodeSize, &sgtDataTables.nItemsCodeSizeEx, szBuffer, nBufferSize);
}

// 0x006315D0
void __fastcall DATATBLS_LoadItemsTxt(void* hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { gszTxtField_code, 10, 0, 128, &sgtDataTables.pItemsLinker },
        { "namestr", 22, 0, 244, (void*)DATATBLS_GetStringIdFromReferenceString },
        { gszTxtField_version, 3, 0, 246, 0 },
        { "compactsave", 6, 0, 323, 0 },
        { "type", 15, 0, 286, &sgtDataTables.pItemTypesLinker },
        { "type2", 15, 0, 288, &sgtDataTables.pItemTypesLinker },
        { "hit class", 13, 0, 316, &sgtDataTables.pHitClassLinker },
        { "gemapplytype", 4, 0, 318, 0 },
        { "levelreq", 4, 0, 319, 0 },
        { "magic lvl", 4, 0, 320, 0 },
        { "auto prefix", 3, 0, 248, 0 },
        { "gamble cost", 2, 0, 212, 0 },
        { "alternategfx", 9, 0, 144, 0 },
        { "spawnable", 4, 0, 307, 0 },
        { "rarity", 4, 0, 252, 0 },
        { "level", 4, 0, 253, 0 },
        { "mindam", 6, 0, 254, 0 },
        { "maxdam", 6, 0, 255, 0 },
        { "2handmindam", 6, 0, 258, 0 },
        { "2handmaxdam", 6, 0, 259, 0 },
        { "minmisdam", 4, 0, 256, 0 },
        { "maxmisdam", 4, 0, 257, 0 },
        { "minac", 2, 0, 204, 0 },
        { "maxac", 2, 0, 208, 0 },
        { "block", 6, 0, 273, 0 },
        { "absorbs", 6, 0, 270, 0 },
        { "rangeadder", 6, 0, 260, 0 },
        { "speed", 2, 0, 216, 0 },
        { "strbonus", 3, 0, 262, 0 },
        { "dexbonus", 3, 0, 264, 0 },
        { "reqstr", 3, 0, 266, 0 },
        { "reqdex", 3, 0, 268, 0 },
        { "invwidth", 4, 0, 271, 0 },
        { "invheight", 4, 0, 272, 0 },
        { "stackable", 4, 0, 306, 0 },
        { "minstack", 2, 0, 228, 0 },
        { "maxstack", 2, 0, 232, 0 },
        { "spawnstack", 2, 0, 236, 0 },
        { "flippyfile", 1, 31, 0, 0 },
        { "invfile", 1, 31, 32, 0 },
        { "uniqueinvfile", 1, 31, 64, 0 },
        { "setinvfile", 1, 31, 96, 0 },
        { "durability", 6, 0, 274, 0 },
        { "nodurability", 4, 0, 275, 0 },
        { "missile", 6, 0, 276, 0 },
        { "component", 4, 0, 277, 0 },
        { "cost", 2, 0, 224, 0 },
        { "normcode", 9, 0, 132, 0 },
        { "ubercode", 9, 0, 136, 0 },
        { "ultracode", 9, 0, 140, 0 },
        { "wclass", 9, 0, 192, 0 },
        { "2handedwclass", 9, 0, 196, 0 },
        { "1or2handed", 6, 0, 317, 0 },
        { "BetterGem", 9, 0, 188, 0 },
        { "rArm", 6, 0, 278, 0 },
        { "lArm", 6, 0, 279, 0 },
        { "torso", 6, 0, 280, 0 },
        { "legs", 6, 0, 281, 0 },
        { "rspad", 6, 0, 282, 0 },
        { "lspad", 6, 0, 283, 0 },
        { "2handed", 6, 0, 284, 0 },
        { "useable", 4, 0, 285, 0 },
        { "subtype", 6, 0, 290, 0 },
        { "dropsound", 20, 0, 292, &sgtDataTables.pSoundsLinker },
        { "dropsfxframe", 4, 0, 296, 0 },
        { "usesound", 20, 0, 294, &sgtDataTables.pSoundsLinker },
        { "unique", 4, 0, 297, 0 },
        { "quest", 4, 0, 298, 0 },
        { "questdiffcheck", 4, 0, 299, 0 },
        { "transparent", 4, 0, 300, 0 },
        { "transtbl", 4, 0, 301, 0 },
        { "lightradius", 4, 0, 303, 0 },
        { "belt", 4, 0, 304, 0 },
        { "autobelt", 4, 0, 305, 0 },
        { "missiletype", 3, 0, 250, 0 },
        { "spellicon", 6, 0, 308, 0 },
        { "durwarning", 4, 0, 309, 0 },
        { "qntwarning", 4, 0, 310, 0 },
        { "hasinv", 6, 0, 311, 0 },
        { "gemsockets", 6, 0, 312, 0 },
        { "gemoffset", 2, 0, 240, 0 },
        { "pSpell", 2, 0, 148, 0 },
        { "state", 20, 0, 152, &sgtDataTables.pStatesLinker },
        { "cstate1", 20, 0, 154, &sgtDataTables.pStatesLinker },
        { "cstate2", 20, 0, 156, &sgtDataTables.pStatesLinker },
        { "len", 25, 0, 176, (void*)DATATBLS_ItemCalcLinker },
        { "stat1", 20, 0, 158, &sgtDataTables.pItemStatCostLinker },
        { "calc1", 25, 0, 164, (void*)DATATBLS_ItemCalcLinker },
        { "stat2", 20, 0, 160, &sgtDataTables.pItemStatCostLinker },
        { "calc2", 25, 0, 168, (void*)DATATBLS_ItemCalcLinker },
        { "stat3", 20, 0, 162, &sgtDataTables.pItemStatCostLinker },
        { "calc3", 25, 0, 172, (void*)DATATBLS_ItemCalcLinker },
        { "spelldesc", 4, 0, 180, 0 },
        { "spelldescstr", 22, 0, 182, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "spelldesccalc", 25, 0, 184, (void*)DATATBLS_ItemCalcLinker },
        { "SkipName", 4, 0, 324, 0 },
        { "bitfield1", 2, 0, 220, 0 },
        { "CharsiMin", 4, 0, 328, 0 },
        { "CharsiMax", 4, 0, 345, 0 },
        { "CharsiMagicMin", 4, 0, 362, 0 },
        { "CharsiMagicMax", 4, 0, 379, 0 },
        { "CharsiMagicLvl", 4, 0, 396, 0 },
        { "GheedMin", 4, 0, 327, 0 },
        { "GheedMax", 4, 0, 344, 0 },
        { "GheedMagicMin", 4, 0, 361, 0 },
        { "GheedMagicMax", 4, 0, 378, 0 },
        { "GheedMagicLvl", 4, 0, 395, 0 },
        { "AkaraMin", 4, 0, 326, 0 },
        { "AkaraMax", 4, 0, 343, 0 },
        { "AkaraMagicMin", 4, 0, 360, 0 },
        { "AkaraMagicMax", 4, 0, 377, 0 },
        { "AkaraMagicLvl", 4, 0, 394, 0 },
        { "FaraMin", 4, 0, 329, 0 },
        { "FaraMax", 4, 0, 346, 0 },
        { "FaraMagicMin", 4, 0, 363, 0 },
        { "FaraMagicMax", 4, 0, 380, 0 },
        { "FaraMagicLvl", 4, 0, 397, 0 },
        { "LysanderMin", 4, 0, 330, 0 },
        { "LysanderMax", 4, 0, 347, 0 },
        { "LysanderMagicMin", 4, 0, 364, 0 },
        { "LysanderMagicMax", 4, 0, 381, 0 },
        { "LysanderMagicLvl", 4, 0, 398, 0 },
        { "DrognanMin", 4, 0, 331, 0 },
        { "DrognanMax", 4, 0, 348, 0 },
        { "DrognanMagicMin", 4, 0, 365, 0 },
        { "DrognanMagicMax", 4, 0, 382, 0 },
        { "DrognanMagicLvl", 4, 0, 399, 0 },
        { "HraltiMin", 4, 0, 332, 0 },
        { "HraltiMax", 4, 0, 349, 0 },
        { "HraltiMagicMin", 4, 0, 366, 0 },
        { "HraltiMagicMax", 4, 0, 383, 0 },
        { "HraltiMagicLvl", 4, 0, 400, 0 },
        { "AlkorMin", 4, 0, 333, 0 },
        { "AlkorMax", 4, 0, 350, 0 },
        { "AlkorMagicMin", 4, 0, 367, 0 },
        { "AlkorMagicMax", 4, 0, 384, 0 },
        { "AlkorMagicLvl", 4, 0, 401, 0 },
        { "OrmusMin", 4, 0, 334, 0 },
        { "OrmusMax", 4, 0, 351, 0 },
        { "OrmusMagicMin", 4, 0, 368, 0 },
        { "OrmusMagicMax", 4, 0, 385, 0 },
        { "OrmusMagicLvl", 4, 0, 402, 0 },
        { "ElzixMin", 4, 0, 335, 0 },
        { "ElzixMax", 4, 0, 352, 0 },
        { "ElzixMagicMin", 4, 0, 369, 0 },
        { "ElzixMagicMax", 4, 0, 386, 0 },
        { "ElzixMagicLvl", 4, 0, 403, 0 },
        { "AshearaMin", 4, 0, 336, 0 },
        { "AshearaMax", 4, 0, 353, 0 },
        { "AshearaMagicMin", 4, 0, 370, 0 },
        { "AshearaMagicMax", 4, 0, 387, 0 },
        { "AshearaMagicLvl", 4, 0, 404, 0 },
        { "CainMin", 4, 0, 337, 0 },
        { "CainMax", 4, 0, 354, 0 },
        { "CainMagicMin", 4, 0, 371, 0 },
        { "CainMagicMax", 4, 0, 388, 0 },
        { "CainMagicLvl", 4, 0, 405, 0 },
        { "HalbuMin", 4, 0, 338, 0 },
        { "HalbuMax", 4, 0, 355, 0 },
        { "HalbuMagicMin", 4, 0, 372, 0 },
        { "HalbuMagicMax", 4, 0, 389, 0 },
        { "HalbuMagicLvl", 4, 0, 406, 0 },
        { "JamellaMin", 4, 0, 339, 0 },
        { "JamellaMax", 4, 0, 356, 0 },
        { "JamellaMagicMin", 4, 0, 373, 0 },
        { "JamellaMagicMax", 4, 0, 390, 0 },
        { "JamellaMagicLvl", 4, 0, 407, 0 },
        { "MalahMin", 4, 0, 340, 0 },
        { "MalahMax", 4, 0, 357, 0 },
        { "MalahMagicMin", 4, 0, 374, 0 },
        { "MalahMagicMax", 4, 0, 391, 0 },
        { "MalahMagicLvl", 4, 0, 408, 0 },
        { "LarzukMin", 4, 0, 341, 0 },
        { "LarzukMax", 4, 0, 358, 0 },
        { "LarzukMagicMin", 4, 0, 375, 0 },
        { "LarzukMagicMax", 4, 0, 392, 0 },
        { "LarzukMagicLvl", 4, 0, 409, 0 },
        { "DrehyaMin", 4, 0, 342, 0 },
        { "DrehyaMax", 4, 0, 359, 0 },
        { "DrehyaMagicMin", 4, 0, 376, 0 },
        { "DrehyaMagicMax", 4, 0, 393, 0 },
        { "DrehyaMagicLvl", 4, 0, 410, 0 },
        { "Transmogrify", 6, 0, 313, 0 },
        { "TMogType", 9, 0, 200, 0 },
        { "TMogMin", 6, 0, 314, 0 },
        { "TMogMax", 6, 0, 315, 0 },
        { "Transform", 4, 0, 321, 0 },
        { "InvTrans", 4, 0, 322, 0 },
        { "PermStoreItem", 4, 0, 420, 0 },
        { "multibuy", 4, 0, 421, 0 },
        { "NightmareUpgrade", 9, 0, 412, 0 },
        { "HellUpgrade", 9, 0, 416, 0 },
        { "Nameable", 4, 0, 325, 0 },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    sgtDataTables.pItemsLinker = FOG_AllocLinker(".\\DATATBLS\\ItemTbls.cpp", 392);

    D2ItemsTxt* pWeapons = (D2ItemsTxt*)DATATBLS_CompileTxt(hArchive, "weapons", pTbl, &gnWeaponsTxtRecordCount, sizeof(D2ItemsTxt));
    D2ItemsTxt* pArmor = (D2ItemsTxt*)DATATBLS_CompileTxt(hArchive, "armor", pTbl, &gnArmorTxtRecordCount, sizeof(D2ItemsTxt));
    D2ItemsTxt* pMisc = (D2ItemsTxt*)DATATBLS_CompileTxt(hArchive, "misc", pTbl, &gnMiscTxtRecordCount, sizeof(D2ItemsTxt));

    gItemDataTables.nItemsTxtRecordCount = gnWeaponsTxtRecordCount + gnArmorTxtRecordCount + gnMiscTxtRecordCount;

    gItemDataTables.pItemsTxt = (D2ItemsTxt*)FOG_AllocPool(0, sizeof(D2ItemsTxt) * gItemDataTables.nItemsTxtRecordCount, ".\\DATATBLS\\ItemTbls.cpp", 399, 0);
    D2ItemsTxt* pItems = gItemDataTables.pItemsTxt;
    gpWeaponsTxt = gItemDataTables.pItemsTxt;
    memcpy(gpWeaponsTxt, pWeapons, sizeof(D2ItemsTxt) * gnWeaponsTxtRecordCount);

    pItems += gnWeaponsTxtRecordCount;
    gpArmorTxt = pItems;
    memcpy(pItems, pArmor, sizeof(D2ItemsTxt) * gnArmorTxtRecordCount);

    pItems += gnArmorTxtRecordCount;
    gpMiscTxt = pItems;
    memcpy(pItems, pMisc, sizeof(D2ItemsTxt) * gnMiscTxtRecordCount);

    DATATBLS_UnloadBin(pWeapons);
    DATATBLS_UnloadBin(pArmor);
    DATATBLS_UnloadBin(pMisc);

    DATATBLS_GetBinFileHandle(hArchive, "itemscode", &sgtDataTables.pItemsCode, &sgtDataTables.nItemsCodeSize, &sgtDataTables.nItemsCodeSizeEx);

    if (!gbCompileTxt)
    {
        for (int i = 0; i < gItemDataTables.nItemsTxtRecordCount; ++i)
        {
            FOG_AddLinkCode(sgtDataTables.pItemsLinker, gItemDataTables.pItemsTxt[i].dwCode);
        }
    }

    gpIndexOldToCurrent = (unsigned short*)FOG_AllocPool(0, sizeof(unsigned short) * gItemDataTables.nItemsTxtRecordCount, ".\\DATATBLS\\ItemTbls.cpp", 431, 0);
    memset(gpIndexOldToCurrent, 0, sizeof(unsigned short) * gItemDataTables.nItemsTxtRecordCount);

    int i = 0;
    if (i < gItemDataTables.nItemsTxtRecordCount)
    {
        D2ItemsTxt* pItemsTxt = gItemDataTables.pItemsTxt;
        int nCount = 0;
        do
        {
            if (pItemsTxt[i].wVersion == 0)
            {
                gpIndexOldToCurrent[nCount] = i;
                ++nCount;
            }
            ++i;
        }
        while (i < gItemDataTables.nItemsTxtRecordCount);
    }
}

// 0x00633540
void __fastcall DATATBLS_UnloadItemsTxt()
{
    FOG_FreeLinker(sgtDataTables.pItemsLinker);

    if (gItemDataTables.pItemsTxt)
    {
        FOG_FreePool(0, gItemDataTables.pItemsTxt, ".\\DATATBLS\\ItemTbls.cpp", 456, 0);
    }

    if (gpIndexOldToCurrent)
    {
        FOG_FreePool(0, gpIndexOldToCurrent, ".\\DATATBLS\\ItemTbls.cpp", 459, 0);
    }

    gItemDataTables.pItemsTxt = 0;
}

// 0x00633590
D2ItemDataTbl* __stdcall DATATBLS_GetItemDataTables()
{
    return &gItemDataTables;
}

// 0x006335A0
int __stdcall DATATBLS_MapOldItemIndexToCurrent(int nItemId)
{
    if (nItemId >= gItemDataTables.nItemsTxtRecordCount)
    {
        return -1;
    }

    if (nItemId < 0)
    {
        return -1;
    }

    ITEM_ASSERT(gpIndexOldToCurrent, 482);
    return gpIndexOldToCurrent[nItemId];
}

// 0x006335F0
D2ItemsTxt* __stdcall DATATBLS_GetItemsTxtRecord(int nItemId)
{
    if ((unsigned int)nItemId >= (unsigned int)gItemDataTables.nItemsTxtRecordCount)
        return 0;

    D2_ASSERT(gItemDataTables.pItemsTxt, 0x1EF);
    return &gItemDataTables.pItemsTxt[nItemId];
}

// 0x00633640
D2ItemsTxt* __stdcall DATATBLS_GetItemRecordFromItemCode(unsigned int dwCode, int* pItemId)
{
    int nItemId = FOG_GetLinkIndexByCode(sgtDataTables.pItemsLinker, dwCode, 0);
    if (nItemId < 0)
    {
        *pItemId = 0;
        return 0;
    }

    *pItemId = nItemId;
    return &gItemDataTables.pItemsTxt[nItemId];
}

// 0x00633680
int __stdcall DATATBLS_GetItemIdFromItemCode(unsigned int dwCode)
{
    return FOG_GetLinkIndexByCode(sgtDataTables.pItemsLinker, dwCode, 0);
}

// 0x006336A0
void __fastcall DATATBLS_ItemParamLinker(char* pSrc, void* pRecord, int nOffset, int nPosition, int nTxtRow, int nTxtColumn)
{
    int nRow = 0;

    if (pRecord)
    {
        int* pValue = (int*)((char*)pRecord + nOffset);
        if (pSrc && *pSrc)
        {
            if (*pSrc == '-' || *pSrc >= '0' && *pSrc <= '9')
            {
                *pValue = atoi(pSrc);
                return;
            }

            if (sgtDataTables.pSkillsLinker)
            {
                nRow = FOG_GetLinkIndex(sgtDataTables.pSkillsLinker, pSrc, 0);
                if (nRow >= 0)
                {
                    *pValue = nRow;
                    return;
                }
            }

            if (sgtDataTables.pMonTypeLinker)
            {
                nRow = FOG_GetLinkIndex(sgtDataTables.pMonTypeLinker, pSrc, 0);
                if (nRow >= 0)
                {
                    *pValue = nRow;
                    return;
                }
            }

            if (!sgtDataTables.pStatesLinker || (nRow = FOG_GetLinkIndex(sgtDataTables.pStatesLinker, pSrc, 0)) < 0)
            {
                *pValue = 0;
                return;
            }

            *pValue = nRow;
            return;
        }

        *pValue = 0;
    }
}

// 0x00633730
void __fastcall DATATBLS_LoadMagicSuffix_Prefix_AutomagicTxt(void* hArchive)
{
    D2MagicAffixTxt* pMagicSuffix;
    D2MagicAffixTxt* pMagicPrefix;
    D2MagicAffixTxt* pAutoMagic;

    int nSuffixRecords;
    int nPrefixRecords;
    int nAutoMagicRecords;

    D2BinFieldStrc pTbl[] =
    {
        { "name", TXTFIELD_ASCII, 31, 0, 0 },
        { "spawnable", TXTFIELD_BYTE, 0, 84, 0 },
        { "level", TXTFIELD_DWORD, 0, 88, 0 },
        { "group", TXTFIELD_DWORD, 0, 92, 0 },
        { gszTxtField_version, TXTFIELD_WORD, 0, 34, 0 },
        { "divide", TXTFIELD_DWORD, 0, 132, 0 },
        { "multiply", TXTFIELD_DWORD, 0, 136, 0 },
        { "add", TXTFIELD_DWORD, 0, 140, 0 },
        { "rare", TXTFIELD_BYTE, 0, 100, 0 },
        { "maxlevel", TXTFIELD_DWORD, 0, 96, 0 },
        { "levelreq", TXTFIELD_BYTE, 0, 101, 0 },
        { "classspecific", TXTFIELD_CODETOBYTE, 0, 102, &sgtDataTables.pPlayerClassLinker },
        { "class", TXTFIELD_CODETOBYTE, 0, 103, &sgtDataTables.pPlayerClassLinker },
        { "classlevelreq", TXTFIELD_BYTE, 0, 104, 0 },
        { "itype1", TXTFIELD_CODETOWORD, 0, 106, &sgtDataTables.pItemTypesLinker },
        { "itype2", TXTFIELD_CODETOWORD, 0, 108, &sgtDataTables.pItemTypesLinker },
        { "itype3", TXTFIELD_CODETOWORD, 0, 110, &sgtDataTables.pItemTypesLinker },
        { "itype4", TXTFIELD_CODETOWORD, 0, 112, &sgtDataTables.pItemTypesLinker },
        { "itype5", TXTFIELD_CODETOWORD, 0, 114, &sgtDataTables.pItemTypesLinker },
        { "itype6", TXTFIELD_CODETOWORD, 0, 116, &sgtDataTables.pItemTypesLinker },
        { "itype7", TXTFIELD_CODETOWORD, 0, 118, &sgtDataTables.pItemTypesLinker },
        { "etype1", TXTFIELD_CODETOWORD, 0, 120, &sgtDataTables.pItemTypesLinker },
        { "etype2", TXTFIELD_CODETOWORD, 0, 122, &sgtDataTables.pItemTypesLinker },
        { "etype3", TXTFIELD_CODETOWORD, 0, 124, &sgtDataTables.pItemTypesLinker },
        { "etype4", TXTFIELD_CODETOWORD, 0, 126, &sgtDataTables.pItemTypesLinker },
        { "etype5", TXTFIELD_CODETOWORD, 0, 128, &sgtDataTables.pItemTypesLinker },
        { "transformcolor", TXTFIELD_CODETOBYTE, 0, 86, &sgtDataTables.pColorsLinker },
        { "frequency", TXTFIELD_BYTE, 0, 130, 0 },
        { "mod1code", TXTFIELD_NAMETODWORD, 0, 36, &sgtDataTables.pPropertiesLinker },
        { "mod1param", TXTFIELD_CALCTODWORD, 0, 40, (void*)DATATBLS_ItemParamLinker },
        { "mod1min", TXTFIELD_DWORD, 0, 44, 0 },
        { "mod1max", TXTFIELD_DWORD, 0, 48, 0 },
        { "mod2code", TXTFIELD_NAMETODWORD, 0, 52, &sgtDataTables.pPropertiesLinker },
        { "mod2param", TXTFIELD_CALCTODWORD, 0, 56, (void*)DATATBLS_ItemParamLinker },
        { "mod2min", TXTFIELD_DWORD, 0, 60, 0 },
        { "mod2max", TXTFIELD_DWORD, 0, 64, 0 },
        { "mod3code", TXTFIELD_NAMETODWORD, 0, 68, &sgtDataTables.pPropertiesLinker },
        { "mod3param", TXTFIELD_CALCTODWORD, 0, 72, (void*)DATATBLS_ItemParamLinker },
        { "mod3min", TXTFIELD_DWORD, 0, 76, 0 },
        { "mod3max", TXTFIELD_DWORD, 0, 80, 0 },
        { gszTxtField_end, TXTFIELD_NONE, 0, 0, 0 },
    };

    pMagicSuffix = (D2MagicAffixTxt*)DATATBLS_CompileTxt(hArchive, "magicsuffix", pTbl, &nSuffixRecords, sizeof(D2MagicAffixTxt));
    pMagicPrefix = (D2MagicAffixTxt*)DATATBLS_CompileTxt(hArchive, "magicprefix", pTbl, &nPrefixRecords, sizeof(D2MagicAffixTxt));
    pAutoMagic = (D2MagicAffixTxt*)DATATBLS_CompileTxt(hArchive, "automagic", pTbl, &nAutoMagicRecords, sizeof(D2MagicAffixTxt));

    sgtMagicItemModsDataTblDesc.nMagicAffixTxtRecordCount = nSuffixRecords + nPrefixRecords + nAutoMagicRecords;
    sgtMagicItemModsDataTblDesc.pMagicAffixTxt = (D2MagicAffixTxt*)FOG_AllocPool(0, sizeof(D2MagicAffixTxt) * sgtMagicItemModsDataTblDesc.nMagicAffixTxtRecordCount, ".\\DATATBLS\\ItemTbls.cpp", 663, 0);

    sgtMagicItemModsDataTblDesc.pMagicSuffix = sgtMagicItemModsDataTblDesc.pMagicAffixTxt;
    memcpy(sgtMagicItemModsDataTblDesc.pMagicAffixTxt, pMagicSuffix, sizeof(D2MagicAffixTxt) * nSuffixRecords);
    memcpy(sgtMagicItemModsDataTblDesc.pMagicPrefix = &sgtMagicItemModsDataTblDesc.pMagicSuffix[nSuffixRecords], pMagicPrefix, sizeof(D2MagicAffixTxt) * nPrefixRecords);
    memcpy(sgtMagicItemModsDataTblDesc.pAutoMagic = &sgtMagicItemModsDataTblDesc.pMagicPrefix[nPrefixRecords], pAutoMagic, sizeof(D2MagicAffixTxt) * nAutoMagicRecords);

    DATATBLS_UnloadBin(pMagicSuffix);
    DATATBLS_UnloadBin(pMagicPrefix);
    DATATBLS_UnloadBin(pAutoMagic);

    const Unicode* pUnicode = 0;
    for (int i = 0; i < sgtMagicItemModsDataTblDesc.nMagicAffixTxtRecordCount; ++i)
    {
        sgtMagicItemModsDataTblDesc.pMagicAffixTxt[i].wTblIndex = STRTABLE_FindString(sgtMagicItemModsDataTblDesc.pMagicAffixTxt[i].szName, &pUnicode);
    }
}

// 0x00633EA0
void __fastcall DATATBLS_UnloadMagicSuffix_Prefix_AutomagicTxt()
{
    if (sgtMagicItemModsDataTblDesc.pMagicAffixTxt)
    {
        FOG_FreePool(0, sgtMagicItemModsDataTblDesc.pMagicAffixTxt, ".\\DATATBLS\\ItemTbls.cpp", 695, 0);
    }
    sgtMagicItemModsDataTblDesc.pMagicAffixTxt = 0;
}

// 0x00633ED0
D2MagicAffixDataTbl* __stdcall DATATBLS_GetMagicAffixDataTables()
{
    return &sgtMagicItemModsDataTblDesc;
}

// 0x00633EE0
D2MagicAffixTxt* __stdcall DATATBLS_GetMagicAffixTxtRecord(int nIndex)
{
    ITEM_ASSERT(sgtMagicItemModsDataTblDesc.pMagicAffixTxt, 712);
    if (nIndex > sgtMagicItemModsDataTblDesc.nMagicAffixTxtRecordCount || nIndex <= 0)
    {
        return 0;
    }
    else
    {
        return &sgtMagicItemModsDataTblDesc.pMagicAffixTxt[nIndex - 1];
    }
}

// 0x00633F40
void __fastcall DATATBLS_LoadRareSuffix_PrefixTxt(void* hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { "name", 1, 0x1F, 0x26, 0 },
        { "version", 3, 0, 0x0E, 0 },
        { "itype1", 15, 0, 0x10, &sgtDataTables.pItemTypesLinker },
        { "itype2", 15, 0, 0x12, &sgtDataTables.pItemTypesLinker },
        { "itype3", 15, 0, 0x14, &sgtDataTables.pItemTypesLinker },
        { "itype4", 15, 0, 0x16, &sgtDataTables.pItemTypesLinker },
        { "itype5", 15, 0, 0x18, &sgtDataTables.pItemTypesLinker },
        { "itype6", 15, 0, 0x1A, &sgtDataTables.pItemTypesLinker },
        { "itype7", 15, 0, 0x1C, &sgtDataTables.pItemTypesLinker },
        { "etype1", 15, 0, 0x1E, &sgtDataTables.pItemTypesLinker },
        { "etype2", 15, 0, 0x20, &sgtDataTables.pItemTypesLinker },
        { "etype3", 15, 0, 0x22, &sgtDataTables.pItemTypesLinker },
        { "etype4", 15, 0, 0x24, &sgtDataTables.pItemTypesLinker },
        { "end", 0, 0, 0, 0 },
    };

    int nRareSuffixCount;
    int nRarePrefixCount;
    D2RareAffixTxt* pRareSuffix = (D2RareAffixTxt*)DATATBLS_CompileTxt(hArchive, "raresuffix", pTbl, &nRareSuffixCount, sizeof(D2RareAffixTxt));
    D2RareAffixTxt* pRarePrefix = (D2RareAffixTxt*)DATATBLS_CompileTxt(hArchive, "rareprefix", pTbl, &nRarePrefixCount, sizeof(D2RareAffixTxt));

    sgtRareItemModsDataTblDesc.nRareAffixTxtRecordCount = nRareSuffixCount + nRarePrefixCount;
    sgtRareItemModsDataTblDesc.pRareAffixTxt = (D2RareAffixTxt*)FOG_AllocPool(0, sizeof(D2RareAffixTxt) * sgtRareItemModsDataTblDesc.nRareAffixTxtRecordCount, ".\\DATATBLS\\ItemTbls.cpp", 0x2F4, 0);
    sgtRareItemModsDataTblDesc.pRareSuffix = sgtRareItemModsDataTblDesc.pRareAffixTxt;
    memcpy(sgtRareItemModsDataTblDesc.pRareSuffix, pRareSuffix, sizeof(D2RareAffixTxt) * nRareSuffixCount);
    sgtRareItemModsDataTblDesc.pRarePrefix = &sgtRareItemModsDataTblDesc.pRareSuffix[nRareSuffixCount];
    memcpy(sgtRareItemModsDataTblDesc.pRarePrefix, pRarePrefix, sizeof(D2RareAffixTxt) * nRarePrefixCount);
    DATATBLS_UnloadBin(pRareSuffix);
    DATATBLS_UnloadBin(pRarePrefix);

    void* pUnicode = 0;
    for (int i = 0; i < sgtRareItemModsDataTblDesc.nRareAffixTxtRecordCount; ++i)
    {
        sgtRareItemModsDataTblDesc.pRareAffixTxt[i].wStringId = STRTABLE_FindString(sgtRareItemModsDataTblDesc.pRareAffixTxt[i].szName, &pUnicode);
    }
}

// 0x00634220
void __fastcall DATATBLS_UnloadRareSuffix_PrefixTxt()
{
    if (sgtRareItemModsDataTblDesc.pRareAffixTxt)
    {
        FOG_FreePool(0, sgtRareItemModsDataTblDesc.pRareAffixTxt, ".\\DATATBLS\\ItemTbls.cpp", 779, 0);
    }
    sgtRareItemModsDataTblDesc.pRareAffixTxt = 0;
}

// 0x00634250
D2RareAffixDataTbl* __fastcall DATATBLS_GetRareAffixDataTables()
{
    return &sgtRareItemModsDataTblDesc;
}

// 0x00634260
D2RareAffixTxt* __stdcall DATATBLS_GetRareAffixTxtRecord(int nId)
{
    if (nId > sgtRareItemModsDataTblDesc.nRareAffixTxtRecordCount || nId <= 0)
    {
        return 0;
    }
    else
    {
        ITEM_ASSERT(sgtRareItemModsDataTblDesc.pRareAffixTxt, 799);
        return &sgtRareItemModsDataTblDesc.pRareAffixTxt[nId - 1];
    }
}

// The loaders from here on are the first to use the two names below. They are declared here, after the magic and
// rare affix loaders, and not at the top: DATATBLS_LoadMagicSuffix_Prefix_AutomagicTxt (0x00633730) and
// DATATBLS_LoadRareSuffix_PrefixTxt (0x00633F40) depend on how many names precede them (docs/declaration-order.md),
// and of the 64 counts both are equal at six; this is one of them, and one name more or fewer is not.
extern const unsigned int gdwBitMasks[32]; // 0x006CE268


int __cdecl DATATBLS_CompareGambleTxtRecords(const void* pRecord1, const void* pRecord2); // 0x00638AC0

// 0x006342B0
void __fastcall DATATBLS_LoadUniqueItemsTxt(void* hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { gszTxtField_index, 1, 31, 2, 0 },
        { gszTxtField_version, 3, 0, 36, 0 },
        { "enabled", 26, 0, 44, 0 },
        { "ladder", 26, 3, 44, 0 },
        { gszTxtField_code, 9, 0, 40, 0 },
        { "rarity", 3, 0, 48, 0 },
        { "lvl", 3, 0, 52, 0 },
        { "lvl req", 3, 0, 54, 0 },
        { "nolimit", 26, 1, 44, 0 },
        { "carry1", 26, 2, 44, 0 },
        { "chrtransform", 13, 0, 56, &sgtDataTables.pColorsLinker },
        { "invtransform", 13, 0, 57, &sgtDataTables.pColorsLinker },
        { "flippyfile", 1, 31, 58, 0 },
        { "invfile", 1, 31, 90, 0 },
        { "cost mult", 2, 0, 124, 0 },
        { "cost add", 2, 0, 128, 0 },
        { "dropsound", 20, 0, 132, &sgtDataTables.pSoundsLinker },
        { "dropsfxframe", 4, 0, 136, 0 },
        { "usesound", 20, 0, 134, &sgtDataTables.pSoundsLinker },
        { "prop1", 19, 0, 140, &sgtDataTables.pPropertiesLinker },
        { "par1", 25, 0, 144, (void*)DATATBLS_ItemParamLinker },
        { "min1", 2, 0, 148, 0 },
        { "max1", 2, 0, 152, 0 },
        { "prop2", 19, 0, 156, &sgtDataTables.pPropertiesLinker },
        { "par2", 25, 0, 160, (void*)DATATBLS_ItemParamLinker },
        { "min2", 2, 0, 164, 0 },
        { "max2", 2, 0, 168, 0 },
        { "prop3", 19, 0, 172, &sgtDataTables.pPropertiesLinker },
        { "par3", 25, 0, 176, (void*)DATATBLS_ItemParamLinker },
        { "min3", 2, 0, 180, 0 },
        { "max3", 2, 0, 184, 0 },
        { "prop4", 19, 0, 188, &sgtDataTables.pPropertiesLinker },
        { "par4", 25, 0, 192, (void*)DATATBLS_ItemParamLinker },
        { "min4", 2, 0, 196, 0 },
        { "max4", 2, 0, 200, 0 },
        { "prop5", 19, 0, 204, &sgtDataTables.pPropertiesLinker },
        { "par5", 25, 0, 208, (void*)DATATBLS_ItemParamLinker },
        { "min5", 2, 0, 212, 0 },
        { "max5", 2, 0, 216, 0 },
        { "prop6", 19, 0, 220, &sgtDataTables.pPropertiesLinker },
        { "par6", 25, 0, 224, (void*)DATATBLS_ItemParamLinker },
        { "min6", 2, 0, 228, 0 },
        { "max6", 2, 0, 232, 0 },
        { "prop7", 19, 0, 236, &sgtDataTables.pPropertiesLinker },
        { "par7", 25, 0, 240, (void*)DATATBLS_ItemParamLinker },
        { "min7", 2, 0, 244, 0 },
        { "max7", 2, 0, 248, 0 },
        { "prop8", 19, 0, 252, &sgtDataTables.pPropertiesLinker },
        { "par8", 25, 0, 256, (void*)DATATBLS_ItemParamLinker },
        { "min8", 2, 0, 260, 0 },
        { "max8", 2, 0, 264, 0 },
        { "prop9", 19, 0, 268, &sgtDataTables.pPropertiesLinker },
        { "par9", 25, 0, 272, (void*)DATATBLS_ItemParamLinker },
        { "min9", 2, 0, 276, 0 },
        { "max9", 2, 0, 280, 0 },
        { "prop10", 19, 0, 284, &sgtDataTables.pPropertiesLinker },
        { "par10", 25, 0, 288, (void*)DATATBLS_ItemParamLinker },
        { "min10", 2, 0, 292, 0 },
        { "max10", 2, 0, 296, 0 },
        { "prop11", 19, 0, 300, &sgtDataTables.pPropertiesLinker },
        { "par11", 25, 0, 304, (void*)DATATBLS_ItemParamLinker },
        { "min11", 2, 0, 308, 0 },
        { "max11", 2, 0, 312, 0 },
        { "prop12", 19, 0, 316, &sgtDataTables.pPropertiesLinker },
        { "par12", 25, 0, 320, (void*)DATATBLS_ItemParamLinker },
        { "min12", 2, 0, 324, 0 },
        { "max12", 2, 0, 328, 0 },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    sgtDataTables.pUniqueItemsLinker = FOG_AllocLinker(".\\DATATBLS\\ItemTbls.cpp", 890);
    sgtDataTables.pUniqueItemsTxt = (D2UniqueItemsTxt*)DATATBLS_CompileTxt(hArchive, "uniqueitems", pTbl, &sgtDataTables.nUniqueItemsTxtRecordCount, 332);
    TBL_ASSERT(sgtDataTables.nUniqueItemsTxtRecordCount < 32767, 892);

    for (int i = 0; i < sgtDataTables.nUniqueItemsTxtRecordCount; ++i)
    {
        D2UniqueItemsTxt* pUniqueItemsTxtRecord = &sgtDataTables.pUniqueItemsTxt[i];
        pUniqueItemsTxtRecord->wId = i;
        FOG_10216_AddRecordToLinkingTable(sgtDataTables.pUniqueItemsLinker, pUniqueItemsTxtRecord->szName);
        void* pUnicode = 0;
        pUniqueItemsTxtRecord->wTblIndex = STRTABLE_FindString(pUniqueItemsTxtRecord->szName, &pUnicode);
        if (!pUniqueItemsTxtRecord->wTblIndex)
        {
            pUniqueItemsTxtRecord->wTblIndex = 5383;
        }
    }
}

// 0x00634D90
void __fastcall DATATBLS_UnloadUniqueItemsTxt()
{
    FOG_FreeLinker(sgtDataTables.pUniqueItemsLinker);
    DATATBLS_UnloadBin(sgtDataTables.pUniqueItemsTxt);
    sgtDataTables.nUniqueItemsTxtRecordCount = 0;
}

// 0x00636730
void __fastcall DATATBLS_UnloadSets_SetItemsTxt()
{
    FOG_FreeLinker(sgtDataTables.pSetsLinker);
    FOG_FreeLinker(sgtDataTables.pSetItemsLinker);
    DATATBLS_UnloadBin(sgtDataTables.pSetItemsTxt);
    DATATBLS_UnloadBin(sgtDataTables.pSetsTxt);
    sgtDataTables.nSetsTxtRecordCount = 0;
    sgtDataTables.nSetItemsTxtRecordCount = 0;
}

// 0x00636770
void __fastcall DATATBLS_LoadQualityItemsTxt(void* hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { "nummods", 4, 0, 10, 0 },
        { "mod1code", 19, 0, 12, &sgtDataTables.pPropertiesLinker },
        { "mod2code", 19, 0, 28, &sgtDataTables.pPropertiesLinker },
        { "mod1param", 2, 0, 16, 0 },
        { "mod1min", 2, 0, 20, 0 },
        { "mod1max", 2, 0, 24, 0 },
        { "mod2param", 2, 0, 32, 0 },
        { "mod2min", 2, 0, 36, 0 },
        { "mod2max", 2, 0, 40, 0 },
        { "effect1", 1, 31, 44, 0 },
        { "effect2", 1, 31, 76, 0 },
        { "armor", 4, 0, 0, 0 },
        { "weapon", 4, 0, 1, 0 },
        { "shield", 4, 0, 2, 0 },
        { "scepter", 4, 0, 3, 0 },
        { "wand", 4, 0, 4, 0 },
        { "staff", 4, 0, 5, 0 },
        { "bow", 4, 0, 6, 0 },
        { "boots", 4, 0, 7, 0 },
        { "gloves", 4, 0, 8, 0 },
        { "belt", 4, 0, 9, 0 },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    gQualityItemDataTables.pQualityItemsTxt = (D2QualityItemsTxt*)DATATBLS_CompileTxt(hArchive, "qualityitems", pTbl, &gQualityItemDataTables.nQualityItemsTxtRecordCount, 112);

    void* pUnicode = 0;
    for (int i = 0; i < gQualityItemDataTables.nQualityItemsTxtRecordCount; ++i)
    {
        if (gQualityItemDataTables.pQualityItemsTxt[i].szEffect1[0])
        {
            gQualityItemDataTables.pQualityItemsTxt[i].wEffect1TblId = STRTABLE_FindString(gQualityItemDataTables.pQualityItemsTxt[i].szEffect1, &pUnicode);
        }

        if (gQualityItemDataTables.pQualityItemsTxt[i].szEffect2[0])
        {
            gQualityItemDataTables.pQualityItemsTxt[i].wEffect2TblId = STRTABLE_FindString(gQualityItemDataTables.pQualityItemsTxt[i].szEffect2, &pUnicode);
        }
    }
}

// 0x00636B00
void __fastcall DATATBLS_UnloadQualityItemsTxt()
{
    DATATBLS_UnloadBin(gQualityItemDataTables.pQualityItemsTxt);
}

// 0x00636B10
D2QualityItemDataTbl* __fastcall DATATBLS_GetQualityItemDataTables()
{
    return &gQualityItemDataTables;
}

// 0x00636B20
D2QualityItemsTxt* __stdcall DATATBLS_GetQualityItemsTxtRecord(int nIndex)
{
    if (nIndex >= gQualityItemDataTables.nQualityItemsTxtRecordCount || nIndex == -1)
    {
        return 0;
    }
    else
    {
        ITEM_ASSERT(gQualityItemDataTables.pQualityItemsTxt, 1266);
        ITEM_ASSERT(&gQualityItemDataTables.pQualityItemsTxt[nIndex], 1266 + 1);
        return &gQualityItemDataTables.pQualityItemsTxt[nIndex];
    }
}

// 0x00636B70
void __fastcall DATATBLS_LoadGemsTxt(void* hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { "name", 1, 31, 0, 0 },
        { "letter", 1, 5, 32, 0 },
        { gszTxtField_code, 11, 0, 40, &sgtDataTables.pItemsLinker },
        { "transform", 4, 0, 47, 0 },
        { "nummods", 4, 0, 46, 0 },
        { "weaponmod1code", 19, 0, 48, &sgtDataTables.pPropertiesLinker },
        { "weaponmod1param", 25, 0, 52, (void*)DATATBLS_ItemParamLinker },
        { "weaponmod1min", 2, 0, 56, 0 },
        { "weaponmod1max", 2, 0, 60, 0 },
        { "weaponmod2code", 19, 0, 64, &sgtDataTables.pPropertiesLinker },
        { "weaponmod2param", 25, 0, 68, (void*)DATATBLS_ItemParamLinker },
        { "weaponmod2min", 2, 0, 72, 0 },
        { "weaponmod2max", 2, 0, 76, 0 },
        { "weaponmod3code", 19, 0, 80, &sgtDataTables.pPropertiesLinker },
        { "weaponmod3param", 25, 0, 84, (void*)DATATBLS_ItemParamLinker },
        { "weaponmod3min", 2, 0, 88, 0 },
        { "weaponmod3max", 2, 0, 92, 0 },
        { "helmmod1code", 19, 0, 96, &sgtDataTables.pPropertiesLinker },
        { "helmmod1param", 25, 0, 100, (void*)DATATBLS_ItemParamLinker },
        { "helmmod1min", 2, 0, 104, 0 },
        { "helmmod1max", 2, 0, 108, 0 },
        { "helmmod2code", 19, 0, 112, &sgtDataTables.pPropertiesLinker },
        { "helmmod2param", 25, 0, 116, (void*)DATATBLS_ItemParamLinker },
        { "helmmod2min", 2, 0, 120, 0 },
        { "helmmod2max", 2, 0, 124, 0 },
        { "helmmod3code", 19, 0, 128, &sgtDataTables.pPropertiesLinker },
        { "helmmod3param", 25, 0, 132, (void*)DATATBLS_ItemParamLinker },
        { "helmmod3min", 2, 0, 136, 0 },
        { "helmmod3max", 2, 0, 140, 0 },
        { "shieldmod1code", 19, 0, 144, &sgtDataTables.pPropertiesLinker },
        { "shieldmod1param", 25, 0, 148, (void*)DATATBLS_ItemParamLinker },
        { "shieldmod1min", 2, 0, 152, 0 },
        { "shieldmod1max", 2, 0, 156, 0 },
        { "shieldmod2code", 19, 0, 160, &sgtDataTables.pPropertiesLinker },
        { "shieldmod2param", 25, 0, 164, (void*)DATATBLS_ItemParamLinker },
        { "shieldmod2min", 2, 0, 168, 0 },
        { "shieldmod2max", 2, 0, 172, 0 },
        { "shieldmod3code", 19, 0, 176, &sgtDataTables.pPropertiesLinker },
        { "shieldmod3param", 25, 0, 180, (void*)DATATBLS_ItemParamLinker },
        { "shieldmod3min", 2, 0, 184, 0 },
        { "shieldmod3max", 2, 0, 188, 0 },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    gGemDataTables.pGemsTxt = (D2GemsTxt*)DATATBLS_CompileTxt(hArchive, "gems", pTbl, &gGemDataTables.nGemsTxtRecordCount, 192);

    char szReference[4];
    void* pUnicode = 0;
    for (int i = 0; i < gGemDataTables.nGemsTxtRecordCount; ++i)
    {
        szReference[0] = (gGemDataTables.pGemsTxt[i].szItemCode[0] == ' ') ? 0 : gGemDataTables.pGemsTxt[i].szItemCode[0];
        szReference[1] = (gGemDataTables.pGemsTxt[i].szItemCode[1] == ' ') ? 0 : gGemDataTables.pGemsTxt[i].szItemCode[1];
        szReference[2] = (gGemDataTables.pGemsTxt[i].szItemCode[2] == ' ') ? 0 : gGemDataTables.pGemsTxt[i].szItemCode[2];
        szReference[3] = 0;

        gGemDataTables.pGemsTxt[i].wStringId = STRTABLE_FindString(szReference, &pUnicode);
    }

    for (int i = 0; i < gGemDataTables.nGemsTxtRecordCount; ++i)
    {
        gItemDataTables.pItemsTxt[i].dwGemOffset = -1;
        int nItemCode = gGemDataTables.pGemsTxt[i].dwItemCode;
        if (nItemCode >= 0)
        {
            gItemDataTables.pItemsTxt[nItemCode].dwGemOffset = i;
        }
    }
}

// 0x006372A0
void __fastcall DATATBLS_UnloadGemsTxt()
{
    DATATBLS_UnloadBin(gGemDataTables.pGemsTxt);
}

// 0x006372B0
D2GemDataTbl* __fastcall DATATBLS_GetGemDataTables()
{
    return &gGemDataTables;
}

// 0x006372C0
D2GemsTxt* __stdcall DATATBLS_GetGemsTxtRecord(int nIndex)
{
    if (nIndex >= gGemDataTables.nGemsTxtRecordCount || nIndex == -1)
    {
        return 0;
    }
    else
    {
        ITEM_ASSERT(gGemDataTables.pGemsTxt, 1379);
        ITEM_ASSERT(&gGemDataTables.pGemsTxt[nIndex], 1379 + 1);
        return &gGemDataTables.pGemsTxt[nIndex];
    }
}

// 0x00637320
void __fastcall DATATBLS_LoadBooksTxt(void* hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { "name", 22, 0, 0, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "scrollspellcode", 9, 0, 24, 0 },
        { "bookspellcode", 9, 0, 28, 0 },
        { "pSpell", 2, 0, 4, 0 },
        { "scrollskill", 19, 0, 8, &sgtDataTables.pSkillsLinker },
        { "bookskill", 19, 0, 12, &sgtDataTables.pSkillsLinker },
        { "spellicon", 4, 0, 2, 0 },
        { "basecost", 2, 0, 16, 0 },
        { "costpercharge", 2, 0, 20, 0 },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    gBookDataTables.pBooksTxt = (D2BooksTxt*)DATATBLS_CompileTxt(hArchive, "books", pTbl, &gBookDataTables.nBooksTxtRecordCount, 32);
}

// 0x00637490
void __fastcall DATATBLS_UnloadBooksTxt()
{
    DATATBLS_UnloadBin(gBookDataTables.pBooksTxt);
}

// 0x006374A0
D2BookDataTbl* __fastcall DATATBLS_GetBookDataTables()
{
    return &gBookDataTables;
}

// 0x006374B0
D2BooksTxt* __stdcall DATATBLS_GetBooksTxtRecord(int nIndex)
{
    if (nIndex >= gBookDataTables.nBooksTxtRecordCount || nIndex == -1)
    {
        return 0;
    }
    else
    {
        ITEM_ASSERT(gBookDataTables.pBooksTxt, 1436);
        ITEM_ASSERT(&gBookDataTables.pBooksTxt[nIndex], 1436 + 1);
        return &gBookDataTables.pBooksTxt[nIndex];
    }
}

// 0x00637500
void __fastcall DATATBLS_LoadLowQualityItemsTxt(void* hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { "Name", 1, 31, 0, 0 },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    gLowQualityItemDataTables.pLowQualityItemsTxt = (D2LowQualityItemsTxt*)DATATBLS_CompileTxt(hArchive, "lowqualityitems", pTbl, &gLowQualityItemDataTables.nLowQualityItemsTxtRecordCount, 34);

    void* pUnicode = 0;
    for (int i = 0; i < gLowQualityItemDataTables.nLowQualityItemsTxtRecordCount; ++i)
    {
        gLowQualityItemDataTables.pLowQualityItemsTxt[i].wTblId = STRTABLE_FindString(gLowQualityItemDataTables.pLowQualityItemsTxt[i].szName, &pUnicode);
    }
}

// 0x006375A0
void __fastcall DATATBLS_UnloadLowQualityItemsTxt()
{
    DATATBLS_UnloadBin(gLowQualityItemDataTables.pLowQualityItemsTxt);
}

// 0x006375B0
D2LowQualityItemDataTbl* __fastcall DATATBLS_GetLowQualityItemDataTables()
{
    return &gLowQualityItemDataTables;
}

// 0x006375C0
D2LowQualityItemsTxt* __stdcall DATATBLS_GetLowQualityItemsTxtRecord(int nIndex)
{
    if (nIndex >= gLowQualityItemDataTables.nLowQualityItemsTxtRecordCount || nIndex == -1)
    {
        return 0;
    }
    else
    {
        ITEM_ASSERT(gLowQualityItemDataTables.pLowQualityItemsTxt, 1488);
        ITEM_ASSERT(&gLowQualityItemDataTables.pLowQualityItemsTxt[nIndex], 1488 + 1);
        return &gLowQualityItemDataTables.pLowQualityItemsTxt[nIndex];
    }
}

// 0x00637620
void __fastcall DATATBLS_LoadItemRatioTxt(void* hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { "Version", 3, 0, 64, 0 },
        { "Uber", 4, 0, 66, 0 },
        { "Class Specific", 4, 0, 67, 0 },
        { "Unique", 2, 0, 0, 0 },
        { "UniqueDivisor", 2, 0, 4, 0 },
        { "UniqueMin", 2, 0, 8, 0 },
        { "Rare", 2, 0, 12, 0 },
        { "RareDivisor", 2, 0, 16, 0 },
        { "RareMin", 2, 0, 20, 0 },
        { "Set", 2, 0, 24, 0 },
        { "SetDivisor", 2, 0, 28, 0 },
        { "SetMin", 2, 0, 32, 0 },
        { "Magic", 2, 0, 36, 0 },
        { "MagicDivisor", 2, 0, 40, 0 },
        { "MagicMin", 2, 0, 44, 0 },
        { "HiQuality", 2, 0, 48, 0 },
        { "HiQualityDivisor", 2, 0, 52, 0 },
        { "Normal", 2, 0, 56, 0 },
        { "NormalDivisor", 2, 0, 60, 0 },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    gItemRatioDataTables.pItemRatioTxt = (D2ItemRatioTxt*)DATATBLS_CompileTxt(hArchive, "itemratio", pTbl, &gItemRatioDataTables.nItemRatioTxtRecordCount, 68);
}

// 0x006378F0
void __fastcall DATATBLS_UnloadItemRatioTxt()
{
    DATATBLS_UnloadBin(gItemRatioDataTables.pItemRatioTxt);
}

// 0x00637900
D2ItemRatioDataTbl* __fastcall DATATBLS_GetItemRatioDataTables()
{
    return &gItemRatioDataTables;
}

// 0x00637910
D2ItemRatioTxt* __stdcall DATATBLS_GetItemRatioTxtRecord(int nItemId, unsigned char nDifficulty, unsigned short wVersion)
{
    int nId = -1;
    int nLastVersion = -1;

    const int nClass = ITEMS_IsClassValidByItemId(nItemId);
    const int nQuest = ITEMS_GetQuestFromItemId(nItemId);

    D2_ASSERT(wVersion == 0 || wVersion == 100, 1565);

    for (int i = 0; i < gItemRatioDataTables.nItemRatioTxtRecordCount; ++i)
    {
        if (nClass == gItemRatioDataTables.pItemRatioTxt[i].nClassSpecific
            && nQuest == gItemRatioDataTables.pItemRatioTxt[i].nUber
            && gItemRatioDataTables.pItemRatioTxt[i].wVersion <= wVersion
            && gItemRatioDataTables.pItemRatioTxt[i].wVersion >= nLastVersion)
        {
            nLastVersion = gItemRatioDataTables.pItemRatioTxt[i].wVersion;
            nId = i;
        }
    }

    if (nId < 0)
    {
        return 0;
    }

    return &gItemRatioDataTables.pItemRatioTxt[nId];
}

// 0x006379D0
int __cdecl DATATBLS_CompareItemStatCostDescs(const void* pRecord1, const void* pRecord2)
{
    D2ItemStatCostDescStrc* pElem1 = (D2ItemStatCostDescStrc*)pRecord1;
    D2ItemStatCostDescStrc* pElem2 = (D2ItemStatCostDescStrc*)pRecord2;

    if (pElem1->nDescPriority < pElem2->nDescPriority)
    {
        return -1;
    }

    return pElem1->nDescPriority != pElem2->nDescPriority;
}

#define STATFLAG_SET(pFlags, nBit) ((pFlags)[(nBit) >> 3] |= (unsigned char)gdwBitMasks[(nBit) & 7])

// 0x00637A00
void __fastcall DATATBLS_LoadItemStatCostTxt(void* hArchive)
{
    D2ItemStatCostDescStrc pStatsWithDescFunc[511];
    D2BinFieldStrc pTbl[] =
    {
        { "stat", 17, 0, 0, &sgtDataTables.pItemStatCostLinker },
        { "send bits", 4, 0, 8, 0 },
        { "send param bits", 4, 0, 9, 0 },
        { "divide", 2, 0, 12, 0 },
        { "multiply", 2, 0, 16, 0 },
        { "add", 2, 0, 20, 0 },
        { "valshift", 4, 0, 24, 0 },
        { "minaccr", 2, 0, 44, 0 },
        { "save bits", 4, 0, 25, 0 },
        { "save add", 2, 0, 28, 0 },
        { "save param bits", 2, 0, 36, 0 },
        { "1.09-save bits", 4, 0, 26, 0 },
        { "1.09-save add", 2, 0, 32, 0 },
        { "encode", 4, 0, 48, 0 },
        { "send other", 26, 0, 4, 0 },
        { "signed", 26, 1, 4, 0 },
        { "updateanimrate", 26, 9, 4, 0 },
        { "fmin", 26, 10, 4, 0 },
        { "damagerelated", 26, 2, 4, 0 },
        { "itemspecific", 26, 3, 4, 0 },
        { "direct", 26, 4, 4, 0 },
        { "fcallback", 26, 11, 4, 0 },
        { "saved", 26, 12, 4, 0 },
        { "csvsigned", 26, 13, 4, 0 },
        { "csvbits", 4, 0, 10, 0 },
        { "csvparam", 4, 0, 11, 0 },
        { "maxstat", 20, 0, 50, &sgtDataTables.pItemStatCostLinker },
        { "itemevent1", 20, 0, 72, &sgtDataTables.pEventsLinker },
        { "itemeventfunc1", 3, 0, 76, 0 },
        { "itemevent2", 20, 0, 74, &sgtDataTables.pEventsLinker },
        { "itemeventfunc2", 3, 0, 78, 0 },
        { "descpriority", 3, 0, 52, 0 },
        { "descfunc", 4, 0, 54, 0 },
        { "descval", 4, 0, 55, 0 },
        { "descstrpos", 22, 0, 56, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "descstrneg", 22, 0, 58, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "descstr2", 22, 0, 60, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dgrp", 3, 0, 62, 0 },
        { "dgrpfunc", 4, 0, 64, 0 },
        { "dgrpval", 4, 0, 65, 0 },
        { "dgrpstrpos", 22, 0, 66, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dgrpstrneg", 22, 0, 68, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dgrpstr2", 22, 0, 70, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "keepzero", 4, 0, 80, 0 },
        { "op", 4, 0, 84, 0 },
        { "op base", 20, 0, 86, &sgtDataTables.pItemStatCostLinker },
        { "op param", 4, 0, 85, 0 },
        { "op stat1", 20, 0, 88, &sgtDataTables.pItemStatCostLinker },
        { "op stat2", 20, 0, 90, &sgtDataTables.pItemStatCostLinker },
        { "op stat3", 20, 0, 92, &sgtDataTables.pItemStatCostLinker },
        { "stuff", 2, 0, 320, 0 },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    sgtDataTables.pItemStatCostLinker = FOG_AllocLinker(".\\DATATBLS\\ItemTbls.cpp", 1716);
    sgtDataTables.pItemStatCostTxt = (D2ItemStatCostTxt*)DATATBLS_CompileTxt(hArchive, "itemstatcost", pTbl, &sgtDataTables.nItemStatCostTxtRecordCount, sizeof(D2ItemStatCostTxt));

    ITEM_ASSERT(sgtDataTables.nItemStatCostTxtRecordCount <= 511, 1718);

    sgtDataTables.nStuff = sgtDataTables.pItemStatCostTxt->nStuff;
    if (sgtDataTables.nStuff <= 0 || sgtDataTables.nStuff > 8)
    {
        sgtDataTables.nStuff = 6;
    }
    sgtDataTables.nShiftedStuff = (1 << sgtDataTables.nStuff) - 1;

    D2ItemStatCostTxt* pTxt = sgtDataTables.pItemStatCostTxt;
    for (int i = 0; i < sgtDataTables.nItemStatCostTxtRecordCount; ++i)
    {
        for (int j = 0; j < 64; ++j)
        {
            pTxt[i].wStatsAffected[j] = 0xFFFF;
        }
    }

    D2ItemStatCostTxt* pItemStatCostTxt = sgtDataTables.pItemStatCostTxt;
    for (int i = 0; i < sgtDataTables.nItemStatCostTxtRecordCount; ++i)
    {
        if (pItemStatCostTxt->nOp > 0 && pItemStatCostTxt->nOp < 14)
        {
            if (pItemStatCostTxt->wOpBase < sgtDataTables.nItemStatCostTxtRecordCount)
            {
                D2ItemStatCostTxt* pOpBase = &sgtDataTables.pItemStatCostTxt[pItemStatCostTxt->wOpBase];
                int j = 0;
                pOpBase->bIsBaseOfOtherStatOp = 1;
                for (j = 0; j < 64; ++j)
                {
                    if (pOpBase->wStatsAffected[j] >= sgtDataTables.nItemStatCostTxtRecordCount)
                    {
                        break;
                    }
                }

                if (j < 64)
                {
                    pOpBase->wStatsAffected[j] = i;
                }

                if (pItemStatCostTxt->nOp == 4 || pItemStatCostTxt->nOp == 5)
                {
                    pItemStatCostTxt->bHasOpApplyingToItem = 1;
                }
            }

            for (int k = 0; k < 3; ++k)
            {
                int nStatId = pItemStatCostTxt->wOpStat[k];
                if (nStatId >= sgtDataTables.nItemStatCostTxtRecordCount)
                {
                    break;
                }

                pItemStatCostTxt->bIsBaseOfOtherStatOp = 1;

                int j = 0;
                for (j = 0; j < 16; ++j)
                {
                    if (!sgtDataTables.pItemStatCostTxt[nStatId].pOpStatData[j].nOp)
                    {
                        break;
                    }
                }

                if (j < 16)
                {
                    sgtDataTables.pItemStatCostTxt[nStatId].pOpStatData[j].nStat = i;
                    sgtDataTables.pItemStatCostTxt[nStatId].pOpStatData[j].nOp = pItemStatCostTxt->nOp;
                    sgtDataTables.pItemStatCostTxt[nStatId].pOpStatData[j].nOpBase = pItemStatCostTxt->wOpBase;
                    sgtDataTables.pItemStatCostTxt[nStatId].pOpStatData[j].nOpParam = pItemStatCostTxt->nOpParam;
                    sgtDataTables.pItemStatCostTxt[nStatId].bHasOpStatData = 1;

                    if (i == 7 || nStatId == 7)
                    {
                        STATFLAG_SET(sgtDataTables.pItemStatCostTxt[i].nItemStatFlags, 6);
                        STATFLAG_SET(sgtDataTables.pItemStatCostTxt[i].nItemStatFlags, 5);
                    }
                    else if (i == 9 || nStatId == 9)
                    {
                        STATFLAG_SET(sgtDataTables.pItemStatCostTxt[i].nItemStatFlags, 7);
                        STATFLAG_SET(sgtDataTables.pItemStatCostTxt[i].nItemStatFlags, 5);
                    }
                    else if (i == 11 || nStatId == 11)
                    {
                        STATFLAG_SET(sgtDataTables.pItemStatCostTxt[i].nItemStatFlags, 8);
                        STATFLAG_SET(sgtDataTables.pItemStatCostTxt[i].nItemStatFlags, 5);
                    }
                }
            }

            ++pItemStatCostTxt;
        }
        else
        {
            pItemStatCostTxt->nOp = 0;
            ++pItemStatCostTxt;
        }
    }

    sgtDataTables.nStatsWithDescFunc = 0;
    for (int i = 0; i < sgtDataTables.nItemStatCostTxtRecordCount; ++i)
    {
        if (sgtDataTables.pItemStatCostTxt[i].nDescFunc)
        {
            pStatsWithDescFunc[sgtDataTables.nStatsWithDescFunc].wStatId = i;
            pStatsWithDescFunc[sgtDataTables.nStatsWithDescFunc].nDescPriority = sgtDataTables.pItemStatCostTxt[i].nDescPriority;
            ++sgtDataTables.nStatsWithDescFunc;
        }
    }

    qsort(pStatsWithDescFunc, sgtDataTables.nStatsWithDescFunc, sizeof(D2ItemStatCostDescStrc), DATATBLS_CompareItemStatCostDescs);

    sgtDataTables.pStatsWithDescFunc = (short*)FOG_AllocPool(0, sizeof(short) * sgtDataTables.nStatsWithDescFunc, ".\\DATATBLS\\ItemTbls.cpp", 1864, 0);
    for (int i = 0; i < sgtDataTables.nStatsWithDescFunc; ++i)
    {
        sgtDataTables.pStatsWithDescFunc[i] = pStatsWithDescFunc[i].wStatId;
    }
}

// 0x006385D0
void __fastcall DATATBLS_UnloadItemStatCostTxt()
{
    if (sgtDataTables.pItemStatCostTxt)
    {
        DATATBLS_UnloadBin(sgtDataTables.pItemStatCostTxt);
    }
    sgtDataTables.pItemStatCostTxt = 0;

    if (sgtDataTables.pItemStatCostLinker)
    {
        FOG_FreeLinker(sgtDataTables.pItemStatCostLinker);
    }
    sgtDataTables.pItemStatCostLinker = 0;
    sgtDataTables.nItemStatCostTxtRecordCount = 0;

    if (sgtDataTables.pStatsWithDescFunc)
    {
        FOG_FreePool(0, sgtDataTables.pStatsWithDescFunc, ".\\DATATBLS\\ItemTbls.cpp", 1891, 0);
    }
    sgtDataTables.nStatsWithDescFunc = 0;
}

// 0x00638630
void __fastcall DATATBLS_LoadPropertiesTxt(void* hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { gszTxtField_code, 17, 0, 0, &sgtDataTables.pPropertiesLinker },
        { "set1", 4, 0, 2, 0 },
        { "val1", 3, 0, 10, 0 },
        { "func1", 4, 0, 24, 0 },
        { "stat1", 20, 0, 32, &sgtDataTables.pItemStatCostLinker },
        { "set2", 4, 0, 3, 0 },
        { "val2", 3, 0, 12, 0 },
        { "func2", 4, 0, 25, 0 },
        { "stat2", 20, 0, 34, &sgtDataTables.pItemStatCostLinker },
        { "set3", 4, 0, 4, 0 },
        { "val3", 3, 0, 14, 0 },
        { "func3", 4, 0, 26, 0 },
        { "stat3", 20, 0, 36, &sgtDataTables.pItemStatCostLinker },
        { "set4", 4, 0, 5, 0 },
        { "val4", 3, 0, 16, 0 },
        { "func4", 4, 0, 27, 0 },
        { "stat4", 20, 0, 38, &sgtDataTables.pItemStatCostLinker },
        { "set5", 4, 0, 6, 0 },
        { "val5", 3, 0, 18, 0 },
        { "func5", 4, 0, 28, 0 },
        { "stat5", 20, 0, 40, &sgtDataTables.pItemStatCostLinker },
        { "set6", 4, 0, 7, 0 },
        { "val6", 3, 0, 20, 0 },
        { "func6", 4, 0, 29, 0 },
        { "stat6", 20, 0, 42, &sgtDataTables.pItemStatCostLinker },
        { "set7", 4, 0, 8, 0 },
        { "val7", 3, 0, 22, 0 },
        { "func7", 4, 0, 30, 0 },
        { "stat7", 20, 0, 44, &sgtDataTables.pItemStatCostLinker },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    sgtDataTables.pPropertiesLinker = FOG_AllocLinker(".\\DATATBLS\\ItemTbls.cpp", 1942);
    sgtDataTables.pPropertiesTxt = (D2PropertiesTxt*)DATATBLS_CompileTxt(hArchive, "properties", pTbl, &sgtDataTables.nPropertiesTxtRecordCount, 46);
}

// 0x00638AA0
void __fastcall DATATBLS_UnloadPropertiesTxt()
{
    DATATBLS_UnloadBin(sgtDataTables.pPropertiesTxt);
    FOG_FreeLinker(sgtDataTables.pPropertiesLinker);
}

// 0x00638AC0
int __cdecl DATATBLS_CompareGambleTxtRecords(const void* pRecord1, const void* pRecord2)
{
    unsigned int nLevel1 = ((const D2GambleTxt*)pRecord1)->nLevel;
    unsigned int nLevel2 = ((const D2GambleTxt*)pRecord2)->nLevel;

    if (nLevel1 > nLevel2)
    {
        return 1;
    }

    if (nLevel1 < nLevel2)
    {
        return -1;
    }

    return 0;
}

// 0x00638AE0
void __fastcall DATATBLS_LoadGambleTxt(void* hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { gszTxtField_code, 9, 0, 0, 0 },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    D2GambleTxt* pGambleTxt = (D2GambleTxt*)DATATBLS_CompileTxt(hArchive, "gamble", pTbl, &gGambleDataTables.nGambleTxtRecordCount, sizeof(D2GambleTxt));

    if (gGambleDataTables.nGambleTxtRecordCount)
    {
        gGambleDataTables.pGambleSelection = (int*)FOG_AllocPool(0, sizeof(unsigned int) * gGambleDataTables.nGambleTxtRecordCount, ".\\DATATBLS\\ItemTbls.cpp", 0x7DB, 0);
        for (int i = 0; i < gGambleDataTables.nGambleTxtRecordCount; ++i)
        {
            const unsigned int dwItemCode = pGambleTxt[i].dwItemCode;
            const int nItemId = FOG_GetLinkIndexByCode(sgtDataTables.pItemsLinker, dwItemCode, 0);
            D2ItemsTxt* pItemsTxtRecord;
            D2_ASSERT(nItemId >= 0 && (pItemsTxtRecord = &gItemDataTables.pItemsTxt[nItemId]) != 0, 0x7E0);
            pGambleTxt[i].nLevel = pItemsTxtRecord->nLevel;
            pGambleTxt[i].nItemId = nItemId;
        }
        qsort(pGambleTxt, gGambleDataTables.nGambleTxtRecordCount, sizeof(D2GambleTxt), DATATBLS_CompareGambleTxtRecords);
    }
    else
    {
        gGambleDataTables.pGambleSelection = 0;
    }

    for (int i = 0; i < gGambleDataTables.nGambleTxtRecordCount; ++i)
    {
        gGambleDataTables.pGambleSelection[i] = pGambleTxt[i].nItemId;
    }

    gGambleDataTables.pGambleChooseLimit[0] = 2;

    for (int i = 1; i < 100; ++i)
    {
        gGambleDataTables.pGambleChooseLimit[i] = gGambleDataTables.nGambleTxtRecordCount;

        for (int nCounter = 0; nCounter < gGambleDataTables.nGambleTxtRecordCount; ++nCounter)
        {
            if (i < pGambleTxt[nCounter].nLevel)
            {
                gGambleDataTables.pGambleChooseLimit[i] = nCounter;
                break;
            }
        }
    }

    DATATBLS_UnloadBin(pGambleTxt);
}

// 0x00638C80
void __fastcall DATATBLS_UnloadGambleTxt()
{
    if (gGambleDataTables.pGambleSelection)
    {
        FOG_FreePool(0, gGambleDataTables.pGambleSelection, ".\\DATATBLS\\ItemTbls.cpp", 2061, 0);
        gGambleDataTables.pGambleSelection = 0;
        gGambleDataTables.nGambleTxtRecordCount = 0;
    }
}

// 0x00638CC0
D2GambleDataTbl* __fastcall DATATBLS_GetGambleDataTables()
{
    return &gGambleDataTables;
}

void __stdcall FOG_AddLinkCode(D2TxtLinkStrc* pLink, int nCode);                                                  // 0x006BD230


// 0x00638CD0
int __fastcall DATATBLS_CheckItemTypesEquivalenceNested(int nItemType1, int nItemType2)
{
    if (nItemType2 <= 0)
        return 1;
    if (nItemType1 <= 0 || nItemType1 >= sgtDataTables.nItemTypesTxtRecordCount)
        return 0;
    int nParentItemTypes[128];
    nParentItemTypes[0] = nItemType1;
    int nIndex = 1;
    do
    {
        int nItemType = nParentItemTypes[--nIndex];
        if (nItemType2 == nItemType)
            return 1;
        if (nItemType >= sgtDataTables.nItemTypesTxtRecordCount)
            return 0;
        if (nIndex > 124)
            return 0;
        D2ItemTypesTxt* pItemTypesTxtRecord = &sgtDataTables.pItemTypesTxt[nItemType];
        if (pItemTypesTxtRecord->nEquiv1 > 0)
        {
            nParentItemTypes[nIndex++] = pItemTypesTxtRecord->nEquiv1;
            if (pItemTypesTxtRecord->nEquiv2)
                nParentItemTypes[nIndex++] = pItemTypesTxtRecord->nEquiv2;
        }
    }
    while (nIndex);
    return 0;
}

// 0x00638D80
void __fastcall DATATBLS_LoadItemTypesTxt(void* hArchive)
{
    unsigned int* pItemTypesNest = 0;

    D2BinFieldStrc pTbl[] =
    {
        { "code", TXTFIELD_ASCIITOCODE, 0, 0, &sgtDataTables.pItemTypesLinker },
        { "equiv1", TXTFIELD_CODETOWORD, 0, 4, &sgtDataTables.pItemTypesLinker },
        { "equiv2", TXTFIELD_CODETOWORD, 0, 6, &sgtDataTables.pItemTypesLinker },
        { "repair", TXTFIELD_BYTE, 0, 8, 0 },
        { "body", TXTFIELD_BYTE, 0, 9, 0 },
        { "bodyloc1", TXTFIELD_CODETOBYTE, 0, 10, &sgtDataTables.pBodyLocsLinker },
        { "bodyloc2", TXTFIELD_CODETOBYTE, 0, 11, &sgtDataTables.pBodyLocsLinker },
        { "shoots", TXTFIELD_CODETOWORD, 0, 12, &sgtDataTables.pItemTypesLinker },
        { "quiver", TXTFIELD_CODETOWORD, 0, 14, &sgtDataTables.pItemTypesLinker },
        { "throwable", TXTFIELD_BYTE, 0, 16, 0 },
        { "reload", TXTFIELD_BYTE, 0, 17, 0 },
        { "reequip", TXTFIELD_BYTE, 0, 18, 0 },
        { "autostack", TXTFIELD_BYTE, 0, 19, 0 },
        { "magic", TXTFIELD_BYTE, 0, 20, 0 },
        { "rare", TXTFIELD_BYTE, 0, 21, 0 },
        { "normal", TXTFIELD_BYTE, 0, 22, 0 },
        { "charm", TXTFIELD_BYTE, 0, 23, 0 },
        { "gem", TXTFIELD_BYTE, 0, 24, 0 },
        { "beltable", TXTFIELD_BYTE, 0, 25, 0 },
        { "maxsock1", TXTFIELD_BYTE, 0, 26, 0 },
        { "maxsock25", TXTFIELD_BYTE, 0, 27, 0 },
        { "maxsock40", TXTFIELD_BYTE, 0, 28, 0 },
        { "treasureclass", TXTFIELD_BYTE, 0, 29, 0 },
        { "rarity", TXTFIELD_BYTE, 0, 30, 0 },
        { "staffmods", TXTFIELD_CODETOBYTE, 0, 31, &sgtDataTables.pPlayerClassLinker },
        { "costformula", TXTFIELD_BYTE, 0, 32, 0 },
        { "class", TXTFIELD_CODETOBYTE, 0, 33, &sgtDataTables.pPlayerClassLinker },
        { "storepage", TXTFIELD_CODETOBYTE, 0, 34, &sgtDataTables.pStorePageLinker },
        { "varinvgfx", TXTFIELD_BYTE, 0, 35, 0 },
        { "invgfx1", TXTFIELD_ASCII, 31, 36, 0 },
        { "invgfx2", TXTFIELD_ASCII, 31, 68, 0 },
        { "invgfx3", TXTFIELD_ASCII, 31, 100, 0 },
        { "invgfx4", TXTFIELD_ASCII, 31, 132, 0 },
        { "invgfx5", TXTFIELD_ASCII, 31, 164, 0 },
        { "invgfx6", TXTFIELD_ASCII, 31, 196, 0 },
        { "end", TXTFIELD_NONE, 0, 0, 0 },
    };

    sgtDataTables.pItemTypesLinker = FOG_AllocLinker(".\\DATATBLS\\ItemTbls.cpp", 0x884);
    sgtDataTables.pItemTypesTxt = (D2ItemTypesTxt*)DATATBLS_CompileTxt(hArchive, "itemtypes", pTbl, &sgtDataTables.nItemTypesTxtRecordCount, sizeof(D2ItemTypesTxt));

    if (!gbCompileTxt && DATATBLS_LoadFromBin)
    {
        for (int i = 0; i < sgtDataTables.nItemTypesTxtRecordCount; ++i)
        {
            FOG_AddLinkCode(sgtDataTables.pItemTypesLinker, *(int*)&sgtDataTables.pItemTypesTxt[i].szCode[0]);
        }
    }

    sgtDataTables.nItemTypesIndex = (sgtDataTables.nItemTypesTxtRecordCount + 31) / 32;
    const int nCount = sgtDataTables.nItemTypesTxtRecordCount * sgtDataTables.nItemTypesIndex;
    sgtDataTables.pItemTypesEquivalenceLUTs = (unsigned int*)FOG_AllocPool(0, sizeof(unsigned int) * nCount, ".\\DATATBLS\\ItemTbls.cpp", 0x893, 0);
    memset(sgtDataTables.pItemTypesEquivalenceLUTs, 0, sizeof(unsigned int) * nCount);

    for (int i = 0; i < sgtDataTables.nItemTypesTxtRecordCount; ++i)
    {
        pItemTypesNest = &sgtDataTables.pItemTypesEquivalenceLUTs[sgtDataTables.nItemTypesIndex * i];

        for (int j = 0; j < sgtDataTables.nItemTypesTxtRecordCount; ++j)
        {
            if (DATATBLS_CheckItemTypesEquivalenceNested(i, j))
            {
                pItemTypesNest[j >> 5] |= gdwBitMasks[j & 31];
            }
        }
    }
}

// 0x006393E0
void __fastcall DATATBLS_UnloadItemTypesTxt()
{
    FOG_FreePool(0, sgtDataTables.pItemTypesEquivalenceLUTs, ".\\DATATBLS\\ItemTbls.cpp", 2215, 0);
    DATATBLS_UnloadBin(sgtDataTables.pItemTypesTxt);
    FOG_FreeLinker(sgtDataTables.pItemTypesLinker);
}

// 0x00639420
static int __stdcall DATATBLS_DoesExcelFileExist(HD2ARCHIVE hArchive, const char* szFileName, const char* szExtension)
{
    char szPath[260];
    HSFILE hFile;

    wsprintfA(szPath, "%s\\%s%s", "DATA\\GLOBAL\\EXCEL", szFileName, szExtension);
    if (!ARCHIVE_OpenFile(hArchive, szPath, &hFile, 1))
    {
        return 0;
    }

    ARCHIVE_CloseFile(hArchive, hFile);
    return 1;
}

// 0x006394A0
void __fastcall DATATBLS_LoadRunesTxt(HD2ARCHIVE hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { "name", TXTFIELD_ASCII, 63, 0, NULL },
        { "rune name", TXTFIELD_ASCII, 63, 0x40, NULL },
        { "complete", TXTFIELD_BYTE, 0, 0x80, NULL },
        { "server", TXTFIELD_BYTE, 0, 0x81, NULL },
        { "itype1", TXTFIELD_CODETOWORD, 0, 0x86, &sgtDataTables.pItemTypesLinker },
        { "itype2", TXTFIELD_CODETOWORD, 0, 0x88, &sgtDataTables.pItemTypesLinker },
        { "itype3", TXTFIELD_CODETOWORD, 0, 0x8a, &sgtDataTables.pItemTypesLinker },
        { "itype4", TXTFIELD_CODETOWORD, 0, 0x8c, &sgtDataTables.pItemTypesLinker },
        { "itype5", TXTFIELD_CODETOWORD, 0, 0x8e, &sgtDataTables.pItemTypesLinker },
        { "itype6", TXTFIELD_CODETOWORD, 0, 0x90, &sgtDataTables.pItemTypesLinker },
        { "etype1", TXTFIELD_CODETOWORD, 0, 0x92, &sgtDataTables.pItemTypesLinker },
        { "etype2", TXTFIELD_CODETOWORD, 0, 0x94, &sgtDataTables.pItemTypesLinker },
        { "etype3", TXTFIELD_CODETOWORD, 0, 0x96, &sgtDataTables.pItemTypesLinker },
        { "rune1", TXTFIELD_UNKNOWN3, 0, 0x98, &sgtDataTables.pItemsLinker },
        { "rune2", TXTFIELD_UNKNOWN3, 0, 0x9c, &sgtDataTables.pItemsLinker },
        { "rune3", TXTFIELD_UNKNOWN3, 0, 0xa0, &sgtDataTables.pItemsLinker },
        { "rune4", TXTFIELD_UNKNOWN3, 0, 0xa4, &sgtDataTables.pItemsLinker },
        { "rune5", TXTFIELD_UNKNOWN3, 0, 0xa8, &sgtDataTables.pItemsLinker },
        { "rune6", TXTFIELD_UNKNOWN3, 0, 0xac, &sgtDataTables.pItemsLinker },
        { "t1code1", TXTFIELD_NAMETODWORD, 0, 0xb0, &sgtDataTables.pPropertiesLinker },
        { "t1param1", TXTFIELD_CALCTODWORD, 0, 0xb4, DATATBLS_ItemParamLinker },
        { "t1min1", TXTFIELD_DWORD, 0, 0xb8, NULL },
        { "t1max1", TXTFIELD_DWORD, 0, 0xbc, NULL },
        { "t1code2", TXTFIELD_NAMETODWORD, 0, 0xc0, &sgtDataTables.pPropertiesLinker },
        { "t1param2", TXTFIELD_CALCTODWORD, 0, 0xc4, DATATBLS_ItemParamLinker },
        { "t1min2", TXTFIELD_DWORD, 0, 0xc8, NULL },
        { "t1max2", TXTFIELD_DWORD, 0, 0xcc, NULL },
        { "t1code3", TXTFIELD_NAMETODWORD, 0, 0xd0, &sgtDataTables.pPropertiesLinker },
        { "t1param3", TXTFIELD_CALCTODWORD, 0, 0xd4, DATATBLS_ItemParamLinker },
        { "t1min3", TXTFIELD_DWORD, 0, 0xd8, NULL },
        { "t1max3", TXTFIELD_DWORD, 0, 0xdc, NULL },
        { "t1code4", TXTFIELD_NAMETODWORD, 0, 0xe0, &sgtDataTables.pPropertiesLinker },
        { "t1param4", TXTFIELD_CALCTODWORD, 0, 0xe4, DATATBLS_ItemParamLinker },
        { "t1min4", TXTFIELD_DWORD, 0, 0xe8, NULL },
        { "t1max4", TXTFIELD_DWORD, 0, 0xec, NULL },
        { "t1code5", TXTFIELD_NAMETODWORD, 0, 0xf0, &sgtDataTables.pPropertiesLinker },
        { "t1param5", TXTFIELD_CALCTODWORD, 0, 0xf4, DATATBLS_ItemParamLinker },
        { "t1min5", TXTFIELD_DWORD, 0, 0xf8, NULL },
        { "t1max5", TXTFIELD_DWORD, 0, 0xfc, NULL },
        { "t1code6", TXTFIELD_NAMETODWORD, 0, 0x100, &sgtDataTables.pPropertiesLinker },
        { "t1param6", TXTFIELD_CALCTODWORD, 0, 0x104, DATATBLS_ItemParamLinker },
        { "t1min6", TXTFIELD_DWORD, 0, 0x108, NULL },
        { "t1max6", TXTFIELD_DWORD, 0, 0x10c, NULL },
        { "t1code7", TXTFIELD_NAMETODWORD, 0, 0x110, &sgtDataTables.pPropertiesLinker },
        { "t1param7", TXTFIELD_CALCTODWORD, 0, 0x114, DATATBLS_ItemParamLinker },
        { "t1min7", TXTFIELD_DWORD, 0, 0x118, NULL },
        { "t1max7", TXTFIELD_DWORD, 0, 0x11c, NULL },
        { "end", TXTFIELD_NONE, 0, 0, NULL },
    };

    sgtDataTables.pRunesLinker = FOG_AllocLinker(".\\DATATBLS\\ItemTbls.cpp", 2303);

    D2_ASSERT(!DATATBLS_DoesExcelFileExist(hArchive, "runessrv", ".txt"), 2308);
    D2_ASSERT(!DATATBLS_DoesExcelFileExist(hArchive, "runessrv", ".bin"), 2312);
    D2_ASSERT(!DATATBLS_DoesExcelFileExist(hArchive, "runessrv", ".xls"), 2316);

    sgtRuneWordsTblDesc.pRunesTxt = (D2RunesTxt*)DATATBLS_CompileTxt(hArchive, "runes", pTbl, &sgtRuneWordsTblDesc.nRunesTxtRecordCount, sizeof(D2RunesTxt));

    const Unicode* pUnicode = NULL;
    int i = 0;
    if (i < sgtRuneWordsTblDesc.nRunesTxtRecordCount)
    {
        hArchive = NULL;
        do
        {
            ((D2RunesTxt*)((char*)sgtRuneWordsTblDesc.pRunesTxt + (int)hArchive))->wStringId = STRTABLE_FindString(((D2RunesTxt*)((char*)sgtRuneWordsTblDesc.pRunesTxt + (int)hArchive))->szName, &pUnicode);
            hArchive = (char*)hArchive + sizeof(D2RunesTxt);
            ++i;
        }
        while (i < sgtRuneWordsTblDesc.nRunesTxtRecordCount);
    }
}

// 0x00639C90
void __fastcall DATATBLS_UnloadRunesTxt()
{
    DATATBLS_UnloadBin(sgtRuneWordsTblDesc.pRunesTxt);
    FOG_FreeLinker(sgtDataTables.pRunesLinker);
}

// 0x00639CB0
D2RuneDataTbl* __fastcall DATATBLS_GetRuneDataTables()
{
    return &sgtRuneWordsTblDesc;
}

// 0x00639CC0
void __stdcall DATATBLS_AddOrChangeRunesTxtRecord(int nRecordId, D2RunesTxt* pRecord)
{
    D2RunesTxt* pRunesTxt = 0;
    D2RunesTxt* pTmp = 0;
    int nSize = 0;

    if (sgtRuneWordsTblDesc.nRunesTxtRecordCount <= nRecordId)
    {
        pRunesTxt = sgtRuneWordsTblDesc.pRunesTxt;
        nSize = sizeof(D2RunesTxt) * (nRecordId + 1);

        if (DATATBLS_LoadFromBin)
        {
            pRunesTxt = (D2RunesTxt*)((char*)sgtRuneWordsTblDesc.pRunesTxt - 4);
            nSize += 4;
        }

        pTmp = (D2RunesTxt*)FOG_ReallocPool(0, pRunesTxt, nSize, ".\\DATATBLS\\ItemTbls.cpp", 2395, 0);

        if (DATATBLS_LoadFromBin)
        {
            *(int*)pTmp = nRecordId + 1;
            pTmp = (D2RunesTxt*)((char*)pTmp + 4);
        }
        sgtRuneWordsTblDesc.pRunesTxt = pTmp;

        memset(&pTmp[sgtRuneWordsTblDesc.nRunesTxtRecordCount], 0, sizeof(D2RunesTxt) * (nRecordId - sgtRuneWordsTblDesc.nRunesTxtRecordCount));
        sgtRuneWordsTblDesc.nRunesTxtRecordCount = nRecordId + 1;
    }

    sgtRuneWordsTblDesc.pRunesTxt[nRecordId] = *pRecord;
}

// Included here and not with the other headers: its names ahead of the unit's code change 0x00633F40
// (docs/declaration-order.md).
#include "D2LanguageNames.h"
