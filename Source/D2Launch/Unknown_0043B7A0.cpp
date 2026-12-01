#include "D2Launch.h"

#include "D2ClientTypes.h"

#include "D2StormTypes.h"

#include "D2Structs.h"

#include "D2DataTbls.h"

#include "D2Drlg.h"

#include "D2MultiTypes.h"

#include "D2LevelTxt.h"

#include "D2Unicode.h"

#include "D2LaunchRequest.h"
#include "FogApi.h"
#include "StormApi.h"
#include "D2LangApi.h"
#include "D2WinApi.h"
#include "D2ClientApi.h"
#include "D2BNClientApi.h"

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize); // 0x00681EF0

void __fastcall MAINMENUS_ShowText(const Unicode* pText, D2LaunchDoneFn pfnDone); // 0x00433450


int __stdcall CHARSEL_OnCreateAccountTick(SMSGHANDLER_PARAMS* pMsg); // 0x0043B8E0

int __stdcall CHARSEL_OnChangePasswordTick(SMSGHANDLER_PARAMS* pMsg); // 0x0043B940

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* szText);                     // 0x006CC200


D2ComInterfaceStrc* __cdecl sub_00518C00();                                                           // 0x00518C00


#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }




void __fastcall MAINMENUS_SetValue(int nValue); // 0x0042FF10

D2ComInterfaceStrc* gpFuncTable; // 0x0077ABF0

extern int gfCharSelCancelled; // 0x0077AC04

static int gbBattleNetConnected; // 0x0077AC08

static int gbConnecting; // 0x0077AC0C

int __stdcall sub_00436E90_AlwaysOne(int nArg); // 0x00436E90

int __stdcall CHARSEL_OnLogonTick(int nArg); // 0x0043B890

int __stdcall CHARSEL_OnCreateAccountTick(int nArg); // 0x0043B8E0

int __stdcall CHARSEL_OnChangePasswordTick(int nArg); // 0x0043B940

int __fastcall CHARSEL_HandleStatus(D2StatusStrc* pStatus); // 0x0043B9F0

extern "C" __declspec(dllimport) int __stdcall TerminateProcess(void* hProcess, unsigned int nExitCode); // 0x006CC274


int __stdcall MAINMENUS_UpdateConnectStatus(int nArg); // 0x004374F0

int __stdcall CHARSEL_OnDownloadTick(int nArg); // 0x0043B850

void __stdcall Unload(int nValue); // 0x00517ED0

// 0x0043B7A0
int __fastcall CHARSEL_InitFuncTable(D2ConfigStrc* pRecord)
{
    if (!pRecord->pComInterface)
    {
        gpFuncTable = sub_00518C00();
        D2_ASSERT(gpFuncTable, 0x94);
        pRecord->pComInterface = gpFuncTable;
        gpFuncTable->pfnInitialize(pRecord);
    }
    return 1;
}

// 0x0043B800
void __cdecl CHARSEL_ClearFuncTable()
{
    gpFuncTable = 0;
    BNCLIENT_DeleteQueueLock();
}

// 0x0043B810
void __cdecl CHARSEL_SetCancelled()
{
    gfCharSelCancelled = 1;
}

// 0x0043B820
void __cdecl CHARSEL_ClearCancelled()
{
    gfCharSelCancelled = 0;
}

// 0x0043B830
int __cdecl CHARSEL_IsCancelled()
{
    return gfCharSelCancelled;
}

// 0x0043B840
int __cdecl CHARSEL_IsBattleNetConnected()
{
    return gbBattleNetConnected;
}

// 0x0043B850
int __stdcall CHARSEL_OnDownloadTick(SMSGHANDLER_PARAMS* pMsg)
{
    if (gpFuncTable->pfnGetPatchState() != 0x65 && !GAME_GetStopMainLoop())
    {
        MAINMENUS_UpdateProgress();
        return 1;
    }
    D2Win_StopMessageLoop();
    return 1;
}

// 0x0043B890
int __stdcall CHARSEL_OnLogonTick(SMSGHANDLER_PARAMS* pMsg)
{
    if (gpFuncTable->pfnGetLogonInfo())
        D2Win_StopMessageLoop();
    if (gfCharSelCancelled || !gpFuncTable->pfnIsSocketConnected() || MAINMENUS_GetDone())
        D2Win_StopMessageLoop();
    return 1;
}

