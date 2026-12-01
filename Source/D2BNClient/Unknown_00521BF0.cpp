#include "D2BNClient.h"

#include "D2BnCryptTypes.h"

#include "D2BnMessages.h"
#include "D2BnPackets.h"
#include "BNGatewayAccess.h"
#include "FogApi.h"
#include "StormApi.h"
#include "D2CommonApi.h"
#include "D2LangApi.h"
#include "FogApi.h"
#include "StormApi.h"
#include "FogApi2.h"
#include "StormApi2.h"
#include "D2WinApi.h"
#include "D2NetApi.h"
#include "D2CommonApi3.h"
#include "D2ClientApi.h"
#include "D2NetApi2.h"
#include "BnclientApi.h"
#include "D2DDrawApi.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void); // 0x006CC260

extern "C" __declspec(dllimport) int __stdcall SystemTimeToFileTime(const D2SystemTimeStrc* pSystemTime, D2FileTimeStrc* pFileTime); // 0x006CC26C

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize);

extern "C" long __cdecl _time32(long* pTime); // 0x006850E6

// 0x00522BB0
// <time.inl>'s wrapper: every use is expanded and the unit still gets its own copy.
static inline long time(long* pTime)
{
    return _time32(pTime);
}

int __fastcall BNMESSQUEUE_SetError(int nError); // 0x005204A0

#include "D2Storm408Elem.h"

extern "C" int __cdecl memcmp(const void* pBuffer1, const void* pBuffer2, D2_SIZE_T nSize);

unsigned char gabNewVerifier[0x40];                                                                // 0x00882640

extern D2BigLoginRecordStrc gtLoginRecord;                                                                // 0x00882680

int __fastcall BNDOWNLOAD_RunCheckRevision(unsigned int* pExeVersion, unsigned int* pExeHash, char* szText); // 0x0051E6D0
char* __fastcall BNDOWNLOAD_GetAlignedData(char* pBuffer); // 0x00523020
extern unsigned int gdwBnClientToken; // 0x00882530

D2BigPairStrc gtBigPair;                                                                           // 0x0088273C

extern "C" __declspec(dllimport) unsigned short __stdcall GetSystemDefaultLangID(void);                    // 0x006CC354

void __cdecl GRID_LockCDKeys();                                                                     // 0x005234D0

void __cdecl GRID_UnlockCDKeys();                                                                   // 0x005239C0

extern "C" const char gszKernel32[];                                                               // 0x006CD6E4

extern int gnLoginRetryCount;                                                                              // 0x00882538

extern char gszAccountName[0x100];                                                                 // 0x00882540

typedef int (__fastcall* D2BnPacketHandler)(const void* pData, int nSize);

const char* __cdecl GAME_GetExeInfo(); // 0x00523AA0

static inline unsigned int GetUILanguageId()
{
    void* hKernel = LoadLibraryA(gszKernel32);
    if (hKernel)
    {
        unsigned short (__stdcall* pfnGetUILanguage)() = (unsigned short (__stdcall*)())GetProcAddress(hKernel, "GetSystemDefaultUILanguage");
        if (pfnGetUILanguage)
        {
            unsigned short nLangId = pfnGetUILanguage();
            FreeLibrary(hKernel);
            return nLangId;
        }
        FreeLibrary(hKernel);
    }
    return GetSystemDefaultLangID();
}

extern const unsigned char gabSrpData1[]; // 0x00730164

extern int gnSrpSize1; // 0x00730168

extern const unsigned char gabSrpData2[]; // 0x0073016C

extern int gnSrpSize2; // 0x0073018C

// 0x00521B50
void __cdecl BNSEND_ReseedLogin()
{
    gtBigPair.SetModulus(gnSrpSize1, gabSrpData1, gnSrpSize2, gabSrpData2);
    gtBigPair.SeedPairRandom(GetTickCount());
}

// 0x00521B90
void __cdecl BNSEND_ClearSrpState()
{
    gtBigPair.ReleaseState();
}

// 0x00521BA0
unsigned int __cdecl BNDOWNLOAD_GetUILanguageId()
{
    void* hKernel = LoadLibraryA(gszKernel32);
    if (hKernel)
    {
        unsigned short (__stdcall* pfnGetUILanguage)() = (unsigned short (__stdcall*)())GetProcAddress(hKernel, "GetSystemDefaultUILanguage");
        if (pfnGetUILanguage)
        {
            unsigned short nLangId = pfnGetUILanguage();
            FreeLibrary(hKernel);
            return nLangId;
        }
        FreeLibrary(hKernel);
    }
    return GetSystemDefaultLangID();
}

