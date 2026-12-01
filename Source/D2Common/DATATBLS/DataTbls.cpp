#include "D2Common.h"
#include "D2CommonInternal.h"

#include "D2Structs.h"

#include "D2Path.h"

#include "D2Txt.h"
#include "D2LevelTxt.h"

#include "D2Records.h"

#include "D2TxtItems.h"

#include "D2Skills.h"

#include "D2TxtTables.h"

#include "D2Unicode.h"
#include "D2DataTbls.h"
#include "D2ExperienceTxt.h"
#include "D2HellApi.h"

struct D2PoolSystemStrc;
struct D2SkillListStrc;

struct D2InventoryStrc;

struct D2PropertyStrc;

struct D2BinFieldStrc;

struct D2BinFileStrc;

struct D2ExperienceTxt;

struct D2ExperienceDataTbl;

struct D2StaticPathStrc;

struct D2SkillsTxt;

struct D2ObjectsTxt;

struct D2RunesTxt;

struct D2RuneDataTbl;

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize); // 0x00681EF0

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, D2_SIZE_T nSize); // 0x006829C0

extern "C" _iobuf* __cdecl fopen(const char* szFileName, const char* szMode); // 0x0068239A

extern "C" int __cdecl fclose(_iobuf* pFile); // 0x00681FDC

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char* szOut, const char* szFormat, ...); // 0x006CC468

unsigned short __stdcall STRTABLE_FindString(const char* szKey, const wchar_t** ppText); // 0x00524D30

void* __fastcall FOG_AllocPool(D2PoolSystemStrc* pMemPool, int nSize, const char* szFile, int nLine, int n0); // 0x0040B430

void* __fastcall FOG_ReallocPool(D2PoolSystemStrc* pMemPool, void* pMemory, int nSize, const char* szFile, int nLine, int n0); // 0x0040B4B0

extern "C" const char gszFileModeWb[]; // 0x006D69E0

extern const unsigned int gdwBitMasks[]; // 0x006CE268


struct D2CompCodeTxt
{
    unsigned int dwCode;
};


int __fastcall DATATBLS_MapSkillsTxtKeywordToNumber(char* szKey); // 0x00611930

int __fastcall DATATBLS_GetSkillsCalcParamCount(int nValue); // 0x006119E0

int __fastcall DATATBLS_SkillsCalcParamCallback(char* szText, int* pResult, int nType, int nKeywordNumber); // 0x006119F0

int __stdcall DATATBLS_CompileExpression(const char* szFormulaString, char* pOutBuffer, int nOutBufferSize, int (__fastcall* pfnKeywordToNumber)(char*), int (__fastcall* pfnGetParameterCount)(int), int (__fastcall* pfnLinkParse)(char*, int*, int, int)); // 0x006C1AE0


extern "C" int __stdcall FOG_GetLinkIndexByCode(D2TxtLinkStrc* pLink, unsigned int nCode, int bLogError); // 0x006BD130

extern "C" const char gszEmptyAssertText; // 0x006CC837

extern "C" const char* __cdecl FOG_GetReturnAddress(); // 0x00408090

extern "C" void __cdecl FOG_DisplayHalt(const char* szText, const char* szFile, int nLine); // 0x00408A60

extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern D2DataTablesStrc* sgptDataTables; // 0x00744304


extern D2ObjectsTxt* gpObjectsTxt; // 0x0096D470


void __stdcall D2Common_10884_COMPOSIT_unk(D2UnitStrc* pUnit, int nClassId, int nMode, int nUnitType, D2InventoryStrc* pInventory, char* szPath, int* pWeaponClassCode, int bAddPathPrefix, int bDetermine); // 0x0064F5B0


int __fastcall FOG_FreePool(D2PoolSystemStrc* pMemPool, void* pFree, const char* szFile, int nLine, int n0); // 0x0040B480

void* __fastcall DATATBLS_ReadExcelFile(void* hArchive, const char* szName, const char* szExtension, int* pSize, const char* szFile, int nLine); // 0x00612280

extern "C" const char gszBinExtension[]; // 0x006DCC68


extern "C" char* __cdecl strncpy(char*, const char*, D2_SIZE_T); // 0x00687330

extern "C" int __cdecl _snprintf(char*, D2_SIZE_T, const char*, ...); // 0x006831DB

extern "C" char* __cdecl sub_006883F8_Copy(char*, const char*); // 0x006883F8

const Unicode* __fastcall D2LANG_GetStringFromTblIndex(unsigned short nIndex); // 0x00524A30

char* __fastcall UNICODE_ToAscii(char* szDest, const Unicode* pSource, int nCount); // 0x00526F70

D2ItemsTxt* __stdcall DATATBLS_GetItemsTxtRecord(int nItemId); // 0x006335F0

extern "C" char* __cdecl strcpy(char* szDest, const char* szSource);

extern "C" char* __cdecl strcat(char* szDest, const char* szSource);

int __fastcall FOG_FreePool(D2PoolSystemStrc* pMemPool, void* pFree, const char* szFile, int nLine, int n0); // 0x0040B480

void __stdcall DATATBLS_WriteBinFile(char* szFileName, void* pWriteBuffer, unsigned int nBufferSize, int nRecordCount); // 0x006121F0

D2BinFileStrc* __stdcall FOG_CreateBinFile(void* pDataBuffer, int nBufferSize); // 0x006BD640

int __stdcall FOG_GetRecordCountFromBinFile(D2BinFileStrc* pBinFile); // 0x006BCDE0

void __stdcall FOG_ParseBinFields(D2BinFileStrc* pBinFile, D2BinFieldStrc* pBinField, void* pTxt, int nRecordCount, int nRecordSize); // 0x006BD780

extern "C" void __stdcall FOG_FreeBinFile(D2BinFileStrc* pBinFile); // 0x006BCDA0

extern "C" const char gszHitclassTxtName[]; // 0x006DCF50

// Every .txt table the game loads. sgptDataTables is how the rest of the game reaches it.
D2DataTablesStrc sgtDataTables; // 0x0096BC30

// Set while the tables are compiled from .txt; it follows the struct and is not a member of it.
int gbCompileTxt; // 0x0096C8B4

void __fastcall DATATBLS_LoadItemTypesTxt(void* hArchive); // 0x00638D80


void __fastcall DATATBLS_LoadSoundsTxt(void* hArchive); // 0x00659BB0

void __fastcall DATATBLS_LoadPetTypeTxt(void* hArchive); // 0x00618D90

void __fastcall DATATBLS_LoadOverlayTxt(void* hArchive); // 0x00664150

void __fastcall DATATBLS_LoadItemStatCostTxt(void* hArchive); // 0x00637A00

void __fastcall DATATBLS_LoadPropertiesTxt(void* hArchive); // 0x00638630

void __fastcall DATATBLS_LoadMissilesTxt(void* hArchive); // 0x00661B20

void __fastcall DATATBLS_LoadStatesTxt(void* hArchive); // 0x00618100

void __stdcall DATATBLS_LoadSkills_SkillDescTxt(void* hArchive); // 0x00613F80

void __stdcall DATATBLS_LoadCharStatsTxt(void* hArchive); // 0x00613260

void __fastcall DATATBLS_LoadArenaTxt(void* hArchive); // 0x006649B0

void __fastcall DATATBLS_LoadCharTemplateTxt(void* hArchive); // 0x00664B80

void __fastcall DATATBLS_LoadItemsTxt(void* hArchive); // 0x006315D0

void __fastcall DATATBLS_LoadMagicSuffix_Prefix_AutomagicTxt(void* hArchive); // 0x00633730

void __fastcall DATATBLS_LoadRareSuffix_PrefixTxt(void* hArchive); // 0x00633F40

void __fastcall DATATBLS_LoadUniqueItemsTxt(void* hArchive); // 0x006342B0

void __fastcall DATATBLS_LoadSets_SetItemsTxt(void* hArchive); // 0x00634DC0

void __fastcall DATATBLS_LoadGemsTxt(void* hArchive); // 0x00636B70

void __fastcall DATATBLS_LoadBooksTxt(void* hArchive); // 0x00637320

void __fastcall DATATBLS_LoadQualityItemsTxt(void* hArchive); // 0x00636770

void __fastcall DATATBLS_LoadLowQualityItemsTxt(void* hArchive); // 0x00637500

void __fastcall DATATBLS_LoadRunesTxt(void* hArchive); // 0x006394A0

void __fastcall DATATBLS_LoadItemRatioTxt(void* hArchive); // 0x00637620

void __fastcall DATATBLS_LoadGambleTxt(void* hArchive); // 0x00638AE0

void __fastcall DATATBLS_LoadPlrType_ModeTxt(void* hArchive); // 0x0065ADC0

void __fastcall DATATBLS_LoadMonModeTxt(void* hArchive); // 0x0065AEF0

void __fastcall DATATBLS_LoadObjType_ModeTxt(void* hArchive); // 0x0065B1B0

void __fastcall DATATBLS_LoadCompositTxt(void* hArchive); // 0x0065B2E0

void __fastcall DATATBLS_LoadArmTypeTxt(void* hArchive); // 0x0065B350

void __stdcall DATATBLS_LoadExperienceTxt(void* hArchive); // 0x00613D30

D2AnimDataTableStrc* __fastcall DATATBLS_LoadAnimDataD2(void* hArchive); // 0x0066A770

void __fastcall DATATBLS_LoadSomeMonsterTxts(void* hArchive); // 0x0065A400

void __fastcall DATATBLS_LoadLevelsTxt(void* hArchive); // 0x0061C540

void __fastcall DATATBLS_LoadLevelDefsBin(void* hArchive); // 0x0061DE00


void __fastcall DATATBLS_AllocGlobalTileLibraryHash(void* hArchive); // 0x0061FAE0

void __fastcall DATATBLS_LoadLvlWarpTxt(void* hArchive); // 0x0061F130

void __fastcall DATATBLS_LoadLvlMazeTxt(void* hArchive); // 0x0061F380

void __fastcall DATATBLS_LoadAutomapTxt(void* hArchive); // 0x0061FCF0

void __fastcall DATATBLS_LoadObjectsTxt(void* hArchive); // 0x0063F690

void __fastcall DATATBLS_LoadObjGroupTxt(void* hArchive); // 0x00640F20


void __fastcall DATATBLS_LoadInventoryTxt(void* hArchive); // 0x0065B660

int __fastcall DATATBLS_LoadExpFieldD2(void* hArchive); // 0x0066A700

void __fastcall DATATBLS_LoadBeltsTxt(void* hArchive); // 0x00660290

void __fastcall DATATBLS_LoadMonItemPercentTxt(void* hArchive); // 0x00654F20

void __fastcall sub_0066A270_Nop(void* hArchive); // 0x0066A270

void __fastcall DATATBLS_LoadCubeMainTxt(void* hArchive); // 0x00669130

void __stdcall DATATBLS_LoadDifficultyLevelsTxt(void* hArchive); // 0x00617D90


void __fastcall DATATBLS_LoadLvlSubTxt(void* hArchive, int bLoadFiles, int extra); // 0x0061F500

void __fastcall DATATBLS_UnloadSoundsTxt(); // 0x00659C30


extern "C" const char gszTxtField_int[]; // 0x006E67EC


void __fastcall DATATBLS_InitUnicodeClassNamesInCharStatsTxt(void* pTable, int nRecordCount, int nRecordSize, int nNameOffset, int nUnicodeNameOffset, int nNameLength); // 0x00612600

enum
{
    TXTFIELD_NONE = 0,
    TXTFIELD_WORD = 3,
    TXTFIELD_BYTE = 4,
    TXTFIELD_CODETOBYTE = 13,
    TXTFIELD_CODETOWORD = 15,
    TXTFIELD_NAMETOINDEX = 17,
    TXTFIELD_NAMETOWORD = 20,
    TXTFIELD_BIT = 26,
};

extern "C" const char gszTxtField_exp[]; // 0x006E7B3C

void __fastcall DATATBLS_BuildStateMask(unsigned int* pMask, int nFlag); // 0x00611D60

void __fastcall DATATBLS_BuildStateListByFlag(short** ppList, short* pnCount, int nFlag); // 0x00611DC0

void __fastcall DATATBLS_BuildStateListByField(short** ppList, short* pnCount, int nFieldOffset); // 0x00611E60

struct D2AnimDataTableStrc;

struct Unicode;

extern "C" const char gszOpenBracket[]; // 0x006E6438

extern "C" const char gszCloseBracket[]; // 0x006E6434

const Unicode* __fastcall D2LANG_GetStringByReferenceString(const char* szKey); // 0x00524E20

Unicode* __fastcall UNICODE_ToUnicode(Unicode* pDest, const char* szSource, int nLength); // 0x00526320




extern "C" const char gszTxtField_Amazon[]; // 0x006E070C

extern "C" const char gszTxtField_Sorceress[]; // 0x006E0700

extern "C" const char gszTxtField_Necromancer[]; // 0x006E06F4

extern "C" const char gszTxtField_Paladin[]; // 0x006E06EC

extern "C" const char gszTxtField_Barbarian[]; // 0x006E06E0

extern "C" const char gszTxtField_Druid[]; // 0x006E06D8

extern "C" const char gszTxtField_Assassin[]; // 0x006E06CC

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
typedef D2_SIZE_T size_t;


int __stdcall FOG_AddLinkCode(void* pLinker, unsigned nCode); // 0x006BD230

void __stdcall DATATBLS_UnloadCompCodeAndCompileBins(); // 0x00612EA0

void __fastcall DATATBLS_UnloadMissilesTxt(); // 0x00663210

void __fastcall DATATBLS_UnloadOverlayTxt(); // 0x00664530

void __fastcall DATATBLS_UnloadSkills_SkillDescTxt(); // 0x00617C30

void __fastcall DATATBLS_UnloadItemStatCostTxt(); // 0x006385D0

void __fastcall DATATBLS_UnloadStatesTxt(); // 0x00618C90

void __fastcall DATATBLS_UnloadItemsTxt(); // 0x00633540

void __fastcall DATATBLS_UnloadPropertiesTxt(); // 0x00638AA0

void __fastcall DATATBLS_UnloadMagicSuffix_Prefix_AutomagicTxt(); // 0x00633EA0