// 0x0043B8E0
int __stdcall CHARSEL_OnCreateAccountTick(SMSGHANDLER_PARAMS* pMsg)
{
    int nValue;
    if (gpFuncTable->pfnGetCreateAccountResult(&nValue))
        D2Win_StopMessageLoop();
    if (gfCharSelCancelled || !gpFuncTable->pfnIsSocketConnected() || MAINMENUS_GetDone())
    {
        gpFuncTable->pfnCloseBNetConnection();
        D2Win_StopMessageLoop();
    }
    return 1;
}

// 0x0043B940
int __stdcall CHARSEL_OnChangePasswordTick(SMSGHANDLER_PARAMS* pMsg)
{
    int nValue;
    if (gpFuncTable->pfnGetChangePasswordResult(&nValue))
        D2Win_StopMessageLoop();
    if (gfCharSelCancelled || !gpFuncTable->pfnIsSocketConnected() || MAINMENUS_GetDone())
    {
        gpFuncTable->pfnCloseBNetConnection();
        D2Win_StopMessageLoop();
    }
    return 1;
}

// 0x0043B9A0
void __cdecl CHARSEL_DisconnectBattleNet()
{
    if (gpFuncTable)
    {
        gfHasCharEntries = 1;
        gpLaunchRecord->szRealm0x361[0] = 0;
        gpLaunchRecord->szRealm0x381[0] = 0;
        OutputDebugStringA("Disconnect from BNET\n");
        D2MCPClientCloseMCP();
        gpFuncTable->pfnCloseBNetConnection();
    }
}

struct UnicodeChar : Unicode
{
    UnicodeChar();
};
void __fastcall MAINMENUS_ShowTwoTexts(const Unicode* pText1, const Unicode* pText2, D2LaunchDoneFn pfnDone); // 0x00433130
void __fastcall MAINMENUS_ShowThreeTexts(const Unicode* pText1, const Unicode* pText2, const Unicode* pText3, D2LaunchDoneFn pfnDone); // 0x004331C0
void __fastcall MAINMENUS_ShowFourTexts(const Unicode* pText1, const Unicode* pText2, const Unicode* pText3, const Unicode* pText4, D2LaunchDoneFn pfnDone); // 0x004332B0
extern int gnLogonRetries; // 0x0070CC4C
extern char gszLastAccount[16]; // 0x0077ABF4

