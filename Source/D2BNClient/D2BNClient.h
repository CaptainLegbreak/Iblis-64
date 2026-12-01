#pragma once

#include "D2SysTypes.h"

struct D2BnMessageStrc;
struct D2FileTimeStrc;
struct D2InAddrStrc;
struct D2SystemTimeStrc;
struct D2TimeZoneInformationStrc;
struct FSafeSock;

bool __fastcall FAULT_CanRunSurvey(const char* szExePath); // 0x00516DE1
const char* __fastcall GRID_GetCDKey(int nSlot); // 0x00523AB0
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject); // 0x006CC134
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void* hModule); // 0x006CC14C
extern "C" __declspec(dllimport) int __stdcall GetLocaleInfoA(unsigned long nLocale, unsigned long nLCType, char* pData, int nData); // 0x006CC394
extern "C" __declspec(dllimport) long __stdcall InterlockedExchange(long volatile* pTarget, long nValue); // 0x006CC3A4
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile* pAddend); // 0x006CC208
extern "C" __declspec(dllimport) struct HINSTANCE__* __stdcall ShellExecuteA(struct HWND__* hWnd, const char* szOperation, const char* szFile, const char* szParameters, const char* szDirectory, int nShowCmd); // 0x006CC438
extern "C" __declspec(dllimport) unsigned long __stdcall CharLowerBuffA(char* pString, unsigned long nLength); // 0x006CC518
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void* hModule, char* szFileName, unsigned long nSize); // 0x006CC1BC
extern "C" __declspec(dllimport) unsigned long __stdcall GetTimeZoneInformation(D2TimeZoneInformationStrc* pTimeZoneInformation); // 0x006CC388
extern "C" __declspec(dllimport) unsigned long __stdcall GetUserDefaultLCID(void); // 0x006CC398
extern "C" __declspec(dllimport) unsigned short __stdcall GetUserDefaultLangID(void); // 0x006CC384
extern "C" __declspec(dllimport) void __stdcall GetLocalTime(D2SystemTimeStrc* pSystemTime); // 0x006CC1D4
extern "C" __declspec(dllimport) void __stdcall GetSystemTime(D2SystemTimeStrc* pSystemTime); // 0x006CC38C
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds); // 0x006CC258
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* szProcName); // 0x006CC148
extern "C" __declspec(dllimport) void* __stdcall LoadLibraryA(const char* szLibFileName); // 0x006CC144
extern "C" char* __cdecl strtok(char* szText, const char* szDelim); // 0x0068264F
extern "C" char* __stdcall inet_ntoa(D2InAddrStrc tAddress); // 0x006B013E
extern "C" const char gszEmptyAssertText; // 0x006CC837
extern "C" const char gszConfiguration[]; // 0x006DEC7C
extern "C" const char gszDiabloGateways[]; // 0x006DEC8C
extern "C" const char gszOverrideGateways[]; // 0x006DECAC
extern "C" const char gszWritingDefaultGateways[]; // 0x006DED24
#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" int __cdecl _strnicmp(const char* szString1, const char* szString2, D2_SIZE_T nCount); // 0x00686040
extern "C" int __cdecl _vsnprintf(char* szDest, D2_SIZE_T nCount, const char* szFormat, char* pArgs); // 0x00682F22
extern "C" int __cdecl sprintf(char* szDest, const char* szFormat, ...); // 0x006823FD
extern "C" int __cdecl toupper(int nChar); // 0x00685385
extern "C" int __stdcall WSAGetLastError(); // 0x006B0168
extern "C" unsigned int __security_cookie; // 0x00749DE0
extern "C" unsigned long __stdcall inet_addr(const char* szAddress); // 0x006B0150
extern D2BnMessageStrc* gpMessageHead; // 0x00882020
extern D2BnMessageStrc* gpMessageTail; // 0x00882024
extern char gszEmptyStateText[]; // 0x00881F80
extern const char* gpszNewsName; // 0x0072FF80
extern int gbCacheLoaded; // 0x00881890
extern unsigned int gadwCacheCrcTable[256]; // 0x0072FB80
void __cdecl SLogWrite(void* hLog, const char* szFormat, ...); // 0x00420190
int __cdecl FOG_IsExpansion(); // 0x00408F20
int __cdecl BNCLIENT_GetLogonType(); // 0x0051A570
int __cdecl GAME_GetAbortFlag(); // 0x00520AE0
int __fastcall FOG_SOCKET_GetPeerName(FSafeSock* pSafeSock, void* pAddress, int* pnLength); // 0x0040DEE0
int __fastcall FOG_SOCKET_Receive(FSafeSock* pSafeSock, char* pBuffer, int nBufferLength); // 0x0040DC60
int __fastcall FOG_SOCKET_Select(FSafeSock* pSafeSock); // 0x0040DDF0
int __fastcall BNDOWNLOAD_SendGetFileTime(const char* szText, int nValue); // 0x0051E3D0
void __fastcall BNDOWNLOAD_RequestDownload(int nType, int nSubType, unsigned int nArg1, unsigned int nArg2, const D2FileTimeStrc* pFileTime, const char* szFile, const char* szLink); // 0x0051F910
int __fastcall BNDOWNLOAD_WaitForReply(unsigned char nReply); // 0x00520B70
int __fastcall BNDOWNLOAD_IsReplyReceived(unsigned char nReply); // 0x00520BF0
void __fastcall BNDOWNLOAD_DecodeCDKey(const char* szKey, void* pArg2, void* pArg3, void* pArg4); // 0x00522AE0
int __stdcall SFileAuthenticateArchive(void* hArchive, unsigned int* pnResult); // 0x004172F0
int __stdcall SFileCloseArchive(void* hArchive); // 0x00419A80
int __stdcall SFileLoadFile(const char* szFileName, void** ppBuffer, unsigned int* pSize, unsigned int nExtraSize, void* pOverlapped); // 0x0041B650
int __stdcall SFileOpenArchive(const char* szMpqName, int nPriority, unsigned int dwFlags, void** phMpq); // 0x0041BA60
int __stdcall SFileOpenFileEx(void* hMpq, const char* szFileName, unsigned int dwFlags, void** phFile); // 0x004192F0
int __stdcall SLogCreate(const char* szFileName, unsigned long dwFlags, void** phLog); // 0x0041FD40
int __stdcall SRegLoadData(const char* szKeyName, const char* szValueName, unsigned int nFlags, void* pBuffer, unsigned int nBufferSize, unsigned int* pnBytesRead); // 0x00414DE0
unsigned int __stdcall SStrPack(char* dest, const char* source, unsigned int limit); // 0x00413800
int __cdecl BNDOWNLOAD_ConfigureLog(int nMode, int nValue); // 0x00518C70
void __cdecl sub_00520AD0_SetDisconnected(); // 0x00520AD0
void __fastcall FOG_SOCKET_Destroy(FSafeSock* pSafeSock); // 0x0040DBD0
void __fastcall BNDOWNLOAD_HashBuffer(unsigned char* pDigest, const void* pData, unsigned int nLength); // 0x005209D0
extern "C" void __fastcall BNDOWNLOAD_ClearReply(unsigned char nSlot); // 0x00520C00
void __stdcall SLogClose(void* hLog); // 0x0041FD00
void __stdcall SErrSetLastError(unsigned int dwErrCode); // 0x0041C340
void __stdcall SMemCopy(void* pDst, const void* pSrc, unsigned int nSize); // 0x0041D2A0
extern "C" void __stdcall SMemZero(void* pLocation, unsigned int nLength); // 0x0041D300
int __stdcall SLogSetIndent(void* hLog, int nDelta); // 0x00420120

