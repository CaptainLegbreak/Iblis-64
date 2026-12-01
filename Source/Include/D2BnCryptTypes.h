#pragma once
// Battle.net client big numbers, hashing and IDEA key records

#include "D2Check.h"
#include "D2BigLogin.h"

struct D2BigServerRecordStrc;
struct D2BigPairStrc;
struct D2BnHashCtxStrc;
struct D2IdeaKeyScheduleStrc;
struct D2BigPowModStrc;
struct D2IdeaUserKeyStrc;
struct D2StormBigStrc;

struct D2SrpDigestStrc
{
    unsigned char ab[20]; // 0x00
};

struct D2BigPairStrc
{
    D2BigPowModStrc* pState; // 0x00

    D2BigPairStrc(); // 0x00528500
    ~D2BigPairStrc(); // 0x00528530
    void RandomBytes(unsigned char* pBuffer, unsigned int nSize); // 0x00527E70
    int ReadBoth(unsigned int* pnFirst, void* pFirst, unsigned int* pnSecond, void* pSecond); // 0x00528550
    int SetModulus(int nSize1, const unsigned char* pData1, int nSize2, const unsigned char* pData2); // 0x005285A0
    void SeedPairRandom(unsigned int nSeed); // 0x00528620
    void ReleaseState(); // 0x00528630
    void MakeVerifier(const char* szName, const char* szPassword, unsigned char* pSalt, unsigned char* pVerifier); // 0x00528660
    void InitLogin(D2BigLoginRecordStrc* pRecord, const char* szName, const char* szPassword); // 0x005286D0
    int ComputeLoginProof(D2BigLoginRecordStrc* pRecord, const unsigned char* pSalt, const unsigned char* pServerPublic); // 0x00528760
    int BNSEND_CompareServerProof(const D2BigLoginRecordStrc* pRecord, const unsigned char* pServerProof); // 0x00528890
    void ComputeServerPublic(D2BigServerRecordStrc* pRecord); // 0x005289F0
    int VerifyClientProof(D2BigServerRecordStrc* pRecord, const unsigned char* pClientProof); // 0x00528AC0
    void ComputeServerProof(D2BigServerRecordStrc* pRecord); // 0x00528C60
};

struct D2BnHashCtxStrc
{
    unsigned int aState[5]; // 0x00
    int nBitCountLo; // 0x14
    int nBitCountHi; // 0x18
    int aBlock[16]; // 0x1C
};

struct D2IdeaKeyScheduleStrc
{
    unsigned short aKey[52]; // 0x00
};

struct D2BigPowModStrc
{
    int bValid; // 0x00
    D2StormBigStrc* hBase; // 0x04
    D2StormBigStrc* hModulus; // 0x08
    D2SrpDigestStrc tDigest; // 0x0C
    D2SrpDigestStrc tSavedDigest; // 0x20
    union
    {
        unsigned int aClear[6]; // 0x34
        struct
        {
            unsigned char abOutput[20]; // 0x34
            unsigned int nRandomBytesLeft; // 0x48
        };
    };

    D2BigPowModStrc(); // 0x00527DC0
    static void operator delete(void* pMemory);
    void SeedRandom(unsigned int nSeed); // 0x00527DD0
    void ComputePrivateKey(const unsigned char* pSalt, const char* szName, const char* szPassword, D2StormBigStrc** phResult); // 0x00527F40
    void PowMod(D2StormBigStrc* const& hExp, D2StormBigStrc* const& hResult); // 0x00528010
    void HashToUInt(D2StormBigStrc* const& hBig, unsigned int* pValue); // 0x00528030
    int ComputeSessionKey(D2StormBigStrc* const& hSecret, D2StormBigStrc* const& hPublic, D2StormBigStrc* const& hExp, D2StormBigStrc* const& hKey); // 0x005280C0
    int ComputeServerKey(D2StormBigStrc* const& hClientPublic, D2StormBigStrc* const& hServerPublic, D2StormBigStrc* const& hSecret, D2StormBigStrc* const& hVerifier, D2StormBigStrc* const& hKey); // 0x005281D0
    void ComputeProof(const char* szName, const unsigned char* pSalt, const unsigned char* pClientPublic, const unsigned char* pServerPublic, const unsigned char* pKey, unsigned char* pProof); // 0x005282A0
    void HashThreeBlocks(const unsigned char* pFirst, const unsigned char* pSecond, const unsigned char* pThird, unsigned char* pDigest); // 0x00528480
};

struct D2IdeaUserKeyStrc
{
    unsigned char aKey[16]; // 0x00
};

D2_CHECK_SIZE(D2SrpDigestStrc, 0x14);
D2_CHECK_SIZE(D2BigPairStrc, 0x4);
D2_CHECK_SIZE(D2BnHashCtxStrc, 0x5C);
D2_CHECK_SIZE(D2IdeaKeyScheduleStrc, 0x68);
D2_CHECK_SIZE(D2BigPowModStrc, 0x4C);
D2_CHECK_SIZE(D2IdeaUserKeyStrc, 0x10);

struct D2EncodedTrailerStrc
{
    unsigned int nDigest;
    unsigned char nReserved;
    unsigned char nLastBlockSize;
    unsigned short wReserved;
};