// 0x0043B9F0
int __fastcall CHARSEL_HandleStatus(D2StatusStrc* pStatus)
{
    Unicode wszText[0x200];
    Unicode wszText3[0x200];
    Unicode wszTitle[0x200];

    int nTitle;
    int nText;
    int nMode;
    D2LaunchDoneFn pfnDone;
    int bClose;
    int nText3;
    bClose = 1;
    pfnDone = MAINMENUS_ShowMainMenu;
    nText3 = -1;
    wszTitle[0].wChar = 0;
    wszText3[0].wChar = 0;

    switch (pStatus->nCode)
    {
    case 1:
        nTitle = 0x147D;
        nText = 0x1443;
        nText3 = 0x1444;
        nMode = 2;
        break;

    case 2:
        nTitle = 0x147E;
        nText = 0x143F;
        nMode = 1;
        break;

    case 3:
    case 7:
        nTitle = 0x147F;
        nText = (pStatus->nCode == 3) ? 0x1442 : 0x2AA0;
        nText3 = 0x144A;
        nMode = 2;
        break;

    case 4:
    case 8:
        nTitle = 0x147F;
        nText = (pStatus->nCode == 4) ? 0x144F : 0x2AA1;
        nMode = 1;
        break;

    case 5:
    case 9:
        nTitle = 0x147F;
        nText = 0x1452;
        nMode = 1;
        break;

    case 6:
    case 10:
    {
        UnicodeChar wszArg[0x200];
        D2_ASSERT(pStatus->nArg, 685);
        Unicode::win2Unicode(wszArg, (const char*)pStatus->nArg, 0x200);
        Unicode::strncpy(wszTitle, D2LANG_GetStringFromTblIndex(0x147F), 0x200);
        Unicode::strncpy(wszText, D2LANG_GetStringFromTblIndex((pStatus->nCode == 6) ? 0x1450 : 0x2AA2), 0x200);
        Unicode::strncpy(wszText3, D2LANG_GetStringFromTblIndex(0x1451), 0x200);
        MAINMENUS_ShowFourTexts(wszTitle, wszText, wszArg, wszText3, MAINMENUS_ShowMainMenu);
        return 0;
    }

    case 11:
        nTitle = 0x147F;
        nText = 0x14EC;
        nMode = 1;
        break;

    case 12:
        nTitle = 0x147F;
        nText = 0x1445;
        nText3 = 0x1446;
        nMode = 2;
        break;

    case 19:
        nTitle = 0x1481;
        nText = 0x146F;
        nMode = 1;
        pfnDone = MAINMENUS_CreateMultiplayerScreen;
        bClose = 0;
        break;

    case 20:
        nTitle = 0x1481;
        nText = 0x1470;
        nMode = 1;
        pfnDone = MAINMENUS_CreateMultiplayerScreen;
        bClose = 0;
        break;

    case 21:
        nTitle = 0x1481;
        nText = 0x1471;
        nMode = 1;
        pfnDone = MAINMENUS_CreateMultiplayerScreen;
        bClose = 0;
        break;

    case 22:
        nTitle = 0x1481;
        nText = 0x1477;
        nMode = 1;
        pfnDone = MAINMENUS_CreateMultiplayerScreen;
        bClose = 0;
        break;

    case 23:
        nTitle = 0x1481;
        nText = 0x1472;
        nMode = 1;
        pfnDone = MAINMENUS_CreateMultiplayerScreen;
        bClose = 0;
        break;

    case 24:
        nTitle = 0x1481;
        nText = 0x1473;
        nMode = 1;
        pfnDone = MAINMENUS_CreateMultiplayerScreen;
        bClose = 0;
        break;

    case 25:
        nTitle = 0x1481;
        nText = 0x1474;
        nMode = 1;
        pfnDone = MAINMENUS_CreateMultiplayerScreen;
        bClose = 0;
        break;

    case 26:
        nTitle = 0x1481;
        nText = 0x1475;
        nMode = 1;
        pfnDone = MAINMENUS_CreateMultiplayerScreen;
        bClose = 0;
        break;

    case 13:
        nTitle = 0x147C;
        nText = 0x1458;
        nMode = 1;
        bClose = 0;
        pfnDone = MAINMENUS_ShowLoginScreen;
        break;

    case 14:
        if (!SStrCmp(gszLastAccount, gpLaunchRecord->szAccount, 0x7FFFFFFF))
        {
            ++gnLogonRetries;
        }
        else
        {
            gnLogonRetries = 1;
            SStrCopy(gszLastAccount, gpLaunchRecord->szAccount, 0x10);
        }
        nTitle = 0x147C;
        nMode = 1;
        bClose = 0;
        pfnDone = MAINMENUS_ShowLoginScreen;
        if (gnLogonRetries >= 2)
        {
            nText = 0x2B63;
            MAINMENUS_SetValue(1);
        }
        else
        {
            nText = 0x1457;
        }
        break;

    case 15:
        nTitle = 0x147C;
        nText = 0x1459;
        nMode = 1;
        bClose = 0;
        pfnDone = MAINMENUS_ShowLoginScreen;
        break;

    case 16:
        nTitle = 0x1480;
        nText = 0x14E5;
        nMode = 1;
        break;

    case 17:
        nTitle = 0x1480;
        nText = 0x14EA;
        nMode = 1;
        break;

    case 18:
        nTitle = 0x1480;
        nText = 0x14E3;
        nMode = 1;
        break;

    case 27:
        UNICODE_Utf8ToUnicode(wszText, (const char*)pStatus->nArg, 0x200);
        Unicode::strncpy(wszTitle, D2LANG_GetStringFromTblIndex(0x147C), 0x200);
        MAINMENUS_ShowTwoTexts(wszTitle, wszText, MAINMENUS_ShowLoginScreen);
        return 0;

    default:
        nTitle = 0x1480;
        nText = 0x1445;
        nText3 = 0x1446;
        nMode = 2;
        break;
    }

    Unicode::strncpy(wszText, D2LANG_GetStringFromTblIndex(nText), 0x200);
    if (nText3 != -1)
        Unicode::strncpy(wszText3, D2LANG_GetStringFromTblIndex(nText3), 0x200);
    if (nTitle != -1)
        Unicode::strncpy(wszTitle, D2LANG_GetStringFromTblIndex(nTitle), 0x200);

    if (nMode == 0)
        MAINMENUS_ShowText(wszText, pfnDone);
    else if (nMode == 1)
        MAINMENUS_ShowTwoTexts(wszTitle, wszText, pfnDone);
    else
        MAINMENUS_ShowThreeTexts(wszTitle, wszText, wszText3, pfnDone);

    if (bClose)
    {
        D2MCPClientCloseMCP();
        gpFuncTable->pfnCloseBNetConnection();
    }
    return 0;
}

