struct D2StormBigStrc;

void __stdcall SBigNew(D2StormBigStrc** phBig); // 0x00423950
void __stdcall SBigFromUnsigned(D2StormBigStrc* hBig, unsigned int nValue); // 0x004238B0
void __stdcall SBigFromBinary(D2StormBigStrc* hBig, const void* pData, unsigned int nSize); // 0x00423850
void __stdcall SBigToBinaryBuffer(D2StormBigStrc* hBig, void* pBuffer, unsigned int nSize, unsigned int* pRead); // 0x00423B30
void __stdcall SBigDel(D2StormBigStrc* hBig); // 0x00424E40
int __stdcall SBigCompare(D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x00421530
void __stdcall SBigShl(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, unsigned int nShift); // 0x00423A80
void __stdcall SBigAdd(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x00423790
void __stdcall SBigSub(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x00423AC0
void __stdcall SBigMul(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x00424F10
void __stdcall SBigDiv(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x00424E70
void __stdcall SBigMod(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x00424ED0
void __stdcall SBigPowMod(D2StormBigStrc* hResult, D2StormBigStrc* hArg1, D2StormBigStrc* hArg2, D2StormBigStrc* hArg3); // 0x00425330
extern "C" void __stdcall SMemZero(void* pDest, unsigned int nSize); // 0x0041D300
int __stdcall SBigIsPrime(D2StormBigStrc* pBig); // 0x004255C0

// 0x0052A240
D2StormBigStrc* __fastcall BIGNUM_FromUnsigned(unsigned int nValue)
{
    D2StormBigStrc* hBig;
    SBigNew(&hBig);
    SBigFromUnsigned(hBig, nValue);
    return hBig;
}

// 0x0052A270
D2StormBigStrc* __fastcall BIGNUM_FromBinary(const void* pData, unsigned int nSize)
{
    D2StormBigStrc* hBig;
    SBigNew(&hBig);
    SBigFromBinary(hBig, pData, nSize);
    return hBig;
}

// 0x0052A2A0
unsigned int __fastcall BIGNUM_ToBinary(D2StormBigStrc* hBig, void* pBuffer, unsigned int nSize)
{
    unsigned int nRead;
    SBigToBinaryBuffer(hBig, pBuffer, nSize, &nRead);
    if (nRead < nSize)
        SMemZero((char*)pBuffer + nRead, nSize - nRead);
    return nRead;
}

// 0x0052A2F0
int __fastcall BIGNUM_CompareUnsigned(D2StormBigStrc* hBig, unsigned int nValue)
{
    D2StormBigStrc* hValue;
    SBigNew(&hValue);
    SBigFromUnsigned(hValue, nValue);
    const int nResult = SBigCompare(hBig, hValue);
    SBigDel(hValue);
    return nResult;
}

// 0x0052A330
void __fastcall BIGNUM_Shl(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, unsigned int nShift)
{
    SBigShl(hResult, hLeft, nShift);
}

// 0x0052A350
void __fastcall BIGNUM_Add(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight)
{
    SBigAdd(hResult, hLeft, hRight);
}

// 0x0052A370
void __fastcall BIGNUM_AddUnsigned(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, unsigned int nValue)
{
    D2StormBigStrc* hValue;
    SBigNew(&hValue);
    SBigFromUnsigned(hValue, nValue);
    SBigAdd(hResult, hLeft, hValue);
    SBigDel(hValue);
}

// 0x0052A3B0
void __fastcall BIGNUM_Sub(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight)
{
    SBigSub(hResult, hLeft, hRight);
}

// 0x0052A3D0
void __fastcall BIGNUM_SubUnsigned(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, unsigned int nValue)
{
    D2StormBigStrc* hValue;
    SBigNew(&hValue);
    SBigFromUnsigned(hValue, nValue);
    SBigSub(hResult, hLeft, hValue);
    SBigDel(hValue);
}

// 0x0052A410
void __fastcall BIGNUM_Mul(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight)
{
    SBigMul(hResult, hLeft, hRight);
}

// 0x0052A430
void __fastcall BIGNUM_MulUnsigned(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, unsigned int nValue)
{
    D2StormBigStrc* hValue;
    SBigNew(&hValue);
    SBigFromUnsigned(hValue, nValue);
    SBigMul(hResult, hLeft, hValue);
    SBigDel(hValue);
}

// 0x0052A470
void __fastcall BIGNUM_DivUnsigned(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, unsigned int nValue)
{
    D2StormBigStrc* hValue;
    SBigNew(&hValue);
    SBigFromUnsigned(hValue, nValue);
    SBigDiv(hResult, hLeft, hValue);
    SBigDel(hValue);
}

// 0x0052A4B0
void __fastcall BIGNUM_Mod(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight)
{
    SBigMod(hResult, hLeft, hRight);
}

// 0x0052A4D0
unsigned int __fastcall BIGNUM_ModUnsigned(D2StormBigStrc* hLeft, unsigned int nValue)
{
    D2StormBigStrc* hValue;
    D2StormBigStrc* hResult;
    SBigNew(&hValue);
    SBigNew(&hResult);
    SBigFromUnsigned(hValue, nValue);
    SBigMod(hResult, hLeft, hValue);
    unsigned char abResult[4];
    abResult[3] = 0;
    abResult[2] = 0;
    abResult[1] = 0;
    abResult[0] = 0;
    SBigToBinaryBuffer(hResult, abResult, sizeof(abResult), 0);
    SBigDel(hValue);
    SBigDel(hResult);
    return (((abResult[3] << 8 | abResult[2]) << 8 | abResult[1]) << 8) | abResult[0];
}

// 0x0052A560
void __fastcall BIGNUM_MulMod(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight, D2StormBigStrc* hSecond)
{
    SBigMul(hResult, hLeft, hRight);
    SBigMod(hResult, hResult, hSecond);
}

// 0x0052A590
void __fastcall BIGNUM_PowMod(D2StormBigStrc* hResult, D2StormBigStrc* hArg1, D2StormBigStrc* hArg2, D2StormBigStrc* hArg3)
{
    SBigPowMod(hResult, hArg1, hArg2, hArg3);
}

// 0x0052A5B0
void __fastcall BIGNUM_PowModUnsigned(D2StormBigStrc* hResult, D2StormBigStrc* hArg1, unsigned int nValue, D2StormBigStrc* hArg3)
{
    D2StormBigStrc* hValue;
    SBigNew(&hValue);
    SBigFromUnsigned(hValue, nValue);
    SBigPowMod(hResult, hArg1, hValue, hArg3);
    SBigDel(hValue);
}

// 0x0052A2E0
int __fastcall BIGNUM_Compare(D2StormBigStrc* hLeft, D2StormBigStrc* hRight)
{
    return SBigCompare(hLeft, hRight);
}

// 0x0052A5F0
int __fastcall BIGNUM_IsPrime(D2StormBigStrc* pBig)
{
    return SBigIsPrime(pBig);
}