// 0x00521BF0
int __stdcall BNSEND_SendAuthInfo()
{
    D2BnAuthInfoPacketStrc tPacket;
    memset(&tPacket, 0, sizeof(tPacket));
    tPacket.nProtocol = 0;
    tPacket.nPlatform = 0x49583836;
    tPacket.nProduct = BNCLIENT_IsExpansion() ? 0x44325850 : 0x44324456;
    tPacket.nVersion = 0xE;
    STRTABLE_GetLanguageInfoField(&tPacket.nLanguage, 3);

    D2SockAddrInStrc tAddress;
    int nLength = 0x10;
    tPacket.nLocalIp = BNSEND_GetSockName(&tAddress, &nLength) ? tAddress.sin_addr.s_addr : 0;

    D2FileTimeStrc tLocalFileTime;
    D2FileTimeStrc tSystemFileTime;
    D2SystemTimeStrc tSystemTime;
    D2SystemTimeStrc tLocalTime;
    GetSystemTime(&tSystemTime);
    GetLocalTime(&tLocalTime);
    SystemTimeToFileTime(&tSystemTime, &tSystemFileTime);
    SystemTimeToFileTime(&tLocalTime, &tLocalFileTime);
    tPacket.nTimeZoneBias = (int)((*(__int64*)&tSystemFileTime - *(__int64*)&tLocalFileTime) / 600000000);
    tPacket.nLcid = GetUserDefaultLCID();
    tPacket.nLangId = GetUILanguageId();

    char szAbbrev[0x40];
    GetLocaleInfoA(0x400, 7, szAbbrev, sizeof(szAbbrev));
    szAbbrev[3] = 0;
    tPacket.nCountryAbbrev = *(unsigned int*)szAbbrev;
    GetLocaleInfoA(0x400, 0x1002, tPacket.szCountry, sizeof(tPacket.szCountry));
    BNSEND_SendPacket(0x50, &tPacket, SStrLen(tPacket.szCountry) + 0x29);
    return 1;
}

// 0x00521DC0
int __cdecl BNSEND_SubmitAuthCheck()
{
    D2AuthCheckPacketStrc tPacket;
    memset(&tPacket, 0, sizeof(tPacket));

    const long nTime = time(0);
    gdwBnClientToken += GetTickCount() + nTime;
    tPacket.dwClientToken = gdwBnClientToken;

    if (!BNDOWNLOAD_HasArchiveName())
    {
        do
        {
            if (GAME_GetAbortFlag())
            {
                return 0;
            }

            Sleep(10);
        }
        while (!BNDOWNLOAD_HasArchiveName());
    }

    char szText[0x100];
    if (!BNDOWNLOAD_RunCheckRevision(&tPacket.nVersion, &tPacket.nChecksum, szText))
    {
        BNMESSQUEUE_SetError(1);
        return 0;
    }

    tPacket.bSpawn = 0;
    GRID_LockCDKeys();

    char* pString;
    if (BNCLIENT_IsExpansion())
    {
        pString = &tPacket.szData[SStrCopy(tPacket.szData, szText, 0x200) + 1];
        tPacket.nKeys = 2;
        BNSEND_BuildCDKeyInfoForSlot(&tPacket.pKeys[0], gdwBnClientToken, 0);
        BNSEND_BuildCDKeyInfoForSlot(&tPacket.pKeys[1], gdwBnClientToken, 1);
        SStrCopy(pString, GAME_GetExeInfo(), &tPacket.szData[0x200] - pString);
    }
    else
    {
        char* pData = (char*)&tPacket.pKeys[1];
        pString = &pData[SStrCopy(pData, szText, 0x200) + 1];
        tPacket.nKeys = 1;
        BNSEND_BuildCDKeyInfoForSlot(&tPacket.pKeys[0], gdwBnClientToken, 0);
        SStrCopy(pString, GAME_GetExeInfo(), &pData[0x200] - pString);
    }

    GRID_UnlockCDKeys();
    BNSEND_SendPacket(0x51, &tPacket, (pString - (char*)&tPacket) + SStrLen(pString) + 1);
    return 1;
}

// 0x00521F60
int __fastcall BNSEND_SendAccountLogon(const char* szName, const char* szPassword)
{
    D2BnLogonPacketStrc tPacket;
    char szPasswordUpper[0x100];
    char szNameUpper[0x100];
    gnLoginRetryCount = 0;
    SStrCopy(gszAccountName, szName, 0x100);
    SMemZero(&gtLoginRecord, sizeof(gtLoginRecord));
    SStrCopy(szNameUpper, szName, 0x100);
    SStrUpper(szNameUpper);
    SStrCopy(szPasswordUpper, szPassword, 0x100);
    SStrUpper(szPasswordUpper);
    gtBigPair.InitLogin(&gtLoginRecord, szNameUpper, szPasswordUpper);
    SMemCopy(tPacket.abPublic, gtLoginRecord.abPublic, sizeof(tPacket.abPublic));
    unsigned int nLength = SStrCopy(tPacket.szName, szName, 0x100);
    BNSEND_SendPacket(0x53, &tPacket, nLength + 0x21);
    return 1;
}

