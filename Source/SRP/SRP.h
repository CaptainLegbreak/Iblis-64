#pragma once

struct D2StormBigStrc;


#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, D2_SIZE_T nSize); // 0x006829C0
int __fastcall BIGNUM_Compare(D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x0052A2E0
int __fastcall BIGNUM_CompareUnsigned(D2StormBigStrc* hBig, unsigned int nValue); // 0x0052A2F0
void __fastcall GAME_DeleteBigNum(void* pArg); // 0x0052A600
unsigned int __fastcall BIGNUM_ToBinary(D2StormBigStrc* hBig, void* pBuffer, unsigned int nSize); // 0x0052A2A0
void __fastcall BIGNUM_AddUnsigned(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, unsigned int nValue); // 0x0052A370
void __fastcall BIGNUM_MulMod(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight, D2StormBigStrc* hSecond); // 0x0052A560
void __fastcall BIGNUM_PowMod(D2StormBigStrc* hResult, D2StormBigStrc* hArg1, D2StormBigStrc* hArg2, D2StormBigStrc* hArg3); // 0x0052A590
void __fastcall BIGNUM_PowModUnsigned(D2StormBigStrc* hResult, D2StormBigStrc* hArg1, unsigned int nValue, D2StormBigStrc* hArg3); // 0x0052A5B0
D2StormBigStrc* __fastcall BIGNUM_FromUnsigned(unsigned int nValue); // 0x0052A240
D2StormBigStrc* __fastcall BIGNUM_FromBinary(const void* pData, unsigned int nSize); // 0x0052A270
