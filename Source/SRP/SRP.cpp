#include "SRP.h"
#include "D2BnCryptTypes.h"
#include "StormApi.h"
#include "StormApi2.h"
#include "BnclientApi.h"
#include "D2Sha1Context.h"

extern "C" int __cdecl rand(); // 0x00687461
extern "C" void __cdecl srand(unsigned int nSeed); // 0x00687454
void __fastcall SHA_Init(D2SrpSha1ContextStrc* pContext); // 0x00529F50
void __fastcall SHA_Update(D2SrpSha1ContextStrc* pContext, const unsigned char* pData, unsigned int nLength); // 0x00529F80
void __fastcall SHA_Final(unsigned char* pDigest, D2SrpSha1ContextStrc* pContext); // 0x0052A040

#define rol(value, bits) _rotl(value, bits)

#define blk0(i) (block->l[i] = (rol(block->l[i],24)&0xFF00FF00)|(rol(block->l[i],8)&0x00FF00FF))

#define blk(i) (block->l[i&15] = rol(block->l[(i+13)&15]^block->l[(i+8)&15]^block->l[(i+2)&15]^block->l[i&15],1))

#define blkF(i) (block->l[i&15] = rol(block->l[(i+13)&15]^block2->l[(i+8)&15]^block2->l[(i+2)&15]^block->l[i&15],1))

#define R0(v,w,x,y,z,i) z+=((w&(x^y))^y)+blk0(i)+0x5A827999+rol(v,5);w=rol(w,30);

#define R1(v,w,x,y,z,i) z+=((w&(x^y))^y)+blk(i)+0x5A827999+rol(v,5);w=rol(w,30);

#define R4F(v,w,x,y,z,i) z+=(w^x^y)+blkF(i)+0xCA62C1D6+rol(v,5);w=rol(w,30);

#define R2(v,w,x,y,z,i) z+=(w^x^y)+blk(i)+0x6ED9EBA1+rol(v,5);w=rol(w,30);

#define R3(v,w,x,y,z,i) z+=(((w|x)&y)|(w&x))+blk(i)+0x8F1BBCDC+rol(v,5);w=rol(w,30);

#define R4(v,w,x,y,z,i) z+=(w^x^y)+blk(i)+0xCA62C1D6+rol(v,5);w=rol(w,30);

struct D2BigServerRecordStrc;

struct D2BigServerHandlesStrc;

struct D2BigServerRecordStrc
{
    unsigned char abSalt[0x20];
    unsigned char abVerifier[0x20];
    char szName[0x20];
    unsigned char abClientPublic[0x20];
    unsigned char abPrivate[0x20];
    unsigned char abServerPublic[0x20];
    unsigned char abKey[0x28];
    unsigned char abClientProof[0x14];
    unsigned char abServerProof[0x14];
};

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" int __cdecl memcmp(const void* pBuffer1, const void* pBuffer2, D2_SIZE_T nSize);

struct D2BigServerHandlesStrc
{
    D2StormBigStrc* hClientPublic;
    D2StormBigStrc* hVerifier;
    D2StormBigStrc* hServerPublic;
    D2StormBigStrc* hPrivate;
};

unsigned char* __fastcall SHA_Interleave(unsigned char* pDest, const unsigned char* pData, unsigned int nSize); // 0x0052A120

extern "C" unsigned int __cdecl _rotl(unsigned int nValue, int nShift);

struct D2Blob32Strc
{
    unsigned char abData[0x20];
};

struct D2BigRecordStrc
{
    D2Blob32Strc tFirst;
    D2Blob32Strc tSecond;
    char szName[0x20];
    D2Blob32Strc tThird;
};

inline void* operator new(D2_SIZE_T nSize, void* pWhere) throw()
{
    return pWhere;
}

struct D2SrpSeedRecordStrc;
struct D2BigLoginRecordStrc;

extern "C" long __cdecl _time32(long* pTime);

// 0x00527DB0
// <time.inl>'s wrapper: every use is expanded and the unit still gets its own copy.
static inline long time(long* pTime)
{
    return _time32(pTime);
}
extern "C" int __cdecl tolower(int nChar);
extern const char gacCDKeyMap[];

struct D2SrpSeedRecordStrc
{
    long nTime;
    unsigned int nSeed;
    int nRandom;
};

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, D2_SIZE_T nSize);
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize);