// 0x00522050
int __cdecl BNDOWNLOAD_ResendAccountLogon()
{
    D2BnLogonPacketStrc tPacket;
    SMemCopy(tPacket.abPublic, gtLoginRecord.abPublic, sizeof(tPacket.abPublic));
    const unsigned int nLength = SStrCopy(tPacket.szName, gszAccountName, sizeof(tPacket.szName));
    BNSEND_SendPacket(0x53, &tPacket, sizeof(tPacket.abPublic) + nLength + 1);
    return 1;
}

// 0x005220B0
int __fastcall BNSEND_SendAccountLogonProof(const unsigned char* pSalt, const unsigned char* pServerPublic)
{
    unsigned char abProof[0x14];
    const int bResult = gtBigPair.ComputeLoginProof(&gtLoginRecord, pSalt, pServerPublic);
    SMemZero(gtLoginRecord.szPassword, sizeof(gtLoginRecord.szPassword));
    if (bResult)
    {
        SMemCopy(abProof, gtLoginRecord.abProof, sizeof(abProof));
        BNSEND_SendPacket(0x54, abProof, sizeof(abProof));
        return 1;
    }
    return 0;
}

// 0x00522130
int __fastcall BNSEND_SendAccountCreate(const char* szName, const char* szPassword)
{
    D2BnAuthAccountCreatePacketStrc tPacket;
    char szPasswordUpper[0x100];
    char szNameUpper[0x100];
    SStrCopy(szNameUpper, szName, 0x100);
    SStrUpper(szNameUpper);
    SStrCopy(szPasswordUpper, szPassword, 0x100);
    SStrUpper(szPasswordUpper);
    gtBigPair.MakeVerifier(szNameUpper, szPasswordUpper, tPacket.abSalt, tPacket.abVerifier);
    unsigned int nLength = SStrCopy(tPacket.szName, szName, 0x7FFFFFFF);
    BNSEND_SendPacket(0x52, &tPacket, nLength + 0x41);
    return 1;
}

// 0x005221F0
int __fastcall BNSEND_SendAccountChange(const char* szAccountName, const char* szOldPassword, const char* szNewPassword)
{
    D2BnLogonPacketStrc tPacket;
    char szOldUpper[0x100];
    char szNewUpper[0x100];
    char szAccountUpper[0x100];
    gnLoginRetryCount = 0;
    SMemZero(&gtLoginRecord, sizeof(gtLoginRecord));
    SStrCopy(szAccountUpper, szAccountName, 0x100);
    SStrUpper(szAccountUpper);
    SStrCopy(szOldUpper, szOldPassword, 0x100);
    SStrUpper(szOldUpper);
    SStrCopy(szNewUpper, szNewPassword, 0x100);
    SStrUpper(szNewUpper);
    gtBigPair.MakeVerifier(szAccountUpper, szNewUpper, gabNewVerifier, &gabNewVerifier[0x20]);
    gtBigPair.InitLogin(&gtLoginRecord, szAccountUpper, szOldUpper);
    SMemCopy(tPacket.abPublic, gtLoginRecord.abPublic, sizeof(tPacket.abPublic));
    unsigned int nLength = SStrCopy(tPacket.szName, szAccountName, 0x100);
    BNSEND_SendPacket(0x55, &tPacket, nLength + 0x21);
    return 0;
}

// 0x00522310
int __fastcall BNSEND_SendAccountChangeProof(const unsigned char* pSalt, const unsigned char* pServerPublic)
{
    D2BnChangeProofStrc tPacket;
    const int bResult = gtBigPair.ComputeLoginProof(&gtLoginRecord, pSalt, pServerPublic);
    SMemZero(gtLoginRecord.szPassword, sizeof(gtLoginRecord.szPassword));
    if (bResult)
    {
        SMemCopy(tPacket.abProof, gtLoginRecord.abProof, sizeof(tPacket.abProof));
        SMemCopy(tPacket.abVerifier, gabNewVerifier, sizeof(tPacket.abVerifier));
        SMemZero(gabNewVerifier, sizeof(gabNewVerifier));
        BNSEND_SendPacket(0x56, &tPacket, sizeof(tPacket));
        return 1;
    }
    return 0;
}