void __fastcall DATATBLS_UnloadRareSuffix_PrefixTxt(); // 0x00634220

void __fastcall DATATBLS_UnloadUniqueItemsTxt(); // 0x00634D90

void __fastcall DATATBLS_UnloadSets_SetItemsTxt(); // 0x00636730

void __fastcall DATATBLS_UnloadQualityItemsTxt(); // 0x00636B00

void __fastcall DATATBLS_UnloadLowQualityItemsTxt(); // 0x006375A0

void __fastcall DATATBLS_UnloadGemsTxt(); // 0x006372A0

void __fastcall DATATBLS_UnloadBooksTxt(); // 0x00637490

void __fastcall DATATBLS_UnloadItemRatioTxt(); // 0x006378F0

void __fastcall DATATBLS_UnloadGambleTxt(); // 0x00638C80

void __fastcall DATATBLS_UnloadItemTypesTxt(); // 0x006393E0

void __fastcall DATATBLS_FreeMonTypeTxt(); // 0x006586D0

void __fastcall DATATBLS_UnloadPlrMode_Type_MonMode_ObjMode_Type_Composit_ArmtypeTxt(); // 0x0065B3C0

void __fastcall DATATBLS_UnloadAnimDataD2(D2AnimDataTableStrc* pAnimData); // 0x0066A830

void __fastcall DATATBLS_UnloadSomeMonsterTxts(); // 0x0065A190

void __fastcall DATATBLS_UnloadLevelsTxt(); // 0x0061DC60

void __fastcall DATATBLS_UnloadLevelDefsBin(); // 0x0061E440

void __fastcall DATATBLS_UnloadLevelTypesTxt(); // 0x0061EA90

void __fastcall DATATBLS_UnloadLvlPrestTxt(); // 0x0061F030

void __fastcall DATATBLS_UnloadLvlWarpTxt(); // 0x0061F300

void __fastcall DATATBLS_UnloadLvlMazeTxt(); // 0x0061F480

void __fastcall DATATBLS_FreeGlobalTileLibraryHash(); // 0x0061FBF0

void __fastcall DATATBLS_UnloadLvlSubTxt(); // 0x0061F9C0

void __fastcall DATATBLS_FreeAutomap(); // 0x006200D0

void __fastcall DATATBLS_UnloadObjectsTxt(); // 0x00640EE0

void __fastcall DATATBLS_UnloadObjGroupTxt(); // 0x00640F00

void __fastcall DATATBLS_UnloadShrinesTxt(); // 0x00641510

void __fastcall DATATBLS_UnloadInventoryTxt(); // 0x0065C130

void __fastcall DATATBLS_UnloadRunesTxt(); // 0x00639C90

int __stdcall DATATBLS_FreeCollisionFieldTable(); // 0x0066A420

void __fastcall DATATBLS_UnloadBeltsTxt(); // 0x00660C60

void __fastcall DATATBLS_UnloadMonItemPercentTxt(); // 0x00654FC0

void __fastcall DATATBLS_UnloadArenaTxt(); // 0x00664AF0

void __fastcall DATATBLS_UnloadCubeMainTxt(); // 0x0066A1A0

void __fastcall DATATBLS_UnloadCharTemplateTxt(); // 0x00665740

void __fastcall D2COMMON_10916_Return(); // 0x0066A280


D2RuneDataTbl sgtRuneWordsTblDesc; // 0x0096CA98


// 0x006117B0
unsigned short __fastcall DATATBLS_GetStringIdFromReferenceString(char* szReference)
{
    const wchar_t* pUnicode;
    unsigned short nIndex = STRTABLE_FindString(szReference, &pUnicode);
    if (!nIndex)
        nIndex = 5382;
    return nIndex;
}

static inline int DATATBLS_GetMaxLevelFromTable(D2ExperienceDataTbl* pExperienceTxt, int nClass)
{
    if (nClass < 0 || nClass >= 7)
    {
        nClass = 0;
    }

    return pExperienceTxt->tMax.dwClass[nClass];
}

// 0x006117D0
unsigned int __stdcall DATATBLS_GetCodeFromCompCodeTxt(int nCompCode)
{
    if (nCompCode >= sgtDataTables.nCompCodeTxtRecordCount)
        return 0;
    return sgtDataTables.pCompCodeTxt[nCompCode].dwCode;
}

// 0x00611800
unsigned int __stdcall DATATBLS_GetLevelThreshold(int nClass, unsigned int dwLevel)
{
    if (nClass < 0 || nClass >= 7)
        nClass = 0;
    return sgtDataTables.pExperienceTxt->aLevels[dwLevel].dwClass[nClass];
}

// 0x00611830
int __stdcall DATATBLS_GetMaxLevel(int nClass)
{
    if (nClass < 0 || nClass >= 7)
        nClass = 0;
    return sgtDataTables.pExperienceTxt->tMax.dwClass[nClass];
}

// 0x00611860
unsigned int __stdcall DATATBLS_GetCurrentLevelFromExp(int nClass, unsigned int dwExperience)
{
    if (nClass < 0 || nClass >= 7)
    {
        nClass = 0;
    }

    D2ExperienceDataTbl* pExperienceTxt = sgtDataTables.pExperienceTxt;
    int nMaxLevel = DATATBLS_GetMaxLevelFromTable(pExperienceTxt, nClass);
    int nLevel = 0;
    while (dwExperience >= pExperienceTxt->aLevels[nLevel].dwClass[nClass] && nLevel < nMaxLevel)
    {
        ++nLevel;
    }

    return nLevel;
}

// 0x006118B0
int __fastcall DATATBLS_AppendMemoryBuffer(char** ppCodes, int* pSize, int* pSizeEx, void* pBuffer, int nBufferSize)
{
    while (*pSize + nBufferSize >= *pSizeEx)
    {
        *pSizeEx += 1024;
        if (*pSizeEx >= 0x7FFFFFFF)
            return 0;
        *ppCodes = (char*)FOG_ReallocPool(0, *ppCodes, *pSizeEx, ".\\DATATBLS\\DataTbls.cpp", 658, 0);
    }
    int nResult = *pSize;
    memcpy(*ppCodes + nResult, pBuffer, nBufferSize);
    *pSize += nBufferSize;
    return nResult;
}

// 0x00611930
int __fastcall DATATBLS_MapSkillsTxtKeywordToNumber(char* szKey)
{
    if (0 == SStrCmpI(szKey, "min", 32))
    {
        return 0;
    }
    else if (0 == SStrCmpI(szKey, "max", 32))
    {
        return 1;
    }
    else if (0 == SStrCmpI(szKey, "rand", 32))
    {
        return 2;
    }
    else if (0 == SStrCmpI(szKey, "skill", 32))
    {
        return 3;
    }
    else if (0 == SStrCmpI(szKey, "miss", 32))
    {
        return 4;
    }
    else if (0 == SStrCmpI(szKey, "stat", 32))
    {
        return 5;
    }
    else if (0 == SStrCmpI(szKey, "sklvl", 32))
    {
        return 6;
    }
    else
    {
        return -1;
    }
}

// 0x006119E0
int __fastcall DATATBLS_GetSkillsCalcParamCount(int nValue)
{
    return (nValue == 6) + 2;
}

// 0x00611760
static inline void DATATBLS_MakeCalcCode(const char* szText, char* szCode)
{
    if (!szText[0])
    {
        szCode[0] = ' ';
        szCode[1] = ' ';
        szCode[2] = ' ';
        szCode[3] = ' ';
        return;
    }
    szCode[0] = szText[0];
    if (!szText[1])
    {
        szCode[1] = ' ';
        szCode[2] = ' ';
        szCode[3] = ' ';
        return;
    }
    szCode[1] = szText[1];
    if (!szText[2])
    {
        szCode[2] = ' ';
        szCode[3] = ' ';
        return;
    }
    szCode[2] = szText[2];
    if (!szText[3])
    {
        szCode[3] = ' ';
        return;
    }
    szCode[3] = szText[3];
}

// 0x006119F0
int __fastcall DATATBLS_SkillsCalcParamCallback(char* szText, int* pResult, int nType, int nKeywordNumber)
{
    char szCode[4];
    if (nType == 1)
    {
        switch (nKeywordNumber)
        {
        case 3:
        {
            if (sgtDataTables.pSkillsLinker)
            {
                const int nRow = FOG_GetLinkIndex(sgtDataTables.pSkillsLinker, szText, 0);
                if (nRow >= 0)
                {
                    *pResult = 1;
                    return nRow;
                }
            }
            DATATBLS_MakeCalcCode(szText, szCode);
            const int nIndex = FOG_GetLinkIndexByCode(sgtDataTables.pSkillCalcLinker, *(unsigned int*)szCode, 1);
            *pResult = 0;
            return nIndex;
        }
        case 4:
        {
            if (sgtDataTables.pMissilesLinker)
            {
                const int nRow = FOG_GetLinkIndex(sgtDataTables.pMissilesLinker, szText, 0);
                if (nRow >= 0)
                {
                    *pResult = 1;
                    return nRow;
                }
            }
            DATATBLS_MakeCalcCode(szText, szCode);
            const int nIndex = FOG_GetLinkIndexByCode(sgtDataTables.pMissileCalcLinker, *(unsigned int*)szCode, 1);
            *pResult = 0;
            return nIndex;
        }
        case 5:
        {
            if (sgtDataTables.pItemStatCostLinker)
            {
                const int nRow = FOG_GetLinkIndex(sgtDataTables.pItemStatCostLinker, szText, 0);
                if (nRow >= 0)
                {
                    *pResult = 1;
                    return nRow;
                }
            }
            if (!SStrCmpI(szText, "base", 32))
            {
                *pResult = 0;
                return 1;
            }
            if (!SStrCmpI(szText, "mod", 32))
            {
                *pResult = 0;
                return 2;
            }
            SStrCmpI(szText, "accr", 32);
            *pResult = 0;
            return 0;
        }
        case 6:
        {
            if (sgtDataTables.pSkillsLinker)
            {
                const int nRow = FOG_GetLinkIndex(sgtDataTables.pSkillsLinker, szText, 0);
                if (nRow >= 0)
                {
                    *pResult = 1;
                    return nRow;
                }
            }
            DATATBLS_MakeCalcCode(szText, szCode);
            const int nIndex = FOG_GetLinkIndexByCode(sgtDataTables.pSkillCalcLinker, *(unsigned int*)szCode, 1);
            *pResult = 0;
            return nIndex;
        }
        }
    }
    DATATBLS_MakeCalcCode(szText, szCode);
    const int nIndex = FOG_GetLinkIndexByCode(sgtDataTables.pSkillCalcLinker, *(unsigned int*)szCode, 1);
    *pResult = 0;
    return nIndex;
}

// 0x00611BD0
void __fastcall DATATBLS_SkillCalcLinker(char* pSrc, void* pRecord, int nOffset, int nPosition, int nTxtRow, int nTxtColumn)
{
    char pBuffer[1024];

    if (!pRecord)
    {
        return;
    }

    if (!pSrc)
    {
        *(int*)((char*)pRecord + nOffset) = -1;
        return;
    }

    const int nBufferSize = DATATBLS_CompileExpression(pSrc, pBuffer, sizeof(pBuffer), DATATBLS_MapSkillsTxtKeywordToNumber, DATATBLS_GetSkillsCalcParamCount, DATATBLS_SkillsCalcParamCallback);
    if (nBufferSize <= 0)
    {
        *(int*)((char*)pRecord + nOffset) = -1;
        return;
    }

    *(int*)((char*)pRecord + nOffset) = DATATBLS_AppendMemoryBuffer(&sgtDataTables.pSkillsCode, &sgtDataTables.nSkillsCodeSize, &sgtDataTables.nSkillsCodeSizeEx, pBuffer, nBufferSize);
}

// 0x00611C70
void __fastcall DATATBLS_SkillDescCalcLinker(char* pSrc, void* pRecord, int nOffset, int nPosition, int nTxtRow, int nTxtColumn)
{
    char pBuffer[1024];

    if (!pRecord)
    {
        return;
    }

    if (!pSrc)
    {
        *(int*)((char*)pRecord + nOffset) = -1;
        return;
    }

    const int nBufferSize = DATATBLS_CompileExpression(pSrc, pBuffer, sizeof(pBuffer), DATATBLS_MapSkillsTxtKeywordToNumber, DATATBLS_GetSkillsCalcParamCount, DATATBLS_SkillsCalcParamCallback);
    if (nBufferSize <= 0)
    {
        *(int*)((char*)pRecord + nOffset) = -1;
        return;
    }

    *(int*)((char*)pRecord + nOffset) = DATATBLS_AppendMemoryBuffer(&sgtDataTables.pSkillDescCode, &sgtDataTables.nSkillDescCodeSize, &sgtDataTables.nSkillDescCodeSizeEx, pBuffer, nBufferSize);
}

// 0x00611D30
D2DifficultyLevelsTxt* __stdcall DATATBLS_GetDifficultyLevelsTxtRecord(int nDifficulty)
{
    nDifficulty = nDifficulty > 0 ? nDifficulty : 0;
    if (nDifficulty >= sgtDataTables.nDifficultyLevelsTxtRecordCount - 1)
    {
        nDifficulty = sgtDataTables.nDifficultyLevelsTxtRecordCount - 1;
    }
    return &sgtDataTables.pDifficultyLevelsTxt[nDifficulty];
}

// 0x00611D60
void __fastcall DATATBLS_BuildStateMask(unsigned int* pMask, int nFlag)
{
    D2StatesTxt* pStatesTxt = sgtDataTables.pStatesTxt;
    for (int i = 0; i < sgtDataTables.nStatesTxtRecordCount; ++i)
    {
        if (pStatesTxt[i].nStateFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7])
            pMask[i >> 5] |= gdwBitMasks[i & 0x1F];
    }
}

// 0x00611DC0
void __fastcall DATATBLS_BuildStateListByFlag(short** ppList, short* pnCount, int nFlag)
{
    *ppList = (short*)FOG_AllocPool(0, sizeof(short) * sgtDataTables.nStatesTxtRecordCount, ".\\DATATBLS\\DataTbls.cpp", 1611, 0);
    memset(*ppList, 0, sizeof(short) * sgtDataTables.nStatesTxtRecordCount);
    D2StatesTxt* pStatesTxt = sgtDataTables.pStatesTxt;
    *pnCount = 0;
    for (int i = 0; i < sgtDataTables.nStatesTxtRecordCount; ++i)
    {
        if (pStatesTxt[i].nStateFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7])
        {
            (*ppList)[*pnCount] = i;
            ++*pnCount;
        }
    }
}

