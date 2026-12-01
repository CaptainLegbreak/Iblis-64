#include "D2Multi.h"
#include "D2Unicode.h"
#include "D2MultiTypes.h"
#include "D2StormTypes.h"
#include "D2LangApi.h"
#include "D2WinApi.h"
#include "D2WinControls.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();                                    // 0x006CC260
extern "C" unsigned int __cdecl strlen(const char* szString);
const Unicode* __fastcall TEXTBOX_GetSelectedText(D2WinTextBoxStrc* pTextBox);                                 // 0x004FBB30
int __fastcall EDITBOX_SetText(D2WinEditBoxStrc* pEditBox, const Unicode* pText); // 0x004FF5A0

extern D2LaunchGameRecStrc gaNewGames[];                                                           // 0x0077BDC8
extern D2WinControlStrc* gpJoinName;                                                               // 0x00798BD4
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
        sub_004FFE10_SetTextA(gpJoinName, pGame->szName);
        CONTROL_SetFocusedEditBox(0);
    }
}

static inline int sub_004450D0_IsDoubleClick(int nSelection)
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
        if (pMsg->uMessage == 0x201 && sub_004450D0_IsDoubleClick(nSelection))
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