// 0x005223A0
int __fastcall BNDOWNLOAD_SendAccountUpgrade(int bRetry)
{
    if (bRetry && (unsigned int)++gnLoginRetryCount > 1)
        return 0;

    gtBigPair.MakeVerifier(gtLoginRecord.szName, gtLoginRecord.szPassword, gabNewVerifier, gabNewVerifier + 0x20);
    BNSEND_SendPacket(0x57, 0, 0);
    return 1;
}

// 0x005223F0
int __fastcall BNSEND_SendAccountUpgradeProof(unsigned int nServerToken)
{
    D2BnUpgradePacketStrc tPacket;
    D2BnUpgradeInputStrc tInput;
    char szPassword[0x100];
    tInput.nTick = GetTickCount();
    tInput.nServerToken = nServerToken;
    CharLowerBuffA(szPassword, SStrCopy(szPassword, gtLoginRecord.szPassword, 0x100));
    BNDOWNLOAD_HashBuffer(tInput.abDigest, szPassword, SStrLen(szPassword));
    tPacket.nTick = tInput.nTick;
    BNDOWNLOAD_HashBuffer(tPacket.abProof, &tInput, sizeof(tInput));
    SMemCopy(tPacket.abVerifier, gabNewVerifier, sizeof(tPacket.abVerifier));
    SMemZero(gabNewVerifier, sizeof(gabNewVerifier));
    BNSEND_SendPacket(0x58, &tPacket, sizeof(tPacket));
    return 0;
}

// 0x005224C0
int __fastcall BNSEND_CheckServerProof(const unsigned char* pServerProof)
{
    return gtBigPair.BNSEND_CompareServerProof(&gtLoginRecord, pServerProof);
}

// 0x005224E0
int __cdecl GAME_GetLoginRetryCount()
{
    return gnLoginRetryCount;
}

// 0x005224F0
void __cdecl BNSEND_ClearPassword()
{
    SMemZero(gtLoginRecord.szPassword, sizeof(gtLoginRecord.szPassword));
}

extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }
#define CHECK(p,line) if(!(p)){FOG_DisplayHalt("",FOG_GetReturnAddress(),line);exit(-1);}

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, D2_SIZE_T nSize); // 0x006829C0

extern "C" void __cdecl srand(unsigned int nSeed); // 0x00687454

extern "C" int __cdecl rand(); // 0x00687461

extern unsigned char gaSubstitutionBox[30][16]; // 0x006DFF20

extern unsigned char gaCdKeyCharMap[256]; // 0x006E0100

unsigned int __fastcall BNDOWNLOAD_MulAddWords(unsigned int nWords, unsigned int nMultiplier, const unsigned int* pSource, unsigned int* pDest, unsigned int nCarry); // 0x005225E0

void __fastcall BNDOWNLOAD_DecodeKeyDigits(const char* szKey, unsigned char* pOut); // 0x00522650

void __stdcall BNDOWNLOAD_SubstituteKeyNibbles(unsigned int* pKey); // 0x00522980

struct D2CipherKeyView {
 void Init(int); // 0x00522C30
};

void __fastcall BSHA_GetDigest(int,void*); // 0x005241C0

static unsigned int BNDOWNLOAD_CountTerminatedBytes(unsigned int maxLength, unsigned int length, const unsigned char* data); // 0x00523280

inline unsigned int GetNibble(const unsigned int* pKey, unsigned int nIndex)
{
    const int nShift = (nIndex & 7) * 4;
    const unsigned int nWord = 3 - (nIndex >> 3);
    return (pKey[nWord] & (0xF << nShift)) >> nShift;
}

inline void SetNibble(unsigned int* pKey, unsigned int nIndex, unsigned char nValue)
{
    const int nShift = (nIndex & 7) * 4;
    const unsigned int nWord = 3 - (nIndex >> 3);
    pKey[nWord] = (pKey[nWord] & ~(0xF << nShift)) | ((nValue & 0xF) << nShift);
}

struct D2CipherKeyStringView
{
    void __thiscall BNDOWNLOAD_InitCipherKeys(int bEncrypt); // 0x00522C30
};

unsigned int __fastcall BNDOWNLOAD_GetAlignedData(unsigned int nSize); // 0x00523020

// 0x00522500
unsigned int __fastcall BNDOWNLOAD_GetKeyNibble(const unsigned int* pKey, unsigned int nIndex)
{
    const int nShift = (nIndex & 7) * 4;
    return (pKey[3 - (nIndex >> 3)] & (0xF << nShift)) >> nShift;
}

