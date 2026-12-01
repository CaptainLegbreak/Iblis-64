#include "D2Multi.h"
#include "D2Unicode.h"
#include "D2MultiTypes.h"
#include "StormApi.h"
#include "D2LangApi.h"
#include "FogApi.h"
#include "D2WinControls.h"
#include "D2WinApi.h"
#include "D2WinApi2.h"

struct D2LaunchResultStrc
{
    int nResult;
};

extern "C" int __cdecl atoi(const char* szString);
extern "C" size_t __cdecl strlen(const char* szString);

int __fastcall CHATDLG_SetupLogin(D2LaunchLoginStrc* pLogin, const char* szText0x37); // 0x0043FE40
void __fastcall CHATDLG_ShowTimedMessage(const Unicode* pText, D2LaunchCallback pfnDone); // 0x004401C0
int __stdcall CHATDLG_CheckStartAdvResult(int nUnused); // 0x00443840
extern "C" const char gszMaxPlayer[]; // 0x006D57C0
extern "C" const char gszLvlRest[]; // 0x006D57CC
extern "C" const char gszDiffLevel[]; // 0x006D57DC
extern D2LaunchFuncsStrc* gpLaunchFuncs; // 0x0077B09C
extern D2ConfigStrc* gpCharInfo; // 0x0077BBD8
extern D2WinControlStrc* gpCreateName; // 0x00798C2C
extern D2WinControlStrc* gpCreatePassword; // 0x00798C30
extern D2WinControlStrc* gpCreateDesc; // 0x00798C34
extern D2WinControlStrc* gpLevelDiffEdit; // 0x00798C3C
extern D2WinControlStrc* gpLevelDiffCheck; // 0x00798C40
extern int gfCreateGameCancelled; // 0x00798CC4
extern int gnDiffSelect; // 0x00798CD0

