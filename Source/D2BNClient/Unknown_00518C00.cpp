#include "D2BNClient.h"
#include "D2BnCache.h"
#include "FogApi.h"
#include "FogApi2.h"
#include "BnclientApi.h"
#include "D2GlideApi.h"

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

struct BnClientInterface;

struct D2CacheHeaderStrc;

struct D2CacheHashEntryStrc;

struct D2CacheBlockEntryStrc;

extern "C" __declspec(dllimport) long __stdcall InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand); // 0x006CC3A0

extern "C" int __cdecl BNDOWNLOAD_SetDisconnected(); // 0x00520AD0

extern BnClientInterface gtBnClientInterface; // 0x0072FAA0


extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09



extern D2CacheHeaderStrc* gpCacheHeader; // 0x00881880

extern D2CacheBlockEntryStrc* gpCacheBlockTable; // 0x00881884

extern unsigned int* gpCacheCryptTable; // 0x00881888

extern D2CacheHashEntryStrc* gpCacheHashTable; // 0x0088188C

extern const char gszH08EmitKey[];

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(); // 0x006CC260

extern "C" __declspec(dllimport) int __stdcall SystemTimeToFileTime(const D2SystemTimeStrc* pSystemTime, void* pFileTime); // 0x006CC26C

int gnLogonType; // 0x008818C0

extern int gfSetEmailRequested; // 0x00881C04

// 0x00518C00
BnClientInterface* __cdecl BNCLIENT_GetInterface()
{
    BNMESSQUEUE_InitMessageQueue();
    return &gtBnClientInterface;
}

// 0x00518C10
void* __cdecl BNCLIENT_GetInterfaceTable()
{
    return &gtBnClientInterface;
}

// 0x0051A480
void __cdecl BNCLIENT_DebugLog(const char* szFormat, ...)
{
}

// 0x0051A550
int __cdecl BNCLIENT_GetServerToken()
{
    return gdwServerToken;
}

// 0x0051A570
int __cdecl BNCLIENT_GetLogonType()
{
    return gnLogonType;
}

// 0x0051BEC0
int __cdecl BNCLIENT_IsExpansion()
{
    return FOG_IsExpansion();
}

struct BNGatewayAccess;
struct D2FileTimeStrc;
int __cdecl BNDOWNLOAD_ConfigureLog(int, int); // 0x00518C70
int __fastcall CACHE_WriteCachedFile(const char*, const void*, unsigned int, const D2FileTimeStrc*, unsigned int, unsigned int); // 0x00519DB0
BNGatewayAccess* __cdecl BNSEND_GetGatewayAccess(void); // 0x0051C180
int __cdecl BNDOWNLOAD_IsReady(); // 0x0051CA30
extern "C" int __fastcall BNSEND_LoadBNetNews(int (__fastcall* pfnMessage)(unsigned int nStamp, const char* szText), int (__cdecl* pfnRefresh)()); // 0x0051DBF0