// 0x00522530
void __fastcall BNDOWNLOAD_SetKeyNibble(unsigned int* pKey, unsigned int nIndex, unsigned char nValue)
{
    const int nShift = (nIndex & 7) * 4;
    const unsigned int nWord = 3 - (nIndex >> 3);
    pKey[nWord] = (pKey[nWord] & ~(0xF << nShift)) | ((nValue & 0xF) << nShift);
}

// 0x00522570
inline unsigned int __fastcall BNDOWNLOAD_GetKeyBit(const unsigned int* pKey, unsigned int nIndex)
{
    const int nShift = nIndex & 0x1F;
    return (pKey[3 - (nIndex >> 5)] & (1 << nShift)) >> nShift;
}

// 0x005225A0
inline void __fastcall BNDOWNLOAD_SetKeyBit(unsigned int* pKey, unsigned int nIndex, unsigned char nValue)
{
    const unsigned int nShift = nIndex & 0x1F;
    const unsigned int nWord = 3 - (nIndex >> 5);
    pKey[nWord] = (pKey[nWord] & ~(1 << nShift)) | ((nValue & 1) << nShift);
}

// 0x005225E0
unsigned int __fastcall BNDOWNLOAD_MulAddWords(unsigned int nWords, unsigned int nMultiplier, const unsigned int* pSource, unsigned int* pDest, unsigned int nCarry)
{
    pSource += nWords;
    pDest += nWords;
    while (nWords > 0)
    {
        --nWords;
        const unsigned __int64 nResult = (unsigned __int64)*--pSource * nMultiplier + nCarry;
        *--pDest = (unsigned int)nResult;
        nCarry = (unsigned int)(nResult >> 32);
    }
    return nCarry;
}

// 0x00522650
void __fastcall BNDOWNLOAD_DecodeKeyDigits(const char* szKey, unsigned char* pOut)
{
    int nBase = 5;
    unsigned int nPosition = 0x21;
    for (unsigned int i = 0; i < 26; ++i)
    {
        const unsigned int nFirst = (nPosition + 0x7B5) % 0x34;
        nPosition = (nFirst + 0x7B5) % 0x34;
        const int nValue = gaCdKeyCharMap[(unsigned char)szKey[i]];
        pOut[nFirst] = nValue / nBase;
        pOut[nPosition] = nValue % nBase;
    }
}

// 0x005226D0
static void __fastcall BNDOWNLOAD_PermuteKeyBits(int nUnused, unsigned int* pKey)
{
    unsigned int aCopy[4];
    aCopy[0] = pKey[0];
    aCopy[1] = pKey[1];
    aCopy[2] = pKey[2];
    aCopy[3] = pKey[3];

    unsigned int nPos = 0;
    for (unsigned int i = 0; i < 120; ++i)
    {
        BNDOWNLOAD_SetKeyBit(pKey, i, (unsigned char)BNDOWNLOAD_GetKeyBit(aCopy, nPos));
        nPos += 11;
        if (nPos >= 120)
        {
            nPos -= 120;
            if ((int)nPos < 0)
            {
                nPos += 11;
            }
        }
    }
}

// 0x00522980
void __stdcall BNDOWNLOAD_SubstituteKeyNibbles(unsigned int* pKey)
{
    for (int i = 29; i >= 0; --i)
    {
        unsigned char nValue = (unsigned char)GetNibble(pKey, i);
        for (int j = 29; j > i; --j)
            nValue = gaSubstitutionBox[i][(unsigned char)GetNibble(pKey, j) ^ gaSubstitutionBox[i][nValue]];
        for (int j = i - 1; j >= 0; --j)
            nValue = gaSubstitutionBox[i][(unsigned char)GetNibble(pKey, j) ^ gaSubstitutionBox[i][nValue]];
        SetNibble(pKey, i, gaSubstitutionBox[i][nValue]);
    }
}

// 0x00522AE0
void __fastcall BNDOWNLOAD_DecodeCDKey(const char* szKey, unsigned int* pProduct, unsigned int* pPublic, unsigned char* pPrivate)
{
    if (!szKey || !pPrivate)
    {
        return;
    }

    unsigned char aDigits[52];
    BNDOWNLOAD_DecodeKeyDigits(szKey, aDigits);

    unsigned int aKey[4] = { 0 };
    for (int i = 52; i > 0; --i)
    {
        BNDOWNLOAD_MulAddWords(4, 5, aKey, aKey, aDigits[i - 1]);
    }

    BNDOWNLOAD_SubstituteKeyNibbles(aKey);
    BNDOWNLOAD_PermuteKeyBits(0, aKey);

    *pProduct = aKey[0] >> 10;
    *pPublic = ((aKey[0] & 0x3FF) << 16) | (aKey[1] >> 16);
    *(unsigned short*)pPrivate = (unsigned short)aKey[1];
    *(unsigned int*)(pPrivate + 2) = aKey[2];
    *(unsigned int*)(pPrivate + 6) = aKey[3];
}