// 0x00611E60
void __fastcall DATATBLS_BuildStateListByField(short** ppList, short* pnCount, int nFieldOffset)
{
    *ppList = (short*)FOG_AllocPool(0, sizeof(short) * sgtDataTables.nStatesTxtRecordCount, ".\\DATATBLS\\DataTbls.cpp", 1634, 0);
    memset(*ppList, 0, sizeof(short) * sgtDataTables.nStatesTxtRecordCount);
    D2StatesTxt* pStatesTxt = sgtDataTables.pStatesTxt;
    *pnCount = 0;
    for (int i = 0; i < sgtDataTables.nStatesTxtRecordCount; ++i)
    {
        if (*(short*)((char*)&pStatesTxt[i] + nFieldOffset) > 0)
        {
            (*ppList)[*pnCount] = i;
            ++*pnCount;
        }
    }
}

// 0x00611EE0
static void DATATBLS_GetPlayerClassDebugName(char* buffer, int length, int id)
{
    if (length <= 0) return;
    if (id >= 0 && id < sgptDataTables->nCharStatsTxtRecordCount)
    {
        D2CharStatsTxt* record = &sgptDataTables->pCharStatsTxt[id];
        if (record && record->szClassName[0])
        {
            strncpy(buffer, record->szClassName, length);
            buffer[length - 1] = 0;
            return;
        }
    }
    _snprintf(buffer, length, "player %d", id);
    buffer[length - 1] = 0;
}

// 0x00611F40
static void DATATBLS_GetMonsterDebugName(char* buffer, int length, int id)
{
    if (length <= 0) return;
    if (id >= 0 && id < sgptDataTables->nMonStatsTxtRecordCount)
    {
        D2MonStatsTxt* record = &sgptDataTables->pMonStatsTxt[id];
        if (record && record->wNameStr != 0x1506)
        {
            const Unicode* name = D2LANG_GetStringFromTblIndex(record->wNameStr);
            UNICODE_ToAscii(buffer, name, length);
            return;
        }
    }
    _snprintf(buffer, length, "monster %d", id);
    buffer[length - 1] = 0;
}

// 0x00611FA0
static void DATATBLS_GetObjectDebugName(char* buffer, int length, int id)
{
    if (length <= 0) return;
    D2ObjectsTxt* record = DATATBLS_GetObjectsTxtRecord(id);
    if (record && record->szName[0])
    {
        strncpy(buffer, record->szName, length);
        buffer[length - 1] = 0;
        return;
    }
    _snprintf(buffer, length, "object %d", id);
    buffer[length - 1] = 0;
}

// 0x00611FE0
static void DATATBLS_GetItemDebugName(char* buffer, int length, int id)
{
    D2ItemsTxt* record = DATATBLS_GetItemsTxtRecord(id);
    if (record && record->wNameStr != 0x1506)
    {
        const Unicode* name = D2LANG_GetStringFromTblIndex(record->wNameStr);
            UNICODE_ToAscii(buffer, name, length);
        return;
    }
    if (length > 0)
    {
        _snprintf(buffer, length, "item %d", id);
        buffer[length - 1] = 0;
    }
}

// 0x00612030
static void DATATBLS_GetMissileDebugName(char* buffer, int length, int id)
{
    if (length > 0)
    {
        _snprintf(buffer, length, "missile %d", id);
        buffer[length - 1] = 0;
    }
}

// 0x00612050
char* __stdcall DATATBLS_GetUnitDebugName(D2UnitStrc* unit, char* buffer, int length)
{
    buffer[0] = 0;
    if (!unit)
    {
        sub_006883F8_Copy(buffer, "NULL Unit");
        return buffer;
    }
    switch (unit->dwUnitType)
    {
    case 0: DATATBLS_GetPlayerClassDebugName(buffer, length, unit->dwClassId); break;
    case 1: DATATBLS_GetMonsterDebugName(buffer, length, unit->dwClassId); break;
    case 2: DATATBLS_GetObjectDebugName(buffer, length, unit->dwClassId); break;
    case 3: DATATBLS_GetMissileDebugName(buffer, length, unit->dwClassId); break;
    case 4: DATATBLS_GetItemDebugName(buffer, length, unit->dwClassId); break;
    default: sub_006883F8_Copy(buffer, "Invalid Unit"); break;
    }
    return buffer;
}

// 0x00612120
char* __stdcall DATATBLS_GetUnitTypeAndClassDebugName(unsigned int type, short id, char* buffer, int length)
{
    buffer[0] = 0;
    switch (type)
    {
    case 0: DATATBLS_GetPlayerClassDebugName(buffer, length, id); break;
    case 1: DATATBLS_GetMonsterDebugName(buffer, length, id); break;
    case 2: DATATBLS_GetObjectDebugName(buffer, length, id); break;
    case 3:
        if (length > 0)
        {
            _snprintf(buffer, length, "missile %d", id);
            buffer[length - 1] = 0;
        }
        break;
    case 4: DATATBLS_GetItemDebugName(buffer, length, id); break;
    default: sub_006883F8_Copy(buffer, "Invalid Unit Type"); break;
    }
    return buffer;
}

// 0x006121F0
void __stdcall DATATBLS_WriteBinFile(char* szFileName, void* pWriteBuffer, unsigned int nBufferSize, int nRecordCount)
{
    char szFilePath[260];
    wsprintfA(szFilePath, gszPathFormat, gszExcelDirectory, szFileName);
    _iobuf* pFile = fopen(szFilePath, "wb");
    if (pFile)
    {
        fwrite(&nRecordCount, sizeof(nRecordCount), 1, pFile);
        fwrite(pWriteBuffer, nBufferSize, 1, pFile);
        fclose(pFile);
    }
}

// 0x00612280
void* __fastcall DATATBLS_ReadExcelFile(void* hArchive, const char* szName, const char* szExtension, unsigned int* pnSize, const char* szFile, int nLine)
{
    char szPath[0x104];
    wsprintfA(szPath, "%s\\%s%s", gszExcelDirectory, szName, szExtension);
    return ARCHIVE_AllocateBufferAndReadFile(hArchive, szPath, pnSize, ".\\DATATBLS\\DataTbls.cpp", 0x82F);
}

// 0x006122F0
void* __stdcall DATATBLS_CompileTxt(void* hArchive, const char* szName, D2BinFieldStrc* pTbl, int* pRecordCount, int nRecordSize)
{
    int nDataSize = 0;
    void* pData;
    void* pTxt;
    int nRecordCount;
    char szPath[256];

    if (gbCompileTxt)
    {
        if (!_stricmp(szName, "leveldefs"))
        {
            pData = DATATBLS_ReadExcelFile(hArchive, "levels", ".txt", &nDataSize, ".\\DATATBLS\\DataTbls.cpp", 2233);
        }
        else
        {
            pData = DATATBLS_ReadExcelFile(hArchive, szName, ".txt", &nDataSize, ".\\DATATBLS\\DataTbls.cpp", 2240);
        }
        D2_ASSERT(pData, 2242);

        D2BinFileStrc* pBinFile = FOG_CreateBinFile(pData, nDataSize);
        nRecordCount = FOG_GetRecordCountFromBinFile(pBinFile);
        pTxt = FOG_AllocPool(0, nRecordSize * nRecordCount, ".\\DATATBLS\\DataTbls.cpp", 2249, 0);
        memset(pTxt, 0, nRecordSize * nRecordCount);
        FOG_ParseBinFields(pBinFile, pTbl, pTxt, nRecordCount, nRecordSize);
        FOG_FreeBinFile(pBinFile);

        strcpy(szPath, szName);
        strcat(szPath, ".bin");
        DATATBLS_WriteBinFile(szPath, pTxt, nRecordSize * nRecordCount, nRecordCount);
        FOG_FreePool(0, pTxt, ".\\DATATBLS\\DataTbls.cpp", 2262, 0);
    }

    if (DATATBLS_LoadFromBin)
    {
        pData = DATATBLS_ReadExcelFile(hArchive, szName, ".bin", &nDataSize, ".\\DATATBLS\\DataTbls.cpp", 2270);
    }
    else
    {
        if (!_stricmp(szName, "leveldefs"))
            pData = DATATBLS_ReadExcelFile(hArchive, "levels", ".txt", &nDataSize, ".\\DATATBLS\\DataTbls.cpp", 2274);
        else
            pData = DATATBLS_ReadExcelFile(hArchive, szName, ".txt", &nDataSize, ".\\DATATBLS\\DataTbls.cpp", 2276);
    }
    D2_ASSERT(pData, 2279);

    if (DATATBLS_LoadFromBin)
    {
        nRecordCount = *(int*)pData;
        pTxt = (char*)pData + 4;
    }
    else
    {
        D2BinFileStrc* pBinFile = FOG_CreateBinFile(pData, nDataSize);
        nRecordCount = FOG_GetRecordCountFromBinFile(pBinFile);
        pTxt = FOG_AllocPool(0, nRecordSize * nRecordCount, ".\\DATATBLS\\DataTbls.cpp", 2308, 0);
        memset(pTxt, 0, nRecordSize * nRecordCount);
        FOG_ParseBinFields(pBinFile, pTbl, pTxt, nRecordCount, nRecordSize);
        FOG_FreeBinFile(pBinFile);
    }

    if (pRecordCount)
    {
        *pRecordCount = nRecordCount;
    }

    return pTxt;
}

// 0x006125A0
void __stdcall DATATBLS_ToggleCompileTxtFlag(int bSilent)
{
    gbCompileTxt = !bSilent;
}

// 0x006125C0
void __stdcall DATATBLS_UnloadBin(void* pBinFile)
{
    if (pBinFile)
    {
        if (DATATBLS_LoadFromBin)
            FOG_FreePool(0, (char*)pBinFile - 4, ".\\DATATBLS\\DataTbls.cpp", 0x924, 0);
        else
            FOG_FreePool(0, pBinFile, ".\\DATATBLS\\DataTbls.cpp", 0x926, 0);
    }
}

// 0x00612600
void __fastcall DATATBLS_InitUnicodeClassNamesInCharStatsTxt(void* pTable, int nRecordCount, int nRecordSize, int nNameOffset, int nUnicodeNameOffset, int nNameLength)
{
    Unicode wszClass[512];
    Unicode wszName[512];
    for (int n = 0; n < 512; ++n)
    {
        wszClass[n].wChar = 0;
    }
    for (int n = 0; n < 512; ++n)
    {
        wszName[n].wChar = 0;
    }
    Unicode wszOpen[16] = {};
    Unicode wszClose[16] = {};

    UNICODE_ToUnicode(wszOpen, "<", 16);
    UNICODE_ToUnicode(wszClose, ">", 16);

    for (int i = 0; i < nRecordCount; ++i)
    {
        char* pRecord = (char*)pTable + i * nRecordSize;
        memset(pRecord + nUnicodeNameOffset, 0, nNameLength);

        const Unicode* pString = D2LANG_GetStringByReferenceString(pRecord + nNameOffset);
        if (!pString)
        {
            Unicode::strcpy(wszClass, wszOpen);
            UNICODE_ToUnicode(wszName, pRecord + nNameOffset, nNameLength - 1);
            Unicode::strcat(wszClass, wszName);
            Unicode::strcat(wszClass, wszClose);
            Unicode::strncpy((Unicode*)(pRecord + nUnicodeNameOffset), wszClass, nNameLength);
        }
        else
        {
            Unicode::strncpy((Unicode*)(pRecord + nUnicodeNameOffset), pString, nNameLength);
        }
    }
}

