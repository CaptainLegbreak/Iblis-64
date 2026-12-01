#pragma once
// D2Lang's exports that the other modules call; included only by the units that use it.

struct D2PoolSystemStrc;
struct Unicode;

int __stdcall STRTABLE_GetSystemLanguage(); // 0x005251C0
void __stdcall STR_GroupUint64DigitsWithSuffix(Unicode* pOut, unsigned __int64 nValue, int nSize); // 0x005255C0
int __fastcall STRTABLE_LoadStringTables(D2PoolSystemStrc* pMemPool, const char* szLanguage, int bExpansion); // 0x005259C0
int __fastcall UNICODE_UnicodeCharUtf8Length(const Unicode* pChar); // 0x005262F0
int __fastcall UNICODE_StrLen(const Unicode* pString); // 0x00526800