#define CACHE_CRC32(dwCrc, pBytes, nCount) \
    dwCrc = 0xFFFFFFFF; \
    for (; nCount; --nCount, ++pBytes) \
        dwCrc = (dwCrc >> 8) ^ gadwCacheCrcTable[(*pBytes ^ dwCrc) & 0xFF]; \
    dwCrc = ~dwCrc
#include "SValidate.h"

#include "D2BigLogin.h"
struct D2BnDnsArgsStrc
{
    char* szResult;
    const char* szHost;
};

struct D2BnMessageStrc
{
    int nId;
    char szText[0x120];
    unsigned int nLength;
    D2BnMessageStrc* pNext;
};

struct D2BnSizedReplyStrc
{
    unsigned int nSize;
    unsigned char abData[0x14];
    unsigned int nValue;
};

struct D2BnStateStrc
{
    int nState;
    void* pArg;
};

struct D2CacheHashEntryStrc
{
    unsigned int dwNameA;
    unsigned int dwNameB;
    unsigned int dwLocale;
    unsigned int dwBlockIndex;
};

#include "D2NetTypes.h"

#include "D2Win32Types.h"

struct D2TimeZoneInformationStrc
{
    long nBias;
    unsigned short wszStandardName[32];
    D2SystemTimeStrc tStandardDate;
    long nStandardBias;
    unsigned short wszDaylightName[32];
    D2SystemTimeStrc tDaylightDate;
    long nDaylightBias;
};

