#include "D2BNClient.h"
#include "BNGatewayAccess.h"

#include "D2Structs.h"

#include "D2DataTbls.h"

#include "D2Primitives.h"

#include "D2ClientMenus.h"

#include "D2BnCryptTypes.h"

#include "D2NetTypes.h"

#include "D2Records.h"

#include "D2LevelTxt.h"

#include "D2StormSha1.h"

#include "D2SetsTxt.h"

#include "D2BnMessages.h"
#include "D2BnPackets.h"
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
#include "D2GameApi.h"
#include "D2ClientDecls.h"

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

struct D2PlayerDataStrc;

struct D2TextHeaderStrc;

struct D2BnSizedReplyStrc;

struct QServer;

struct D2CriticalSectionStrc;

struct D2BnRegistrationPacketStrc;

struct D2BnLogonRequestStrc;

struct D2BnCheckAdPacketStrc;

struct D2BnVersionPacketStrc;

struct D2BnLocalePacketStrc;

struct D2CommonChatIgnoreListStrc;

struct D2CommonIgnoreListStrc;

struct D2SetsTxt;

struct D2SetItemsTxt;

struct D2UniqueItemsTxt;

struct D2UnitStrc;

struct D2DataTablesStrc;

struct D2HotkeyStrc;

struct D2BnGamesListPacketStrc;

struct D2BnAuthHashStrc;

struct D2BnLogonRealmPacketStrc;

struct D2Storm408ElemStrc;

struct D2StormArray408Strc;

struct D2BigLoginRecordStrc;

struct D2BigPowModStrc;

struct D2BigPairStrc;

struct D2BnAdClickStrc;


struct D2BnKeyValuePacketStrc;

struct D2BnReadUserDataReplyStrc;

struct FSafeSock;

struct D2SystemTimeStrc;

struct D2FileTimeStrc;

struct D2TimeZoneInformationStrc;

struct D2BnRegistrationPacketStrc
{
    unsigned long nLead;
    unsigned long nRegistrationVersion;
    unsigned long nRegistrationAuthority;
    unsigned long nClientId;
    unsigned long nClientToken;
    char szText[0x400];
};

struct D2BnLogonRequestStrc
{
    unsigned int dwPlatform;
    unsigned int dwProduct;
    unsigned int dwVersion;
    unsigned int dwUnk0x0C;
};

struct D2BnCheckAdPacketStrc
{
    unsigned int dwPlatform;
    unsigned int dwProduct;
    unsigned int dwVersion;
    long nTime;
};

struct D2BnVersionPacketStrc
{
    unsigned int dwPlatform;
    unsigned int dwProduct;
    unsigned int dwVersion;
    char szText[0x500];
};

struct D2BnLocalePacketStrc
{
    D2FileTimeStrc tSystemTime;
    D2FileTimeStrc tLocalTime;
    long nTimeZoneBias;
    unsigned long nSystemLcid;
    unsigned long nUserLcid;
    unsigned long nUserLangId;
    char szText[0x100];
};

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile* pAddend); // 0x006CC204

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void); // 0x006CC260

extern "C" __declspec(dllimport) int __stdcall SystemTimeToFileTime(const D2SystemTimeStrc* pSystemTime, D2FileTimeStrc* pFileTime); // 0x006CC26C

extern "C" __declspec(dllimport) unsigned long __stdcall GetSystemDefaultLCID(void); // 0x006CC39C

extern "C" __declspec(dllimport) long __stdcall InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand); // 0x006CC3A0

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize);

extern "C" unsigned int __cdecl strlen(const char* szString);

extern "C" long __cdecl _time32(long* pTime); // 0x006850E6

// 0x0051DC70
// <time.inl>'s wrapper: every use is expanded and the unit still gets its own copy.
static inline long time(long* pTime)
{
    return _time32(pTime);
}


int __fastcall BNSEND_SendReportVersion(unsigned int dwExeVersion, unsigned int dwExeHash, const char* szExeInfo); // 0x0051A8F0

int __fastcall BNSEND_SendPacket(unsigned char nId, const void* pData, unsigned int nSize); // 0x0051C5C0

int __fastcall BNSEND_SplitPackets(unsigned char* pBuffer, int nLength); // 0x0051C760

int __fastcall BNDOWNLOAD_RunCheckRevision(int* pArg1, int* pArg2, char* szText); // 0x0051E6D0

extern "C" const char gabSha1Pad00[]; // 0x006DEF80

extern long gnConnected; // 0x00881BF0

extern long gnReceiveThreads; // 0x00881BF4

extern int gbReady; // 0x00881BF8

extern long gnDnsDone; // 0x00881BFC

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned int nSize); // 0x006829C0

int __stdcall SUniConvertWinToUTF16(unsigned short* pDst, const char* szSrc, unsigned int nCount); // 0x006C7960

void* gpChannelList;                                                                               // 0x008818C8

char* gpAdUrlReply; // 0x008818DC


struct D2CommonChatIgnoreListStrc
{
    virtual int IGNORELIST_AddName(const char* szName) = 0;                                                   // 0x00610EB0
    virtual int IGNORELIST_RemoveName(const char* szName) = 0;                                                // 0x0060FB20
    virtual int IGNORELIST_IsListed(const char* szName) = 0;                                              // 0x00610380
    virtual void IGNORELIST_AddAlias() = 0;                                                              // 0x00610F90
    virtual int IGNORELIST_RemoveAlias(const char* szName) = 0;                                           // 0x0060FBE0
    virtual void IGNORELIST_IsTextFiltered() = 0;                                                              // 0x0060FC40
    virtual void IGNORELIST_StoreAccountAlias() = 0;                                                              // 0x00611320
    virtual void IGNORELIST_TranslateAlias(const char* szName, char* szOut, int nSize) = 0;                    // 0x0060F870
    virtual int IGNORELIST_IsEnabled() = 0;                                                               // 0x0060DDF0
    virtual void IGNORELIST_SetEnabled(int bEnabled) = 0;                                                 // 0x0060DE00
    virtual void IGNORELIST_ClearAccountAliases() = 0;                                                             // 0x0060F500
};

struct D2CommonIgnoreListStrc : D2CommonChatIgnoreListStrc
{
};

enum
{
    NUM_HOTKEYS = 114,
};

typedef void (__cdecl* D2WheelCallbackFn)();

typedef int (__stdcall* D2FarProcFn)();


extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern "C" __declspec(dllimport) int __stdcall IsBadCodePtr(D2FarProcFn lpfn); // 0x006CC34C

extern D2WheelCallbackFn gpfnWheelUp; // 0x007A7404

extern D2WheelCallbackFn gpfnWheelDown; // 0x007A7408

extern D2HotkeyStrc gtHotkeys_007A6F90[NUM_HOTKEYS]; // 0x007A6F90

extern unsigned char gabColors_007BCAD8[5]; // 0x007BCAD8

extern int gnDialogState; // 0x00721E34

extern int gnHoverTopX; // 0x00721E3C

extern int gnHoverTopY; // 0x00721E40

extern int gnHoverBottomX; // 0x00721E44

extern int gnHoverBottomY; // 0x00721E48

extern int gnHoverCellX; // 0x00721E4C

extern int gnHoverCellY; // 0x00721E50

extern int gbHoverInBodyLoc; // 0x007BCBE8

extern int gpLastHoverItem; // 0x007BCBF8

extern int gbTextPanelOpen; // 0x007BF1FA

void* gpReply;                                                                                     // 0x008818D0

struct D2BnGamesListPacketStrc
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int nCount;
    char szText[0x100];
};

struct D2BnAuthHashStrc
{
    int nClientToken;
    int nServerToken;
    unsigned char abPasswordHash[0x14];
};

struct D2BnLogonRealmPacketStrc
{
    int nClientToken;
    unsigned char abProof[0x14];
    char szRealmName[0x100];
};


int gdwServerToken; // 0x008818BC

D2BnSizedReplyStrc* gpSizedReply;                                                                  // 0x008818D4

int gbDnsPending; // 0x008818E0

struct D2Storm408ElemStrc
{
    char unk0x00[0x408];
};

struct D2StormArray408Strc
{
    unsigned int m_alloc;
    unsigned int m_count;
    D2Storm408ElemStrc* m_data;
    unsigned int m_chunk;
};

struct D2BnAdClickStrc
{
    int nAdId;
    int bFlag;
};

extern "C" __declspec(dllimport) void* __stdcall CreateThread(void* pThreadAttributes, unsigned long nStackSize, unsigned long (__stdcall* pStartAddress)(void*), void* pParameter, unsigned long nCreationFlags, unsigned long* pThreadId); // 0x006CC250

extern "C" int __cdecl memcmp(const void* pBuffer1, const void* pBuffer2, unsigned int nSize);

int __fastcall BNSEND_SendChangePasswordLegacy(const char* szAccountName, const char* szOldPassword, const char* szNewPassword); // 0x0051A7D0

int __cdecl sub_0051C470_CloseBNetConnection(); // 0x0051C470

unsigned long __cdecl BattleConnectFastest(void* pParameter); // 0x0051D0A0

int __fastcall BNSEND_SendAccountChange(const char* szAccountName, const char* szOldPassword, const char* szNewPassword); // 0x005221F0


extern "C" const char gszTypeNewsTableItem_0072FF8C[]; // 0x0072FF8C

extern int (__fastcall* gpfnNewsMessage)(unsigned int nStamp, const char* szText); // 0x00881C28

extern int (__cdecl* gpfnNewsRefresh)(); // 0x00881C2C

extern D2StormArray408Strc gtNewsItems; // 0x00881C30

extern unsigned int gnNewsNewest; // 0x00881C44


D2BigLoginRecordStrc gtLoginRecord;                                                                // 0x00882680

int __fastcall BNDOWNLOAD_RunCheckRevision(int* pExeVersion, int* pExeHash, char* szText); // 0x0051E6D0
unsigned int __fastcall BNDOWNLOAD_GetAlignedData(unsigned int nSize); // 0x00523020


struct D2BnKeyValuePacketStrc
{
    int nType;
    unsigned int nCount;
    char szText[1];
};


extern "C" char* __cdecl strncpy(char* szDest, const char* szSource, unsigned int nCount); // 0x00687330

struct D2BnReadUserDataReplyStrc
{
    unsigned int nAccounts;
    unsigned int nKeys;
    unsigned int nCookie;
    char aData[1];
};

void* gpReply40;                                                                                     // 0x008818CC

unsigned int gnVersion; // 0x0088252C

struct D2BnHashInputStrc;

struct D2BnLogonResponsePacketStrc;

struct D2BnCreateAccountPacketStrc;

struct D2BnChangePasswordPacketStrc;

struct D2BnReportVersionPacketStrc;

struct D2BnJoinChannelPacketStrc;

struct D2BnStartAdvexPacketStrc;

struct D2BnNotifyJoinPacketStrc;