#pragma pack(push, 1)
struct d2data_0072FAA0_t
{
    void (__fastcall* p0)(void* pArg);
    void* (__cdecl* p1)(void);
    int (__fastcall* p2)(const char* szName, const char* szPassword);
    int (__cdecl* p3)(void);
    int (__cdecl* p4)(void);
    int (__fastcall* p5)(const char* szText);
    void* (__cdecl* p6)(void);
    int (__fastcall* p7)(const char* szChannel, int bFlag, int bNoExpansion);
    int (__fastcall* p8)(int bNoExpansion);
    unsigned int (__fastcall* p9)(int* pId, void* pBuffer);
    int (__fastcall* p10)(D2BnStateStrc* pState);
    int (__fastcall* p11)(const char* szText, int nValue);
    int (__cdecl* p12)(void);
    int (__fastcall* p13)(const char* szGameName, const char* szPassword, const char* szStatstring, int nGameType);
    void* (__fastcall* p14)(const char* szGameName, const char* szGamePassword, int nUnused1, int nUnused2);
    int (__fastcall* p15)(const char* szGameName, const char* szPassword);
    void* (__cdecl* p16)(void);
    D2BnSizedReplyStrc* (__fastcall* p17)(const char* szRealmName, const char* szRealmPassword);
    int (__fastcall* p18)(int* pResult);
    int (__cdecl* p19)(void);
    int (__fastcall* p20)(const char* szText, int nLen);
    int (__fastcall* p21)(const char* szArg1, const char* szArg2, int nArg3, const char* szText, int nFlags);
    int (__cdecl* p22)(void);
    int (__cdecl* p23)(void);
    int (__fastcall* p24)(const char* szName, const char* szPassword);
    int (__fastcall* p25)(int* pResult);
    int (__cdecl* p26)(void);
    int (__fastcall* p27)(int nAdId, int bFlag);
    void (__cdecl* p28)(void);
    int (__fastcall* p29)(const char* szName, unsigned int nCount, const char** ppKeys, const char** ppValues);
    int (__fastcall* p30)(const char* szAccount, unsigned int nKeys, unsigned int nCookie, const char* const* ppKeys);
    int (__fastcall* p31)(unsigned int nKeys, unsigned int nCookie, char** ppValues, const unsigned int* pSizes);
    void (__fastcall* p32)(int* pState);
    void (__cdecl* p33)(const char* szFormat, ...);
    int (__cdecl* p34)(int nArg1, int nArg2);
    int (__fastcall* p35)(int* pValue);
    int (__cdecl* p36)(void);
    int (__stdcall* p37)(void);
    BNGatewayAccess* (__cdecl* p38)(void);
    int (__fastcall* p39)(const char* szAccountName, const char* szOldPassword, const char* szNewPassword);
    int (__fastcall* p40)(int* pResult);
    char* (__fastcall* p41)(int nAdId);
    int (__fastcall* p42)(int (__fastcall* pfnMessage)(unsigned int nStamp, const char* szText), int (__cdecl* pfnRefresh)());
    int (__cdecl* p43)(void);
    char (__cdecl* p44)(void);
    int (__cdecl* p45)(void);
    int (__fastcall* p46)(const char* szEmail);
    int (__fastcall* p47)(const char* szAccountName, const char* szEmail);
    int (__fastcall* p48)(const char* first,const char* second,const char* third);
    int (__cdecl* p49)(void);
    int (__fastcall* p50)(void* pData, unsigned int nSize);
    int (__fastcall* p51)(const char* szName,D2FileTimeStrc* time,void** data,unsigned int* size);
    int (__fastcall* p52)(const char* szName, const void* pData, unsigned int nSize, const D2FileTimeStrc* pTime, unsigned int nArg5, unsigned int nArg6);
    unsigned char b53[4];
};
#pragma pack(pop)

extern "C" struct d2data_0072FAA0_t gData_0072FAA0 = { // 0x0072FAA0
    &sub_00518BC0_Field00,
    &BNSEND_OpenBNetConnection,
    &BNSEND_Logon,
    &BNSEND_GetLogonResult,
    &sub_0051C470_CloseBNetConnection,
    &BNSEND_ChatCommand,
    &BNSEND_GetInfoText,
    &BNSEND_JoinChannel,
    &BNSEND_GetChannelList,
    &BNMESSQUEUE_TakeMessage,
    &BNMESSQUEUE_TakeState,
    &BNDOWNLOAD_SendGetFileTime,
    &BNSEND_CheckAd,
    &BNSEND_SendStartAdvex,
    &BNSEND_GetGamesList,
    &BNSEND_SendNotifyJoin,
    &BNSEND_QueryRealms,
    &BNSEND_LogonRealm,
    &BNSEND_GetPatchResult,
    &BNCLIENT_GetDownloadPercent,
    &BNDOWNLOAD_RequestNamedFile,
    &BNDOWNLOAD_EnterChat,
    &BNSEND_LeaveChat,
    &sub_0051CA10_Return14,
    &BNSEND_CreateAccount,
    &BNSEND_GetCreateAccountResult,
    &BNDOWNLOAD_IsReady,
    &BNSEND_SendAdClick,
    &BNDOWNLOAD_StopDownloads,
    &BNSEND_SendWriteUserData,
    &BNSEND_SendReadUserData,
    &BNSEND_GetReadUserDataReply,
    &BNSEND_GetDnsPending,
    &BNDOWNLOAD_LogPrintf,
    &BNDOWNLOAD_ConfigureLog,
    &BNSEND_GetStartAdvResult,
    &BNSEND_SendStopAdv,
    &BNSEND_CheckCDKeys,
    &BNSEND_GetGatewayAccess,
    &BNSEND_ChangePassword,
    &BNSEND_GetChangePasswordResult,
    &BNSEND_QueryAdUrl,
    &BNSEND_LoadBNetNews,
    &BNNEWS_UnloadBNetNews,
    &BNSEND_GetGatewayLetter,
    &BNCLIENT_IsSetEmailRequested,
    &BNSEND_SetEmail,
    &BNSEND_ResetPassword,
    &BNSEND_ChangeEmail,
    &BNSEND_LeaveGame,
    &CACHE_FreeCachedFile,
    &CACHE_LoadCachedFile,
    &CACHE_WriteCachedFile,
    { 0 }
};
#pragma comment(linker, "/alternatename:?gtBnClientInterface@@3UBnClientInterface@@A=_gData_0072FAA0")

// 0x0051CA10
int __cdecl sub_0051CA10_Return14()
{
    return 14;
}

// 0x0051CA70
int __cdecl BNCLIENT_IsSetEmailRequested()
{
    return gfSetEmailRequested;
}