// 0x0043BF40
static void CHARSEL_ReportStatus(int nCode, int nArg)
{
    D2StatusStrc tStatus;
    tStatus.nCode = nCode;
    tStatus.nArg = nArg;
    CHARSEL_HandleStatus(&tStatus);
}

// 0x0043BF60
int __cdecl CHARSEL_ConnectToBattleNet()
{
    if (!gpFuncTable)
    {
        return 0;
    }

    D2_ASSERT(!gbConnecting, 296);
    gbConnecting = 1;
    gfHasCharEntries = 1;
    MAINMENUS_ClearStopMainLoop();
    OutputDebugStringA("------------------\nConnect to Battle.net\n------------------\n");
    D2MCPClientCloseMCP();

    if (!gpFuncTable->pfnCloseBNetConnectionResult())
    {
        D2StatusStrc tStatus;
        gbConnecting = 0;
        tStatus.nCode = 0;
        tStatus.nArg = 0;
        return CHARSEL_HandleStatus(&tStatus);
    }

    gbBattleNetConnected = 0;
    MAINMENUS_CreateStatusScreen();
    D2Win_RunMessageLoop(MAINMENUS_UpdateConnectStatus);

    if (gfCharSelCancelled)
    {
        gbConnectCancelled = 1;
        MAINMENUS_DestroyStatusScreen();
        gpFuncTable->pfnCloseBNetConnectionResult();
        gbConnecting = 0;
        return 0;
    }

    if (gpFuncTable->pfnGetPatchState() != 0x66)
    {
        MAINMENUS_ShowProgressScreen();
        D2Win_RunMessageLoop(CHARSEL_OnDownloadTick);

        if (!GAME_GetStopMainLoop() && gpFuncTable->pfnGetPatchState() == 0x65)
        {
            int nValue = 0;
            const int nResult = gpFuncTable->pfnGetPatchResult(&nValue);
            if (nValue)
            {
                int bSkipToOpen = 0;
                if (gnLaunchMode == 3)
                {
                    bSkipToOpen = 1;
                }
                SRegSaveValue("Diablo II", "UseCmdLine", 0, 1);
                SRegSaveValue("Diablo II", "Skip To Open", 0, bSkipToOpen);
                D2Win_CloseSpriteCache();
                gpFuncTable->pfnCloseBNetConnectionResult();
                gbConnecting = 0;
                Unload(gpFuncTable->pfnGetBnGatewayAccessResult());
                TerminateProcess(GetCurrentProcess(), 0);
                return 0;
            }

            if (!nResult)
            {
                D2StatusStrc tStatus;
                gbConnecting = 0;
                tStatus.nCode = 0x12;
                tStatus.nArg = 0;
                return CHARSEL_HandleStatus(&tStatus);
            }
        }
        else
        {
            gpFuncTable->pfnCloseBNetConnectionResult();
            gbConnecting = 0;
            MAINMENUS_ShowMainMenu();
            return 0;
        }
    }

    MAINMENUS_DestroyStatusScreen();
    D2StatusStrc tResult;
    gpFuncTable->pfnBnMessageQueueGetLastError(&tResult);
    gbConnecting = 0;
    if (tResult.nCode)
    {
        return CHARSEL_HandleStatus(&tResult);
    }

    return gpFuncTable->pfnIsSocketConnected() != 0;
}