struct D2BnReadUserDataPacketStrc;

struct D2BnHashInputStrc
{
    unsigned int nClientToken;
    unsigned int nServerToken;
    unsigned char abDigest[20];
};

struct D2BnLogonResponsePacketStrc
{
    unsigned int nClientToken;
    unsigned int nServerToken;
    unsigned char abProof[20];
    char szName[0x100];
};

struct D2BnCreateAccountPacketStrc
{
    unsigned char abPasswordHash[20];
    char szName[0x100];
};

struct D2BnChangePasswordPacketStrc
{
    unsigned int nClientToken;
    unsigned int nServerToken;
    unsigned char abOldProof[20];
    unsigned char abNewHash[20];
    char szName[0x100];
};

struct D2BnReportVersionPacketStrc
{
    unsigned int dwPlatform;
    unsigned int dwProduct;
    unsigned int dwVersion;
    unsigned int nExeVersion;
    unsigned int nExeHash;
    char szExeInfo[0x100];
};

struct D2BnJoinChannelPacketStrc
{
    unsigned int dwFlags;
    char szChannel[0x100];
};

struct D2BnStartAdvexPacketStrc
{
    unsigned int dwState;
    unsigned int dwUptime;
    unsigned int dwGameType;
    unsigned int dwUnknown0C;
    unsigned int f_10;
    char aData[0x100];
};

struct D2BnNotifyJoinPacketStrc
{
    unsigned int dwProduct;
    unsigned int dwVersion;
    char aData[0x200];
};

struct D2BnReadUserDataPacketStrc
{
    unsigned int nAccounts;
    unsigned int nKeys;
    unsigned int nCookie;
    char aData[4];
};

extern "C" void __fastcall __security_check_cookie(unsigned int); // 0x00681A48

extern "C" unsigned short __stdcall ntohs(unsigned short nValue);                                           // 0x006B019E

static void* gpReadUserDataReply;                                                                                    // 0x008818D8


extern "C" __declspec(dllimport) unsigned short __stdcall GetSystemDefaultLangID(void);                    // 0x006CC354


int __fastcall BNSEND_GetSockName(void* pAddress, int* pnLength); // 0x0051C9E0

int __fastcall BNSEND_DecodeCDKey16(int* pProduct, int* pValue1, const char* szKey, int* pValue2);   // 0x0051DDD0


extern "C" const char gszKernel32[];                                                               // 0x006CD6E4

extern BNGatewayAccess gtBnGatewayAccess;                                                           // 0x00881838

#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))

struct D2BnDnsArgsStrc;

class BNGatewayAccess;

struct D2BnPacketHeaderStrc;

static long BNSEND_ExchangeConnected(long nComparand, long nExchange); // 0x0051BEB0

extern "C" int __cdecl isdigit(int c); // 0x00686F0F

extern "C" D2HostentStrc* __stdcall gethostbyname(const char* szName); // 0x006B0192

extern "C" void __cdecl srand(unsigned int nSeed); // 0x00687454

extern "C" int __cdecl rand(); // 0x00687461

extern "C" const char gszSemicolon[]; // 0x006CDA54

int __fastcall BNSEND_SendLogonResponseEx(const char* szName, const char* szPassword); // 0x0051A660

int __fastcall BNSEND_SendCreateAccountEx(const char* szName, const char* szPassword); // 0x0051A740

int __cdecl BNSEND_SendLeaveChat(); // 0x0051AF20

int __fastcall BNSEND_SendAccountCreate(const char* szName, const char* szPassword); // 0x00522130

struct D2BnPacketHeaderStrc
{
    unsigned char nSignature;
    unsigned char nId;
    unsigned short nLength;
};

typedef int (__fastcall* D2BnPacketHandler)(const void* pData, int nSize);

extern D2BnPacketHandler gapfnPacketHandlers[]; // 0x0072FFB0

extern "C" char* __cdecl strchr(const char* s, int c); // 0x00687740

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(D2CriticalSectionStrc* pLock); // 0x006CC214

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(D2CriticalSectionStrc* pLock); // 0x006CC218

extern D2CriticalSectionStrc gtMessageLock; // 0x00882004


void __fastcall BNSEND_GetServerAddress(char* szText, int nSize); // 0x0051C190

int __stdcall sFastestConnect(char* szServerList); // 0x0051CA90

int gnClientToken; // 0x008818C4

unsigned long __stdcall BNSEND_ReceiveThread(void* pParameter); // 0x0051C7E0

int gfSetEmailRequested; // 0x00881C04

unsigned long gnDnsAddr; // 0x00881C08

char* gapDnsAddrList[2]; // 0x00881C0C

D2HostentStrc gtDnsHostent; // 0x00881C14

char gszInfoText[256]; // 0x00882028

char gszBnetHost[0x100]; // 0x008818E8

char gszBnetAddress[0x100]; // 0x008819E8

long gnSendBusy; // 0x00881C00

#define FD_ZERO(set) (((D2FdSetStrc*)(set))->fd_count = 0)

#define FD_SET(fd, set) do { \
    if (((D2FdSetStrc*)(set))->fd_count < 64) \
        ((D2FdSetStrc*)(set))->fd_array[((D2FdSetStrc*)(set))->fd_count++] = (fd); \
} while (0)

struct D2BnCheckAdReplyStrc;

struct D2BnStateStrc;

extern "C" char* __cdecl strcpy(char* szDst, const char* szSrc);

extern "C" int __stdcall __WSAFDIsSet(unsigned int nSocket, D2FdSetStrc* pSet); // 0x006B0180

extern "C" int __stdcall select(int nCount, D2FdSetStrc* pRead, D2FdSetStrc* pWrite, D2FdSetStrc* pExcept, const D2TimevalStrc* pTimeout); // 0x006B0186

FSafeSock* __fastcall FOG_SOCKET_ConnectEx(char* szHostAddress, int nPortNumber, unsigned long (__stdcall* pThreadProc)(void* pParam), void* lpParameter, const char* szName, int bNonBlocking); // 0x0040D8E0

int __cdecl sub_00521DC0_SendAuthCheck();

unsigned short __fastcall CUNIT_GetHotkeyBinding(int nA, int nB); // 0x00469AA0

// 0x0051A490
int __cdecl BNSEND_SendClientId()
{
    D2BnRegistrationPacketStrc tPacket;
    SRegLoadValue("Configuration", "Registration Version", 2, &tPacket.nRegistrationVersion);
    SRegLoadValue("Configuration", "Registration Authority", 2, &tPacket.nRegistrationAuthority);
    SRegLoadValue("Configuration", "Client ID", 2, &tPacket.nClientId);
    SRegLoadValue("Configuration", "Client Token", 2, &tPacket.nClientToken);
    tPacket.nLead = 1;
    tPacket.szText[1] = tPacket.szText[0] = 0;
    BNSEND_SendPacket(0x1E, &tPacket, 0x16);
    return 1;
}

// 0x0051A540
void __fastcall sub_0051A540_SetValue(int nValue)
{
    gdwServerToken = nValue;
}

// 0x0051A560
void __fastcall sub_0051A560_SetValue(int nValue)
{
    gnLogonType = nValue;
}

// 0x0051A580
int __fastcall BNSEND_SendLogonResponse(const char* szName, const char* szPassword)
{
    D2BnLogonResponsePacketStrc tPacket;
    D2BnHashInputStrc tInput;
    char szLower[0x100];
    BNDOWNLOAD_ClearReply(0x29);
    SStrCopy(szLower, szPassword, 0x100);
    unsigned int nLength = SStrLen(szLower);
    CharLowerBuffA(szLower, nLength);
    tInput.nClientToken = GetTickCount();
    tInput.nServerToken = gdwServerToken;
    BNDOWNLOAD_HashBuffer(tInput.abDigest, szLower, nLength);
    tPacket.nClientToken = tInput.nClientToken;
    tPacket.nServerToken = tInput.nServerToken;
    BNDOWNLOAD_HashBuffer(tPacket.abProof, &tInput, sizeof(tInput));
    BNSEND_SendPacket(0x29, &tPacket, SStrCopy(tPacket.szName, szName, 0x100) + 0x1D);
    return 1;
}

// 0x0051A660
int __fastcall BNSEND_SendLogonResponseEx(const char* szName, const char* szPassword)
{
    D2BnLogonResponsePacketStrc tPacket;
    D2BnHashInputStrc tInput;
    char szLower[0x100];
    BNDOWNLOAD_ClearReply(0x3A);
    SStrCopy(szLower, szPassword, 0x100);
    unsigned int nLength = SStrLen(szLower);
    CharLowerBuffA(szLower, nLength);
    tInput.nClientToken = GetTickCount();
    tInput.nServerToken = gdwServerToken;
    BNDOWNLOAD_HashBuffer(tInput.abDigest, szLower, nLength);
    tPacket.nClientToken = tInput.nClientToken;
    tPacket.nServerToken = tInput.nServerToken;
    BNDOWNLOAD_HashBuffer(tPacket.abProof, &tInput, sizeof(tInput));
    BNSEND_SendPacket(0x3A, &tPacket, SStrCopy(tPacket.szName, szName, 0x100) + 0x1D);
    return 1;
}

// 0x0051A740
int __fastcall BNSEND_SendCreateAccountEx(const char* szName, const char* szPassword)
{
    D2BnCreateAccountPacketStrc tPacket;
    char szLower[0x100];
    SStrCopy(szLower, szPassword, 0x100);
    unsigned int nLength = SStrLen(szLower);
    CharLowerBuffA(szLower, nLength);
    BNDOWNLOAD_HashBuffer(tPacket.abPasswordHash, szLower, nLength);
    BNSEND_SendPacket(0x3D, &tPacket, SStrCopy(tPacket.szName, szName, 0x100) + 0x15);
    return 1;
}

// 0x0051A7D0
int __fastcall BNSEND_SendChangePasswordLegacy(const char* szAccountName, const char* szOldPassword, const char* szNewPassword)
{
    D2BnChangePasswordPacketStrc tPacket;
    D2BnHashInputStrc tInput;
    char szLower[0x100];
    SStrCopy(szLower, szOldPassword, 0x100);
    unsigned int nLength = SStrLen(szLower);
    CharLowerBuffA(szLower, nLength);
    tInput.nClientToken = GetTickCount();
    tInput.nServerToken = gdwServerToken;
    BNDOWNLOAD_HashBuffer(tInput.abDigest, szLower, nLength);
    SStrCopy(szLower, szNewPassword, 0x100);
    nLength = SStrLen(szLower);
    CharLowerBuffA(szLower, nLength);
    tPacket.nClientToken = tInput.nClientToken;
    tPacket.nServerToken = tInput.nServerToken;
    BNDOWNLOAD_HashBuffer(tPacket.abOldProof, &tInput, sizeof(tInput));
    BNDOWNLOAD_HashBuffer(tPacket.abNewHash, szLower, nLength);
    BNSEND_SendPacket(0x31, &tPacket, SStrCopy(tPacket.szName, szAccountName, 0x100) + 0x31);
    return 1;
}

