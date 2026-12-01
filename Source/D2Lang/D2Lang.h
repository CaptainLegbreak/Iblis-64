#pragma once

#include "D2LangTypes.h"

struct D2LangCharMapEntryStrc;
struct Unicode;

const Unicode* __fastcall STRTABLE_GetStringFromTable(D2TblHeaderStrc* pTable, void* pIndex, unsigned short nIndex); // 0x00524930
extern "C" char* __cdecl _ultoa(unsigned long nValue, char* szOut, int nRadix); // 0x00687652
extern "C" const char gszEmptyAssertText; // 0x006CC837
extern "C" const char gszStar[]; // 0x006D5830
extern "C" const char* __cdecl FOG_GetReturnAddress(); // 0x00408090
extern "C" int __cdecl sprintf(char* szDest, const char* szFormat, ...); // 0x006823FD
extern D2LangCharMapEntryStrc* gpCharMap; // 0x00882B24
extern unsigned short gawToUpperTable[0x100]; // 0x00730578
int __cdecl STRTABLE_GetLanguage(); // 0x00525150
int __fastcall FOG_Free(void* pFree, const char* szFile, int nLine, int n0); // 0x0040B3C0
void* __fastcall FOG_Alloc(int nSize, const char* szFile, int nLine, int n0); // 0x0040B380
void* __fastcall sub_00517079(void* hArchive, const char* szPath, int* pSize, const char* szFile, int nLine); // 0x00517079

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

struct D2LangCharMapEntryStrc
{
    unsigned short wValue;
    unsigned short wChar;
};

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
typedef D2_SIZE_T size_t;

Unicode* __fastcall sub_00526F20_ToUnicode(Unicode* pDst, const char* szSrc, int nMaxLength); // 0x00526F20
extern "C" void* __cdecl bsearch(const void* pKey, const void* pBase, D2_SIZE_T nCount, D2_SIZE_T nSize, int (__cdecl* pfCompare)(const void*, const void*)); // 0x006881B1
extern D2LangByteRangeStrc* gpLeadByteRanges; // 0x00882B28
extern unsigned short* gpCharMapIndex; // 0x00882B2C
int __cdecl UNISYS_CompareKey(const void* pLeft, const void* pRight); // 0x00527AE0

Unicode* __fastcall UNICODE_ToUnicode(Unicode* pDest, const char* szSource, int nLength); // 0x00526320
Unicode* __fastcall sub_005267E0(Unicode* pDest, const Unicode* pSource); // 0x005267E0
int __fastcall UNICODE_StrLen(const Unicode* pString); // 0x00526800
char* __fastcall UNICODE_ToAscii(char* szDest, const Unicode* pSource, int nCount); // 0x00526F70
void __cdecl UNISYS_FreeCodePageTables(); // 0x00527720
int __fastcall UNISYS_LoadSysMap(void* hArchive, const char* szPath); // 0x00527790
int __fastcall UNISYS_GetCodePageCharCount(const char* szSrc, int nCount); // 0x00527D50
