#pragma once
// D2BNClient's exports that the other modules call; included only by the units that use it.

struct BNGatewayAccess;
struct D2BnCheckAdReplyStrc;
struct D2BnClientIdReplyStrc;
struct D2BnReply00520DC0Strc;
struct D2BnReplyStrc;
struct D2BnStartVersioningStrc;
struct D2BnStateStrc;
struct D2CDKeyInfoStrc;
struct D2FileTimeStrc;
struct D2VersionReplyStrc;

void* __cdecl BNCLIENT_GetInterfaceTable(); // 0x00518C10
int __cdecl BNDOWNLOAD_ConfigureLog(int nMode, int nValue); // 0x00518C70
int __fastcall CACHE_FreeCachedFile(void* pData, unsigned int nSize); // 0x005193C0
int __fastcall CACHE_LoadCachedFile(const char* szName,D2FileTimeStrc* time,void** data,unsigned int* size); // 0x00519920
int __fastcall CACHE_WriteCachedFile(const char* szName, const void* pData, unsigned int nSize, const D2FileTimeStrc* pFileTime, unsigned int nSeconds1, unsigned int nSeconds2); // 0x00519DB0
void __cdecl BNCLIENT_DebugLog(const char* szFormat, ...); // 0x0051A480
void __fastcall sub_0051A540_SetValue(int nValue); // 0x0051A540
void __fastcall sub_0051A560_SetValue(int nValue); // 0x0051A560
void __fastcall BNSEND_SetAdUrlReply(const void* pData, unsigned int nSize); // 0x0051AB30
int __fastcall BNSEND_JoinChannel(const char* szChannel, int bFlag, int bNoExpansion); // 0x0051ACA0
int __fastcall BNSEND_SendEnterChat(const char* szArg1, const char* szArg2, int nArg3); // 0x0051AE10
int __cdecl BNSEND_SendDisplayAd(); // 0x0051B060
void __cdecl BNSEND_FreeGamesList(); // 0x0051B210
void __fastcall BNSEND_SetRealmLogonReply(const void* pData, unsigned int nSize); // 0x0051B3E0
void __fastcall BNSEND_SetReadUserDataReply(const void* pData, unsigned int nSize); // 0x0051B820
void __fastcall BNSEND_SetRealmList(const void* pData, unsigned int nSize); // 0x0051BD60
void __fastcall BNSEND_SetChannelList(const void* pData, unsigned int nSize); // 0x0051BDC0
void __fastcall BNSEND_SetGamesList(const void* pData, unsigned int nSize); // 0x0051BE20
int __cdecl BNCLIENT_IsExpansion(); // 0x0051BEC0
unsigned long __stdcall BNSEND_ResolveHostThread(void* pArguments); // 0x0051BEE0
BNGatewayAccess* __cdecl BNSEND_GetGatewayAccess(); // 0x0051C180
void __fastcall BNSEND_GetServerAddress(char* szText, int nSize); // 0x0051C190
int __fastcall BNSEND_GetPeerName(void* pAddress, int* pnLength); // 0x0051C9B0
int __cdecl BNDOWNLOAD_IsReady(); // 0x0051CA30
void __fastcall BNSEND_SetEmailRequested(int nValue); // 0x0051CA80
void __fastcall BNNEWS_SelectNewsFile(int bAlternate); // 0x0051D260
void __cdecl sub_0051D2D0_Nop(); // 0x0051D2D0
void __cdecl sub_0051D2E0_Nop(); // 0x0051D2E0
int __fastcall BNNEWS_ParseNewsInfo(const char* data); // 0x0051D860
int __fastcall BNSEND_BuildCDKeyInfoForSlot(D2CDKeyInfoStrc* pInfo, unsigned int dwClientToken, int nSlot); // 0x0051E340
int __fastcall BNDOWNLOAD_SetDownloadText(const void* pSource, unsigned int nSize); // 0x0051E370
int __fastcall BNDOWNLOAD_RunCheckRevision(int* pVersion, int* pChecksum, char* szExeInfo); // 0x0051E6D0
void __cdecl BNMESSQUEUE_InitMessageQueue(); // 0x005201E0
void __cdecl BNMESSQUEUE_DeleteQueueLock(); // 0x00520200
int __fastcall BNMESSQUEUE_QueueMessage(int nId, const void* pData, unsigned int nLength); // 0x00520210
int __fastcall BNMESSQUEUE_QueueText(int nId, const char* szText); // 0x005202F0
int __fastcall BNMESSQUEUE_GetState(D2BnStateStrc* pState); // 0x005205F0
int __fastcall BNSEND_SetInfoText(const char* szText); // 0x00520630
int __fastcall BNDOWNLOAD_HandleChatEvent(const void* pData, unsigned int nSize); // 0x00520660
void __fastcall BNMESSQUEUE_SetSlot(unsigned char nIndex, int nValue); // 0x00520C30
int __cdecl sub_00520C40_AlwaysOne(); // 0x00520C40
int __fastcall BNDOWNLOAD_HandleCreateAccount(const int* pData, unsigned int nSize); // 0x00520C50
int __fastcall BNDOWNLOAD_HandleCreateAccountEx(const int* pData, unsigned int nSize); // 0x00520C60
int __fastcall BNDOWNLOAD_HandleChangePassword(const int* pData, unsigned int nSize); // 0x00520C80
int __fastcall BNDOWNLOAD_HandleClientId(const D2BnClientIdReplyStrc* pData, unsigned int nSize); // 0x00520CB0
int __fastcall BNDOWNLOAD_HandleLogonChallenge(const int* pData, unsigned int nSize); // 0x00520D50
int __fastcall BNDOWNLOAD_HandleStartAdvex(const int* pData, unsigned int nSize); // 0x00520D60
int __fastcall BNDOWNLOAD_HandleLogonChallengeEx(const int* pData, unsigned int nSize); // 0x00520D70
int __fastcall BNDOWNLOAD_HandleLogonResponse(const int* pData, unsigned int nSize); // 0x00520DA0
int __fastcall BNDOWNLOAD_HandleStatus(D2BnReply00520DC0Strc* pReply); // 0x00520DC0
int __fastcall BNDOWNLOAD_HandleReportVersion(D2VersionReplyStrc* pReply, int nSize); // 0x00520E50
int __fastcall BNDOWNLOAD_HandleStartVersioning(const D2BnStartVersioningStrc* pData, unsigned int nSize); // 0x00520F60
int __fastcall BNDOWNLOAD_HandlePing(const void* pData, unsigned int nSize); // 0x00520FC0
int __fastcall BNDOWNLOAD_HandleCdKeyReply(D2BnReplyStrc* pReply); // 0x00520FE0
int __fastcall BNDOWNLOAD_HandleServerList(const void* pData, unsigned int nSize); // 0x005210A0
int __fastcall BNDOWNLOAD_HandleGetChannelList(const void* pData, unsigned int nSize); // 0x005210C0
int __fastcall BNDOWNLOAD_HandleGetAdvListEx(const void* pData, unsigned int nSize); // 0x005210D0
int __cdecl sub_005210E0_AlwaysOne(); // 0x005210E0
int __fastcall BNDOWNLOAD_HandleEnterChat(const void* pData, unsigned int nSize); // 0x005210F0
int __fastcall BNDOWNLOAD_HandleGetFileTime(const void* pData, unsigned int nSize); // 0x00521110
int __fastcall BNDOWNLOAD_HandleCheckAd(const D2BnCheckAdReplyStrc* pPacket, unsigned int nSize); // 0x00521150
int __fastcall BNDOWNLOAD_HandleQueryRealms(const void* pData, unsigned int nSize); // 0x005211D0
int __fastcall BNDOWNLOAD_HandleQueryAdUrl(const void* pData, unsigned int nSize); // 0x005211E0
int __fastcall BNDOWNLOAD_HandleLogonRealmEx(const void* pData, unsigned int nSize); // 0x005211F0
int __fastcall BNDOWNLOAD_HandleReadUserData(const void* pData, unsigned int nSize); // 0x00521200
int __fastcall BNDOWNLOAD_HandleNewsInfo(const void* pData, unsigned int nSize); // 0x00521210
int __fastcall BNDOWNLOAD_HandleAuthInfo(const unsigned char* pData, unsigned int nSize); // 0x00521220
int __fastcall BNDOWNLOAD_HandleAuthCheck(const unsigned char* pData, unsigned int nSize); // 0x005212D0
int __fastcall BNDOWNLOAD_HandleAuthAccountCreate(const void* pData, unsigned int nSize); // 0x005215B0
int __fastcall BNDOWNLOAD_HandleAuthAccountLogon(const void* pData, unsigned int nSize); // 0x005216B0
int __fastcall BNDOWNLOAD_HandleAuthAccountLogonProof(const void* pData, unsigned int nSize); // 0x00521760
int __fastcall BNDOWNLOAD_HandleAuthAccountChange(const void* pData, unsigned int nSize); // 0x00521800
int __fastcall BNDOWNLOAD_HandleAuthAccountChangeProof(const void* pData, unsigned int nSize); // 0x005218A0
int __fastcall BNDOWNLOAD_HandleAuthAccountUpgrade(const void* pData, unsigned int nSize); // 0x00521950
int __fastcall BNDOWNLOAD_HandleAuthAccountUpgradeProof(const void* pData, unsigned int nSize); // 0x005219B0
int __fastcall BNDOWNLOAD_HandleSetEmail(const void* pData, unsigned int nSize); // 0x00521AB0
int __fastcall BNDOWNLOAD_HandleOptionalWork(const void* pData, unsigned int nSize); // 0x00521AC0
int __fastcall BNDOWNLOAD_HandleRequiredWork(const void* pData, unsigned int nSize); // 0x00521AE0
int __cdecl BNSEND_SubmitAuthCheck(); // 0x00521DC0
int __cdecl BNDOWNLOAD_ResendAccountLogon(); // 0x00522050
int __fastcall BNSEND_SendAccountLogonProof(const unsigned char* pSalt, const unsigned char* pServerPublic); // 0x005220B0
int __fastcall BNSEND_SendAccountCreate(const char* szName, const char* szPassword); // 0x00522130
int __fastcall BNSEND_SendAccountChange(const char* szAccountName, const char* szOldPassword, const char* szNewPassword); // 0x005221F0
int __fastcall BNSEND_SendAccountChangeProof(const unsigned char* pSalt, const unsigned char* pServerPublic); // 0x00522310
int __fastcall BNDOWNLOAD_SendAccountUpgrade(int bRetry); // 0x005223A0
int __fastcall BNSEND_SendAccountUpgradeProof(unsigned int nServerToken); // 0x005223F0
int __fastcall BNSEND_CheckServerProof(const unsigned char* pServerProof); // 0x005224C0
int __cdecl GAME_GetLoginRetryCount(); // 0x005224E0
void __cdecl BNSEND_ClearPassword(); // 0x005224F0
char* __fastcall BNDOWNLOAD_GetAlignedData(char* pBuffer); // 0x00523020
void __cdecl GRID_LockCDKeys(); // 0x005234D0
void __cdecl GRID_UnlockCDKeys(); // 0x005239C0
int __cdecl GAME_GetExeInfo(); // 0x00523AA0
extern "C" extern const char gszTypeNewsTableItem_0072FF8C[24]; // 0x0072FF8C
extern int gbDnsPending; // 0x008818E0
extern long gnConnected; // 0x00881BF0
extern long gnDnsDone; // 0x00881BFC
extern unsigned int gnNewsNewest; // 0x00881C44
extern int ganSlotArrayA[94]; // 0x00882128
extern unsigned int gnVersion; // 0x0088252C
extern unsigned int gdwBnClientToken; // 0x00882530
extern char gszAccountName[0x100]; // 0x00882540
extern unsigned char gabNewVerifier[0x40]; // 0x00882640
extern void* gpKeyFile3Data; // 0x0088274C