// 0x00612750
static void DATATBLS_LoadSomeTxts(void* hArchive)
{
    int nRecordCount;

    D2BinFieldStrc pCompCodeTbl[] =
    {
        { "code", 10, 0, 0, &sgtDataTables.pCompCodeLinker },
        { gszTxtField_end, 0, 0, 0, 0 },
    };
    sgtDataTables.pCompCodeLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 115);
    sgtDataTables.pCompCodeTxt = (D2CompCodeTxt*)DATATBLS_CompileTxt(hArchive, "compcode", pCompCodeTbl, &sgtDataTables.nCompCodeTxtRecordCount, 4);

    if (gbCompileTxt)
    {
        D2BinFieldStrc pPlayerClassTbl[] =
        {
            { "code", 10, 0, 0, &sgtDataTables.pPlayerClassLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        sgtDataTables.pPlayerClassLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 132);
        sgtDataTables.pPlayerClassTxt = DATATBLS_CompileTxt(hArchive, "playerclass", pPlayerClassTbl, &nRecordCount, 4);

        D2BinFieldStrc pBodyLocsTbl[] =
        {
            { "code", 10, 0, 0, &sgtDataTables.pBodyLocsLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        sgtDataTables.pBodyLocsLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 144);
        sgtDataTables.pBodyLocsTxt = DATATBLS_CompileTxt(hArchive, "bodylocs", pBodyLocsTbl, &nRecordCount, 4);

        D2BinFieldStrc pStorePageTbl[] =
        {
            { "code", 10, 0, 0, &sgtDataTables.pStorePageLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        sgtDataTables.pStorePageLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 156);
        sgtDataTables.pStorePageTxt = DATATBLS_CompileTxt(hArchive, "storepage", pStorePageTbl, &nRecordCount, 4);

        D2BinFieldStrc pElemTypesTbl[] =
        {
            { "code", 10, 0, 0, &sgtDataTables.pElemTypesLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        sgtDataTables.pElemTypesLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 168);
        sgtDataTables.pElemTypesTxt = DATATBLS_CompileTxt(hArchive, "elemtypes", pElemTypesTbl, &nRecordCount, 4);

        D2BinFieldStrc pHitClassTbl[] =
        {
            { "code", 10, 0, 0, &sgtDataTables.pHitClassLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        sgtDataTables.pHitClassLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 184);
        sgtDataTables.pHitClassTxt = DATATBLS_CompileTxt(hArchive, "hitclass", pHitClassTbl, &nRecordCount, 4);

        D2BinFieldStrc pColorsTbl[] =
        {
            { "code", 10, 0, 0, &sgtDataTables.pColorsLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        sgtDataTables.pColorsLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 196);
        sgtDataTables.pColorsTxt = DATATBLS_CompileTxt(hArchive, "colors", pColorsTbl, &nRecordCount, 4);

        D2BinFieldStrc pHireDescTbl[] =
        {
            { "code", 10, 0, 0, &sgtDataTables.pHireDescLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        sgtDataTables.pHireDescLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 208);
        sgtDataTables.pHireDescTxt = DATATBLS_CompileTxt(hArchive, "hiredesc", pHireDescTbl, &nRecordCount, 4);

        D2BinFieldStrc pMonModeTbl[] =
        {
            { "code", 10, 0, 0, &sgtDataTables.pMonModeLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        sgtDataTables.pMonModeLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 220);
        sgtDataTables.pMonModeTxtStub = DATATBLS_CompileTxt(hArchive, "monmode", pMonModeTbl, &nRecordCount, 4);

        D2BinFieldStrc pPlrModeTbl[] =
        {
            { "code", 10, 0, 0, &sgtDataTables.pPlrModeLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        sgtDataTables.pPlrModeLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 232);
        sgtDataTables.pPlrModeTxtStub = DATATBLS_CompileTxt(hArchive, "plrmode", pPlrModeTbl, &nRecordCount, 4);

        D2BinFieldStrc pMonAiTbl[] =
        {
            { "AI", 17, 0, 0, &sgtDataTables.pMonAiLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        sgtDataTables.pMonAiLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 244);
        sgtDataTables.pMonAiTxt = DATATBLS_CompileTxt(hArchive, "monai", pMonAiTbl, &sgtDataTables.nMonAiTxtRecordCount, 2);

        D2BinFieldStrc pMonPlaceTbl[] =
        {
            { "code", 17, 0, 0, &sgtDataTables.pMonPlaceLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        sgtDataTables.pMonPlaceLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 256);
        sgtDataTables.pMonPlaceTxt = DATATBLS_CompileTxt(hArchive, "monplace", pMonPlaceTbl, &sgtDataTables.nMonPlaceTxtRecordCount, 2);

        D2BinFieldStrc pSkillCalcTbl[] =
        {
            { "code", 10, 0, 0, &sgtDataTables.pSkillCalcLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        sgtDataTables.pSkillCalcLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 268);
        sgtDataTables.pSkillCalcTxt = DATATBLS_CompileTxt(hArchive, "skillcalc", pSkillCalcTbl, &nRecordCount, 4);

        D2BinFieldStrc pMissileCalcTbl[] =
        {
            { "code", 10, 0, 0, &sgtDataTables.pMissileCalcLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        sgtDataTables.pMissileCalcLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 280);
        sgtDataTables.pMissileCalcTxt = DATATBLS_CompileTxt(hArchive, "misscalc", pMissileCalcTbl, &nRecordCount, 4);

        D2BinFieldStrc pSkillCodeTbl[] =
        {
            { "skill", 17, 0, 0, &sgtDataTables.pSkillCodeLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        sgtDataTables.pSkillCodeLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 291);
        sgtDataTables.pSkillCode = DATATBLS_CompileTxt(hArchive, "skills", pSkillCodeTbl, &nRecordCount, 2);

        D2BinFieldStrc pEventsTbl[] =
        {
            { "event", 17, 0, 0, &sgtDataTables.pEventsLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        sgtDataTables.pEventsLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 303);
        sgtDataTables.pEventsTxt = DATATBLS_CompileTxt(hArchive, "events", pEventsTbl, &nRecordCount, 2);
    }
}

static inline void DATATBLS_UnloadBinInline(void* pBinFile)
{
    if (pBinFile)
    {
        if (DATATBLS_LoadFromBin)
            FOG_FreePool(0, (char*)pBinFile - 4, ".\\DATATBLS\\DataTbls.cpp", 0x924, 0);
        else
            FOG_FreePool(0, pBinFile, ".\\DATATBLS\\DataTbls.cpp", 0x926, 0);
    }
}

// 0x00612EA0
void __stdcall DATATBLS_UnloadCompCodeAndCompileBins()
{
    DATATBLS_UnloadBinInline(sgtDataTables.pCompCodeTxt);
    FOG_FreeLinker(sgtDataTables.pCompCodeLinker);

    if (gbCompileTxt)
    {
        DATATBLS_UnloadBinInline(sgtDataTables.pPlayerClassTxt);
        FOG_FreeLinker(sgtDataTables.pPlayerClassLinker);
        DATATBLS_UnloadBinInline(sgtDataTables.pBodyLocsTxt);
        FOG_FreeLinker(sgtDataTables.pBodyLocsLinker);
        DATATBLS_UnloadBinInline(sgtDataTables.pStorePageTxt);
        FOG_FreeLinker(sgtDataTables.pStorePageLinker);
        DATATBLS_UnloadBinInline(sgtDataTables.pElemTypesTxt);
        FOG_FreeLinker(sgtDataTables.pElemTypesLinker);
        DATATBLS_UnloadBinInline(sgtDataTables.pHitClassTxt);
        FOG_FreeLinker(sgtDataTables.pHitClassLinker);
        DATATBLS_UnloadBinInline(sgtDataTables.pColorsTxt);
        FOG_FreeLinker(sgtDataTables.pColorsLinker);
        DATATBLS_UnloadBinInline(sgtDataTables.pHireDescTxt);
        FOG_FreeLinker(sgtDataTables.pHireDescLinker);
        DATATBLS_UnloadBinInline(sgtDataTables.pMonModeTxtStub);
        FOG_FreeLinker(sgtDataTables.pMonModeLinker);
        DATATBLS_UnloadBinInline(sgtDataTables.pPlrModeTxtStub);
        FOG_FreeLinker(sgtDataTables.pPlrModeLinker);
        DATATBLS_UnloadBinInline(sgtDataTables.pMonAiTxt);
        FOG_FreeLinker(sgtDataTables.pMonAiLinker);
        DATATBLS_UnloadBinInline(sgtDataTables.pMonPlaceTxt);
        FOG_FreeLinker(sgtDataTables.pMonPlaceLinker);
        DATATBLS_UnloadBinInline(sgtDataTables.pSkillCalcTxt);
        FOG_FreeLinker(sgtDataTables.pSkillCalcLinker);
        DATATBLS_UnloadBinInline(sgtDataTables.pMissileCalcTxt);
        FOG_FreeLinker(sgtDataTables.pMissileCalcLinker);
        DATATBLS_UnloadBinInline(sgtDataTables.pSkillCode);
        FOG_FreeLinker(sgtDataTables.pSkillCodeLinker);
        DATATBLS_UnloadBinInline(sgtDataTables.pEventsTxt);
        FOG_FreeLinker(sgtDataTables.pEventsLinker);
    }
}

struct D2UnitStrc;

// 0x00613260
void __stdcall DATATBLS_LoadCharStatsTxt(void* hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { "class", 1, 15, 32, 0 },
        { "str", 4, 0, 48, 0 },
        { "dex", 4, 0, 49, 0 },
        { "vit", 4, 0, 51, 0 },
        { gszTxtField_int, 4, 0, 50, 0 },
        { "stamina", 4, 0, 52, 0 },
        { "hpadd", 4, 0, 53, 0 },
        { "PercentStr", 4, 0, 54, 0 },
        { "PercentDex", 4, 0, 56, 0 },
        { "PercentVit", 4, 0, 57, 0 },
        { "PercentInt", 4, 0, 55, 0 },
        { "ManaRegen", 4, 0, 58, 0 },
        { "ToHitFactor", 2, 0, 60, 0 },
        { "WalkVelocity", 4, 0, 64, 0 },
        { "RunVelocity", 4, 0, 65, 0 },
        { "RunDrain", 4, 0, 66, 0 },
        { "LifePerLevel", 4, 0, 67, 0 },
        { "StaminaPerLevel", 4, 0, 68, 0 },
        { "ManaPerLevel", 4, 0, 69, 0 },
        { "LifePerVitality", 4, 0, 70, 0 },
        { "StaminaPerVitality", 4, 0, 71, 0 },
        { "ManaPerMagic", 4, 0, 72, 0 },
        { "BlockFactor", 4, 0, 73, 0 },
        { "basewclass", 9, 0, 76, 0 },
        { "StrAllSkills", 22, 0, 82, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "StrSkillTab1", 22, 0, 84, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "StrSkillTab2", 22, 0, 86, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "StrSkillTab3", 22, 0, 88, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "StrClassOnly", 22, 0, 90, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "StartSkill", 20, 0, 172, &sgtDataTables.pSkillsLinker },
        { "Skill 1", 20, 0, 174, &sgtDataTables.pSkillsLinker },
        { "Skill 2", 20, 0, 176, &sgtDataTables.pSkillsLinker },
        { "Skill 3", 20, 0, 178, &sgtDataTables.pSkillsLinker },
        { "Skill 4", 20, 0, 180, &sgtDataTables.pSkillsLinker },
        { "Skill 5", 20, 0, 182, &sgtDataTables.pSkillsLinker },
        { "Skill 6", 20, 0, 184, &sgtDataTables.pSkillsLinker },
        { "Skill 7", 20, 0, 186, &sgtDataTables.pSkillsLinker },
        { "Skill 8", 20, 0, 188, &sgtDataTables.pSkillsLinker },
        { "Skill 9", 20, 0, 190, &sgtDataTables.pSkillsLinker },
        { "Skill 10", 20, 0, 192, &sgtDataTables.pSkillsLinker },
        { "StatPerLevel", 4, 0, 80, 0 },
        { "item1loc", 13, 0, 96, &sgtDataTables.pBodyLocsLinker },
        { "item2loc", 13, 0, 104, &sgtDataTables.pBodyLocsLinker },
        { "item3loc", 13, 0, 112, &sgtDataTables.pBodyLocsLinker },
        { "item4loc", 13, 0, 120, &sgtDataTables.pBodyLocsLinker },
        { "item5loc", 13, 0, 128, &sgtDataTables.pBodyLocsLinker },
        { "item6loc", 13, 0, 136, &sgtDataTables.pBodyLocsLinker },
        { "item7loc", 13, 0, 144, &sgtDataTables.pBodyLocsLinker },
        { "item8loc", 13, 0, 152, &sgtDataTables.pBodyLocsLinker },
        { "item9loc", 13, 0, 160, &sgtDataTables.pBodyLocsLinker },
        { "item10loc", 13, 0, 168, &sgtDataTables.pBodyLocsLinker },
        { "item1", 9, 0, 92, 0 },
        { "item1count", 4, 0, 97, 0 },
        { "item2", 9, 0, 100, 0 },
        { "item2count", 4, 0, 105, 0 },
        { "item3", 9, 0, 108, 0 },
        { "item3count", 4, 0, 113, 0 },
        { "item4", 9, 0, 116, 0 },
        { "item4count", 4, 0, 121, 0 },
        { "item5", 9, 0, 124, 0 },
        { "item5count", 4, 0, 129, 0 },
        { "item6", 9, 0, 132, 0 },
        { "item6count", 4, 0, 137, 0 },
        { "item7", 9, 0, 140, 0 },
        { "item7count", 4, 0, 145, 0 },
        { "item8", 9, 0, 148, 0 },
        { "item8count", 4, 0, 153, 0 },
        { "item9", 9, 0, 156, 0 },
        { "item9count", 4, 0, 161, 0 },
        { "item10", 9, 0, 164, 0 },
        { "item10count", 4, 0, 169, 0 },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    sgtDataTables.pCharStatsTxt = (D2CharStatsTxt*)DATATBLS_CompileTxt(hArchive, "charstats", pTbl, &sgtDataTables.nCharStatsTxtRecordCount, 196);
    DATATBLS_InitUnicodeClassNamesInCharStatsTxt(sgtDataTables.pCharStatsTxt, sgtDataTables.nCharStatsTxtRecordCount, 196, 32, 0, 16);
}

// 0x00613D30
void __stdcall DATATBLS_LoadExperienceTxt(void* hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { "Amazon", 2, 0, 0, 0 },
        { "Sorceress", 2, 0, 4, 0 },
        { "Necromancer", 2, 0, 8, 0 },
        { "Paladin", 2, 0, 12, 0 },
        { "Barbarian", 2, 0, 16, 0 },
        { "Druid", 2, 0, 20, 0 },
        { "Assassin", 2, 0, 24, 0 },
        { "ExpRatio", 2, 0, 28, 0 },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    sgtDataTables.pExperienceTxt = (D2ExperienceDataTbl*)DATATBLS_CompileTxt(hArchive, "experience", pTbl, 0, 32);
}

// 0x00613E60
unsigned int __stdcall DATATBLS_GetExpRatio(int nLevel)
{
    if (!sgtDataTables.pExperienceTxt)
        return 0;
    if (nLevel <= 0)
        return sgtDataTables.pExperienceTxt->tMax.dwExpRatio;
    if (nLevel > (int)sgtDataTables.pExperienceTxt->tMax.dwClass[0])
        return 0;
    return sgtDataTables.pExperienceTxt->aLevels[nLevel].dwExpRatio;
}

// 0x00613E90
void __fastcall DATATBLS_GetBinFileHandle(void* hArchive, const char* szFile, char** ppFileHandle, int* pSize, int* pSizeEx)
{
    int nSize;
    char szFilePath[0x104];
    if (gbCompileTxt && *ppFileHandle)
    {
        wsprintfA(szFilePath, "%s\\%s.bin", gszExcelDirectory, szFile);
        _iobuf* pFile = fopen(szFilePath, "wb");
        if (pFile)
        {
            fwrite(*ppFileHandle, *pSize, 1, pFile);
            fclose(pFile);
        }
        FOG_FreePool(0, *ppFileHandle, ".\\DATATBLS\\DataTbls.cpp", 0x275, 0);
    }
    *ppFileHandle = (char*)DATATBLS_ReadExcelFile(hArchive, szFile, ".bin", &nSize, ".\\DATATBLS\\DataTbls.cpp", 0x27A);
    *pSizeEx = nSize;
    *pSize = nSize;
}

// 0x00613F80
void __stdcall DATATBLS_LoadSkills_SkillDescTxt(void* hArchive)
{
    D2TxtLinkStrc* pRangeLinker = 0;
    D2TxtLinkStrc* pMonStatsLinker = 0;
    D2TxtLinkStrc* pSkillDescLinker = 0;
    int nRecordCount;
    void* pMonStats = 0;
    void* pSkillDesc = 0;
    D2SkillsTxt* pSkillsTxtRecord = 0;

    D2BinFieldStrc pSkillDescTbl[] =
    {
        { "skilldesc", 17, 0, 0, &sgtDataTables.pSkillDescLinker },
        { "skillpage", 4, 0, 2, 0 },
        { "skillrow", 4, 0, 3, 0 },
        { "skillcolumn", 4, 0, 4, 0 },
        { "ListRow", 4, 0, 5, 0 },
        { "ListPool", 4, 0, 6, 0 },
        { "iconcel", 4, 0, 7, 0 },
        { "str name", 22, 0, 8, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "str short", 22, 0, 10, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "str long", 22, 0, 12, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "str alt", 22, 0, 14, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "str mana", 22, 0, 16, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "descdam", 3, 0, 18, 0 },
        { "descatt", 3, 0, 20, 0 },
        { "ddam calc1", 25, 0, 24, (void*)DATATBLS_SkillDescCalcLinker },
        { "ddam calc2", 25, 0, 28, (void*)DATATBLS_SkillDescCalcLinker },
        { "p1dmelem", 13, 0, 32, &sgtDataTables.pElemTypesLinker },
        { "p1dmmin", 25, 0, 36, (void*)DATATBLS_SkillDescCalcLinker },
        { "p1dmmax", 25, 0, 48, (void*)DATATBLS_SkillDescCalcLinker },
        { "p2dmelem", 13, 0, 33, &sgtDataTables.pElemTypesLinker },
        { "p2dmmin", 25, 0, 40, (void*)DATATBLS_SkillDescCalcLinker },
        { "p2dmmax", 25, 0, 52, (void*)DATATBLS_SkillDescCalcLinker },
        { "p3dmelem", 13, 0, 34, &sgtDataTables.pElemTypesLinker },
        { "p3dmmin", 25, 0, 44, (void*)DATATBLS_SkillDescCalcLinker },
        { "p3dmmax", 25, 0, 56, (void*)DATATBLS_SkillDescCalcLinker },
        { "descmissile1", 20, 0, 60, &sgtDataTables.pMissilesLinker },
        { "descmissile2", 20, 0, 62, &sgtDataTables.pMissilesLinker },
        { "descmissile3", 20, 0, 64, &sgtDataTables.pMissilesLinker },
        { "descline1", 4, 0, 66, 0 },
        { "desctexta1", 22, 0, 84, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "desctextb1", 22, 0, 118, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "desccalca1", 25, 0, 152, (void*)DATATBLS_SkillDescCalcLinker },
        { "desccalcb1", 25, 0, 220, (void*)DATATBLS_SkillDescCalcLinker },
        { "descline2", 4, 0, 67, 0 },
        { "desctexta2", 22, 0, 86, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "desctextb2", 22, 0, 120, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "desccalca2", 25, 0, 156, (void*)DATATBLS_SkillDescCalcLinker },
        { "desccalcb2", 25, 0, 224, (void*)DATATBLS_SkillDescCalcLinker },
        { "descline3", 4, 0, 68, 0 },
        { "desctexta3", 22, 0, 88, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "desctextb3", 22, 0, 122, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "desccalca3", 25, 0, 160, (void*)DATATBLS_SkillDescCalcLinker },
        { "desccalcb3", 25, 0, 228, (void*)DATATBLS_SkillDescCalcLinker },
        { "descline4", 4, 0, 69, 0 },
        { "desctexta4", 22, 0, 90, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "desctextb4", 22, 0, 124, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "desccalca4", 25, 0, 164, (void*)DATATBLS_SkillDescCalcLinker },
        { "desccalcb4", 25, 0, 232, (void*)DATATBLS_SkillDescCalcLinker },
        { "descline5", 4, 0, 70, 0 },
        { "desctexta5", 22, 0, 92, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "desctextb5", 22, 0, 126, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "desccalca5", 25, 0, 168, (void*)DATATBLS_SkillDescCalcLinker },
        { "desccalcb5", 25, 0, 236, (void*)DATATBLS_SkillDescCalcLinker },
        { "descline6", 4, 0, 71, 0 },
        { "desctexta6", 22, 0, 94, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "desctextb6", 22, 0, 128, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "desccalca6", 25, 0, 172, (void*)DATATBLS_SkillDescCalcLinker },
        { "desccalcb6", 25, 0, 240, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc2line1", 4, 0, 72, 0 },
        { "dsc2texta1", 22, 0, 96, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc2textb1", 22, 0, 130, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc2calca1", 25, 0, 176, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc2calcb1", 25, 0, 244, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc2line2", 4, 0, 73, 0 },
        { "dsc2texta2", 22, 0, 98, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc2textb2", 22, 0, 132, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc2calca2", 25, 0, 180, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc2calcb2", 25, 0, 248, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc2line3", 4, 0, 74, 0 },
        { "dsc2texta3", 22, 0, 100, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc2textb3", 22, 0, 134, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc2calca3", 25, 0, 184, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc2calcb3", 25, 0, 252, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc2line4", 4, 0, 75, 0 },
        { "dsc2texta4", 22, 0, 102, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc2textb4", 22, 0, 136, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc2calca4", 25, 0, 188, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc2calcb4", 25, 0, 256, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc3line1", 4, 0, 76, 0 },
        { "dsc3texta1", 22, 0, 104, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc3textb1", 22, 0, 138, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc3calca1", 25, 0, 192, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc3calcb1", 25, 0, 260, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc3line2", 4, 0, 77, 0 },
        { "dsc3texta2", 22, 0, 106, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc3textb2", 22, 0, 140, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc3calca2", 25, 0, 196, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc3calcb2", 25, 0, 264, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc3line3", 4, 0, 78, 0 },
        { "dsc3texta3", 22, 0, 108, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc3textb3", 22, 0, 142, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc3calca3", 25, 0, 200, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc3calcb3", 25, 0, 268, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc3line4", 4, 0, 79, 0 },
        { "dsc3texta4", 22, 0, 110, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc3textb4", 22, 0, 144, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc3calca4", 25, 0, 204, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc3calcb4", 25, 0, 272, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc3line5", 4, 0, 80, 0 },
        { "dsc3texta5", 22, 0, 112, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc3textb5", 22, 0, 146, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc3calca5", 25, 0, 208, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc3calcb5", 25, 0, 276, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc3line6", 4, 0, 81, 0 },
        { "dsc3texta6", 22, 0, 114, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc3textb6", 22, 0, 148, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc3calca6", 25, 0, 212, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc3calcb6", 25, 0, 280, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc3line7", 4, 0, 82, 0 },
        { "dsc3texta7", 22, 0, 116, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc3textb7", 22, 0, 150, (void*)DATATBLS_GetStringIdFromReferenceString },
        { "dsc3calca7", 25, 0, 216, (void*)DATATBLS_SkillDescCalcLinker },
        { "dsc3calcb7", 25, 0, 284, (void*)DATATBLS_SkillDescCalcLinker },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    D2BinFieldStrc pSkillsTbl[] =
    {
        { "skill", 17, 0, 0, &sgtDataTables.pSkillsLinker },
        { "charclass", 13, 0, 12, &sgtDataTables.pPlayerClassLinker },
        { "skilldesc", 20, 0, 404, &pSkillDescLinker },
        { "srvstfunc", 3, 0, 44, 0 },
        { "srvdofunc", 3, 0, 46, 0 },
        { "srvprgfunc1", 3, 0, 48, 0 },
        { "srvprgfunc2", 3, 0, 50, 0 },
        { "srvprgfunc3", 3, 0, 52, 0 },
        { "prgcalc1", 25, 0, 56, (void*)DATATBLS_SkillCalcLinker },
        { "prgcalc2", 25, 0, 60, (void*)DATATBLS_SkillCalcLinker },
        { "prgcalc3", 25, 0, 64, (void*)DATATBLS_SkillCalcLinker },
        { "prgdam", 4, 0, 68, 0 },
        { "srvmissile", 20, 0, 70, &sgtDataTables.pMissilesLinker },
        { "srvmissilea", 20, 0, 72, &sgtDataTables.pMissilesLinker },
        { "srvmissileb", 20, 0, 74, &sgtDataTables.pMissilesLinker },
        { "srvmissilec", 20, 0, 76, &sgtDataTables.pMissilesLinker },
        { "srvoverlay", 20, 0, 78, &sgtDataTables.pOverlayLinker },
        { "lob", 26, 1, 4, 0 },
        { "decquant", 26, 0, 4, 0 },
        { "immediate", 26, 15, 4, 0 },
        { "aurafilter", 2, 0, 80, 0 },
        { "aurastate", 20, 0, 128, &sgtDataTables.pStatesLinker },
        { "auratargetstate", 20, 0, 130, &sgtDataTables.pStatesLinker },
        { "auralencalc", 25, 0, 96, (void*)DATATBLS_SkillCalcLinker },
        { "aurarangecalc", 25, 0, 100, (void*)DATATBLS_SkillCalcLinker },
        { "aurastat1", 20, 0, 84, &sgtDataTables.pItemStatCostLinker },
        { "aurastatcalc1", 25, 0, 104, (void*)DATATBLS_SkillCalcLinker },
        { "aurastat2", 20, 0, 86, &sgtDataTables.pItemStatCostLinker },
        { "aurastatcalc2", 25, 0, 108, (void*)DATATBLS_SkillCalcLinker },
        { "aurastat3", 20, 0, 88, &sgtDataTables.pItemStatCostLinker },
        { "aurastatcalc3", 25, 0, 112, (void*)DATATBLS_SkillCalcLinker },
        { "aurastat4", 20, 0, 90, &sgtDataTables.pItemStatCostLinker },
        { "aurastatcalc4", 25, 0, 116, (void*)DATATBLS_SkillCalcLinker },
        { "aurastat5", 20, 0, 92, &sgtDataTables.pItemStatCostLinker },
        { "aurastatcalc5", 25, 0, 120, (void*)DATATBLS_SkillCalcLinker },
        { "aurastat6", 20, 0, 94, &sgtDataTables.pItemStatCostLinker },
        { "aurastatcalc6", 25, 0, 124, (void*)DATATBLS_SkillCalcLinker },
        { "auraevent1", 20, 0, 132, &sgtDataTables.pEventsLinker },
        { "auraeventfunc1", 3, 0, 138, 0 },
        { "auraevent2", 20, 0, 134, &sgtDataTables.pEventsLinker },
        { "auraeventfunc2", 3, 0, 140, 0 },
        { "auraevent3", 20, 0, 136, &sgtDataTables.pEventsLinker },
        { "auraeventfunc3", 3, 0, 142, 0 },
        { "auratgtevent", 20, 0, 144, &sgtDataTables.pEventsLinker },
        { "auratgteventfunc", 3, 0, 146, 0 },
        { "passivestate", 20, 0, 148, &sgtDataTables.pStatesLinker },
        { "passiveitype", 15, 0, 150, &sgtDataTables.pItemTypesLinker },
        { "passivestat1", 20, 0, 152, &sgtDataTables.pItemStatCostLinker },
        { "passivecalc1", 25, 0, 164, (void*)DATATBLS_SkillCalcLinker },
        { "passivestat2", 20, 0, 154, &sgtDataTables.pItemStatCostLinker },
        { "passivecalc2", 25, 0, 168, (void*)DATATBLS_SkillCalcLinker },
        { "passivestat3", 20, 0, 156, &sgtDataTables.pItemStatCostLinker },
        { "passivecalc3", 25, 0, 172, (void*)DATATBLS_SkillCalcLinker },
        { "passivestat4", 20, 0, 158, &sgtDataTables.pItemStatCostLinker },
        { "passivecalc4", 25, 0, 176, (void*)DATATBLS_SkillCalcLinker },
        { "passivestat5", 20, 0, 160, &sgtDataTables.pItemStatCostLinker },
        { "passivecalc5", 25, 0, 180, (void*)DATATBLS_SkillCalcLinker },
        { "passiveevent", 20, 0, 184, &sgtDataTables.pEventsLinker },
        { "passiveeventfunc", 3, 0, 186, 0 },
        { "summon", 20, 0, 188, &pMonStatsLinker },
        { "pettype", 21, 0, 190, &sgtDataTables.pPetTypeLinker },
        { "summode", 13, 0, 191, &sgtDataTables.pMonModeLinker },
        { "petmax", 25, 0, 192, (void*)DATATBLS_SkillCalcLinker },
        { "sumskill1", 20, 0, 196, &sgtDataTables.pSkillsLinker },
        { "sumsk1calc", 25, 0, 208, (void*)DATATBLS_SkillCalcLinker },
        { "sumskill2", 20, 0, 198, &sgtDataTables.pSkillsLinker },
        { "sumsk2calc", 25, 0, 212, (void*)DATATBLS_SkillCalcLinker },
        { "sumskill3", 20, 0, 200, &sgtDataTables.pSkillsLinker },
        { "sumsk3calc", 25, 0, 216, (void*)DATATBLS_SkillCalcLinker },
        { "sumskill4", 20, 0, 202, &sgtDataTables.pSkillsLinker },
        { "sumsk4calc", 25, 0, 220, (void*)DATATBLS_SkillCalcLinker },
        { "sumskill5", 20, 0, 204, &sgtDataTables.pSkillsLinker },
        { "sumsk5calc", 25, 0, 224, (void*)DATATBLS_SkillCalcLinker },
        { "sumumod", 3, 0, 228, 0 },
        { "sumoverlay", 20, 0, 230, &sgtDataTables.pOverlayLinker },
        { "cltmissile", 20, 0, 232, &sgtDataTables.pMissilesLinker },
        { "cltmissilea", 20, 0, 234, &sgtDataTables.pMissilesLinker },
        { "cltmissileb", 20, 0, 236, &sgtDataTables.pMissilesLinker },
        { "cltmissilec", 20, 0, 238, &sgtDataTables.pMissilesLinker },
        { "cltmissiled", 20, 0, 240, &sgtDataTables.pMissilesLinker },
        { "cltstfunc", 3, 0, 242, 0 },
        { "cltdofunc", 3, 0, 244, 0 },
        { "cltprgfunc1", 3, 0, 246, 0 },
        { "cltprgfunc2", 3, 0, 248, 0 },
        { "cltprgfunc3", 3, 0, 250, 0 },
        { "stsuccessonly", 26, 12, 4, 0 },
        { "stsound", 20, 0, 252, &sgtDataTables.pSoundsLinker },
        { "stsoundclass", 20, 0, 254, &sgtDataTables.pSoundsLinker },
        { "stsounddelay", 26, 13, 4, 0 },
        { "weaponsnd", 26, 14, 4, 0 },
        { "dosound", 20, 0, 256, &sgtDataTables.pSoundsLinker },
        { "dosound a", 20, 0, 258, &sgtDataTables.pSoundsLinker },
        { "dosound b", 20, 0, 260, &sgtDataTables.pSoundsLinker },
        { "tgtsound", 20, 0, 266, &sgtDataTables.pSoundsLinker },
        { "tgtoverlay", 20, 0, 264, &sgtDataTables.pOverlayLinker },
        { "castoverlay", 20, 0, 262, &sgtDataTables.pOverlayLinker },
        { "cltoverlaya", 20, 0, 272, &sgtDataTables.pOverlayLinker },
        { "cltoverlayb", 20, 0, 274, &sgtDataTables.pOverlayLinker },
        { "prgsound", 20, 0, 270, &sgtDataTables.pSoundsLinker },
        { "prgoverlay", 20, 0, 268, &sgtDataTables.pOverlayLinker },
        { "cltcalc1", 25, 0, 276, (void*)DATATBLS_SkillCalcLinker },
        { "cltcalc2", 25, 0, 280, (void*)DATATBLS_SkillCalcLinker },
        { "cltcalc3", 25, 0, 284, (void*)DATATBLS_SkillCalcLinker },
        { "warp", 26, 38, 4, 0 },
        { "anim", 13, 0, 16, &sgtDataTables.pPlrModeLinker },
        { "seqtrans", 13, 0, 18, &sgtDataTables.pPlrModeLinker },
        { "monanim", 13, 0, 17, &sgtDataTables.pMonModeLinker },
        { "seqnum", 4, 0, 19, 0 },
        { "seqinput", 4, 0, 22, 0 },
        { "range", 13, 0, 20, &pRangeLinker },
        { "weapsel", 4, 0, 360, 0 },
        { "itypea1", 15, 0, 24, &sgtDataTables.pItemTypesLinker },
        { "itypea2", 15, 0, 26, &sgtDataTables.pItemTypesLinker },
        { "itypea3", 15, 0, 28, &sgtDataTables.pItemTypesLinker },
        { "etypea1", 15, 0, 36, &sgtDataTables.pItemTypesLinker },
        { "etypea2", 15, 0, 38, &sgtDataTables.pItemTypesLinker },
        { "itypeb1", 15, 0, 30, &sgtDataTables.pItemTypesLinker },
        { "itypeb2", 15, 0, 32, &sgtDataTables.pItemTypesLinker },
        { "itypeb3", 15, 0, 34, &sgtDataTables.pItemTypesLinker },
        { "etypeb1", 15, 0, 40, &sgtDataTables.pItemTypesLinker },
        { "etypeb2", 15, 0, 42, &sgtDataTables.pItemTypesLinker },
        { "maxlvl", 3, 0, 300, 0 },
        { "progressive", 26, 2, 4, 0 },
        { "finishing", 26, 3, 4, 0 },
        { "prgstack", 26, 7, 4, 0 },
        { "InTown", 26, 8, 4, 0 },
        { "ResultFlags", 3, 0, 302, 0 },
        { "HitFlags", 8, 0, 304, 0 },
        { "HitClass", 8, 0, 308, 0 },
        { "Kick", 26, 9, 4, 0 },
        { "passive", 26, 4, 4, 0 },
        { "aura", 26, 5, 4, 0 },
        { "periodic", 26, 6, 4, 0 },
        { "perdelay", 25, 0, 296, (void*)DATATBLS_SkillCalcLinker },
        { "general", 26, 35, 4, 0 },
        { "scroll", 26, 36, 4, 0 },
        { "ItemEffect", 3, 0, 362, 0 },
        { "ItemCltEffect", 3, 0, 364, 0 },
        { "ItemTgtDo", 26, 29, 4, 0 },
        { "ItemCheckStart", 26, 33, 4, 0 },
        { "ItemCltCheckStart", 26, 34, 4, 0 },
        { "ItemTarget", 4, 0, 288, 0 },
        { "ItemCastSound", 20, 0, 290, &sgtDataTables.pSoundsLinker },
        { "ItemCastOverlay", 20, 0, 292, &sgtDataTables.pOverlayLinker },
        { "InGame", 26, 10, 4, 0 },
        { "lineofsight", 4, 0, 399, 0 },
        { "attackrank", 4, 0, 398, 0 },
        { "noammo", 26, 16, 4, 0 },
        { "enhanceable", 26, 17, 4, 0 },
        { "durability", 26, 18, 4, 0 },
        { "UseAttackRate", 26, 19, 4, 0 },
        { "SelectProc", 4, 0, 21, 0 },
        { "TargetableOnly", 26, 20, 4, 0 },
        { "SearchEnemyXY", 26, 21, 4, 0 },
        { "SearchEnemyNear", 26, 22, 4, 0 },
        { "SearchOpenXY", 26, 23, 4, 0 },
        { "TargetCorpse", 26, 24, 4, 0 },
        { "TargetPet", 26, 25, 4, 0 },
        { "TargetAlly", 26, 26, 4, 0 },
        { "TargetItem", 26, 27, 4, 0 },
        { "AttackNoMana", 26, 28, 4, 0 },
        { "leftskill", 26, 30, 4, 0 },
        { "interrupt", 26, 31, 4, 0 },
        { "TgtPlaceCheck", 26, 32, 4, 0 },
        { "repeat", 26, 11, 4, 0 },
        { "skpoints", 25, 0, 368, (void*)DATATBLS_SkillCalcLinker },
        { "reqlevel", 3, 0, 372, 0 },
        { "reqstr", 3, 0, 374, 0 },
        { "reqdex", 3, 0, 376, 0 },
        { "reqint", 3, 0, 378, 0 },
        { "reqvit", 3, 0, 380, 0 },
        { "reqskill1", 20, 0, 382, &sgtDataTables.pSkillsLinker },
        { "reqskill2", 20, 0, 384, &sgtDataTables.pSkillsLinker },
        { "reqskill3", 20, 0, 386, &sgtDataTables.pSkillsLinker },
        { "delay", 25, 0, 400, (void*)DATATBLS_SkillCalcLinker },
        { "usemanaondo", 26, 37, 4, 0 },
        { "startmana", 3, 0, 388, 0 },
        { "minmana", 3, 0, 390, 0 },
        { "manashift", 3, 0, 392, 0 },
        { "mana", 3, 0, 394, 0 },
        { "lvlmana", 3, 0, 396, 0 },
        { "Param1", 2, 0, 328, 0 },
        { "Param2", 2, 0, 332, 0 },
        { "Param3", 2, 0, 336, 0 },
        { "Param4", 2, 0, 340, 0 },
        { "Param5", 2, 0, 344, 0 },
        { "Param6", 2, 0, 348, 0 },
        { "Param7", 2, 0, 352, 0 },
        { "Param8", 2, 0, 356, 0 },
        { "calc1", 25, 0, 312, (void*)DATATBLS_SkillCalcLinker },
        { "calc2", 25, 0, 316, (void*)DATATBLS_SkillCalcLinker },
        { "calc3", 25, 0, 320, (void*)DATATBLS_SkillCalcLinker },
        { "calc4", 25, 0, 324, (void*)DATATBLS_SkillCalcLinker },
        { "ToHit", 2, 0, 408, 0 },
        { "LevToHit", 2, 0, 412, 0 },
        { "ToHitCalc", 25, 0, 416, (void*)DATATBLS_SkillCalcLinker },
        { "HitShift", 4, 0, 420, 0 },
        { "SrcDam", 4, 0, 421, 0 },
        { "MinDam", 2, 0, 424, 0 },
        { "MinLevDam1", 2, 0, 432, 0 },
        { "MinLevDam2", 2, 0, 436, 0 },
        { "MinLevDam3", 2, 0, 440, 0 },
        { "MinLevDam4", 2, 0, 444, 0 },
        { "MinLevDam5", 2, 0, 448, 0 },
        { "MaxDam", 2, 0, 428, 0 },
        { "MaxLevDam1", 2, 0, 452, 0 },
        { "MaxLevDam2", 2, 0, 456, 0 },
        { "MaxLevDam3", 2, 0, 460, 0 },
        { "MaxLevDam4", 2, 0, 464, 0 },
        { "MaxLevDam5", 2, 0, 468, 0 },
        { "DmgSymPerCalc", 25, 0, 472, (void*)DATATBLS_SkillCalcLinker },
        { "EType", 13, 0, 476, &sgtDataTables.pElemTypesLinker },
        { "EMin", 2, 0, 480, 0 },
        { "EMinLev1", 2, 0, 488, 0 },
        { "EMinLev2", 2, 0, 492, 0 },
        { "EMinLev3", 2, 0, 496, 0 },
        { "EMinLev4", 2, 0, 500, 0 },
        { "EMinLev5", 2, 0, 504, 0 },
        { "EMax", 2, 0, 484, 0 },
        { "EMaxLev1", 2, 0, 508, 0 },
        { "EMaxLev2", 2, 0, 512, 0 },
        { "EMaxLev3", 2, 0, 516, 0 },
        { "EMaxLev4", 2, 0, 520, 0 },
        { "EMaxLev5", 2, 0, 524, 0 },
        { "EDmgSymPerCalc", 25, 0, 528, (void*)DATATBLS_SkillCalcLinker },
        { "ELen", 2, 0, 532, 0 },
        { "ELevLen1", 2, 0, 536, 0 },
        { "ELevLen2", 2, 0, 540, 0 },
        { "ELevLen3", 2, 0, 544, 0 },
        { "ELenSymPerCalc", 25, 0, 548, (void*)DATATBLS_SkillCalcLinker },
        { "restrict", 4, 0, 552, 0 },
        { "state1", 20, 0, 554, &sgtDataTables.pStatesLinker },
        { "state2", 20, 0, 556, &sgtDataTables.pStatesLinker },
        { "state3", 20, 0, 558, &sgtDataTables.pStatesLinker },
        { "aitype", 4, 0, 560, 0 },
        { "aibonus", 3, 0, 562, 0 },
        { "cost mult", 2, 0, 564, 0 },
        { "cost add", 2, 0, 568, 0 },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    if (gbCompileTxt)
    {
        pRangeLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 1311);
        FOG_AddLinkCode(pRangeLinker, 0x656E6F6E);
        FOG_AddLinkCode(pRangeLinker, 0x20683268);
        FOG_AddLinkCode(pRangeLinker, 0x20676E72);
        FOG_AddLinkCode(pRangeLinker, 0x68746F62);
        FOG_AddLinkCode(pRangeLinker, 0x20636F6C);

        D2BinFieldStrc pMonStatsTbl[] =
        {
            { "Id", 17, 0, 0, &pMonStatsLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        pMonStatsLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 1324);
        pMonStats = DATATBLS_CompileTxt(hArchive, "monstats", pMonStatsTbl, &nRecordCount, 2);

        D2BinFieldStrc pSkillDescLinkTbl[] =
        {
            { "skilldesc", 17, 0, 0, &pSkillDescLinker },
            { gszTxtField_end, 0, 0, 0, 0 },
        };
        pSkillDescLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 1333);
        pSkillDesc = DATATBLS_CompileTxt(hArchive, "skilldesc", pSkillDescLinkTbl, &nRecordCount, 2);
    }

    sgtDataTables.pSkillsLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 1340);
    sgtDataTables.pSkillsTxt = (D2SkillsTxt*)DATATBLS_CompileTxt(hArchive, "skills", pSkillsTbl, &sgtDataTables.nSkillsTxtRecordCount, sizeof(D2SkillsTxt));
    D2_ASSERT(sgtDataTables.nSkillsTxtRecordCount < 32767, 1342);

    sgtDataTables.nPassiveSkills = 0;

    sgtDataTables.pSkillDescLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 1346);
    sgtDataTables.pSkillDescTxt = (D2SkillDescTxt*)DATATBLS_CompileTxt(hArchive, "skilldesc", pSkillDescTbl, &sgtDataTables.nSkillDescTxtRecordCount, 288);
    D2_ASSERT(sgtDataTables.nSkillDescTxtRecordCount < 32767, 1348);

    if (gbCompileTxt)
    {
        FOG_FreeLinker(pRangeLinker);
        FOG_FreeLinker(pMonStatsLinker);
        DATATBLS_UnloadBin(pMonStats);
        FOG_FreeLinker(pSkillDescLinker);
        DATATBLS_UnloadBin(pSkillDesc);
    }

    DATATBLS_GetBinFileHandle(hArchive, "skillscode", &sgtDataTables.pSkillsCode, &sgtDataTables.nSkillsCodeSize, &sgtDataTables.nSkillsCodeSizeEx);
    DATATBLS_GetBinFileHandle(hArchive, "skilldesccode", &sgtDataTables.pSkillDescCode, &sgtDataTables.nSkillDescCodeSize, &sgtDataTables.nSkillDescCodeSizeEx);

    sgtDataTables.nClassSkillCount = (int*)FOG_AllocPool(0, 7 * sizeof(int), ".\\DATATBLS\\DataTbls.cpp", 1366, 0);
    for (int nClass = 0; nClass < 7; ++nClass)
    {
        sgtDataTables.nClassSkillCount[nClass] = 0;
    }

    int nSkillId;
    for (nSkillId = 0; nSkillId < sgtDataTables.nSkillsTxtRecordCount; ++nSkillId)
    {
        pSkillsTxtRecord = &sgtDataTables.pSkillsTxt[nSkillId];
        if (pSkillsTxtRecord->nCharClass >= 0 && pSkillsTxtRecord->nCharClass < 7)
        {
            ++sgtDataTables.nClassSkillCount[pSkillsTxtRecord->nCharClass];
        }

        if (nSkillId > 0)
        {
            if (pSkillsTxtRecord->nPassiveState < 0)
            {
                goto NextSkill;
            }
        }
        else
        {
            if (pSkillsTxtRecord->nPassiveState < 0)
            {
                goto NextSkill;
            }
        }
        ++sgtDataTables.nPassiveSkills;
NextSkill:
        ;
    }

    sgtDataTables.nHighestClassSkillCount = 0;
    for (int nClass = 0; nClass < 7; ++nClass)
    {
        if (sgtDataTables.nClassSkillCount[nClass] > sgtDataTables.nHighestClassSkillCount)
        {
            sgtDataTables.nHighestClassSkillCount = sgtDataTables.nClassSkillCount[nClass];
        }
    }

    sgtDataTables.nClassSkillList = (short*)FOG_AllocPool(0, sizeof(short) * 7 * sgtDataTables.nHighestClassSkillCount, ".\\DATATBLS\\DataTbls.cpp", 1398, 0);
    memset(sgtDataTables.nClassSkillList, 0, sizeof(short) * 7 * sgtDataTables.nHighestClassSkillCount);

    for (int nClass = 0; nClass < 7; ++nClass)
    {
        sgtDataTables.nClassSkillCount[nClass] = 0;
    }

    sgtDataTables.pPassiveSkills = (unsigned short*)FOG_AllocPool(0, sizeof(short) * sgtDataTables.nPassiveSkills, ".\\DATATBLS\\DataTbls.cpp", 1402, 0);
    memset(sgtDataTables.pPassiveSkills, 0, sizeof(short) * sgtDataTables.nPassiveSkills);
    sgtDataTables.nPassiveSkills = 0;

    for (int i = 0; i < sgtDataTables.nSkillsTxtRecordCount; ++i)
    {
        pSkillsTxtRecord = &sgtDataTables.pSkillsTxt[i];
        if (pSkillsTxtRecord->nCharClass >= 0 && pSkillsTxtRecord->nCharClass < 7)
        {
            sgtDataTables.nClassSkillList[pSkillsTxtRecord->nCharClass * sgtDataTables.nHighestClassSkillCount + sgtDataTables.nClassSkillCount[pSkillsTxtRecord->nCharClass]] = i;
            ++sgtDataTables.nClassSkillCount[pSkillsTxtRecord->nCharClass];
        }

        if (pSkillsTxtRecord->nPassiveState >= 0)
        {
            sgtDataTables.pPassiveSkills[sgtDataTables.nPassiveSkills] = i;
            ++sgtDataTables.nPassiveSkills;
        }
    }

    for (nSkillId = 0; nSkillId < sgtDataTables.nSkillsTxtRecordCount; ++nSkillId)
    {
        if (sgtDataTables.pSkillsTxt[nSkillId].nPetType >= 0 && sgtDataTables.pSkillsTxt[nSkillId].nPetType < sgtDataTables.nPetTypeTxtRecordCount)
        {
            D2PetTypeTxt* pPetTypeTxtRecord = &sgtDataTables.pPetTypeTxt[sgtDataTables.pSkillsTxt[nSkillId].nPetType];
            if (pPetTypeTxtRecord->nSkillCount < 15)
            {
                pPetTypeTxtRecord->wSkillIds[pPetTypeTxtRecord->nSkillCount] = nSkillId;
                ++pPetTypeTxtRecord->nSkillCount;
            }
        }
    }
}

// 0x00617C20
void __fastcall DATATBLS_LoadSkills(void* hArchive) {
 DATATBLS_LoadSkills_SkillDescTxt(hArchive);
}

// 0x00617C30
void __fastcall DATATBLS_UnloadSkills_SkillDescTxt()
{
    if (sgtDataTables.nClassSkillCount)
    {
        FOG_FreePool(0, sgtDataTables.nClassSkillCount, ".\\DATATBLS\\DataTbls.cpp", 0x5B8, 0);
        sgtDataTables.nClassSkillCount = 0;
    }
    if (sgtDataTables.nClassSkillList)
    {
        FOG_FreePool(0, sgtDataTables.nClassSkillList, ".\\DATATBLS\\DataTbls.cpp", 0x5BE, 0);
        sgtDataTables.nClassSkillList = 0;
    }
    sgtDataTables.nHighestClassSkillCount = 0;
    if (sgtDataTables.pPassiveSkills)
    {
        FOG_FreePool(0, sgtDataTables.pPassiveSkills, ".\\DATATBLS\\DataTbls.cpp", 0x5C5, 0);
        sgtDataTables.pPassiveSkills = 0;
    }
    sgtDataTables.nPassiveSkills = 0;
    if (sgtDataTables.pSkillsCode)
    {
        FOG_FreePool(0, sgtDataTables.pSkillsCode, ".\\DATATBLS\\DataTbls.cpp", 0x5CC, 0);
        sgtDataTables.pSkillsCode = 0;
    }
    sgtDataTables.nSkillsCodeSize = 0;
    sgtDataTables.nSkillsCodeSizeEx = 0;
    if (sgtDataTables.pSkillDescCode)
    {
        FOG_FreePool(0, sgtDataTables.pSkillDescCode, ".\\DATATBLS\\DataTbls.cpp", 0x5D4, 0);
        sgtDataTables.pSkillDescCode = 0;
    }
    sgtDataTables.nSkillDescCodeSize = 0;
    sgtDataTables.nSkillDescCodeSizeEx = 0;
    DATATBLS_UnloadBinInline(sgtDataTables.pSkillsTxt);
    FOG_FreeLinker(sgtDataTables.pSkillsLinker);
    sgtDataTables.nSkillsTxtRecordCount = 0;
    DATATBLS_UnloadBinInline(sgtDataTables.pSkillDescTxt);
    FOG_FreeLinker(sgtDataTables.pSkillDescLinker);
    sgtDataTables.nSkillDescTxtRecordCount = 0;
}

// 0x00617D90
void __stdcall DATATBLS_LoadDifficultyLevelsTxt(void* hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { "ResistPenalty", 2, 0, 0, 0 },
        { "DeathExpPenalty", 2, 0, 4, 0 },
        { "UberCodeOddsNormal", 2, 0, 8, 0 },
        { "UberCodeOddsGood", 2, 0, 12, 0 },
        { "UltraCodeOddsNormal", 2, 0, 32, 0 },
        { "UltraCodeOddsGood", 2, 0, 36, 0 },
        { "LifeStealDivisor", 2, 0, 40, 0 },
        { "ManaStealDivisor", 2, 0, 44, 0 },
        { "MonsterSkillBonus", 2, 0, 16, 0 },
        { "MonsterFreezeDivisor", 2, 0, 20, 0 },
        { "MonsterColdDivisor", 2, 0, 24, 0 },
        { "AiCurseDivisor", 2, 0, 28, 0 },
        { "UniqueDamageBonus", 2, 0, 48, 0 },
        { "ChampionDamageBonus", 2, 0, 52, 0 },
        { "HireableBossDamagePercent", 2, 0, 56, 0 },
        { "MonsterCEDamagePercent", 2, 0, 60, 0 },
        { "StaticFieldMin", 2, 0, 64, 0 },
        { "GambleRare", 2, 0, 68, 0 },
        { "GambleSet", 2, 0, 72, 0 },
        { "GambleUnique", 2, 0, 76, 0 },
        { "GambleUber", 2, 0, 80, 0 },
        { "GambleUltra", 2, 0, 84, 0 },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    sgtDataTables.pDifficultyLevelsTxt = (D2DifficultyLevelsTxt*)DATATBLS_CompileTxt(hArchive, "difficultylevels", pTbl, &sgtDataTables.nDifficultyLevelsTxtRecordCount, 88);
    TBL_ASSERT(sgtDataTables.nDifficultyLevelsTxtRecordCount == 3, 1567);
}

// 0x00618100
void __fastcall DATATBLS_LoadStatesTxt(void* hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { "state", TXTFIELD_NAMETOINDEX, 0, 0, &sgtDataTables.pStatesLinker },
        { "group", TXTFIELD_WORD, 0, 30, 0 },
        { "nosend", TXTFIELD_BIT, 0, 16, 0 },
        { "hide", TXTFIELD_BIT, 2, 16, 0 },
        { "transform", TXTFIELD_BIT, 3, 16, 0 },
        { "aura", TXTFIELD_BIT, 1, 16, 0 },
        { "pgsv", TXTFIELD_BIT, 4, 16, 0 },
        { "active", TXTFIELD_BIT, 5, 16, 0 },
        { "remhit", TXTFIELD_BIT, 6, 16, 0 },
        { "damblue", TXTFIELD_BIT, 7, 16, 0 },
        { "damred", TXTFIELD_BIT, 8, 16, 0 },
        { "attblue", TXTFIELD_BIT, 9, 16, 0 },
        { "attred", TXTFIELD_BIT, 10, 16, 0 },
        { "curse", TXTFIELD_BIT, 11, 16, 0 },
        { "curable", TXTFIELD_BIT, 12, 16, 0 },
        { "plrstaydeath", TXTFIELD_BIT, 13, 16, 0 },
        { "monstaydeath", TXTFIELD_BIT, 14, 16, 0 },
        { "bossstaydeath", TXTFIELD_BIT, 15, 16, 0 },
        { "disguise", TXTFIELD_BIT, 16, 16, 0 },
        { "bossinv", TXTFIELD_BIT, 37, 16, 0 },
        { "meleeonly", TXTFIELD_BIT, 38, 16, 0 },
        { "restrict", TXTFIELD_BIT, 17, 16, 0 },
        { "blue", TXTFIELD_BIT, 18, 16, 0 },
        { "armblue", TXTFIELD_BIT, 19, 16, 0 },
        { "rfblue", TXTFIELD_BIT, 20, 16, 0 },
        { "rcblue", TXTFIELD_BIT, 21, 16, 0 },
        { "rlblue", TXTFIELD_BIT, 22, 16, 0 },
        { "rpblue", TXTFIELD_BIT, 23, 16, 0 },
        { "stambarblue", TXTFIELD_BIT, 24, 16, 0 },
        { "armred", TXTFIELD_BIT, 25, 16, 0 },
        { "rfred", TXTFIELD_BIT, 26, 16, 0 },
        { "rcred", TXTFIELD_BIT, 27, 16, 0 },
        { "rlred", TXTFIELD_BIT, 28, 16, 0 },
        { "rpred", TXTFIELD_BIT, 29, 16, 0 },
        { "exp", TXTFIELD_BIT, 30, 16, 0 },
        { "shatter", TXTFIELD_BIT, 31, 16, 0 },
        { "life", TXTFIELD_BIT, 32, 16, 0 },
        { "udead", TXTFIELD_BIT, 33, 16, 0 },
        { "green", TXTFIELD_BIT, 34, 16, 0 },
        { "nooverlays", TXTFIELD_BIT, 35, 16, 0 },
        { "notondead", TXTFIELD_BIT, 39, 16, 0 },
        { "noclear", TXTFIELD_BIT, 36, 16, 0 },
        { "overlay1", TXTFIELD_NAMETOWORD, 0, 2, &sgtDataTables.pOverlayLinker },
        { "overlay2", TXTFIELD_NAMETOWORD, 0, 4, &sgtDataTables.pOverlayLinker },
        { "overlay3", TXTFIELD_NAMETOWORD, 0, 6, &sgtDataTables.pOverlayLinker },
        { "overlay4", TXTFIELD_NAMETOWORD, 0, 8, &sgtDataTables.pOverlayLinker },
        { "pgsvoverlay", TXTFIELD_NAMETOWORD, 0, 14, &sgtDataTables.pOverlayLinker },
        { "castoverlay", TXTFIELD_NAMETOWORD, 0, 10, &sgtDataTables.pOverlayLinker },
        { "removerlay", TXTFIELD_NAMETOWORD, 0, 12, &sgtDataTables.pOverlayLinker },
        { "stat", TXTFIELD_NAMETOWORD, 0, 24, &sgtDataTables.pItemStatCostLinker },
        { "setfunc", TXTFIELD_WORD, 0, 26, 0 },
        { "remfunc", TXTFIELD_WORD, 0, 28, 0 },
        { "missile", TXTFIELD_NAMETOWORD, 0, 58, &sgtDataTables.pMissilesLinker },
        { "skill", TXTFIELD_NAMETOWORD, 0, 56, &sgtDataTables.pSkillCodeLinker },
        { "colorpri", TXTFIELD_BYTE, 0, 32, 0 },
        { "colorshift", TXTFIELD_BYTE, 0, 33, 0 },
        { "light-r", TXTFIELD_BYTE, 0, 34, 0 },
        { "light-g", TXTFIELD_BYTE, 0, 35, 0 },
        { "light-b", TXTFIELD_BYTE, 0, 36, 0 },
        { "onsound", TXTFIELD_NAMETOWORD, 0, 38, &sgtDataTables.pSoundsLinker },
        { "offsound", TXTFIELD_NAMETOWORD, 0, 40, &sgtDataTables.pSoundsLinker },
        { "itemtype", TXTFIELD_CODETOWORD, 0, 42, &sgtDataTables.pItemTypesLinker },
        { "itemtrans", TXTFIELD_CODETOBYTE, 0, 44, &sgtDataTables.pColorsLinker },
        { "gfxtype", TXTFIELD_BYTE, 0, 45, 0 },
        { "gfxclass", TXTFIELD_WORD, 0, 46, 0 },
        { "cltevent", TXTFIELD_NAMETOWORD, 0, 48, &sgtDataTables.pEventsLinker },
        { "clteventfunc", TXTFIELD_WORD, 0, 50, 0 },
        { "cltactivefunc", TXTFIELD_WORD, 0, 52, 0 },
        { "srvactivefunc", TXTFIELD_WORD, 0, 54, 0 },
        { gszTxtField_end, TXTFIELD_NONE, 0, 0, 0 },
    };

    sgtDataTables.pStatesLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 1735);
    sgtDataTables.pStatesTxt = (D2StatesTxt*)DATATBLS_CompileTxt(hArchive, "states", pTbl, &sgtDataTables.nStatesTxtRecordCount, sizeof(D2StatesTxt));

    D2_ASSERT(sgtDataTables.nStatesTxtRecordCount < 256, 1737);

    unsigned int nMaskSize = sizeof(unsigned int) * ((sgtDataTables.nStatesTxtRecordCount + 32 - 1) / 32);
    unsigned int nSize = 40 * nMaskSize;
    sgtDataTables.pStateMasks = (unsigned int*)FOG_AllocPool(0, nSize, ".\\DATATBLS\\DataTbls.cpp", 1742, 0);
    memset(sgtDataTables.pStateMasks, 0, nSize);

    for (int i = 0; i < 40; ++i)
    {
        sgtDataTables.fStateMasks[i] = &sgtDataTables.pStateMasks[i * (nMaskSize / sizeof(unsigned int))];
        DATATBLS_BuildStateMask(sgtDataTables.fStateMasks[i], i);
    }

    DATATBLS_BuildStateListByFlag(&sgtDataTables.pProgressiveStates, &sgtDataTables.nProgressiveStates, 4);
    DATATBLS_BuildStateListByFlag(&sgtDataTables.pCurseStates, &sgtDataTables.nCurseStates, 11);
    DATATBLS_BuildStateListByFlag(&sgtDataTables.pTransformStates, &sgtDataTables.nTransformStates, 16);
    DATATBLS_BuildStateListByFlag(&sgtDataTables.pActionStates, &sgtDataTables.nActionStates, 5);
    DATATBLS_BuildStateListByField(&sgtDataTables.pColourStates, &sgtDataTables.nColourStates, 42);
}

// 0x00618C90
void __fastcall DATATBLS_UnloadStatesTxt()
{
    if (sgtDataTables.pStateMasks)
    {
        FOG_FreePool(0, sgtDataTables.pStateMasks, ".\\DATATBLS\\DataTbls.cpp", 0x6E8, 0);
        sgtDataTables.pStateMasks = 0;
    }
    if (sgtDataTables.pProgressiveStates)
    {
        FOG_FreePool(0, sgtDataTables.pProgressiveStates, ".\\DATATBLS\\DataTbls.cpp", 0x6ED, 0);
        sgtDataTables.pProgressiveStates = 0;
    }
    if (sgtDataTables.pCurseStates)
    {
        FOG_FreePool(0, sgtDataTables.pCurseStates, ".\\DATATBLS\\DataTbls.cpp", 0x6F2, 0);
        sgtDataTables.pCurseStates = 0;
    }
    if (sgtDataTables.pTransformStates)
    {
        FOG_FreePool(0, sgtDataTables.pTransformStates, ".\\DATATBLS\\DataTbls.cpp", 0x6F7, 0);
        sgtDataTables.pTransformStates = 0;
    }
    if (sgtDataTables.pActionStates)
    {
        FOG_FreePool(0, sgtDataTables.pActionStates, ".\\DATATBLS\\DataTbls.cpp", 0x6FC, 0);
        sgtDataTables.pActionStates = 0;
    }
    memset(sgtDataTables.fStateMasks, 0, sizeof(sgtDataTables.fStateMasks));
    DATATBLS_UnloadBinInline(sgtDataTables.pStatesTxt);
    FOG_FreeLinker(sgtDataTables.pStatesLinker);
}

// 0x00618D90
void __fastcall DATATBLS_LoadPetTypeTxt(void* hArchive)
{
    D2BinFieldStrc pTbl[] =
    {
        { "pet type", 18, 0, 0, &sgtDataTables.pPetTypeLinker },
        { "group", 3, 0, 8, 0 },
        { "basemax", 3, 0, 10, 0 },
        { "warp", 26, 0, 4, 0 },
        { "range", 26, 1, 4, 0 },
        { "partysend", 26, 2, 4, 0 },
        { "unsummon", 26, 3, 4, 0 },
        { "automap", 26, 4, 4, 0 },
        { "drawhp", 26, 5, 4, 0 },
        { "icontype", 4, 0, 14, 0 },
        { "baseicon", 1, 32, 15, 0 },
        { "mclass1", 3, 0, 178, 0 },
        { "micon1", 1, 32, 47, 0 },
        { "mclass2", 3, 0, 180, 0 },
        { "micon2", 1, 32, 79, 0 },
        { "mclass3", 3, 0, 182, 0 },
        { "micon3", 1, 32, 111, 0 },
        { "mclass4", 3, 0, 184, 0 },
        { "micon4", 1, 32, 143, 0 },
        { "name", 22, 0, 12, (void*)DATATBLS_GetStringIdFromReferenceString },
        { gszTxtField_end, 0, 0, 0, 0 },
    };

    sgtDataTables.pPetTypeLinker = FOG_AllocLinker(".\\DATATBLS\\DataTbls.cpp", 1833);
    sgtDataTables.pPetTypeTxt = (D2PetTypeTxt*)DATATBLS_CompileTxt(hArchive, "pettype", pTbl, &sgtDataTables.nPetTypeTxtRecordCount, 224);
    TBL_ASSERT(sgtDataTables.nPetTypeTxtRecordCount < 256, 1835);
    sgtDataTables.nPetTypeTxtRecordCount = sgtDataTables.nPetTypeTxtRecordCount <= 0 ? 0 : sgtDataTables.nPetTypeTxtRecordCount;
    if (sgtDataTables.nPetTypeTxtRecordCount >= 256)
    {
        sgtDataTables.nPetTypeTxtRecordCount = 256;
    }
}

// 0x00619100
void __fastcall DATATBLS_UnloadPetTypeTxt()
{
    DATATBLS_UnloadBinInline(sgtDataTables.pPetTypeTxt);
    FOG_FreeLinker(sgtDataTables.pPetTypeLinker);
}

// 0x00619140
void __stdcall DATATBLS_UnloadAllBins()
{
    DATATBLS_UnloadCompCodeAndCompileBins();
    DATATBLS_UnloadBinInline(sgtDataTables.pCharStatsTxt);
    DATATBLS_UnloadMissilesTxt();
    DATATBLS_UnloadOverlayTxt();
    DATATBLS_UnloadSkills_SkillDescTxt();
    DATATBLS_UnloadItemStatCostTxt();
    DATATBLS_UnloadStatesTxt();
    DATATBLS_UnloadBinInline(sgtDataTables.pPetTypeTxt);
    FOG_FreeLinker(sgtDataTables.pPetTypeLinker);
    DATATBLS_UnloadItemsTxt();
    DATATBLS_UnloadPropertiesTxt();
    DATATBLS_UnloadMagicSuffix_Prefix_AutomagicTxt();
    DATATBLS_UnloadRareSuffix_PrefixTxt();
    DATATBLS_UnloadUniqueItemsTxt();
    DATATBLS_UnloadSets_SetItemsTxt();
    DATATBLS_UnloadQualityItemsTxt();
    DATATBLS_UnloadLowQualityItemsTxt();
    DATATBLS_UnloadGemsTxt();
    DATATBLS_UnloadBooksTxt();
    DATATBLS_UnloadItemRatioTxt();
    DATATBLS_UnloadGambleTxt();
    DATATBLS_UnloadItemTypesTxt();
    DATATBLS_FreeMonTypeTxt();
    DATATBLS_UnloadPlrMode_Type_MonMode_ObjMode_Type_Composit_ArmtypeTxt();
    DATATBLS_UnloadBinInline(sgtDataTables.pExperienceTxt);
    DATATBLS_UnloadAnimDataD2(sgtDataTables.pAnimData);
    DATATBLS_UnloadSomeMonsterTxts();
    DATATBLS_UnloadLevelsTxt();
    DATATBLS_UnloadLevelDefsBin();
    DATATBLS_UnloadLevelTypesTxt();
    DATATBLS_UnloadLvlPrestTxt();
    DATATBLS_UnloadLvlWarpTxt();
    DATATBLS_UnloadLvlMazeTxt();
    DATATBLS_FreeGlobalTileLibraryHash();
    DATATBLS_UnloadLvlSubTxt();
    DATATBLS_FreeAutomap();
    DATATBLS_UnloadObjectsTxt();
    DATATBLS_UnloadObjGroupTxt();
    DATATBLS_UnloadShrinesTxt();
    DATATBLS_UnloadInventoryTxt();
    DATATBLS_UnloadRunesTxt();
    DATATBLS_FreeCollisionFieldTable();
    DATATBLS_UnloadBeltsTxt();
    DATATBLS_UnloadMonItemPercentTxt();
    DATATBLS_UnloadArenaTxt();
    DATATBLS_UnloadCubeMainTxt();
    DATATBLS_UnloadCharTemplateTxt();
    D2COMMON_10916_Return();
    DATATBLS_UnloadBinInline(sgtDataTables.pDifficultyLevelsTxt);
}

// 0x00619300
void __stdcall DataTablesInitAll(void* hArchive, int bLoadFiles, int extra)
{
    DATATBLS_LoadSomeTxts(hArchive);
    DATATBLS_LoadItemTypesTxt(hArchive);
    DATATBLS_LoadMonTypeTxt(hArchive);
    DATATBLS_LoadSoundsTxt(hArchive);
    DATATBLS_LoadPetTypeTxt(hArchive);
    DATATBLS_LoadOverlayTxt(hArchive);
    DATATBLS_LoadItemStatCostTxt(hArchive);
    DATATBLS_LoadPropertiesTxt(hArchive);
    DATATBLS_LoadMissilesTxt(hArchive);
    DATATBLS_LoadStatesTxt(hArchive);
    DATATBLS_LoadSkills_SkillDescTxt(hArchive);
    DATATBLS_LoadCharStatsTxt(hArchive);
    DATATBLS_LoadArenaTxt(hArchive);
    DATATBLS_LoadCharTemplateTxt(hArchive);
    DATATBLS_LoadItemsTxt(hArchive);
    DATATBLS_LoadMagicSuffix_Prefix_AutomagicTxt(hArchive);
    DATATBLS_LoadRareSuffix_PrefixTxt(hArchive);
    DATATBLS_LoadUniqueItemsTxt(hArchive);
    DATATBLS_LoadSets_SetItemsTxt(hArchive);
    DATATBLS_LoadGemsTxt(hArchive);
    DATATBLS_LoadBooksTxt(hArchive);
    DATATBLS_LoadQualityItemsTxt(hArchive);
    DATATBLS_LoadLowQualityItemsTxt(hArchive);
    DATATBLS_LoadRunesTxt(hArchive);
    DATATBLS_LoadItemRatioTxt(hArchive);
    DATATBLS_LoadGambleTxt(hArchive);
    DATATBLS_LoadPlrType_ModeTxt(hArchive);
    DATATBLS_LoadMonModeTxt(hArchive);
    DATATBLS_LoadObjType_ModeTxt(hArchive);
    DATATBLS_LoadCompositTxt(hArchive);
    DATATBLS_LoadArmTypeTxt(hArchive);
    DATATBLS_LoadExperienceTxt(hArchive);
    sgtDataTables.pAnimData = DATATBLS_LoadAnimDataD2(hArchive);
    DATATBLS_LoadSomeMonsterTxts(hArchive);
    DATATBLS_LoadLevelsTxt(hArchive);
    DATATBLS_LoadLevelDefsBin(hArchive);
    DATATBLS_LoadLevelTypesTxt(hArchive);
    if (bLoadFiles)
    {
        DATATBLS_AllocGlobalTileLibraryHash(hArchive);
    }
    DATATBLS_LoadLvlPrestTxt(hArchive, bLoadFiles);
    DATATBLS_LoadLvlWarpTxt(hArchive);
    DATATBLS_LoadLvlMazeTxt(hArchive);
    DATATBLS_LoadLvlSubTxt(hArchive, bLoadFiles, extra);
    DATATBLS_LoadAutomapTxt(hArchive);
    DATATBLS_LoadObjectsTxt(hArchive);
    DATATBLS_LoadObjGroupTxt(hArchive);
    DATATBLS_LoadShrinesTxt(hArchive);
    DATATBLS_LoadInventoryTxt(hArchive);
    DATATBLS_LoadExpFieldD2(hArchive);
    DATATBLS_LoadBeltsTxt(hArchive);
    DATATBLS_LoadMonItemPercentTxt(hArchive);
    sub_0066A270_Nop(hArchive);
    DATATBLS_LoadCubeMainTxt(hArchive);
    DATATBLS_LoadDifficultyLevelsTxt(hArchive);
    DATATBLS_UnloadSoundsTxt();
}

// 0x00625560
int __stdcall STATLIST_GetUnitStatBonus(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit->pStatListEx)
    {
        return 0;
    }

    D2StatListStrc* pStatList = pUnit->pStatListEx;
    int nValue = STATLIST_GetTotalStatValue(pStatList, nStatId, nLayer);
    return nValue - STATLIST_GetBaseStatValue(pStatList, nStatId, nLayer);
}

// 0x00611D10
D2CharStatsTxt* __fastcall DATATBLS_GetCharstatsTxtTable()
{
    return sgtDataTables.pCharStatsTxt;
}

// 0x00611D20
D2AnimDataTableStrc* __fastcall DATATBLS_GetAnimData()
{
    return sgtDataTables.pAnimData;
}

extern "C" const char* gData_007442C8[15] = { // 0x007442C8
    "English",
    "Spanish",
    "German",
    "French",
    "Portuguese",
    "Italian",
    "Japanese",
    "Korean",
    "Simplified Chinese",
    "Traditional Chinese",
    "Polish",
    "Russian",
    "English with Korean Chat",
    "Unknown",
    "14"
};

D2DataTablesStrc* sgptDataTables = &sgtDataTables; // 0x00744304

int DATATBLS_LoadFromBin = 1; // 0x00744308

extern "C" const char* gData_0074430C[11] = { // 0x0074430C
    "English",
    "Spanish",
    "German",
    "French",
    "Portuguese",
    "Italian",
    "Japanese",
    "Korean",
    "Simplified Chinese",
    "Traditional Chinese",
    "Polish"
};

extern "C" const char* gData_00744338[4] = { "Russian", "English with Korean Chat", "Unknown", "14" }; // 0x00744338