// 0x0043C180
int __fastcall CHARSEL_Connect(D2ConfigStrc* pRecord, int bFlag, int nMode)
{
    D2StatusStrc tStatus;

    if (!gpFuncTable->pfnIsSocketConnected())
    {
        MAINMENUS_ShowText(D2LANG_GetStringFromTblIndex(0x14E3), MAINMENUS_ShowMainMenu);
        return 0;
    }

    if (gbBattleNetConnected)
    {
        return 1;
    }

    MAINMENUS_ShowConnectingPopup();
    gpFuncTable->pfnBnMessageQueueGetLastError(&tStatus);
    if (bFlag && !tStatus.nCode)
    {
        gpFuncTable->pfnCreateAccount(pRecord->szAccount, pRecord->szPassword);
        D2Win_RunMessageLoop(CHARSEL_OnCreateAccountTick);
        if (gfCharSelCancelled)
        {
            MAINMENUS_DestroyStatusScreen();
            return 0;
        }

        gpFuncTable->pfnGetCreateAccountResult(&nMode);
        if (nMode && gpFuncTable->pfnIsSocketConnected())
        {
            int nCode;
            switch (nMode)
            {
            case 2:
                nCode = 0x14;
                break;
            case 3:
                nCode = 0x15;
                break;
            case 4:
                nCode = 0x16;
                break;
            case 5:
                nCode = 0x17;
                break;
            case 6:
                nCode = 0x18;
                break;
            case 7:
                nCode = 0x19;
                break;
            case 8:
                nCode = 0x1A;
                break;
            default:
                nCode = 0x13;
                break;
            }

            CHARSEL_ReportStatus(nCode, 0);
            return 0;
        }
    }
    else if (nMode && !tStatus.nCode)
    {
        gpFuncTable->pfnChangePassword(pRecord->szAccount, gszOldPassword, pRecord->szPassword);
        D2Win_RunMessageLoop(CHARSEL_OnChangePasswordTick);
        if (gfCharSelCancelled)
        {
            MAINMENUS_DestroyStatusScreen();
            return 0;
        }

        gpFuncTable->pfnGetChangePasswordResult(&nMode);
        if (nMode != 1 && gpFuncTable->pfnIsSocketConnected())
        {
            CHARSEL_ReportStatus(0xE, 0);
            return 0;
        }
    }

    if (gpFuncTable->pfnIsSocketConnected() && !tStatus.nCode)
    {
        gpFuncTable->pfnLogon(pRecord->szAccount, pRecord->szPassword);
        memset(pRecord->szPassword, 0, 0x18);
        D2Win_RunMessageLoop(CHARSEL_OnLogonTick);
        if (gfCharSelCancelled || MAINMENUS_GetDone())
        {
            MAINMENUS_DestroyStatusScreen();
            return 0;
        }
    }

    gpFuncTable->pfnBnMessageQueueGetLastError(&tStatus);
    MAINMENUS_DestroyStatusScreen();
    if (tStatus.nCode)
    {
        return CHARSEL_HandleStatus(&tStatus);
    }

    gbBattleNetConnected = 1;
    int bConnected = gpFuncTable->pfnIsSocketConnected();
    if (bConnected && gpFuncTable->pfnIsSetEmailRequested())
    {
        CHARSEL_CreateConnectScreen();
        D2Win_RunMessageLoop(sub_00436E90_AlwaysOne);
        MAINMENUS_DestroyStatusScreen();
        if (MAINMENUS_IsConnectCancelled())
        {
            D2MCPClientCloseMCP();
            gpFuncTable->pfnCloseBNetConnectionResult();
            MAINMENUS_ShowMainMenu();
            return 0;
        }

        bConnected = gpFuncTable->pfnIsSocketConnected();
    }

    if (bConnected)
    {
        MAINMENUS_SetValue(0);
        return 1;
    }

    D2StatusStrc tError;
    tError.nCode = 0x12;
    tError.nArg = 0;
    CHARSEL_HandleStatus(&tError);
    return 0;
}

extern "C" const char* gData_0070CC10[15] = { // 0x0070CC10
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

int gnLogonRetries = 1; // 0x0070CC4C