// 0x0051A8F0
int __fastcall BNSEND_SendReportVersion(unsigned int dwExeVersion, unsigned int dwExeHash, const char* szExeInfo)
{
    D2BnReportVersionPacketStrc tPacket;
    memset(&tPacket, 0, sizeof(tPacket));
    tPacket.dwPlatform = 0x49583836;
    tPacket.dwProduct = BNCLIENT_IsExpansion() ? 0x44325850 : 0x44324456;
    tPacket.dwVersion = 0xE;
    tPacket.nExeVersion = dwExeVersion;
    tPacket.nExeHash = dwExeHash;
    SStrCopy(tPacket.szExeInfo, szExeInfo, 0x100);
    return BNSEND_SendPacket(7, &tPacket, strlen(tPacket.szExeInfo) + 0x15) >= 0;
}

// 0x0051A9C0
int __cdecl BNSEND_SendStartVersioning()
{
    BNDOWNLOAD_ClearReply(7);
    BNDOWNLOAD_SetArchiveName("");
    D2BnLogonRequestStrc tRequest;
    memset(&tRequest, 0, sizeof(tRequest));
    tRequest.dwPlatform = 0x49583836;
    tRequest.dwProduct = BNCLIENT_IsExpansion() ? 0x44325850 : 0x44324456;
    tRequest.dwVersion = 0x0E;
    BNDOWNLOAD_ClearReply(6);
    if (BNSEND_SendPacket(6, &tRequest, sizeof(tRequest)) < 0)
        return 0;
    while (!BNDOWNLOAD_HasArchiveName())
    {
        if (BNDOWNLOAD_IsReplyReceived(7))
            break;
        if (GAME_GetAbortFlag())
            return 0;
        Sleep(10);
    }
    BNDOWNLOAD_SetStatus(0x66);
    if (BNDOWNLOAD_IsReplyReceived(7))
        return 0;
    char szText[0x100] = { 0 };
    int nArg2;
    int nArg1;
    if (!BNDOWNLOAD_RunCheckRevision(&nArg1, &nArg2, szText))
    {
        BNMESSQUEUE_SetError(1);
        return 0;
    }
    BNDOWNLOAD_SetDownloadText(gabSha1Pad00, 2);
    BNSEND_SendReportVersion(nArg1, nArg2, szText);
    BNDOWNLOAD_WaitForReply(7);
    return 0;
}

// 0x0051AB30
void __fastcall BNSEND_SetAdUrlReply(const void* pData, unsigned int nSize)
{
    if (gpAdUrlReply)
        SMemFree(gpAdUrlReply, ".\\BnSend.cpp", 0x188, 0);
    gpAdUrlReply = (char*)SMemAlloc(nSize, ".\\BnSend.cpp", 0x189, 0);
    memcpy(gpAdUrlReply, pData, nSize);
}

// 0x0051AB80
void __cdecl BNSEND_FreeRealmList()
{
    if (gpReply40)
    {
        FOG_Free(gpReply40, ".\\BnSend.cpp", 410, 0);
    }
    gpReply40 = 0;
}

// 0x0051ABB0
char* __fastcall BNSEND_QueryAdUrl(int nAdId)
{
    BNDOWNLOAD_ClearReply(0x41);
    if (BNSEND_SendPacket(0x41, &nAdId, 4) < 0)
    {
        return 0;
    }

    BNDOWNLOAD_WaitForReply(0x41);
    if (!gpAdUrlReply)
    {
        return 0;
    }

    return gpAdUrlReply + 4;
}

// 0x0051ABF0
void* __cdecl BNSEND_QueryRealms()
{
    BNDOWNLOAD_ClearReply(0x40);
    if (BNSEND_SendPacket(0x40, 0, 0) < 0)
    {
        return 0;
    }
    BNDOWNLOAD_WaitForReply(0x40);
    return gpReply40;
}

// 0x0051AC20
void __cdecl BNSEND_FreeChannelList()
{
    if (gpChannelList)
    {
        FOG_Free((void*)gpChannelList, ".\\BnSend.cpp", 0x1EF, 0);
    }
    gpChannelList = 0;
}

// 0x0051AC50
int __fastcall BNSEND_GetChannelList(int bNoExpansion)
{
    unsigned int nFlags = 0;
    if (BNCLIENT_IsExpansion() && !bNoExpansion)
    {
        nFlags |= 1;
    }

    BNDOWNLOAD_ClearReply(0x0B);
    BNSEND_SendPacket(0x0B, &nFlags, 4);
    BNDOWNLOAD_WaitForReply(0x0B);
    return (int)gpChannelList;
}

// 0x0051ACA0
int __fastcall BNSEND_JoinChannel(const char* szChannel, int bFlag, int bNoExpansion)
{
    D2BnJoinChannelPacketStrc tPacket;
    memset(&tPacket, 0, sizeof(tPacket));
    if (szChannel && *szChannel)
    {
        tPacket.dwFlags = bFlag ? 2 : 0;
        SStrCopy(tPacket.szChannel, szChannel, 0x100);
    }
    else
    {
        tPacket.dwFlags = 1;
        if (BNCLIENT_IsExpansion() && !bNoExpansion)
            tPacket.dwFlags |= 4;
        SStrCopy(tPacket.szChannel, "Diablo II", 0x100);
    }
    BNSEND_SendPacket(0xC, &tPacket, strlen(tPacket.szChannel) + 5);
    return 1;
}

// 0x0051AD70
int __fastcall BNSEND_EscapeBytes(unsigned char* data, unsigned int length)
{
 if(length>0) {
 unsigned int i=0;
 do {
  if(i==255)return 0;
  if(data[0]==0) {
   SMemCopy(data+2,data+1,256);
   ++length;
   data[1]=1;
   data[0]=255;
   ++data;
   ++i;
  } else if(data[0]==255) {
   SMemCopy(data+2,data+1,256);
   ++length;
   data[1]=255;
   data[0]=255;
   ++data;
   ++i;
  }
 ++i;
 ++data;
 } while(i<length);
 }
 return 1;
}

// 0x0051AE10
int __fastcall BNSEND_SendEnterChat(const char* szArg1, const char* szArg2, int nArg3)
{
    int nProduct = BNCLIENT_IsExpansion() ? 0x44325850 : 0x44324456;
    BNSEND_SendPacket(0x0B, &nProduct, 4);

    char szBuffer[0x200] = { 0 };
    SStrCopy(szBuffer, szArg1, 0x100);
    SStrCopy(&szBuffer[strlen(szBuffer) + 1], szArg2, 0x100);
    return BNSEND_SendPacket(0x0A, szBuffer, strlen(szBuffer) + strlen(&szBuffer[strlen(szBuffer) + 1]) + 2) >= 0;
}

// 0x0051AF20
int __cdecl BNSEND_SendLeaveChat()
{
    return BNSEND_SendPacket(0x10, 0, 0) >= 0;
}

// 0x0051AF40
int __fastcall BNSEND_ChatCommand(const char* szText)
{
    if (!szText || !strlen(szText))
    {
        return 0;
    }

    unsigned short wszText[0x200];
    unsigned int nLength = SUniConvertWinToUTF16(wszText, szText, 0x1FF);
    if (!nLength)
    {
        return 0;
    }

    wszText[nLength] = 0;

    char szBuffer[0x200];
    if (SUniConvertUTF16to8(szBuffer, 0x1FF, wszText, 0x1FF, &nLength, 0))
    {
        return 0;
    }

    szBuffer[nLength] = 0;
    return BNSEND_SendPacket(0x0E, szBuffer, nLength) >= 0;
}

// 0x0051B010
int __cdecl BNSEND_CheckAd()
{
    D2BnCheckAdPacketStrc tPacket;
    tPacket.dwPlatform = 0x49583836;
    tPacket.dwProduct = BNCLIENT_IsExpansion() ? 0x44325850 : 0x44324456;
    tPacket.dwVersion = gnVersion;
    tPacket.nTime = time(0);
    BNSEND_SendPacket(0x15, &tPacket, sizeof(tPacket));
    return 1;
}

// 0x0051B060
int __cdecl BNSEND_SendDisplayAd()
{
    D2BnVersionPacketStrc tPacket;
    tPacket.dwPlatform = 0x49583836;
    tPacket.dwProduct = BNCLIENT_IsExpansion() ? 0x44325850 : 0x44324456;
    tPacket.dwVersion = gnVersion;
    tPacket.szText[1] = tPacket.szText[0] = 0;
    BNSEND_SendPacket(0x21, &tPacket, 0x0E);
    return 1;
}

// 0x0051B0E0
int __fastcall BNSEND_SendStartAdvex(const char* szGameName, const char* szPassword, const char* szStatstring, int nGameType)
{
    D2BnStartAdvexPacketStrc tPacket;
    tPacket.dwState = 0;
    tPacket.dwUptime = 0;
    tPacket.dwGameType = nGameType;
    tPacket.dwUnknown0C = 0;
    tPacket.f_10 = 0;
    if (!szGameName)
        szGameName = "";
    if (!szPassword)
        szPassword = "";
    if (!szStatstring)
        szStatstring = "";
    if (*szPassword)
        tPacket.dwState = 1;
    char* pText = tPacket.aData;
    pText += SStrCopy(pText, szGameName, 0x100) + 1;
    pText += SStrCopy(pText, szPassword, 0x100) + 1;
    unsigned int nLength = SStrCopy(pText, szStatstring, 0x100);
    nLength += (pText - tPacket.aData) + 0x15;
    BNSEND_SendPacket(0x1C, &tPacket, nLength);
    return 1;
}

// 0x0051B1B0
int __cdecl BNSEND_SendStopAdv()
{
    BNSEND_SendPacket(2, 0, 0);
    return 1;
}

// 0x0051B1D0
int __cdecl BNSEND_LeaveGame()
{
    IGNORELIST_GetOrCreateIgnoreList()->IGNORELIST_ClearAccountAliases();
    BNSEND_SendPacket(0x1F, 0, 0);
    return 1;
}

// 0x0051B1F0
int __fastcall BNSEND_GetStartAdvResult(int* pValue)
{
    *pValue = BNDOWNLOAD_GetReplyValue(0x1C);
    return BNDOWNLOAD_IsReplyReceived(0x1C);
}

// 0x0051B210
void __cdecl BNSEND_FreeGamesList()
{
    if (gpReply)
    {
        FOG_Free(gpReply, ".\\BnSend.cpp", 0x36A, 0);
    }

    gpReply = 0;
}