// 0x00522BC0
void __fastcall BNDOWNLOAD_FillRandomBytes(char* szBuffer, int nSize)
{
    srand(0x150B);
    for (int i = 0; i < nSize - 1; )
    {
        const char c = (char)rand();
        if (c)
        {
            szBuffer[i] = c;
            i += 1;
        }
    }
    srand(time(0));
    szBuffer[nSize - 1] = 0;
}

// 0x00522C20
void __cdecl BNDOWNLOAD_ClearCryptState()
{
    IDEA_ClearKeySchedules();
    BSHA_ClearContexts();
}

// 0x00522C30
void __fastcall BNDOWNLOAD_InitCipherKeys(const char* szKey, int nUnused, volatile int bEncrypt)
{
    unsigned char abRandom[0x70];
    unsigned char abBlock[0x40];
    unsigned char abDigest[20];

    D2_ASSERT(szKey, 0x4E);

    srand(0x4FA7);
    unsigned char* pRandom = abRandom;
    int nCount = 0x70;
    while (nCount--)
    {
        *pRandom++ = (unsigned char)rand();
    }
    srand(time(0));

    int j = 0;
    for (int i = 0; i < 0x40; ++i)
    {
        if (!szKey[j])
        {
            j = 0;
        }
        abBlock[i] = szKey[j];
        ++j;
    }

    BSHA_InitContext(0);
    BSHA_HashBlock(0, abBlock, (unsigned int*)abDigest);
    BSHA_ClearContexts();

    for (unsigned int i = 0; i < 0x70; ++i)
    {
        abRandom[i] ^= abDigest[i % 20];
    }

    for (int i = 0; i < 3; ++i)
    {
        IDEA_SetKey(i, bEncrypt, (const D2IdeaUserKeyStrc*)&abRandom[i * 16]);
        BSHA_InitContext(i);
        BSHA_HashBlock(i, &abRandom[0x30], 0);
    }
}

// 0x00522E10
unsigned int __fastcall BNDOWNLOAD_DecryptData(unsigned char* data,unsigned int size,unsigned int key)
{
 struct { unsigned char input[64],output[64]; } buffers;
 unsigned char digest[20];
 CHECK(data,0x91);
 const unsigned int& keyValue=key;
 const char* checkedKey=(const char*)keyValue;
 CHECK(checkedKey,0x92);
 ((D2CipherKeyView*)checkedKey)->Init(0);
 if(size<=8)return 0;
 size-=8;
 if(size&63)return 0;
 unsigned int remaining=size;
 int blockIndex=0;
 while(remaining){
  memcpy(buffers.input,data,64);
  BSHA_GetDigest(0,digest);
  if(!(blockIndex&7)){
   for(int i=0;i<64;i+=8)IDEA_CipherBlock(0,(const unsigned short*)&buffers.input[i],(unsigned short*)&buffers.output[i]);
  }else memcpy(buffers.output,buffers.input,64);
  for(int i=0;i<64;++i)buffers.input[i]=buffers.output[i]-digest[(63-i)%20];
  if(!(blockIndex&15))BSHA_HashBlock(0,buffers.input,0);
  ++blockIndex;
  memcpy(data,buffers.input,64);
  remaining-=64;
  data+=64;
 }
 if(data[4]>0){
  IDEA_ClearKeySchedules();BSHA_ClearContexts();return 0;
 }
 BSHA_GetDigest(0,digest);
 if(*(unsigned int*)data!=*(unsigned int*)digest){
  IDEA_ClearKeySchedules();BSHA_ClearContexts();return 0;
 }
 size+=data[5];
 size-=64;
 IDEA_ClearKeySchedules();BSHA_ClearContexts();return size;
}

// 0x00523020
char* __fastcall BNDOWNLOAD_GetAlignedData(char* pBuffer)
{
    D2_ASSERT(pBuffer, 0xF2);
    const unsigned int nMisalign = (unsigned int)pBuffer & 0x3F;
    if (nMisalign)
        pBuffer += 0x40 - nMisalign;
    return pBuffer + 8;
}

