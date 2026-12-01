#include "D2Multi.h"
#include "D2Unicode.h"
#include "D2MultiTypes.h"
#include "D2StormTypes.h"
#include "D2LangApi.h"
#include "D2WinApi.h"
#include "D2WinControls.h"
#include "D2WinApi2.h"
#include "D2MultiApi.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();                                    // 0x006CC260
#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" D2_SIZE_T __cdecl strlen(const char* szString);
extern D2LaunchGameRecStrc gaNewGames[];                                                           // 0x0077BDC8
unsigned long gdwGameListLastClickTick;                                                                    // 0x00798CEC

// 0x00442E30
static void CHATDLG_ShowGameInfo(int nIndex)
{
    if (!gpGameInfoText)
        return;

    D2LaunchGameRecStrc* pGame = &gaNewGames[nIndex];
    sub_004FB6A0_ClearText(gpGameInfoText);
    if (strlen(&pGame->szName[0x10]))
    {
        TEXTBOX_AddAnsiText(gpGameInfoText, &pGame->szName[0x10]);
        TEXTBOX_AddAnsiText(gpGameInfoText, "");
    }
    TEXTBOX_SetCurrentLine(static_cast<D2WinTextBoxStrc*>(gpGameInfoText), 0);
    if (pGame->szName)
    {
        EDITBOX_SetAnsiText(gpJoinName, pGame->szName);
        CONTROL_SetFocusedEditBox(0);
    }
}

static inline int CHATDLG_IsDoubleClick(int nSelection)
{
    const unsigned long dwTick = GetTickCount();
    if (nSelection == gnGameListLastSelection && dwTick - gdwGameListLastClickTick <= 500)
        return 1;

    gnGameListLastSelection = nSelection;
    gdwGameListLastClickTick = dwTick;
    return 0;
}

// 0x004450D0
int __stdcall CHATDLG_OnGameListEvent(SMSGHANDLER_PARAMS* pMsg)
{
    const int nSelection = sub_004FB990_GetSelection(gpGameList);
    sub_004FB6A0_ClearText(gpGameInfoText);
    if (nSelection != -1)
    {
        if (pMsg->uMessage == 0x201 && CHATDLG_IsDoubleClick(nSelection))
        {
            CHATDLG_JoinByName(0);
            return 0;
        }

        if (MCPCONNECT_QueryAddress())
        {
            const Unicode* pText = TEXTBOX_GetSelectedText(static_cast<D2WinTextBoxStrc*>(gpGameList));
            if (pText)
            {
                char szText[0x100];
                UNICODE_ToAscii(szText, pText, 0x100);
                while (++gwRequestId == 0)
                {
                }
                CHATDLG_SetPendingText(szText, gwRequestId);
                EDITBOX_SetText(static_cast<D2WinEditBoxStrc*>(gpJoinName), pText);
                CONTROL_SetFocusedEditBox(0);
            }
        }
        else
        {
            CHATDLG_ShowGameInfo(nSelection);
        }
    }
    return 0;
}

int gnGameListLastSelection = -2; // 0x0070EBDC