// 0x0051B240
void* __fastcall BNSEND_GetGamesList(const char* szGameName, const char* szGamePassword, int nUnused1, int nUnused2)
{
    D2BnGamesListPacketStrc tPacket;
    tPacket.unk0x00 = 0;
    tPacket.unk0x04 = 0;
    tPacket.unk0x08 = 0;
    tPacket.nCount = 0x19;

    char* pText = tPacket.szText;
    if (szGameName)
    {
        pText += SStrCopy(pText, szGameName, 0x100) + 1;
    }
    else
    {
        pText += SStrCopy(pText, "", 0x100) + 1;
    }

    if (szGamePassword)
    {
        pText += SStrCopy(pText, szGamePassword, 0x100) + 1;
    }
    else
    {
        pText += SStrCopy(pText, "", 0x100) + 1;
    }

    const int nLength = SStrCopy(pText, "", 0x100);
    const int nSize = (int)(pText - tPacket.szText) + nLength + 1 + 0x10;

    BNDOWNLOAD_ClearReply(9);
    BNSEND_SendPacket(9, &tPacket, nSize);
    BNDOWNLOAD_WaitForReply(9);
    return gpReply;
}

// 0x0051B320
int __fastcall BNSEND_SendNotifyJoin(const char* szGameName, const char* szPassword)
{
    D2BnNotifyJoinPacketStrc tPacket;
    tPacket.dwProduct = BNCLIENT_IsExpansion() ? 0x44325850 : 0x44324456;
    tPacket.dwVersion = 0xE;
    char* pText = tPacket.aData;
    pText += SStrCopy(pText, szGameName, 0x100) + 1;
    unsigned int nLength = SStrCopy(pText, szPassword, 0x100);
    nLength += (pText - tPacket.aData) + 9;
    BNSEND_SendPacket(0x22, &tPacket, nLength);
    return 1;
}

// 0x0051B3B0
void __cdecl BNSEND_FreeRealmLogonReply()
{
    if (gpSizedReply)
    {
        FOG_Free(gpSizedReply, ".\\BnSend.cpp", 0x3B2, 0);
    }
    gpSizedReply = 0;
}

// 0x0051B3E0
void __fastcall BNSEND_SetRealmLogonReply(const void* pData, unsigned int nSize)
{
    if (gpSizedReply)
        FOG_Free(gpSizedReply, ".\\BnSend.cpp", 0x3B2, 0);
    gpSizedReply = 0;
    gpSizedReply = (D2BnSizedReplyStrc*)FOG_Alloc(nSize + 4, ".\\BnSend.cpp", 0x3BB, 0);
    gpSizedReply->nSize = nSize;
    memcpy(gpSizedReply->abData, pData, nSize);
    if (nSize != 8 && nSize >= 0x48)
    {
        unsigned int* pValue = &gpSizedReply->nValue;
        *pValue = ntohs(*pValue);
    }
}

// 0x0051B460
D2BnSizedReplyStrc* __fastcall BNSEND_LogonRealm(const char* szRealmName, const char* szRealmPassword)
{
    if (!szRealmName)
    {
        return 0;
    }

    D2BnAuthHashStrc tHash;
    gnClientToken += 1;
    tHash.nClientToken = gnClientToken;
    tHash.nServerToken = gdwServerToken;
    BNDOWNLOAD_HashBuffer(tHash.abPasswordHash, szRealmPassword, strlen(szRealmPassword));

    D2BnLogonRealmPacketStrc tPacket;
    tPacket.nClientToken = gnClientToken;
    BNDOWNLOAD_HashBuffer(tPacket.abProof, &tHash, 0x1C);
    const int nLength = SStrCopy(tPacket.szRealmName, szRealmName, 0x100) + 1;

    BNDOWNLOAD_ClearReply(0x3E);
    if (BNSEND_SendPacket(0x3E, &tPacket, nLength + 0x18) < 0)
    {
        return 0;
    }

    BNDOWNLOAD_WaitForReply(0x3E);
    return gpSizedReply;
}

// 0x0051B540
void __cdecl BNSEND_SendLocaleInfo()
{
    D2TimeZoneInformationStrc tTimeZone;
    memset(&tTimeZone, 0, sizeof(tTimeZone));
    GetTimeZoneInformation(&tTimeZone);
    D2SystemTimeStrc tSystemTime;
    GetSystemTime(&tSystemTime);
    D2SystemTimeStrc tLocalTime;
    GetLocalTime(&tLocalTime);
    D2BnLocalePacketStrc tPacket;
    SystemTimeToFileTime(&tSystemTime, &tPacket.tSystemTime);
    SystemTimeToFileTime(&tLocalTime, &tPacket.tLocalTime);
    tPacket.nTimeZoneBias = tTimeZone.nBias;
    tPacket.nSystemLcid = GetSystemDefaultLCID();
    tPacket.nUserLcid = GetUserDefaultLCID();
    tPacket.nUserLangId = GetUserDefaultLangID();
    tPacket.szText[0] = 0;
    GetLocaleInfoA(0x400, 3, tPacket.szText, 0x40);
    char* p = tPacket.szText + strlen(tPacket.szText) + 1;
    GetLocaleInfoA(0x400, 5, p, 0x40);
    p += strlen(p) + 1;
    GetLocaleInfoA(0x400, 7, p, 0x40);
    p += strlen(p) + 1;
    GetLocaleInfoA(0x400, 0x1002, p, 0x40);
    p += strlen(p) + 1;
    BNSEND_SendPacket(0x12, &tPacket, p - tPacket.szText + 0x20);
}

// 0x0051B6C0
int __fastcall BNSEND_SendAdClick(int nAdId, int bFlag)
{
    D2BnAdClickStrc tRecord;
    tRecord.nAdId = nAdId;
    tRecord.bFlag = bFlag != 0;
    BNSEND_SendPacket(0x16, &tRecord, sizeof(tRecord));
    return 1;
}

// 0x0051B6F0
int __fastcall BNSEND_SendWriteUserData(const char* szName, unsigned int nCount, const char** ppKeys, const char** ppValues)
{
    unsigned int nSize = SStrLen(szName) + 1;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        nSize += SStrLen(ppKeys[i]) + 1;
        nSize += SStrLen(ppValues[i]) + 1;
    }

    D2BnKeyValuePacketStrc* pPacket = (D2BnKeyValuePacketStrc*)FOG_Alloc(nSize + 8, ".\\BnSend.cpp", 0x4C4, 0);
    pPacket->nType = 1;
    pPacket->nCount = nCount;

    char* pText = pPacket->szText;
    pText += SStrCopy(pText, szName, 0x7FFFFFFF) + 1;

    unsigned int i;
    for (i = 0; i < nCount; ++i)
    {
        pText += SStrCopy(pText, ppKeys[i], 0x7FFFFFFF) + 1;
    }

    for (i = 0; i < nCount; ++i)
    {
        pText += SStrCopy(pText, ppValues[i], 0x7FFFFFFF) + 1;
    }

    BNDOWNLOAD_ClearReply(0x27);
    int bResult = BNSEND_SendPacket(0x27, pPacket, (unsigned int)(pText - (char*)pPacket)) >= 0;
    FOG_Free(pPacket, ".\\BnSend.cpp", 0x4E0, 0);
    return bResult;
}

// 0x0051B820
void __fastcall BNSEND_SetReadUserDataReply(const void* pData, unsigned int nSize)
{
    if (gpReadUserDataReply)
        FOG_Free(gpReadUserDataReply, ".\\BnSend.cpp", 0x4EC, 0);
    gpReadUserDataReply = FOG_Alloc(nSize, ".\\BnSend.cpp", 0x4ED, 0);
    memcpy(gpReadUserDataReply, pData, nSize);
}

// 0x0051B870
int __fastcall BNSEND_SendReadUserData(const char* szAccount, unsigned int nKeys, unsigned int nCookie, const char* const* ppKeys)
{
    unsigned int nSize = SStrLen(szAccount) + 1;
    for (unsigned int i = 0; i < nKeys; ++i)
        nSize += SStrLen(ppKeys[i]) + 1;

    D2BnReadUserDataPacketStrc* pPacket = (D2BnReadUserDataPacketStrc*)FOG_Alloc(nSize + 0xC, ".\\BnSend.cpp", 0x506, 0);
    pPacket->nAccounts = 1;
    pPacket->nKeys = nKeys;
    pPacket->nCookie = nCookie;
    char* pText = pPacket->aData;
    pText += SStrCopy(pText, szAccount, 0x7FFFFFFF) + 1;
    for (unsigned int i = 0; i < nKeys; ++i)
        pText += SStrCopy(pText, ppKeys[i], 0x7FFFFFFF) + 1;

    BNDOWNLOAD_ClearReply(0x26);
    int bResult = BNSEND_SendPacket(0x26, pPacket, pText - (char*)pPacket) >= 0;
    FOG_Free(pPacket, ".\\BnSend.cpp", 0x521, 0);
    return bResult != 0;
}

// 0x0051B960
int __fastcall BNSEND_GetReadUserDataReply(unsigned int nKeys, unsigned int nCookie, char** ppValues, const unsigned int* pSizes)
{
    if (!BNDOWNLOAD_IsReplyReceived(0x26))
        return 0;

    D2BnReadUserDataReplyStrc* pReply = (D2BnReadUserDataReplyStrc*)gpReadUserDataReply;
    if (!pReply || pReply->nAccounts != 1 || pReply->nKeys != nKeys || pReply->nCookie != nCookie)
        return 0;

    const char* pText = pReply->aData;
    for (unsigned int i = 0; i < nKeys; ++i)
    {
        if (*pText)
        {
            strncpy(ppValues[i], pText, pSizes[i]);
            const unsigned int nSize = pSizes[i];
            ppValues[i][nSize] = 0;
        }
        else
        {
            *ppValues[i] = 0;
        }
        pText += SStrLen(pText) + 1;
    }
    return 1;
}

// 0x0051BA00
int __fastcall BNSEND_SetEmail(const char* szEmail)
{
    char szBuffer[0x100];
    D2_ASSERT(szEmail, 0x55D);
    unsigned int nLength = SStrLen(szEmail);
    D2_ASSERT(nLength < 0x100, 0x565);
    memcpy(szBuffer, szEmail, nLength);
    szBuffer[nLength] = 0;
    return BNSEND_SendPacket(0x59, szBuffer, nLength + 1) >= 0;
}

// 0x0051BAA0
int __fastcall BNSEND_ResetPassword(const char* szAccountName, const char* szEmail)
{
    char szBuffer[0x200];
    D2_ASSERT(szAccountName, 0x578);
    D2_ASSERT(*szAccountName, 0x579);
    if (szEmail && *szEmail)
    {
        unsigned int nAccount = SStrLen(szAccountName) + 1;
        D2_ASSERT(nAccount <= 0x100, 0x581);
        memcpy(szBuffer, szAccountName, nAccount);
        unsigned int nEmail = SStrLen(szEmail) + 1;
        D2_ASSERT(nEmail <= 0x100, 0x588);
        memcpy(&szBuffer[nAccount], szEmail, nEmail);
        return BNSEND_SendPacket(0x5A, szBuffer, nEmail + nAccount) >= 0;
    }
    return 0;
}