void __fastcall BIGNUM_PowMod(D2StormBigStrc* hResult, D2StormBigStrc* hArg1, D2StormBigStrc* hArg2, D2StormBigStrc* hArg3); // 0x0052A590
extern const char* gpszSrpSeparator; // 0x00730ADC
int __fastcall BIGNUM_Compare(D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x0052A2E0
void __fastcall BIGNUM_Add(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x0052A350
void __fastcall BIGNUM_Sub(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x0052A3B0
void __fastcall BIGNUM_MulUnsigned(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, unsigned int nValue); // 0x0052A430

static unsigned int BNSEND_NibbleToHex(unsigned int nValue)
{
    nValue &= 0xF;
    if (nValue >= 10)
        return nValue + 0x37;
    return nValue + 0x30;
}

static int BNSEND_HexToNibble(char cChar)
{
    char cLower = (char)tolower(cChar);
    if (cLower >= 'a')
        return cLower - 0x57;
    return cLower - 0x30;
}

static int BNSEND_MapKeyChar(unsigned char cChar)
{
    return gacCDKeyMap[cChar];
}

// 0x00527DC0
D2BigPowModStrc::D2BigPowModStrc() : bValid(0), nRandomBytesLeft(0)
{
}

// 0x00527DD0
void D2BigPowModStrc::SeedRandom(unsigned int nSeed)
{
    D2SrpSeedRecordStrc tRecord;
    D2SrpSha1ContextStrc tContext;
    time(&tRecord.nTime);
    tRecord.nSeed = nSeed;
    srand(nSeed);
    tRecord.nRandom = rand();
    SHA_Init(&tContext);
    SHA_Update(&tContext, (const unsigned char*)&tRecord, sizeof(tRecord));
    SHA_Final(tDigest.ab, &tContext);
    memcpy(&tSavedDigest, &tDigest, sizeof(tSavedDigest));
    memset(aClear, 0, sizeof(aClear));
}

// 0x00527E70
void D2BigPairStrc::RandomBytes(unsigned char* pBuffer, unsigned int nSize)
{
    D2SrpSha1ContextStrc tContext;

    if (!nSize)
        return;

    unsigned int nAvail = pState->nRandomBytesLeft;
    while (nSize > nAvail)
    {
        memcpy(pBuffer, &pState->abOutput[sizeof(pState->abOutput) - nAvail], nAvail);
        pBuffer += pState->nRandomBytesLeft;
        nSize -= pState->nRandomBytesLeft;
        SHA_Init(&tContext);
        SHA_Update(&tContext, pState->tDigest.ab, 0x14);
        SHA_Update(&tContext, pState->abOutput, 0x14);
        SHA_Update(&tContext, pState->tSavedDigest.ab, 0x14);
        SHA_Final(pState->abOutput, &tContext);
        pState->nRandomBytesLeft = 0x14;
        nAvail = pState->nRandomBytesLeft;
    }

    if (nSize > 0)
    {
        memcpy(pBuffer, &pState->abOutput[sizeof(pState->abOutput) - pState->nRandomBytesLeft], nSize);
        pState->nRandomBytesLeft -= nSize;
    }
}

// 0x00527F40
void D2BigPowModStrc::ComputePrivateKey(const unsigned char* pSalt, const char* szName, const char* szPassword, D2StormBigStrc** phResult)
{
    D2SrpSha1ContextStrc tContext;
    unsigned char abDigest[0x14];
    SHA_Init(&tContext);
    SHA_Update(&tContext, (const unsigned char*)szName, SStrLen(szName));
    SHA_Update(&tContext, (const unsigned char*)gpszSrpSeparator, SStrLen(gpszSrpSeparator));
    SHA_Update(&tContext, (const unsigned char*)szPassword, SStrLen(szPassword));
    SHA_Final(abDigest, &tContext);
    SHA_Init(&tContext);
    SHA_Update(&tContext, pSalt, 0x20);
    SHA_Update(&tContext, abDigest, 0x14);
    SHA_Final(abDigest, &tContext);
    *phResult = BIGNUM_FromBinary(abDigest, 0x14);
}
// 0x00528010
void D2BigPowModStrc::PowMod(D2StormBigStrc* const& hExp, D2StormBigStrc* const& hResult)
{
    BIGNUM_PowMod(hResult, hBase, hExp, hModulus);
}
// 0x00528030
void D2BigPowModStrc::HashToUInt(D2StormBigStrc* const& hBig, unsigned int* pValue)
{
    unsigned char abBuffer[0x20];
    D2SrpSha1ContextStrc tContext;
    unsigned char abDigest[20];
    const unsigned int nSize = BIGNUM_ToBinary(hBig, abBuffer, 0x20);
    SHA_Init(&tContext);
    SHA_Update(&tContext, abBuffer, nSize);
    SHA_Final(abDigest, &tContext);
    *pValue = ((((abDigest[0] << 8) | abDigest[1]) << 8 | abDigest[2]) << 8) | abDigest[3];
}

// 0x005280C0
int D2BigPowModStrc::ComputeSessionKey(D2StormBigStrc* const& hSecret, D2StormBigStrc* const& hPublic, D2StormBigStrc* const& hExp, D2StormBigStrc* const& hKey)
{
    if (BIGNUM_Compare(hPublic, hModulus) < 0)
    {
        if (BIGNUM_CompareUnsigned(hPublic, 0))
        {
            unsigned int nScrambler;
            HashToUInt(hPublic, &nScrambler);
            if (nScrambler)
            {
                D2StormBigStrc* hPower = BIGNUM_FromUnsigned(0);
                D2StormBigStrc* hResult = hPower;
                PowMod(hExp, hResult);
                D2StormBigStrc* hBase = BIGNUM_FromUnsigned(0);
                D2StormBigStrc* hTemp = BIGNUM_FromUnsigned(0);
                if (BIGNUM_Compare(hPublic, hPower) < 0)
                {
                    BIGNUM_Add(hTemp, hPublic, hModulus);
                    BIGNUM_Sub(hBase, hTemp, hPower);
                }
                else
                {
                    BIGNUM_Sub(hBase, hPublic, hPower);
                }
                BIGNUM_MulUnsigned(hTemp, hExp, nScrambler);
                BIGNUM_Add(hTemp, hTemp, hSecret);
                BIGNUM_PowMod(hKey, hBase, hTemp, hModulus);
                GAME_DeleteBigNum(hTemp);
                GAME_DeleteBigNum(hBase);
                GAME_DeleteBigNum(hPower);
                return 1;
            }
        }
    }
    return 0;
}

// 0x005281D0
int D2BigPowModStrc::ComputeServerKey(D2StormBigStrc* const& hClientPublic, D2StormBigStrc* const& hServerPublic, D2StormBigStrc* const& hSecret, D2StormBigStrc* const& hVerifier, D2StormBigStrc* const& hKey)
{
    unsigned int nHash;
    HashToUInt(hServerPublic, &nHash);
    const unsigned int nScrambler = nHash;
    if (!nScrambler)
        return 0;
    D2StormBigStrc* hTemp = BIGNUM_FromUnsigned(0);
    BIGNUM_PowModUnsigned(hTemp, hVerifier, nScrambler, hModulus);
    BIGNUM_MulMod(hTemp, hClientPublic, hTemp, hModulus);
    if (BIGNUM_CompareUnsigned(hTemp, 1) <= 0)
    {
        GAME_DeleteBigNum(hTemp);
        return 0;
    }
    D2StormBigStrc* hCheck = BIGNUM_FromUnsigned(0);
    BIGNUM_AddUnsigned(hCheck, hTemp, 1);
    if (!BIGNUM_Compare(hCheck, hModulus))
    {
        GAME_DeleteBigNum(hCheck);
        GAME_DeleteBigNum(hTemp);
        return 0;
    }
    GAME_DeleteBigNum(hCheck);
    BIGNUM_PowMod(hKey, hTemp, hSecret, hModulus);
    GAME_DeleteBigNum(hTemp);
    return 1;
}

// 0x005282A0
void D2BigPowModStrc::ComputeProof(const char* szName, const unsigned char* pSalt, const unsigned char* pClientPublic, const unsigned char* pServerPublic, const unsigned char* pKey, unsigned char* pProof)
{
    D2SrpSha1ContextStrc tContext;
    unsigned char abHashBase[0x14];
    unsigned char abBuffer[0x20];
    unsigned char abHash[0x14];

    unsigned int nLength = BIGNUM_ToBinary(hModulus, abBuffer, 0x20);
    SHA_Init(&tContext);
    SHA_Update(&tContext, abBuffer, nLength);
    SHA_Final(abHash, &tContext);

    nLength = BIGNUM_ToBinary(hBase, abBuffer, 0x20);
    SHA_Init(&tContext);
    SHA_Update(&tContext, abBuffer, nLength);
    SHA_Final(abHashBase, &tContext);

    for (int i = 0; i < 0x14; ++i)
        abBuffer[i] = abHashBase[i] ^ abHash[i];

    SHA_Init(&tContext);
    SHA_Update(&tContext, (const unsigned char*)szName, SStrLen(szName));
    SHA_Final(abHash, &tContext);

    SHA_Init(&tContext);
    SHA_Update(&tContext, abBuffer, 0x14);
    SHA_Update(&tContext, abHash, 0x14);
    SHA_Update(&tContext, pSalt, 0x20);
    SHA_Update(&tContext, pClientPublic, 0x20);
    SHA_Update(&tContext, pServerPublic, 0x20);
    SHA_Update(&tContext, pKey, 0x28);
    SHA_Final(pProof, &tContext);
}

// 0x00528480
void D2BigPowModStrc::HashThreeBlocks(const unsigned char* pFirst, const unsigned char* pSecond, const unsigned char* pThird, unsigned char* pDigest)
{
    D2SrpSha1ContextStrc tContext;
    SHA_Init(&tContext);
    SHA_Update(&tContext, pFirst, 0x20);
    SHA_Update(&tContext, pSecond, 0x14);
    SHA_Update(&tContext, pThird, 0x28);
    SHA_Final(pDigest, &tContext);
}

// 0x00528500
D2BigPairStrc::D2BigPairStrc()
{
    void* pMemory = SMemAlloc(sizeof(D2BigPowModStrc), ".\\SRP.cpp", 0x157, 0);
    pState = pMemory ? new (pMemory) D2BigPowModStrc : 0;
}

// 0x005284F0
int __fastcall SRP_IsStateValid(D2BigPowModStrc* pState)
{
    return pState->bValid != 0;
}

// 0x00528550
int D2BigPairStrc::ReadBoth(unsigned int* pnFirst, void* pFirst, unsigned int* pnSecond, void* pSecond)
{
    if (!pState->bValid)
        return 0;
    *pnFirst = BIGNUM_ToBinary(pState->hBase, pFirst, 0x20);
    *pnSecond = BIGNUM_ToBinary(pState->hModulus, pSecond, 0x20);
    return 1;
}

// 0x005285A0
int D2BigPairStrc::SetModulus(int nSize1, const unsigned char* pData1, int nSize2, const unsigned char* pData2)
{
    if (pState->bValid)
    {
        GAME_DeleteBigNum(pState->hModulus);
        GAME_DeleteBigNum(pState->hBase);
    }
    pState->hBase = BIGNUM_FromBinary(pData1, nSize1);
    pState->hModulus = BIGNUM_FromBinary(pData2, nSize2);
    pState->bValid = 1;
    if (!SRP_IsStateValid(pState))
    {
        GAME_DeleteBigNum(pState->hModulus);
        GAME_DeleteBigNum(pState->hBase);
        pState->bValid = 0;
    }
    return pState->bValid;
}

// 0x00528660
void D2BigPairStrc::MakeVerifier(const char* szName, const char* szPassword, unsigned char* pSalt, unsigned char* pVerifier)
{
    RandomBytes(pSalt, 0x20);
    D2StormBigStrc* hExp;
    pState->ComputePrivateKey(pSalt, szName, szPassword, &hExp);
    D2StormBigStrc* hVerifier = BIGNUM_FromUnsigned(0);
    {
        D2StormBigStrc* hResult = hVerifier;
        pState->PowMod(hExp, hResult);
    }
    BIGNUM_ToBinary(hVerifier, pVerifier, 0x20);
    GAME_DeleteBigNum(hExp);
    GAME_DeleteBigNum(hVerifier);
}

inline void D2BigPowModStrc::operator delete(void* pMemory)
{
    SMemFree(pMemory, "delete", -1, 0);
}

// 0x00528620
void D2BigPairStrc::SeedPairRandom(unsigned int nSeed)
{
    pState->SeedRandom(nSeed);
}

// 0x00528530
D2BigPairStrc::~D2BigPairStrc()
{
    if (pState)
    {
        delete pState;
    }
}

// 0x00528630
void D2BigPairStrc::ReleaseState()
{
    if (pState->bValid)
    {
        GAME_DeleteBigNum(pState->hModulus);
        GAME_DeleteBigNum(pState->hBase);
    }
    pState->bValid = 0;
}

// 0x005286D0
void D2BigPairStrc::InitLogin(D2BigLoginRecordStrc* pRecord, const char* szName, const char* szPassword)
{
    SStrCopy(pRecord->szName, szName, 0x7FFFFFFF);
    SStrCopy(pRecord->szPassword, szPassword, 0x7FFFFFFF);
    RandomBytes(pRecord->abPrivate, 0x20);
    D2StormBigStrc* hPrivate = BIGNUM_FromBinary(pRecord->abPrivate, 0x20);
    D2StormBigStrc* hPublic = BIGNUM_FromUnsigned(0);
    BIGNUM_PowMod(hPublic, pState->hBase, hPrivate, pState->hModulus);
    GAME_DeleteBigNum(hPrivate);
    BIGNUM_ToBinary(hPublic, pRecord->abPublic, 0x20);
    GAME_DeleteBigNum(hPublic);
}

// 0x00528970
int __stdcall SRP_FillRecord(D2BigRecordStrc* pRecord, const char* szName, const D2Blob32Strc* pFirst, const D2Blob32Strc* pSecond, const D2Blob32Strc* pThird)
{
    SStrCopy(pRecord->szName, szName, 0x7FFFFFFF);
    pRecord->tFirst = *pFirst;
    pRecord->tSecond = *pSecond;
    pRecord->tThird = *pThird;
    D2StormBigStrc* hBig = BIGNUM_FromBinary(pThird, 0x20);
    const int nResult = BIGNUM_CompareUnsigned(hBig, 0);
    GAME_DeleteBigNum(hBig);
    return nResult == 1;
}

// 0x005289F0
void D2BigPairStrc::ComputeServerPublic(D2BigServerRecordStrc* pRecord)
{
    D2StormBigStrc* hVerifier = BIGNUM_FromBinary(pRecord->abVerifier, 0x20);
    RandomBytes(pRecord->abPrivate, 0x20);
    D2StormBigStrc* hPrivate = BIGNUM_FromBinary(pRecord->abPrivate, 0x20);
    D2StormBigStrc* hPublic = BIGNUM_FromUnsigned(0);
    BIGNUM_PowMod(hPublic, pState->hBase, hPrivate, pState->hModulus);
    BIGNUM_Add(hPublic, hPublic, hVerifier);
    while (BIGNUM_Compare(hPublic, pState->hModulus) > 0)
        BIGNUM_Sub(hPublic, hPublic, pState->hModulus);
    GAME_DeleteBigNum(hPrivate);
    GAME_DeleteBigNum(hVerifier);
    BIGNUM_ToBinary(hPublic, pRecord->abServerPublic, 0x20);
    GAME_DeleteBigNum(hPublic);
}

// 0x00528C60
void D2BigPairStrc::ComputeServerProof(D2BigServerRecordStrc* pRecord)
{
    pState->HashThreeBlocks(pRecord->abClientPublic, pRecord->abClientProof, pRecord->abKey, pRecord->abServerProof);
}

// 0x00528AC0
int D2BigPairStrc::VerifyClientProof(D2BigServerRecordStrc* pRecord, const unsigned char* pClientProof)
{
    unsigned char abKey[0x20];
    D2StormBigStrc* hKey = BIGNUM_FromUnsigned(0);
    D2BigServerHandlesStrc tHandles;
    tHandles.hVerifier = BIGNUM_FromBinary(pRecord->abVerifier, 0x20);
    tHandles.hPrivate = BIGNUM_FromBinary(pRecord->abPrivate, 0x20);
    tHandles.hServerPublic = BIGNUM_FromBinary(pRecord->abServerPublic, 0x20);
    tHandles.hClientPublic = BIGNUM_FromBinary(pRecord->abClientPublic, 0x20);
    pState->ComputeServerKey(tHandles.hClientPublic, tHandles.hServerPublic, tHandles.hPrivate, tHandles.hVerifier, hKey);
    GAME_DeleteBigNum(tHandles.hClientPublic);
    GAME_DeleteBigNum(tHandles.hServerPublic);
    GAME_DeleteBigNum(tHandles.hPrivate);
    GAME_DeleteBigNum(tHandles.hVerifier);
    const unsigned int nSize = BIGNUM_ToBinary(hKey, abKey, 0x20);
    GAME_DeleteBigNum(hKey);
    SHA_Interleave(pRecord->abKey, abKey, nSize);
    pState->ComputeProof(pRecord->szName, pRecord->abSalt, pRecord->abClientPublic, pRecord->abServerPublic, pRecord->abKey, pRecord->abClientProof);
    return memcmp(pRecord->abClientProof, pClientProof, sizeof(pRecord->abClientProof)) == 0;
}

extern "C" const char* gData_00730AA0[15] = { // 0x00730AA0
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

extern const char* gpszSrpSeparator = ":"; // 0x00730ADC

extern "C" const unsigned char gabSha1Pad80[4] = { 0x80 }; // 0x006E03F0
