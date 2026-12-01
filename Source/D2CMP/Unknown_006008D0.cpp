#include "D2CMP.h"
#include "D2DrlgMaps.h"
#include "D2CmpCache.h"
#include "D2HellApi.h"

struct D2TileLibraryEntryStrc;
struct D2TileLibraryHeaderStrc;
struct D2TileRecordStrc;

typedef void (__fastcall* TILEFN)(D2TileLibraryEntryStrc* pTile, void* pArg);

extern "C" const char gszPalShiftGrey[]; // 0x006DCDA0
extern "C" const char gszPalShiftGrey2[]; // 0x006DCD98
extern "C" const char gszTxtField_gold[]; // 0x006DCD90
extern "C" const char gszPalShiftBrown[]; // 0x006DCD88
extern "C" const char gszPalShiftGreyBrown[]; // 0x006DCD7C
extern "C" const char gszPalShiftInvGrey[]; // 0x006DCD74
extern "C" const char gszPalShiftInvGrey2[]; // 0x006DCD68
extern "C" const char gszPalShiftInvGreyBrown[]; // 0x006DCD58
void __fastcall D2CMP_LoadItemPalShift(const char* szName, int nIndex); // 0x006009C0

extern "C" const char gszEmptyAssertText;                                                                   // 0x006CC837
extern "C" const char* __cdecl FOG_GetReturnAddress();                                                      // 0x00408090
extern "C" void __cdecl FOG_DisplayHalt(const char* szText, const char* szFile, int nLine);                   // 0x00408A60
extern "C" __declspec(noreturn) void __cdecl exit(int nCode);                                               // 0x00681E09
#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize);
extern "C" char* __cdecl strcpy(char* szDest, const char* szSource);
extern "C" char* __cdecl strcat(char* szDest, const char* szSource);
unsigned char gaItemShiftMaps[9][105][256];                                                                 // 0x008ADBB8

static D2TileRecordStrc* gpTileRecords; // 0x008ADBB4

// 0x006008D0
int __stdcall D2CMPIterateAllTiles(TILEFN pfnTile, void* pArg)
{
    D2TileRecordStrc* pRecord = gpTileRecords;
    int nCount = 0;
    if (!pfnTile)
    {
        return 0;
    }

    for (; pRecord; pRecord = pRecord->pPrev)
    {
        D2TileLibraryHeaderStrc* pLibrary = pRecord->pLibrary;
        for (int i = 0; i < pLibrary->nTiles; ++i)
        {
            pfnTile(&pLibrary->pFirst[i], pArg);
            ++nCount;
        }
    }

    return nCount;
}

// The original builds this function without optimization (its code keeps every value on the stack), as it does
// PALSHIFT_LoadPalShift in D2Client.
#pragma optimize("", off)
// 0x006009C0
void __fastcall D2CMP_LoadItemPalShift(const char* szName, int nIndex)
{
    void* hFile;
    unsigned int nSize;

    {
        char szPath[0x100];

        strcpy(szPath, "Data\\Global\\Items\\Palette\\");
        strcat(szPath, szName);
        strcat(szPath, ".dat");
        nSize = 0x1500;
        if (!ARCHIVE_OpenFile(0, szPath, &hFile, 1))
        {
            D2_ASSERT(0, 0x39);
            memset(gaItemShiftMaps[nIndex], 0, nSize);
        }
        else
        {
            ARCHIVE_ReadFileToBuffer(0, hFile, gaItemShiftMaps[nIndex], nSize);
            ARCHIVE_CloseFile(0, hFile);
        }
    }
}
#pragma optimize("", on)

// 0x00600B80
void __cdecl D2CMP_LoadItemPalShifts()
{
    D2CMP_LoadItemPalShift("grey", 1);
    D2CMP_LoadItemPalShift("grey2", 2);
    D2CMP_LoadItemPalShift("gold", 3);
    D2CMP_LoadItemPalShift("brown", 4);
    D2CMP_LoadItemPalShift("greybrown", 5);
    D2CMP_LoadItemPalShift("invgrey", 6);
    D2CMP_LoadItemPalShift("invgrey2", 7);
    D2CMP_LoadItemPalShift("invgreybrown", 8);
}