// 0x0051BB90
int __fastcall BNSEND_ChangeEmail(const char* first,const char* second,const char* third)
{
 char buffer[768];
 D2_ASSERT(first,1433);
 D2_ASSERT(*first,1434);
 if(!second || !*second || !third || !*third) return 0;
 unsigned int firstSize=SStrLen(first)+1;
 D2_ASSERT(firstSize<=256,1444);
 memcpy(buffer,first,firstSize);
 char* cursor=buffer+firstSize;
 char** ppCursor=&cursor;
 unsigned int secondSize=SStrLen(second)+1;
 D2_ASSERT(secondSize<=256,1452);
 memcpy(*ppCursor,second,secondSize);
 *ppCursor+=secondSize;
 unsigned int thirdSize=SStrLen(third)+1;
 D2_ASSERT(thirdSize<=256,1460);
 memcpy(*ppCursor,third,thirdSize);
 return BNSEND_SendPacket(0x5B,buffer,thirdSize+secondSize+firstSize)>=0;
}

// 0x0051BCF0
int __cdecl BNSEND_SendCrashDump()
{
    unsigned int nSize = 0x5DC;
    char aBuffer[0x5DC];
    if (!EXCEPTIONS_ReadCrashDump(aBuffer, &nSize))
        return 0;
    return BNSEND_SendPacket(0x5D, aBuffer, nSize) >= 0;
}

// 0x0051BD60
void __fastcall BNSEND_SetRealmList(const void* pData, unsigned int nSize)
{
    if (gpReply40)
        FOG_Free(gpReply40, ".\\BnSend.cpp", 0x19A, 0);
    gpReply40 = 0;
    gpReply40 = FOG_Alloc(nSize, ".\\BnSend.cpp", 0x16B, 0);
    memcpy(gpReply40, pData, nSize);
}

// 0x0051BDC0
void __fastcall BNSEND_SetChannelList(const void* pData, unsigned int nSize)
{
    if (gpChannelList)
        FOG_Free(gpChannelList, ".\\BnSend.cpp", 0x1EF, 0);
    gpChannelList = 0;
    gpChannelList = FOG_Alloc(nSize, ".\\BnSend.cpp", 0x1E6, 0);
    memcpy(gpChannelList, pData, nSize);
}

// 0x0051BE20
void __fastcall BNSEND_SetGamesList(const void* pData, unsigned int nSize)
{
    if (gpReply)
        FOG_Free(gpReply, ".\\BnSend.cpp", 0x36A, 0);
    gpReply = 0;
    gpReply = FOG_Alloc(nSize, ".\\BnSend.cpp", 0x326, 0);
    memcpy(gpReply, pData, nSize);
}

// 0x0051BEA0
long __cdecl BNSEND_IsConnected()
{
    return InterlockedCompareExchange(&gnConnected, 0, 0);
}

// 0x0051BEB0
static long BNSEND_ExchangeConnected(long nComparand, long nExchange)
{
    return InterlockedCompareExchange(&gnConnected, nExchange, nComparand);
}

// 0x0051BED0
void __fastcall BNSEND_SetDnsPending(int bPending)
{
    gbDnsPending = bPending;
    Sleep(10);
}

long __fastcall ExchangeConnectedContext(long nExchange, long nComparand)
{
    return BNSEND_ExchangeConnected(nComparand, nExchange);
}

// 0x0051BEE0
unsigned long __stdcall BNSEND_ResolveHostThread(void* pArguments)
{
    D2BnDnsArgsStrc* pArgs = (D2BnDnsArgsStrc*)pArguments;
    char* szOut = pArgs->szResult;
    const char* szHost = pArgs->szHost;
    D2HostentStrc* pHost;
    if (isdigit(*szHost))
    {
        const unsigned long nAddr = inet_addr(szHost);
        if (nAddr == 0xFFFFFFFF)
        {
            BNDOWNLOAD_LogPrintf("ERROR GetServersList: inet_addr failed to convert IP (%d)", WSAGetLastError());
            return 0;
        }
        gtDnsHostent.h_addr_list = gapDnsAddrList;
        gapDnsAddrList[0] = (char*)&gnDnsAddr;
        gapDnsAddrList[1] = 0;
        pHost = &gtDnsHostent;
        gnDnsAddr = nAddr;
    }
    else
    {
        pHost = gethostbyname(szHost);
        if (!pHost)
        {
            BNDOWNLOAD_LogPrintf("ERROR GetServersList: gethostbyname failed to get server list (%d)", WSAGetLastError());
            return 0;
        }
    }

    char** ppList = pHost->h_addr_list;
    int nCount = 0;
    BNCLIENT_DebugLog("");
    BNCLIENT_DebugLog("Original servlist:");
    while (ppList[nCount])
    {
        BNCLIENT_DebugLog("%d --> %s", nCount, inet_ntoa(*(D2InAddrStrc*)ppList[nCount]));
        ++nCount;
    }
    BNCLIENT_DebugLog("");
    BNCLIENT_DebugLog("Scrambled servlist:");

    srand(GetTickCount());
    for (int j = 0; j < nCount - 1; ++j)
    {
        const int k = rand() * (nCount - 1 - j) / 0x8000 + j;
        D2_ASSERT(j <= k, 0x1AD);
        BNCLIENT_DebugLog("%d <-> %d SWAP", j, k);
        const unsigned long nTemp = ((D2InAddrStrc*)ppList[j])->s_addr;
        ((D2InAddrStrc*)ppList[j])->s_addr = ((D2InAddrStrc*)ppList[k])->s_addr;
        ((D2InAddrStrc*)ppList[k])->s_addr = nTemp;
    }
    BNCLIENT_DebugLog("");

    char* p = szOut;
    for (char** pp = pHost->h_addr_list; *pp; ++pp)
    {
        p += SStrCopy(p, inet_ntoa(*(D2InAddrStrc*)*pp), 0x7FFFFFFF);
        p += SStrCopy(p, gszSemicolon, 0x7FFFFFFF);
    }
    if (p > szOut)
        p[-1] = 0;
    return 1;
}

// 0x0051C170
int __cdecl BNSEND_RequestBnServerIni()
{
    return BNDOWNLOAD_SendGetFileTime("bnserver-D2DV.ini", 0x80000004);
}

// 0x0051C180
BNGatewayAccess* __cdecl BNSEND_GetGatewayAccess()
{
    gtBnGatewayAccess.Load();
    return &gtBnGatewayAccess;
}

// 0x0051C190
void __fastcall BNSEND_GetServerAddress(char* szText, int nSize)
{
    char szBuffer[0x100];
    *szText = 0;
    gtBnGatewayAccess.Load();
    SStrCopy(szText, gtBnGatewayAccess.DNS(gtBnGatewayAccess.m_nCurGateway), nSize);
    if (SRegLoadString("Diablo II", "BNETIP", 0, szBuffer, 0x100))
        SStrCopy(szText, szBuffer, nSize);
}

// 0x0051C210
void __fastcall BNSEND_GetDnsPending(int* pState)
{
    D2_ASSERT(pState, 0x280);
    *pState = gbDnsPending;
}

// 0x0051C240
int __fastcall BNSEND_Logon(const char* szName, const char* szPassword)
{
    switch (BNCLIENT_GetLogonType())
    {
    case 0:
        BNDOWNLOAD_ClearReply(0x3A);
        BNSEND_SendLogonResponseEx(szName, szPassword);
        return 1;
    case 1:
        BNDOWNLOAD_ClearReply(0x54);
        return BNSEND_SendAccountLogon(szName, szPassword);
    }
    return 0;
}

// 0x0051C290
int __cdecl BNSEND_GetLogonResult()
{
    if (GAME_GetAbortFlag())
    {
        BNMESSQUEUE_SetError(0x12);
        return 0;
    }
    switch (BNCLIENT_GetLogonType())
    {
    case 0:
        return BNDOWNLOAD_IsReplyReceived(0x3A);
    case 1:
        return BNDOWNLOAD_IsReplyReceived(0x54);
    }
    return 0;
}

// 0x0051C2D0
int __fastcall BNSEND_CreateAccount(const char* szName, const char* szPassword)
{
    switch (BNCLIENT_GetLogonType())
    {
    case 0:
        BNDOWNLOAD_ClearReply(0x3D);
        BNSEND_SendCreateAccountEx(szName, szPassword);
        return 1;
    case 1:
        BNDOWNLOAD_ClearReply(0x52);
        return BNSEND_SendAccountCreate(szName, szPassword);
    }
    return 0;
}

// 0x0051C320
int __fastcall BNSEND_GetCreateAccountResult(int* pResult)
{
    *pResult = GAME_GetCreateAccountResult();
    switch (BNCLIENT_GetLogonType())
    {
    case 0:
        return BNDOWNLOAD_IsReplyReceived(0x3D);
    case 1:
        return BNDOWNLOAD_IsReplyReceived(0x52);
    }
    return 0;
}

// 0x0051C350
int __fastcall BNSEND_ChangePassword(const char* szAccountName, const char* szOldPassword, const char* szNewPassword)
{
    switch (BNCLIENT_GetLogonType())
    {
    case 0:
        BNDOWNLOAD_ClearReply(0x31);
        BNSEND_SendChangePasswordLegacy(szAccountName, szOldPassword, szNewPassword);
        return 1;
    case 1:
        BNDOWNLOAD_ClearReply(0x56);
        return BNSEND_SendAccountChange(szAccountName, szOldPassword, szNewPassword);
    }
    return 0;
}

// 0x0051C3B0
int __fastcall BNSEND_GetChangePasswordResult(int* pResult)
{
    *pResult = GAME_GetChangePasswordResult();
    switch (BNCLIENT_GetLogonType())
    {
    case 0:
        return BNDOWNLOAD_IsReplyReceived(0x31);
    case 1:
        return BNDOWNLOAD_IsReplyReceived(0x56);
    }
    return 0;
}

extern long gnConnected; // 0x00881BF0

extern "C" const char gszNewline[]; // 0x006FFCB0

// 0x0051C460
int __cdecl BNSEND_LeaveChat()
{
    BNSEND_SendLeaveChat();
    return 1;
}