// 0x00523060
void __fastcall BNDOWNLOAD_EncodeData(unsigned char* pData, unsigned int nSize, unsigned int nBufferSize, unsigned int nKey)
{
    unsigned char abDigest[20];
    unsigned char aaBlocks[2][64];
    unsigned char abFinalDigest[20];

    D2_ASSERT(pData, 0x105);
    const unsigned int& nKeyValue = nKey;
    const char* szKey = (const char*)nKeyValue;
    D2_ASSERT(szKey, 0x106);
    D2_ASSERT(nBufferSize == BNDOWNLOAD_GetAlignedData(nSize), 0x108);

    ((D2CipherKeyStringView*)szKey)->BNDOWNLOAD_InitCipherKeys(1);

    unsigned int nBlock = 0;
    unsigned int nChunk = 0;
    while (nSize)
    {
        nChunk = nSize;
        if (nChunk >= 0x40)
            nChunk = 0x40;

        memcpy(aaBlocks[0], pData, nChunk);
        if (nChunk < 0x40)
            memset(&aaBlocks[0][nChunk], 0, 0x40 - nChunk);

        BSHA_GetDigest(0, (unsigned int*)abDigest);
        if (!(nBlock & 0xF))
            BSHA_HashBlock(0, aaBlocks[0], 0);

        for (int i = 0; i < 0x40; ++i)
            aaBlocks[1][i] = abDigest[(unsigned int)(0x3F - i) % 20] + aaBlocks[0][i];

        if (!(nBlock & 7))
        {
            for (int i = 0; i < 0x40; i += 8)
                IDEA_CipherBlock(0, (unsigned short*)&aaBlocks[1][i], (unsigned short*)&aaBlocks[0][i]);
        }
        else
        {
            memcpy(aaBlocks[0], aaBlocks[1], 0x40);
        }

        memcpy(pData, aaBlocks[0], 0x40);
        nSize -= nChunk;
        pData += 0x40;
        ++nBlock;
    }

    BSHA_GetDigest(0, (unsigned int*)abFinalDigest);
    D2EncodedTrailerStrc* pTrailer = (D2EncodedTrailerStrc*)pData;
    pTrailer->nDigest = *(unsigned int*)abFinalDigest;
    pTrailer->nReserved = 0;
    pTrailer->nLastBlockSize = (unsigned char)nChunk;
    pTrailer->wReserved = 0;

    IDEA_ClearKeySchedules();
    BSHA_ClearContexts();
}

// 0x00523280
static unsigned int BNDOWNLOAD_CountTerminatedBytes(unsigned int maxLength, unsigned int length, const unsigned char* data)
{
    unsigned int count = 0;
    if (length >= maxLength)
        length = maxLength;
    if (!length)
        return 0;
    do
    {
        --length;
        ++count;
        if (!(*data++))
            return count;
    } while (length);
    return 0;
}