// 0x004456D0
int __stdcall CHATDLG_SubmitCreateGame(int nArg)
{
    char szName[0x100];
    D2LaunchLoginStrc tLogin;
    char szNumber[8];
    char szDesc[0x200];
    const Unicode* pName;
    const Unicode* pPassword;
    const Unicode* pDesc;

    if (!CONTROL_IsEnabled(gpCreateButton))
        return 0;

    pName = D2Win_10077_EDITBOX_GetText(static_cast<D2WinEditBoxStrc*>(gpCreateName));
    if (pName)
    {
        UNICODE_ToAscii(szName, pName, 0xFF);
        if (strlen(szName) < 1)
            return 0;

        pPassword = D2Win_10077_EDITBOX_GetText(static_cast<D2WinEditBoxStrc*>(gpCreatePassword));
        pDesc = D2Win_10077_EDITBOX_GetText(static_cast<D2WinEditBoxStrc*>(gpCreateDesc));
        if (MCPCONNECT_QueryAddress())
        {
            const Unicode* pMaxPlayers = D2Win_10077_EDITBOX_GetText(static_cast<D2WinEditBoxStrc*>(gpMaxPlayerControl));
            tLogin.nValue0x44 = 1;
            if (sub_00500960_IsPressed(gpLevelDiffCheck))
            {
                const Unicode* pLevel = D2Win_10077_EDITBOX_GetText(static_cast<D2WinEditBoxStrc*>(gpLevelDiffEdit));
                UNICODE_ToAscii(szNumber, pLevel, 3);
                tLogin.nValue0x45 = atoi(szNumber);
            }
            else
            {
                tLogin.nValue0x45 = -1;
            }
            UNICODE_ToAscii(szNumber, pMaxPlayers, 3);
            tLogin.nValue0x46 = atoi(szNumber);
        }

        UNICODE_ToAscii(tLogin.szText0x00, pName, 0x10);
        UNICODE_ToAscii(tLogin.szText0x10, pPassword, 0x10);
        UNICODE_ToAscii(tLogin.szText0x20, pDesc, 0x20);
        tLogin.nValue0x40 = 0;
        STRING_CapitalizeWords(tLogin.szText0x00);
        STRING_CapitalizeWords(tLogin.szText0x10);
        tLogin.nValue0x40 = tLogin.nValue0x40 & 0xFFFF8FFF | (gnDiffSelect << 12);

        if (strlen(tLogin.szText0x00) < 1)
            return 0;

        if (!MCPCONNECT_QueryAddress())
        {
            int bExpansion = (gpCharInfo->wFlags1EF) & 4;
            int bLadder = (gpCharInfo->wFlags1EF) & 0x20;
            if (bExpansion)
                gpCharInfo->dwFlags209 |= 0x800;
            if (bLadder)
                gpCharInfo->dwFlags209 |= 0x100000;

            szDesc[0] = (bExpansion ? 3 : 0) + gnDiffSelect + '1';
            SStrCopy(&szDesc[1], tLogin.szText0x20, 0x7FFFFFFF);

            int nFlags = 0;
            if (gpCharInfo->nByte210 == 1)
                nFlags = 1;
            if (gpCharInfo->nByte210 == 2)
                nFlags |= 2;
            if ((gpCharInfo->wFlags1EF) & 4)
                nFlags |= 4;
            if ((gpCharInfo->wFlags1EF) & 0x20)
                nFlags |= 8;

            gpLaunchFuncs->pfnRefreshGame(tLogin.szText0x00, tLogin.szText0x10, szDesc, nFlags);
            CHATDLG_ShowTimedMessage(D2LANG_GetStringFromTblIndex(0x147B), 0);
            D2Win_RunMessageLoop(CHATDLG_CheckStartAdvResult);
            CHATDLG_DestroyPopupControls();

            D2LaunchResultStrc tResult;
            gpLaunchFuncs->pfnGetCreateGameResult((int*)&tResult);
            if (!tResult.nResult)
            {
                CHATDLG_ShowTimedMessage(D2LANG_GetStringFromTblIndex(0x1412), 0);
                return 1;
            }
        }
        else
        {
            char szValue[5];
            const Unicode* pValue = D2Win_10077_EDITBOX_GetText(static_cast<D2WinEditBoxStrc*>(gpMaxPlayerControl));
            UNICODE_ToUtf8(szValue, pValue, 5);
            SRegSaveValue("Diablo II", "MAX_PLAYER", 0, atoi(szValue));
            SRegSaveValue("Diablo II", "DIFF_LEVEL", 0, gnDiffSelect);
            if (!sub_00500960_IsPressed(gpLevelDiffCheck))
            {
                SRegSaveValue("Diablo II", "LVL_REST", 0, 666);
            }
            else
            {
                pValue = D2Win_10077_EDITBOX_GetText(static_cast<D2WinEditBoxStrc*>(gpLevelDiffEdit));
                UNICODE_ToUtf8(szValue, pValue, 5);
                SRegSaveValue("Diablo II", "LVL_REST", 0, atoi(szValue));
            }
        }

        CHATDLG_SetupLogin(&tLogin, FOG_GetHostIPAddress());
        if (!MCPCONNECT_QueryAddress())
        {
            CHATDLG_ShowTimedMessage(D2LANG_GetStringFromTblIndex(0x147B), 0);
            CHATDLG_DestroyCreateControls();
            return 1;
        }

        gfCreateGameCancelled = 0;
        CHATDLG_ShowTimedMessage(D2LANG_GetStringFromTblIndex(0x147B), CHATDLG_SetCancel);
        D2Win_RunMessageLoop(CHATDLG_PollMcp);
        CHATDLG_DestroyPopupControls();
        if (gfCreateGameCancelled)
            CHARSEL_CancelGameCreate();
        CHATDLG_DestroyCreateControls();
        if (GAME_IsMcpCreateQueued())
            COMCALLBACK_BuildCreateGamePanel();
    }

    return 1;
}