extern "C" int __cdecl BNDOWNLOAD_SetDisconnected(); // 0x00520AD0
// 0x0051C470
int __cdecl sub_0051C470_CloseBNetConnection()
{
    BNSEND_FreeChannelList();
    BNSEND_FreeGamesList();
    CACHE_FreeCache();
    BNMESSQUEUE_FreeAllMessages();
    BNSEND_ClearSrpState();
    InterlockedExchange(&gnDnsDone, 1);
    while (InterlockedCompareExchange(&gnReceiveThreads, 0, 0))
        Sleep(10);
    const long hSocket = InterlockedCompareExchange(&gnConnected, 0, 0);
    if (hSocket)
    {
        BNDOWNLOAD_SetDisconnected();
        while (InterlockedCompareExchange(&gnSendBusy, 0, 0))
            Sleep(10);
        if (InterlockedCompareExchange(&gnConnected, 0, hSocket) == hSocket)
            FOG_SOCKET_Destroy((FSafeSock*)hSocket);
    }
    BNDOWNLOAD_StopDownloads();
    while (BNDOWNLOAD_HasPendingDownloads())
        Sleep(10);
    if (InterlockedCompareExchange(&gnSendBusy, 0, 0))
    {
        int nWaited = 0;
        do
        {
            nWaited += 100;
            Sleep(10);
            if (nWaited > 60)
                return 0;
        }
        while (InterlockedCompareExchange(&gnSendBusy, 0, 0));
    }
    return 1;
}

// 0x0051C570
int __fastcall BNSEND_SendLine(const char* szLine)
{
    FSafeSock* pSocket = (FSafeSock*)InterlockedCompareExchange(&gnConnected, 0, 0);
    FOG_SOCKET_Send(pSocket, (char *)szLine, strlen(szLine));
    FOG_SOCKET_Send(pSocket, (char *)gszNewline, 1);
    return 1;
}

// 0x0051C5C0
int __fastcall BNSEND_SendPacket(unsigned char nId, const void* pData, unsigned int nSize)
{
    D2BnPacketHeaderStrc tHeader;
    char aBuffer[0x2000];
    tHeader.nSignature = 0xFF;
    tHeader.nId = nId;
    tHeader.nLength = (unsigned short)(nSize + 4);
    FSafeSock* pSafeSock = (FSafeSock*)InterlockedCompareExchange(&gnConnected, 0, 0);
    if (!pSafeSock || InterlockedCompareExchange(&gnDnsDone, 0, 0))
    {
        BNDOWNLOAD_SetDisconnected();
        return 0;
    }
    if (!pData)
        nSize = 0;
    unsigned int nTotal = nSize + 4;
    SMemCopy(aBuffer, &tHeader, 4);
    if (pData && nTotal < 0x2000)
        SMemCopy(aBuffer + 4, pData, nSize);
    return FOG_SOCKET_Send(pSafeSock, aBuffer, nTotal);
}

// 0x0051C6B0
int __fastcall BNSEND_QueueTextLine(const char* szText)
{
    return BNMESSQUEUE_QueueText(1, szText);
}

// 0x0051C6C0
void __fastcall BNSEND_QueueTextLines(const char* szText)
{
    char szLine[288];

    const char* pEnd = strchr(szText, '\r');
    while (pEnd)
    {
        const int nLength = D2_MIN(pEnd - szText, 287);
        memcpy(szLine, szText, nLength);
        szLine[nLength] = 0;
        BNMESSQUEUE_QueueText(1, szLine);
        szText = pEnd + 1;
        if (pEnd[1] == '\n')
            ++szText;
        pEnd = strchr(szText, '\r');
    }
}

long gnReceiveThreads; // 0x00881BF4
long gnDnsDone; // 0x00881BFC
long gnConnected; // 0x00881BF0
int gbReady; // 0x00881BF8

// 0x0051C760
int __fastcall BNSEND_SplitPackets(unsigned char* pBuffer, int nLength)
{
    unsigned char* p = pBuffer;
    for (;;)
    {
        while (*p != 0xFF && p - pBuffer < nLength)
            ++p;
        const unsigned short nSize = *(unsigned short*)(p + 2);
        const int nLeft = pBuffer + nLength - p;
        if ((unsigned int)nLeft < 4 || nLeft < nSize)
            break;
        BNSEND_DispatchPacket(p[1], p + 4, nSize - 4);
        p += nSize;
    }
    const int nRemain = pBuffer + nLength - p;
    memcpy(pBuffer, p, nRemain);
    return nRemain;
}

// 0x0051C7E0
unsigned long __stdcall BNSEND_ReceiveThread(void* pParameter)
{
    char aBuffer[0x2000 + 1];
    int nResult = 1;
    if (InterlockedIncrement(&gnReceiveThreads) > 1)
    {
        InterlockedDecrement(&gnReceiveThreads);
        return 1;
    }
    while (!InterlockedCompareExchange(&gnDnsDone, 0, 0) && !gbReady)
        Sleep(10);
    unsigned long dwLastTick = GetTickCount();
    int nUsed = 0;
    FSafeSock* pSafeSock = (FSafeSock*)InterlockedCompareExchange(&gnConnected, 0, 0);
    while (pSafeSock && !pSafeSock->bStopping && !InterlockedCompareExchange(&gnDnsDone, 0, 0))
    {
        const int bReady = FOG_SOCKET_Select(pSafeSock);
        pSafeSock = (FSafeSock*)InterlockedCompareExchange(&gnConnected, 0, 0);
        if (!pSafeSock || pSafeSock->bStopping || InterlockedCompareExchange(&gnDnsDone, 0, 0))
            break;
        if (bReady)
        {
            const int nReceived = FOG_SOCKET_Receive(pSafeSock, &aBuffer[nUsed], 0x2000 - nUsed);
            if (nReceived <= 0)
            {
                BNDOWNLOAD_SetDisconnected();
                nResult = 0;
                break;
            }
            nUsed = BNSEND_SplitPackets((unsigned char*)aBuffer, nReceived + nUsed);
        }
        const unsigned long dwTick = GetTickCount();
        if (dwTick - dwLastTick >= 180000)
        {
            BNSEND_SendPacket(0, 0, 0);
            dwLastTick = dwTick;
        }
        pSafeSock = (FSafeSock*)InterlockedCompareExchange(&gnConnected, 0, 0);
    }
    InterlockedDecrement(&gnReceiveThreads);
    return nResult;
}

// 0x0051C9B0
int __fastcall BNSEND_GetPeerName(void* pAddress, int* pnLength)
{
    FSafeSock* pSocket = (FSafeSock*)InterlockedCompareExchange(&gnConnected, 0, 0);
    if (pSocket)
        return FOG_SOCKET_GetPeerName(pSocket, pAddress, pnLength);
    return 0;
}

// 0x0051C9E0
int __fastcall BNSEND_GetSockName(void* pAddress, int* pnLength)
{
    FSafeSock* pSocket = (FSafeSock*)InterlockedCompareExchange(&gnConnected, 0, 0);
    if (pSocket)
        return FOG_SOCKET_GetSockName(pSocket, pAddress, pnLength);
    return 0;
}

// 0x0051CA20
char __cdecl BNSEND_GetGatewayLetter()
{
    return 'G';
}

// 0x0051CA80
void __fastcall BNSEND_SetEmailRequested(int nValue)
{
    gfSetEmailRequested = nValue;
}

inline int __cdecl BNDOWNLOAD_IsReady()
{
    D2BnStateStrc tState;
    BNMESSQUEUE_GetState(&tState);
    if (!GAME_GetAbortFlag() && tState.nState == 0 && InterlockedCompareExchange(&gnConnected, 0, 0))
        return 1;
    return 0;
}

// 0x0051CA90
int __stdcall sFastestConnect(char* szServerList)
{
    D2BnServerEntryStrc aServers[32];

    BNCLIENT_DebugLog("sFastestConnect()");
    memset(aServers, 0, sizeof(aServers));
    BNDOWNLOAD_SetStatus(0x66);
    if (!szServerList)
        return 1;

    gbReady = 0;
    gbDnsPending = 2;
    Sleep(10);
    BNDOWNLOAD_LogPrintf("searching for the fastest server");

    char* szToken = strtok(szServerList, " ,;");
    int nServers = 0;
    unsigned long dwLastTick = GetTickCount() - 5000;
    D2TimevalStrc tTimeout;
    tTimeout.tv_sec = 1;
    tTimeout.tv_usec = 0;
    int nRetries = 0;
    FSafeSock* pConnected = (FSafeSock*)InterlockedCompareExchange(&gnConnected, 0, 0);
    if (!pConnected)
    {
        D2BnServerEntryStrc* pEntry = aServers;
        do
        {
        if (InterlockedCompareExchange(&gnDnsDone, 0, 0))
            break;

        if (GetTickCount() - dwLastTick >= 5000)
        {
            dwLastTick = GetTickCount();
            if (szToken && *szToken && nServers < 32)
            {
                BNCLIENT_DebugLog("  Try to connect to %s", szToken);
                strcpy(pEntry->szAddress, szToken);
                pEntry->pSafeSock = FOG_SOCKET_ConnectEx(pEntry->szAddress, 6112, BNSEND_ReceiveThread, 0, "Client->BNet", 1);
                ++nServers;
                ++pEntry;
                szToken = strtok(0, " ,;");
            }
        }

        D2FdSetStrc tWrite;
        D2FdSetStrc tExcept;
        FD_ZERO(&tWrite);
        FD_ZERO(&tExcept);
        int nActive = 0;
        for (int i = 0; i < nServers; ++i)
        {
            if (aServers[i].pSafeSock)
            {
                unsigned int nSocket = aServers[i].pSafeSock->nSocket;
                FD_SET(nSocket, &tWrite);
                FD_SET(nSocket, &tExcept);
                ++nActive;
            }
        }

        if (!nActive)
        {
            if (!szToken || !*szToken)
                break;
            Sleep(10);
            continue;
        }

        int nResult = select(0x40, 0, &tWrite, &tExcept, &tTimeout);
        if (!nResult)
        {
            if (nRetries++ > 60)
                break;
        }
        else if (nResult == -1)
        {
            WSAGetLastError();
        }
        else
        {
            for (int i = 0; i < nServers; ++i)
            {
                if (aServers[i].pSafeSock && __WSAFDIsSet(aServers[i].pSafeSock->nSocket, &tExcept))
                {
                    FOG_SOCKET_Destroy(aServers[i].pSafeSock);
                    aServers[i].pSafeSock = 0;
                }
            }

            for (int i = 0; i < nServers; ++i)
            {
                if (aServers[i].pSafeSock && __WSAFDIsSet(aServers[i].pSafeSock->nSocket, &tWrite))
                {
                    if (!InterlockedCompareExchange(&gnConnected, (long)aServers[i].pSafeSock, 0))
                    {
                        pConnected = aServers[i].pSafeSock;
                        pConnected->bConnected = 1;
                        pConnected->bConnecting = 0;
                    }
                    break;
                }
            }

            if (pConnected)
                break;
        }
        } while (!(pConnected = (FSafeSock*)InterlockedCompareExchange(&gnConnected, 0, 0)));
    }

    for (int i = 0; i < nServers; ++i)
    {
        if (aServers[i].pSafeSock && aServers[i].pSafeSock != pConnected)
        {
            FOG_SOCKET_Destroy(aServers[i].pSafeSock);
            aServers[i].pSafeSock = 0;
        }
    }

    if (!pConnected)
    {
        BNDOWNLOAD_LogPrintf("no servers found");
        return 0;
    }

    gbReady = 1;
    if (!BNDOWNLOAD_IsReady())
    {
        BNCLIENT_DebugLog("  Error, not connected.");
        return 0;
    }

    int nLength = 16;
    D2SockAddrInStrc tAddress;
    FSafeSock* pSafeSock = (FSafeSock*)InterlockedCompareExchange(&gnConnected, 0, 0);
    if (pSafeSock && FOG_SOCKET_GetPeerName(pSafeSock, &tAddress, &nLength))
        BNDOWNLOAD_LogPrintf("Connected to server %s", inet_ntoa(tAddress.sin_addr));

    gbDnsPending = 3;
    Sleep(10);
    BNDOWNLOAD_LogPrintf("accessing accounts");
    FOG_SOCKET_SetBlockingMode(pConnected, 0);
    char nByte = 1;
    if (FOG_SOCKET_Send(pConnected, &nByte, 1) <= 0)
    {
        BNCLIENT_DebugLog("  Failed send.");
        return 0;
    }

    BNDOWNLOAD_ClearReply(0x50);
    BNSEND_SendAuthInfo();
    if (!BNDOWNLOAD_WaitForReply(0x50) && !BNDOWNLOAD_IsReady())
    {
        FOG_SOCKET_Destroy(pConnected);
        InterlockedCompareExchange(&gnConnected, 0, (long)pConnected);
        return 0;
    }

    if (GAME_GetAbortFlag())
    {
        BNMESSQUEUE_SetState(0xB);
        return 1;
    }

    gbDnsPending = 4;
    Sleep(10);
    BNDOWNLOAD_LogPrintf("Checking for the latest version");
    BNDOWNLOAD_SetStatus(0x66);
    BNDOWNLOAD_ClearReply(0x51);
    if (!sub_00521DC0_SendAuthCheck())
        return 0;
    if (!BNDOWNLOAD_WaitForReply(0x51))
        return 0;

    D2BnStateStrc tState;
    BNMESSQUEUE_GetState(&tState);
    if (!tState.nState && BNDOWNLOAD_GetReplyValue(0x51))
    {
        BNDOWNLOAD_SendGetFileTime("bnserver-D2DV.ini", 0x80000004);
        BNDOWNLOAD_LogPrintf("Connected to Battle.net");
    }
    return 1;
}

