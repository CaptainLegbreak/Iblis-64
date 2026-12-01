#include "Bnclient.h"
#include "D2BnCryptTypes.h"

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" int __cdecl memcmp(const void* pBuffer1, const void* pBuffer2, D2_SIZE_T nSize);
unsigned char* __fastcall SHA_Interleave(unsigned char* pDest, const unsigned char* pData, unsigned int nSize); // 0x0052A120

// 0x00528760
int D2BigPairStrc::ComputeLoginProof(D2BigLoginRecordStrc* pRecord, const unsigned char* pSalt, const unsigned char* pServerPublic)
{
    unsigned char abKey[0x20];
    D2StormBigStrc* hPublic = BIGNUM_FromBinary(pServerPublic, 0x20);
    D2StormBigStrc* hPublicRef = hPublic;
    if (BIGNUM_CompareUnsigned(hPublic, 0) != 1)
    {
        GAME_DeleteBigNum(hPublic);
        return 0;
    }
    D2StormBigStrc* hExp;
    pState->ComputePrivateKey(pSalt, pRecord->szName, pRecord->szPassword, &hExp);
    D2StormBigStrc* hKey = BIGNUM_FromUnsigned(0);
    D2StormBigStrc* hKeyRef = hKey;
    D2StormBigStrc* hSecret = BIGNUM_FromBinary(pRecord->abPrivate, 0x20);
    const int nResult = pState->ComputeSessionKey(hSecret, hPublicRef, hExp, hKeyRef);
    GAME_DeleteBigNum(hSecret);
    GAME_DeleteBigNum(hPublicRef);
    GAME_DeleteBigNum(hExp);
    if (!nResult)
    {
        GAME_DeleteBigNum(hKey);
        return 0;
    }
    const unsigned int nSize = BIGNUM_ToBinary(hKey, abKey, 0x20);
    SHA_Interleave(pRecord->abKey, abKey, nSize);
    GAME_DeleteBigNum(hKeyRef);
    pState->ComputeProof(pRecord->szName, pSalt, pRecord->abPublic, pServerPublic, pRecord->abKey, pRecord->abProof);
    return 1;
}

// 0x00528890
int D2BigPairStrc::BNSEND_CompareServerProof(const D2BigLoginRecordStrc* pRecord, const unsigned char* pServerProof)
{
    unsigned char abProof[0x14];
    pState->HashThreeBlocks(pRecord->abPublic, pRecord->abProof, pRecord->abKey, abProof);
    return memcmp(abProof, pServerProof, sizeof(abProof)) == 0;
}