int __fastcall BNDOWNLOAD_HandleChatEvent(const void*, unsigned int); // 0x00520660
int __fastcall BNDOWNLOAD_HandleCreateAccount(const int*, unsigned int); // 0x00520C50
int __fastcall BNDOWNLOAD_HandleCreateAccountEx(const int*, unsigned int); // 0x00520C60
int __fastcall BNDOWNLOAD_HandleChangePassword(const int*, unsigned int); // 0x00520C80
int __fastcall BNDOWNLOAD_HandleClientId(const D2BnClientIdReplyStrc*, unsigned int); // 0x00520CB0
int __fastcall BNDOWNLOAD_HandleLogonChallenge(const int*, unsigned int); // 0x00520D50
int __fastcall BNDOWNLOAD_HandleStartAdvex(const int*, unsigned int); // 0x00520D60
int __fastcall BNDOWNLOAD_HandleLogonChallengeEx(const int*, unsigned int); // 0x00520D70
int __fastcall BNDOWNLOAD_HandleLogonResponse(const int*, unsigned int); // 0x00520DA0
struct D2BnReply00520DC0Strc;
int __fastcall BNDOWNLOAD_HandleStatus(D2BnReply00520DC0Strc* pReply); // 0x00520DC0
struct D2VersionReplyStrc;
int __fastcall BNDOWNLOAD_HandleReportVersion(D2VersionReplyStrc* pReply, int nSize); // 0x00520E50
int __fastcall BNDOWNLOAD_HandleStartVersioning(const D2BnStartVersioningStrc*, unsigned int); // 0x00520F60
int __fastcall BNDOWNLOAD_HandlePing(const void*, unsigned int); // 0x00520FC0
struct D2BnReplyStrc;
int __fastcall BNDOWNLOAD_HandleCdKeyReply(D2BnReplyStrc* pReply); // 0x00520FE0
int __fastcall BNDOWNLOAD_HandleServerList(const void*, unsigned int); // 0x005210A0
int __fastcall BNDOWNLOAD_HandleGetChannelList(const void*, unsigned int); // 0x005210C0
int __fastcall BNDOWNLOAD_HandleGetAdvListEx(const void*, unsigned int); // 0x005210D0
int __fastcall BNDOWNLOAD_HandleEnterChat(const void*, unsigned int); // 0x005210F0
int __fastcall BNDOWNLOAD_HandleGetFileTime(const void*, unsigned int); // 0x00521110
int __fastcall BNDOWNLOAD_HandleCheckAd(const D2BnCheckAdReplyStrc*, unsigned int); // 0x00521150
int __fastcall BNDOWNLOAD_HandleQueryRealms(const void*, unsigned int); // 0x005211D0
int __fastcall BNDOWNLOAD_HandleQueryAdUrl(const void*, unsigned int); // 0x005211E0
int __fastcall BNDOWNLOAD_HandleLogonRealmEx(const void*, unsigned int); // 0x005211F0
int __fastcall BNDOWNLOAD_HandleReadUserData(const void*, unsigned int); // 0x00521200
int __fastcall BNDOWNLOAD_HandleNewsInfo(const void*, unsigned int); // 0x00521210
int __fastcall BNDOWNLOAD_HandleAuthInfo(const unsigned char*, unsigned int); // 0x00521220
int __fastcall BNDOWNLOAD_HandleAuthCheck(const unsigned char*, unsigned int); // 0x005212D0
int __fastcall BNDOWNLOAD_HandleAuthAccountCreate(const void*, unsigned int); // 0x005215B0
int __fastcall BNDOWNLOAD_HandleAuthAccountLogon(const void*, unsigned int); // 0x005216B0
int __fastcall BNDOWNLOAD_HandleAuthAccountLogonProof(const void*, unsigned int); // 0x00521760
int __fastcall BNDOWNLOAD_HandleAuthAccountChange(const void*, unsigned int); // 0x00521800
int __fastcall BNDOWNLOAD_HandleAuthAccountChangeProof(const void*, unsigned int); // 0x005218A0
int __fastcall BNDOWNLOAD_HandleAuthAccountUpgrade(const void*, unsigned int); // 0x00521950
int __fastcall BNDOWNLOAD_HandleAuthAccountUpgradeProof(const void*, unsigned int); // 0x005219B0
int __fastcall BNDOWNLOAD_HandleSetEmail(const void*, unsigned int); // 0x00521AB0
int __fastcall BNDOWNLOAD_HandleOptionalWork(const void*, unsigned int); // 0x00521AC0
int __fastcall BNDOWNLOAD_HandleRequiredWork(const void*, unsigned int); // 0x00521AE0
int __cdecl sub_00520C40_AlwaysOne(void); // 0x00520C40
int __cdecl sub_005210E0_AlwaysOne(void); // 0x005210E0

extern "C" const char gData_006DEF80[4] = ""; // 0x006DEF80
#pragma comment(linker, "/alternatename:_szEmpty_006DEF80=_gData_006DEF80")
#pragma comment(linker, "/alternatename:_gabSha1Pad00=_gData_006DEF80")

D2BnPacketHandler gapfnPacketHandlers[94] = { // 0x0072FFB0
    (D2BnPacketHandler)&sub_00520C40_AlwaysOne,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleServerList,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleClientId,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleStartVersioning,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleReportVersion,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleGetAdvListEx,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleEnterChat,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleGetChannelList,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleChatEvent,
    0,
    0,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleCheckAd,
    0,
    0,
    0,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleStartAdvex,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleLogonChallengeEx,
    0,
    0,
    (D2BnPacketHandler)&sub_005210E0_AlwaysOne,
    0,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandlePing,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleReadUserData,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleLogonChallenge,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleLogonResponse,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleCreateAccount,
    0,
    0,
    0,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleChangePassword,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleGetFileTime,
    0,
    0,
    0,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleStatus,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleCreateAccountEx,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleLogonRealmEx,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleQueryRealms,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleQueryAdUrl,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleCdKeyReply,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleNewsInfo,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleOptionalWork,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleRequiredWork,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthInfo,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthCheck,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthAccountCreate,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthAccountLogon,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthAccountLogonProof,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthAccountChange,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthAccountChangeProof,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthAccountUpgrade,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthAccountUpgradeProof,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleSetEmail,
    0,
    0,
    0,
    0
};

extern "C" const char* gData_00730128[15] = { // 0x00730128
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

unsigned int __fastcall CountTerminatedBytesContext(unsigned int length, const unsigned char* data, unsigned int maxLength)
{
    return BNDOWNLOAD_CountTerminatedBytes(maxLength, length, data);
}