// 0x0051D0A0
unsigned long __cdecl BattleConnectFastest(void* pParameter)
{
    BNCLIENT_DebugLog("BattleConnectFastest()");
    if (InterlockedIncrement(&gnSendBusy) > 1)
    {
        InterlockedDecrement(&gnSendBusy);
        return 0;
    }

    BNDOWNLOAD_SetStatus(0x66);
    BNSEND_GetServerAddress(gszBnetHost, 0x100);
    BNCLIENT_DebugLog("   connect to: %s", gszBnetHost);
    BNDOWNLOAD_ConfigureLog(2, 4);
    BNDOWNLOAD_LogPrintf("querying gateway %s", gszBnetHost);
    gszBnetAddress[0] = 0;
    if (FOG_SOCKET_WSAStartup())
        BNDOWNLOAD_ResolveHost(gszBnetAddress, gszBnetHost);

    if (!gszBnetAddress[0])
    {
        InterlockedDecrement(&gnSendBusy);
        BNMESSQUEUE_SetState(0xC);
        BNCLIENT_DebugLog("   failed to get server list");
        BNDOWNLOAD_ConfigureLog(2, -4);
        return 0;
    }

    BNMESSQUEUE_SetState(0);
    sFastestConnect(gszBnetAddress);
    BNDOWNLOAD_ConfigureLog(2, -4);
    if (!InterlockedCompareExchange(&gnConnected, 0, 0) && !InterlockedCompareExchange(&gnDnsDone, 0, 0))
        BNMESSQUEUE_SetState(0xC);

    InterlockedDecrement(&gnSendBusy);
    return 1;
}

// 0x0051D1C0
void* __cdecl BNSEND_OpenBNetConnection()
{
    unsigned long nThreadId;
    BNDOWNLOAD_LogPrintf("Connecting to Battle.net...");
    if (InterlockedCompareExchange(&gnConnected, 0, 0))
    {
        BNCLIENT_DebugLog("   already connected");
        return 0;
    }
    if (!sub_0051C470_CloseBNetConnection())
        return 0;
    InterlockedExchange(&gnDnsDone, 0);
    gbDnsPending = 0;
    Sleep(10);
    CACHE_LoadCache();
    BNDOWNLOAD_ResetReplies();
    BNSEND_ReseedLogin();
    gfSetEmailRequested = 0;
    return CreateThread(0, 0, (unsigned long (__stdcall*)(void*))BattleConnectFastest, 0, 0, &nThreadId);
}

// 0x0051DBF0
int __fastcall BNSEND_LoadBNetNews(int (__fastcall* pfnMessage)(unsigned int nStamp, const char* szText), int (__cdecl* pfnRefresh)())
{
    gbNewsActive = 1;
    gpfnNewsMessage = pfnMessage;
    gpfnNewsRefresh = pfnRefresh;
    if (gtNewsItems.m_data)
        SMemFree(gtNewsItems.m_data, gszTypeNewsTableItem_0072FF8C, -2, 0);
    gtNewsItems.m_alloc = 0;
    gtNewsItems.m_count = 0;
    gtNewsItems.m_data = 0;
    gnNewsNewest = 0;
    gnNewsFirstIndex = 0;
    if (BNNEWS_LoadNews())
        BNNEWS_ReportNews();
    unsigned int nStamp = gnNewsNewest;
    BNSEND_SendPacket(0x46, &nStamp, sizeof(nStamp));
    return 1;
}

#define NULL 0

extern "C" int __cdecl tolower(int nChar); // 0x0068523E

extern const char gacCDKeyMap[]; // 0x006DF238

extern "C" unsigned long __cdecl strtoul(const char* szString, char** ppEnd, int nRadix); // 0x006867B2


struct D2CDKeyHash16Strc
{
    unsigned int nClientToken;
    unsigned int nServerToken;
    int nProduct;
    int nValue1;
    int f_10;
    int nValue3;
};

struct D2CDKeyHash26Strc
{
    unsigned int nClientToken;
    unsigned int nServerToken;
    int nProduct;
    int nValue1;
    unsigned char abPrivate[12];
};

struct D2AuthCheck2Strc
{
    unsigned int nClientToken;
    unsigned int nKeys;
    unsigned int nExeHash;
    D2CDKeyInfoStrc aKeys[2];
    char szExeInfo[0x100];
};

struct D2AuthCheck1Strc
{
    unsigned int nClientToken;
    unsigned int nKeys;
    unsigned int nExeHash;
    D2CDKeyInfoStrc aKeys[1];
    char szExeInfo[0x100];
};

const char* __cdecl GAME_GetExeInfo(); // 0x00523AA0

extern unsigned int gdwClientToken; // 0x00881C48

int __stdcall BNSEND_SendAuthCheck(); // 0x0051E0B0

unsigned int gdwClientToken; // 0x00881C48

// 0x0051DC80
void __fastcall BNSEND_ComputeShaDigest(unsigned char* pDigest, const unsigned char* pData, unsigned int nLength)
{
    Sha1 tContext;
    tContext.Initialize();
    tContext.Append(pData, nLength);
    tContext.Final(pDigest);
}

static inline int CheckCDKeySlot(int nSlot, int* pProduct, int* pValue1, int* pValue2, char* pKeyBlock)
{
    const char* szKey = GRID_GetCDKey(nSlot);
    unsigned int nLength = SStrLen(szKey);
    if (nLength != 0x10)
    {
        if (nLength != 0x1A)
            return 0;
        if (!szKey)
            return 0;
        BNDOWNLOAD_DecodeCDKey(szKey, pProduct, pValue1, pKeyBlock);
        return 1;
    }
    return BNSEND_DecodeCDKey16(pProduct, pValue1, szKey, pValue2);
}

// 0x0051DCD0
static inline void __stdcall BNSEND_EncodeChar(char* pChar, unsigned int* pBits, int nFlag)
{
    const char ch = (char)toupper(*pChar);
    *pChar = ch;
    if (ch <= 0x37)
    {
        *pChar = (char)((*pBits & 7) ^ ch);
        *pBits >>= 3;
    }
    else if (ch < 0x41)
    {
        *pChar = (char)((nFlag & 1) ^ ch);
    }
}

// 0x0051DD10
static inline unsigned int BNSEND_NibbleToHex(unsigned int nValue)
{
    nValue &= 0xF;
    if (nValue >= 10)
        return nValue + 0x37;
    return nValue + 0x30;
}

// 0x0051DD20
static inline int BNSEND_HexToNibble(char cChar)
{
    char cLower = (char)tolower(cChar);
    if (cLower >= 'a')
        return cLower - 0x57;
    return cLower - 0x30;
}

// 0x0051DD40
static inline int BNSEND_MapKeyChar(unsigned char cChar)
{
    return gacCDKeyMap[cChar];
}

// 0x0051DD50
static void BNSEND_DecodeKeyPairs(char* szKey, unsigned int* pValue)
{
    unsigned int nBit = 1;
    *pValue = 0;
    for (int i = 0; i < 16; i += 2, nBit <<= 1)
    {
        unsigned int nPair = BNSEND_MapKeyChar(szKey[i]) * 24 + BNSEND_MapKeyChar(szKey[i + 1]);
        if (nPair >= 0x100)
        {
            nPair -= 0x100;
            *pValue |= nBit;
        }

        szKey[i] = BNSEND_NibbleToHex(nPair >> 4);
        szKey[i + 1] = BNSEND_NibbleToHex(nPair);
    }
}

// 0x0051DDD0
int __fastcall BNSEND_DecodeCDKey16(int* pProduct, int* pValue1, const char* szKey, int* pValue2)
{
    *pProduct = 0;
    *pValue1 = 0;
    *pValue2 = 0;
    if (!szKey)
    {
        return 0;
    }

    char szBuffer[0x20];
    SStrCopy(szBuffer, szKey, 0x20);

    unsigned int nValue;
    BNSEND_DecodeKeyPairs(szBuffer, &nValue);

    unsigned int nChecksum = 3;
    for (unsigned int i = 0; i < 0x10; ++i)
    {
        nChecksum += (nChecksum * 2) ^ BNSEND_HexToNibble(szBuffer[i]);
    }

    if ((unsigned char)nChecksum != nValue)
    {
        return 0;
    }

    for (int i = 15; i >= 0; --i)
    {
        const int j = (i + 7) & 15;
        const char c = szBuffer[i];
        szBuffer[i] = szBuffer[j];
        szBuffer[j] = c;
    }

    nValue = 0x13AC9741;
    for (int i = 15; i >= 0; --i)
    {
        BNSEND_EncodeChar(&szBuffer[i], &nValue, i);
    }

    char szPart2[7];
    char szPart3[9];
    SStrCopy((char*)&nValue, szBuffer, 3);
    SStrCopy(szPart2, &szBuffer[2], 7);
    SStrCopy(szPart3, &szBuffer[8], 9);
    *pProduct = strtoul((char*)&nValue, NULL, 0x10);
    *pValue1 = strtoul(szPart2, NULL, 0x10);
    *pValue2 = strtoul(szPart3, NULL, 0x10);
    return 1;
}