#include "D2FogSafeSock.h"

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
typedef D2_SIZE_T size_t;
struct D2CDKeyInfoStrc;
void __fastcall sub_00518BC0_Field00(void* pArg); // 0x00518BC0
void __cdecl BNDOWNLOAD_LogPrintf(const char* szFormat, ...); // 0x00518D40
void __cdecl CACHE_InitCryptTable(); // 0x00519000
void __cdecl CACHE_FreeCache(); // 0x00519300
int __fastcall CACHE_FreeCachedFile(void* pData, unsigned int nSize); // 0x005193C0
int __fastcall CACHE_LoadCachedFile(const char* szName,D2FileTimeStrc* time,void** data,unsigned int* size); // 0x00519920
char* __fastcall BNSEND_QueryAdUrl(int nAdId); // 0x0051ABB0
void* __cdecl BNSEND_QueryRealms(); // 0x0051ABF0
void __cdecl BNSEND_FreeChannelList(); // 0x0051AC20
int __fastcall BNSEND_GetChannelList(int bNoExpansion); // 0x0051AC50
int __fastcall BNSEND_JoinChannel(const char* szChannel, int bFlag, int bNoExpansion); // 0x0051ACA0
int __fastcall BNSEND_ChatCommand(const char* szText); // 0x0051AF40
int __cdecl BNSEND_CheckAd(); // 0x0051B010
int __fastcall BNSEND_SendStartAdvex(const char* szGameName, const char* szPassword, const char* szStatstring, int nGameType); // 0x0051B0E0
int __cdecl BNSEND_SendStopAdv(); // 0x0051B1B0
int __cdecl BNSEND_LeaveGame(); // 0x0051B1D0
int __fastcall BNSEND_GetStartAdvResult(int* pValue); // 0x0051B1F0
void __cdecl BNSEND_FreeGamesList(); // 0x0051B210
void* __fastcall BNSEND_GetGamesList(const char* szGameName, const char* szGamePassword, int nUnused1, int nUnused2); // 0x0051B240
int __fastcall BNSEND_SendNotifyJoin(const char* szGameName, const char* szPassword); // 0x0051B320
D2BnSizedReplyStrc* __fastcall BNSEND_LogonRealm(const char* szRealmName, const char* szRealmPassword); // 0x0051B460
int __fastcall BNSEND_SendAdClick(int nAdId, int bFlag); // 0x0051B6C0
int __fastcall BNSEND_SendWriteUserData(const char* szName, unsigned int nCount, const char** ppKeys, const char** ppValues); // 0x0051B6F0
int __fastcall BNSEND_SendReadUserData(const char* szAccount, unsigned int nKeys, unsigned int nCookie, const char* const* ppKeys); // 0x0051B870
int __fastcall BNSEND_GetReadUserDataReply(unsigned int nKeys, unsigned int nCookie, char** ppValues, const unsigned int* pSizes); // 0x0051B960
int __fastcall BNSEND_SetEmail(const char* szEmail); // 0x0051BA00
int __fastcall BNSEND_ResetPassword(const char* szAccountName, const char* szEmail); // 0x0051BAA0
int __fastcall BNSEND_ChangeEmail(const char* first,const char* second,const char* third); // 0x0051BB90
int __cdecl BNCLIENT_IsExpansion(); // 0x0051BEC0
void __fastcall BNSEND_GetDnsPending(int* pState); // 0x0051C210
int __fastcall BNSEND_Logon(const char* szName, const char* szPassword); // 0x0051C240
int __cdecl BNSEND_GetLogonResult(); // 0x0051C290
int __fastcall BNSEND_CreateAccount(const char* szName, const char* szPassword); // 0x0051C2D0
int __fastcall BNSEND_GetCreateAccountResult(int* pResult); // 0x0051C320
int __fastcall BNSEND_ChangePassword(const char* szAccountName, const char* szOldPassword, const char* szNewPassword); // 0x0051C350
int __fastcall BNSEND_GetChangePasswordResult(int* pResult); // 0x0051C3B0
int __fastcall BNDOWNLOAD_EnterChat(const char* szArg1, const char* szArg2, int nArg3, const char* szText, int nFlags); // 0x0051C3E0
int __cdecl BNSEND_LeaveChat(); // 0x0051C460
int __cdecl sub_0051C470_CloseBNetConnection(); // 0x0051C470
int __fastcall BNSEND_SendPacket(unsigned char nId, const void* pData, unsigned int nSize); // 0x0051C5C0
int __fastcall BNSEND_GetSockName(void* pAddress, int* pnLength); // 0x0051C9E0
char __cdecl BNSEND_GetGatewayLetter(); // 0x0051CA20
void* __cdecl BNSEND_OpenBNetConnection(); // 0x0051D1C0
int __cdecl BNNEWS_UnloadBNetNews(); // 0x0051D750
int __stdcall BNSEND_CheckCDKeys(); // 0x0051E270
int __fastcall BNSEND_BuildCDKeyInfoForSlot(D2CDKeyInfoStrc* pInfo, unsigned int dwClientToken, int nSlot); // 0x0051E340
void __cdecl BNDOWNLOAD_StopDownloads(); // 0x0051E5D0
extern "C" int __cdecl BNDOWNLOAD_HasPendingDownloads(); // 0x0051E5E0
int __cdecl BNCLIENT_GetDownloadPercent(); // 0x0051EA70
int __cdecl BNDOWNLOAD_HasArchiveName(); // 0x0051EAA0
int __fastcall BNSEND_GetPatchResult(int* pResult); // 0x0051F2D0
void __cdecl BNMESSQUEUE_InitMessageQueue(); // 0x005201E0
void __cdecl BNMESSQUEUE_DeleteQueueLock(); // 0x00520200
extern void* gpBnStateArg; // 0x00882000
extern int gnBnState; // 0x0088201C
int __cdecl CACHE_LoadCache(); // 0x005193E0
void __cdecl BNCLIENT_DebugLog(const char* szFormat, ...); // 0x0051A480
int __cdecl BNCLIENT_GetServerToken(); // 0x0051A550
void __fastcall BNDOWNLOAD_ResolveHost(char* szResult, const char* szHost); // 0x0051C0E0
void __cdecl BNNEWS_ReportNews(); // 0x0051D510
int __cdecl BNNEWS_LoadNews(); // 0x0051DA30
int __fastcall BNDOWNLOAD_SetDownloadText(const void* pSource, unsigned int nSize); // 0x0051E370
void __fastcall BNDOWNLOAD_SetStatus(int nStatus); // 0x0051EA40
int __fastcall BNDOWNLOAD_SetArchiveName(const char* szName); // 0x0051EA80
int __fastcall BNDOWNLOAD_ApplyPatches(int* pResult); // 0x0051ED00
int __fastcall BNDOWNLOAD_RequestNamedFile(const char* szText, int nLen); // 0x00520020
int __fastcall BNMESSQUEUE_QueueText(int nId, const char* szText); // 0x005202F0
unsigned int __fastcall BNMESSQUEUE_TakeMessage(int* pId, void* pBuffer); // 0x005203B0
int __cdecl BNMESSQUEUE_FreeAllMessages(); // 0x00520440
int __fastcall BNMESSQUEUE_SetError(int nError); // 0x005204A0
int __fastcall BNMESSQUEUE_SetState(int nState); // 0x00520520
int __fastcall BNMESSQUEUE_TakeState(D2BnStateStrc* pState); // 0x00520580
int __fastcall BNMESSQUEUE_GetState(D2BnStateStrc* pState); // 0x005205F0
void* __cdecl BNSEND_GetInfoText(); // 0x00520650
int __cdecl BNDOWNLOAD_ResetReplies(); // 0x00520B30
extern "C" int __fastcall BNDOWNLOAD_GetReplyValue(unsigned char nSlot); // 0x00520C20
int __fastcall BNSEND_DispatchPacket(unsigned char nId, const void* pData, int nSize); // 0x00521B00
int __stdcall BNSEND_SendAuthInfo(); // 0x00521BF0
int __fastcall BNSEND_SendAccountLogon(const char* szName, const char* szPassword); // 0x00521F60
void __cdecl GRID_LockCDKeys(); // 0x005234D0
void __cdecl GRID_UnlockCDKeys(); // 0x005239C0
int __cdecl GAME_GetExeHash(); // 0x00523A00
extern int gdwServerToken; // 0x008818BC
extern int gnLogonType; // 0x008818C0
extern long gnConnected; // 0x00881BF0
extern long gnReceiveThreads; // 0x00881BF4
extern long gnDnsDone; // 0x00881BFC
extern long gnSendBusy; // 0x00881C00
extern int gbNewsActive; // 0x00881C24
extern unsigned int gnNewsFirstIndex; // 0x00881C40
extern int ganSlotArrayA[94]; // 0x00882128
extern unsigned int gdwBnClientToken; // 0x00882530
extern int gnLoginRetryCount; // 0x00882538
extern char gszAccountName[0x100]; // 0x00882540