// 0x0051DFC0
static int __stdcall BNSEND_BuildCDKeyInfo(D2CDKeyInfoStrc* pInfo, const char* szKey, unsigned int dwClientToken, unsigned int dwServerToken)
{
    D2CDKeyHash26Strc tHash26;
    int nValue1;
    D2CDKeyHash16Strc tHash16;
    switch (SStrLen(szKey))
    {
    case 0x10:
        tHash16.nClientToken = dwClientToken;
        tHash16.nServerToken = dwServerToken;
        if (!BNSEND_DecodeCDKey16(&tHash16.nProduct, &nValue1, szKey, &tHash16.nValue3))
            return 0;

        tHash16.nValue1 = nValue1;
        tHash16.f_10 = 0;
        pInfo->nKeyLength = SStrLen(szKey);
        pInfo->nProduct = tHash16.nProduct;
        pInfo->nValue1 = tHash16.nValue1;
        pInfo->f_C = tHash16.f_10;
        BNDOWNLOAD_HashBuffer(pInfo->abDigest, &tHash16, 0x18);
        return 1;

    case 0x1A:
        tHash26.nClientToken = dwClientToken;
        tHash26.nServerToken = dwServerToken;
        if (!szKey)
            return 0;

        BNDOWNLOAD_DecodeCDKey(szKey, &tHash26.nProduct, &nValue1, tHash26.abPrivate);
        tHash26.nValue1 = nValue1;
        pInfo->nKeyLength = SStrLen(szKey);
        pInfo->nProduct = tHash26.nProduct;
        pInfo->nValue1 = tHash26.nValue1;
        pInfo->f_C = 0;
        BNSEND_ComputeShaDigest(pInfo->abDigest, (const unsigned char*)&tHash26, 0x1A);
        return 1;
    }

    return 0;
}

// 0x0051E0B0
int __stdcall BNSEND_SendAuthCheck()
{
    const char* szExeInfo = GAME_GetExeInfo();
    const char* szKey0 = GRID_GetCDKey(0);
    const char* szKey1 = GRID_GetCDKey(1);
    const unsigned int dwExeHash = GAME_GetExeHash();
    gdwClientToken += time(0);
    gdwClientToken += GetTickCount();
    if (BNCLIENT_IsExpansion())
    {
        D2AuthCheck2Strc tPacket;
        if (!BNSEND_BuildCDKeyInfo(&tPacket.aKeys[0], szKey0, gdwClientToken, BNCLIENT_GetServerToken()))
            return 0;
        if (!BNSEND_BuildCDKeyInfo(&tPacket.aKeys[1], szKey1, gdwClientToken, BNCLIENT_GetServerToken()))
            return 0;

        tPacket.nClientToken = gdwClientToken;
        tPacket.nKeys = 2;
        tPacket.nExeHash = dwExeHash;
        if (BNSEND_SendPacket(0x42, &tPacket, SStrCopy(tPacket.szExeInfo, szExeInfo, 0x100) + 0x55) < 0)
            return 0;
    }
    else
    {
        D2AuthCheck1Strc tPacket;
        tPacket.nClientToken = gdwClientToken;
        tPacket.nKeys = 1;
        tPacket.nExeHash = dwExeHash;
        if (!BNSEND_BuildCDKeyInfo(&tPacket.aKeys[0], szKey0, gdwClientToken, BNCLIENT_GetServerToken()))
            return 0;

        if (BNSEND_SendPacket(0x42, &tPacket, SStrCopy(tPacket.szExeInfo, szExeInfo, 0x100) + 0x31) < 0)
            return 0;
    }

    return 1;
}

// 0x0051E240
int __cdecl BNSEND_CheckAuth()
{
    GRID_LockCDKeys();
    const int nResult = BNSEND_SendAuthCheck();
    GRID_UnlockCDKeys();
    if (!nResult)
        BNMESSQUEUE_SetState(3);
    return nResult;
}

// 0x0051E270
int __stdcall BNSEND_CheckCDKeys()
{
    int nProduct;
    int nValue1;
    int nValue2;
    char aKeyBlock[12];
    GRID_LockCDKeys();
    int bResult = CheckCDKeySlot(0, &nProduct, &nValue1, &nValue2, aKeyBlock);
    if (bResult && BNCLIENT_IsExpansion())
        bResult = CheckCDKeySlot(1, &nProduct, &nValue1, &nValue2, aKeyBlock);
    GRID_UnlockCDKeys();
    return bResult;
}

// 0x0051E340
int __fastcall BNSEND_BuildCDKeyInfoForSlot(D2CDKeyInfoStrc* pInfo, unsigned int dwClientToken, int nSlot)
{
    return BNSEND_BuildCDKeyInfo(pInfo, GRID_GetCDKey(nSlot), dwClientToken, BNCLIENT_GetServerToken());
}

// 0x005204D0
int __fastcall BNSEND_SetErrorText(int nError, const char* szText)
{
    EnterCriticalSection(&gtMessageLock);
    if (!gnBnState)
    {
        gnBnState = nError;
        SStrCopy(gszEmptyStateText, szText, 0x80);
    }
    LeaveCriticalSection(&gtMessageLock);
    return 1;
}

// 0x00520630
int __fastcall BNSEND_SetInfoText(const char* szText)
{
    SStrCopy(gszInfoText, szText, 0x100);
    return 1;
}

// 0x00520650
void* __cdecl BNSEND_GetInfoText()
{
    return gszInfoText;
}

extern "C" void __cdecl BNDOWNLOAD_HandleChatEvent(); // 0x00520660
extern "C" void __cdecl BNDOWNLOAD_HandleCreateAccount(); // 0x00520C50
extern "C" void __cdecl BNDOWNLOAD_HandleCreateAccountEx(); // 0x00520C60
extern "C" void __cdecl BNDOWNLOAD_HandleChangePassword(); // 0x00520C80
extern "C" void __cdecl BNDOWNLOAD_HandleClientId(); // 0x00520CB0
extern "C" void __cdecl BNDOWNLOAD_HandleLogonChallenge(); // 0x00520D50
extern "C" void __cdecl BNDOWNLOAD_HandleStartAdvex(); // 0x00520D60
extern "C" void __cdecl BNDOWNLOAD_HandleLogonChallengeEx(); // 0x00520D70
extern "C" void __cdecl BNDOWNLOAD_HandleLogonResponse(); // 0x00520DA0
extern "C" void __cdecl BNDOWNLOAD_HandleStatus(); // 0x00520DC0
extern "C" void __cdecl sub_00520E50(); // 0x00520E50
extern "C" void __cdecl BNDOWNLOAD_HandleStartVersioning(); // 0x00520F60
extern "C" void __cdecl BNDOWNLOAD_HandlePing(); // 0x00520FC0
extern "C" void __cdecl BNDOWNLOAD_HandleCdKeyReply(); // 0x00520FE0
extern "C" void __cdecl BNDOWNLOAD_HandleServerList(); // 0x005210A0
extern "C" void __cdecl BNDOWNLOAD_HandleGetChannelList(); // 0x005210C0
extern "C" void __cdecl BNDOWNLOAD_HandleGetAdvListEx(); // 0x005210D0
extern "C" void __cdecl BNDOWNLOAD_HandleEnterChat(); // 0x005210F0
extern "C" void __cdecl BNDOWNLOAD_HandleGetFileTime(); // 0x00521110
extern "C" void __cdecl BNDOWNLOAD_HandleCheckAd(); // 0x00521150
extern "C" void __cdecl BNDOWNLOAD_HandleQueryRealms(); // 0x005211D0
extern "C" void __cdecl BNDOWNLOAD_HandleQueryAdUrl(); // 0x005211E0
extern "C" void __cdecl BNDOWNLOAD_HandleLogonRealmEx(); // 0x005211F0
extern "C" void __cdecl BNDOWNLOAD_HandleReadUserData(); // 0x00521200
extern "C" void __cdecl BNDOWNLOAD_HandleNewsInfo(); // 0x00521210
extern "C" void __cdecl BNDOWNLOAD_HandleAuthInfo(); // 0x00521220
extern "C" void __cdecl BNDOWNLOAD_HandleAuthCheck(); // 0x005212D0
extern "C" void __cdecl BNDOWNLOAD_HandleAuthAccountCreate(); // 0x005215B0
extern "C" void __cdecl BNDOWNLOAD_HandleAuthAccountLogon(); // 0x005216B0
extern "C" void __cdecl BNDOWNLOAD_HandleAuthAccountLogonProof(); // 0x00521760
extern "C" void __cdecl BNDOWNLOAD_HandleAuthAccountChange(); // 0x00521800
extern "C" void __cdecl BNDOWNLOAD_HandleAuthAccountChangeProof(); // 0x005218A0
extern "C" void __cdecl BNDOWNLOAD_HandleAuthAccountUpgrade(); // 0x00521950
extern "C" void __cdecl BNDOWNLOAD_HandleAuthAccountUpgradeProof(); // 0x005219B0
extern "C" void __cdecl BNDOWNLOAD_HandleSetEmail(); // 0x00521AB0
extern "C" void __cdecl BNDOWNLOAD_HandleOptionalWork(); // 0x00521AC0
extern "C" void __cdecl BNDOWNLOAD_HandleRequiredWork(); // 0x00521AE0
extern "C" void __cdecl sub_00520C40_AlwaysOne(); // 0x00520C40
extern "C" void __cdecl sub_005210E0_AlwaysOne(); // 0x005210E0

extern "C" const char gszKernel32[13] = "kernel32.dll"; // 0x006CD6E4

extern "C" const char gszSemicolon[2] = ";"; // 0x006CDA54

extern const char gacCDKeyMap[256] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, 0, -1, 1, -1, 2, 3, 4, 5, -1, -1, -1, -1, -1, -1,
    -1, -1, 6, 7, 8, 9, 10, 11, 12, -1, 13, 14, -1, 15, 16, -1,
    17, -1, 18, -1, 19, -1, 20, 21, 22, -1, 23, -1, -1, -1, -1, -1,
    -1, -1, 6, 7, 8, 9, 10, 11, 12, -1, 13, 14, -1, 15, 16, -1,
    17, -1, 18, -1, 19, -1, 20, 21, 22, -1, 23, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1
}; // 0x006DF238
