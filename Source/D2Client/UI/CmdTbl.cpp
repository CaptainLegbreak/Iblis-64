#include "D2ItemTypes.h"
#include "D2StatIds.h"
#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2ClientTypes.h"
#include "D2ClientMenus.h"
#include "D2StormTypes.h"
#include "D2Unicode.h"
#include "D2ClientKeyConfig.h"
#include "D2Structs.h"
#include "D2PlayerModes.h"
#include "FogApi.h"
#include "D2CommonApi.h"
#include "D2LangApi.h"
#include "FogApi.h"
#include "StormApi.h"
#include "D2GfxApi.h"
#include "D2HellApi.h"
#include "D2ClientDecls.h"

#pragma intrinsic(memcpy)

#define NUM_HOTKEYS 114

#define NUM_HOTKEY_COMMANDS 0x39

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

struct D2HotkeyCommandStrc;

struct D2HotkeyStrc;

struct D2MsgHandlerEntryStrc;

typedef void (__cdecl* HOTKEYCOMMANDFN)();
















































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































struct D2HotkeyCommandStrc
{
    HOTKEYCOMMANDFN pfnCommand;
    HOTKEYCOMMANDFN pfnUnk0x04;
    int nModeFlag;
};


extern "C" const char gszEmptyAssertText; // 0x006CC837



extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern "C" __declspec(dllimport) int __stdcall IsBadCodePtr(FARPROC lpfn); // 0x006CC34C

extern "C" int __cdecl isalpha(int c); // 0x00686DA5

void __cdecl CMDTBL_LoadHotkeyFile(); // 0x0046AAE0

extern D2HotkeyCommandStrc gaHotkeyCommands[]; // 0x00712698

extern D2HotkeyStrc gtHotkeys_007A6F90[NUM_HOTKEYS]; // 0x007A6F90

extern HOTKEYCOMMANDFN gpfnMButtonDownCommand; // 0x007A6B10

extern HOTKEYCOMMANDFN gpfnMButtonUpCommand; // 0x007A740C

extern HOTKEYCOMMANDFN gpfnXButton1DownCommand; // 0x007A7414

extern HOTKEYCOMMANDFN gpfnXButton1UpCommand; // 0x007A6B14

extern HOTKEYCOMMANDFN gpfnXButton2DownCommand; // 0x007A7410

extern D2MsgHandlerEntryStrc gaHotkeyHandlers[4]; // 0x00712944

extern D2MsgHandlerEntryStrc gaHotkeyUpHandlers[2]; // 0x00712974

void __cdecl CMDTBL_SaveHotkeyFile(); // 0x00469780

void __cdecl CMDTBL_BindMouseHotkeys(); // 0x004694A0

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, D2_SIZE_T nSize);


void __stdcall CMDTBL_LoadKeyConfig(int bInstallDir); // 0x004698D0

D2HotkeyStrc gaHotkeysSaved[NUM_HOTKEYS]; // 0x007A6B18

#define HOTKEY_COMMAND_LIMIT 0x38


int __fastcall CMDTBL_IsValidKey(unsigned short nKey); // 0x00469AE0



extern int gnHotkeyMode; // 0x007A7418


struct Unicode;


Unicode gwszKeyText_007A741C[4]; // 0x007A741C

extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize);

const Unicode* __fastcall CMDTBL_GetKeyText(int nKey, int nArg2); // 0x00469DE0

extern "C" int __cdecl sprintf(char* szDest, const char* szFormat, ...); // 0x006823FD
extern "C" char* __cdecl strcat(char* szDst, const char* szSrc);


enum D2C_CmdTblConstants
{
    VK_MENU = 0x12,
    VK_F4 = 0x73,
};


#define BODYLOC_BELT 8
































void (__cdecl* gpfnMButtonDownCommand)(); // 0x007A6B10

void (__cdecl* gpfnMButtonUpCommand)(); // 0x007A740C

void (__cdecl* gpfnXButton1DownCommand)(); // 0x007A7414

void (__cdecl* gpfnXButton1UpCommand)(); // 0x007A6B14

void (__cdecl* gpfnXButton2DownCommand)(); // 0x007A7410

// 0x00468940
void __cdecl CMDTBL_SetUIVar2()
{
    UI_SetUIVar(2, 2, 1);
}

// 0x00468950
void __cdecl CMDTBL_SetUIVar1()
{
    UI_SetUIVar(1, 2, 1);
}

// 0x00468960
void __cdecl CMDTBL_SetUIVar22()
{
    if (GAME_GetConnectionType())
        UI_SetUIVar(0x16, 2, 1);
}

// 0x00468980
void __cdecl CMDTBL_SetUIVar24()
{
    UI_SetUIVar(0x18, 2, 0);
}

// 0x00468990
void __cdecl CMDTBL_OpenMode1()
{
    if (!GAME_IsExitPending() && !CUNIT_IsPlayerDeadOrMissing())
        QUESTLOG_ToggleQuestLog(1);
}

// 0x004689B0
void __cdecl CMDTBL_SetUIVar5()
{
    if (!GAME_IsExitPending())
        UI_SetUIVar(5, 2, 0);
}

// 0x004689D0
extern "C" void __cdecl SCMD_ShowHelpOnce()
{
    if (GAME_IsExitPending())
        return;
    if (CUNIT_IsPlayerDeadOrMissing())
        return;

    UI_SetUIVar(0x21, 2, 0);
    unsigned long dwValue;
    if (!SRegLoadValue("Diablo II", "Help Menu", 1, &dwValue) || !dwValue)
    {
        dwValue = 1;
        SRegSaveValue("Diablo II", "Help Menu", 1, dwValue);
    }
}

// 0x00468A30
void __cdecl CMDTBL_SetUIVar10()
{
    UI_SetUIVar(0xA, 2, 0);
    if (!GAME_GetUIVarState(0xA))
        AUTOMAP_ResetBaseOffset(0);
}

// 0x00468A60
void __cdecl CMDTBL_Force()
{
    AUTOMAP_ResetBaseOffset(1);
}

// 0x00468A70
void __cdecl CMDTBL_CycleSetting()
{
    AUTOMAP_SetAutomapFade((AUTOMAP_GetAutomapFade() + 1) % 4);
}

// 0x00468A90
void __cdecl CMDTBL_ToggleSetting()
{
    AUTOMAP_SaveAutomapParty(!AUTOMAP_GetAutomapParty());
}

// 0x00468AB0
void __cdecl CMDTBL_ToggleAutomapPartyNames()
{
    AUTOMAP_SaveAutomapPartyNames(!AUTOMAP_GetAutomapPartyNames());
}

// 0x00468AD0
void __cdecl CMDTBL_ToggleAutomapLeft()
{
    AUTOMAP_SaveAutomapLeft(!AUTOMAP_GetAutomapLeft());
}

// 0x00468AF0
void __cdecl CMDTBL_SetUIVar4()
{
    UI_SetUIVar(4, 2, 1);
}

// 0x00468B00
void __cdecl CMDTBL_SetUIVar3()
{
    UI_SetUIVar(3, 2, 0);
    SPELLSEL_SetSkillSelectRight(0);
}

// 0x00468B20
static inline void sub_00468B20_HandleHotkey(int nHotkey)
{
    if (GAME_IsExitPending())
        return;
    if (CUNIT_IsPlayerDeadOrMissing())
        return;
    if (nHotkey > 8 && !GAME_IsExpansion())
        return;
    D2_ASSERT(nHotkey >= 0 || nHotkey <= 15, 0xFC);
    if (GAME_GetUIVarState(3))
        SPELLSEL_AssignHotkey(nHotkey);
    else
        SPELLSEL_SelectHotkey(nHotkey);
}



// 0x00468B90
void __cdecl CMDTBL_Hotkey0()
{
    sub_00468B20_HandleHotkey(0);
}

// 0x00468BC0
void __cdecl CMDTBL_Hotkey1()
{
    sub_00468B20_HandleHotkey(1);
}

// 0x00468BF0
void __cdecl CMDTBL_Hotkey2()
{
    sub_00468B20_HandleHotkey(2);
}

// 0x00468C20
void __cdecl CMDTBL_Hotkey3()
{
    sub_00468B20_HandleHotkey(3);
}

// 0x00468C50
void __cdecl CMDTBL_Hotkey4()
{
    sub_00468B20_HandleHotkey(4);
}

// 0x00468C80
void __cdecl CMDTBL_Hotkey5()
{
    sub_00468B20_HandleHotkey(5);
}

// 0x00468CB0
void __cdecl CMDTBL_Hotkey6()
{
    sub_00468B20_HandleHotkey(6);
}

// 0x00468CE0
void __cdecl CMDTBL_Hotkey7()
{
    sub_00468B20_HandleHotkey(7);
}

// 0x00468D10
void __cdecl CMDTBL_Hotkey8()
{
    sub_00468B20_HandleHotkey(8);
}

// 0x00468D40
void __cdecl CMDTBL_Hotkey9()
{
    sub_00468B20_HandleHotkey(9);
}

// 0x00468D80
void __cdecl CMDTBL_Hotkey10()
{
    sub_00468B20_HandleHotkey(10);
}

// 0x00468DC0
void __cdecl CMDTBL_Hotkey11()
{
    sub_00468B20_HandleHotkey(11);
}

// 0x00468E00
void __cdecl CMDTBL_Hotkey12()
{
    sub_00468B20_HandleHotkey(12);
}

// 0x00468E40
void __cdecl CMDTBL_Hotkey13()
{
    sub_00468B20_HandleHotkey(13);
}

// 0x00468E80
void __cdecl CMDTBL_Hotkey14()
{
    sub_00468B20_HandleHotkey(14);
}

// 0x00468EC0
void __cdecl CMDTBL_Hotkey15()
{
    sub_00468B20_HandleHotkey(15);
}

// 0x00468F00
void __cdecl CMDTBL_ShowBelt()
{
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    if (pPlayer)
    {
        D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc(pPlayer->pInventory, BODYLOC_BELT);
        if (pItem && ITEMSIsA(pItem, ITEMTYPE_BELT))
        {
            UI_SetUIVar(0x1F, 2, 0);
        }
    }
}





// 0x00468F40
void __cdecl CMDTBL_BeltHotkey0()
{
    PANEL_BeltHotkeyFirst();
}

// 0x00468F50
void __cdecl CMDTBL_BeltHotkey1()
{
    PANEL_BeltHotkeySecond();
}

// 0x00468F60
void __cdecl CMDTBL_BeltHotkey2()
{
    PANEL_BeltHotkeyThird();
}

// 0x00468F70
void __cdecl CMDTBL_BeltHotkey3()
{
    PANEL_BeltHotkeyFourth();
}

// 0x00468F80
void __cdecl CMDTBL_Phrase19()
{
    MSG_SendWord(0x3F, 0x19);
}

// 0x00468F90
void __cdecl CMDTBL_Phrase1A()
{
    MSG_SendWord(0x3F, 0x1A);
}

// 0x00468FA0
void __cdecl CMDTBL_Phrase1B()
{
    MSG_SendWord(0x3F, 0x1B);
}

// 0x00468FB0
void __cdecl CMDTBL_Phrase1C()
{
    MSG_SendWord(0x3F, 0x1C);
}

// 0x00468FC0
void __cdecl CMDTBL_Phrase1D()
{
    MSG_SendWord(0x3F, 0x1D);
}

// 0x00468FD0
void __cdecl CMDTBL_Phrase1E()
{
    MSG_SendWord(0x3F, 0x1E);
}

// 0x00468FE0
void __cdecl CMDTBL_Phrase1F()
{
    MSG_SendWord(0x3F, 0x1F);
}

// 0x00468FF0
void __cdecl CMDTBL_Phrase20()
{
    MSG_SendWord(0x3F, 0x20);
}

// 0x00469000
void __cdecl CMDTBL_HotkeyRunOn()
{
    GAME_SetRunKeyHeld(1);
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    if (!pPlayer)
        return;
    if (GAME_IsExitPending())
        return;
    if (CUNIT_IsPlayerDeadOrMissing())
        return;
    if (pPlayer->dwUnitType != UNIT_PLAYER)
        return;
    if (pPlayer->dwAnimMode != PLRMODE_WALK)
        return;
    if (!STATLIST_UnitGetStatValue(pPlayer, STAT_STAMINA, 0))
        return;
    UNITMODE_SetUnitMode(pPlayer, 3);
    MSG_SendHeaderOnly(0x53);
}

// 0x00469060
void __cdecl CMDTBL_ToggleAlwaysRun()
{
    GAME_SetAlwaysRun(!GAME_GetAlwaysRun());
}

// 0x00469080
void __cdecl CMDTBL_HotkeySetValue()
{
    GAME_SetStandStillHeld(1);
}

// 0x00469090
void __cdecl CMDTBL_HotkeyUiVarOff()
{
    UI_SetUIVar(0xD, 0, 0);
}

// 0x004690A0
void __cdecl CMDTBL_HotkeyClearScreen()
{
    GAME_CloseAllPanels();
}

// 0x004690B0
void __cdecl CMDTBL_HotkeyEscape()
{
    if (NPCMENU_IsAnyDialogOpen())
        return;
    if (TEXT_IsTextBoxOpen())
        return;
    if (GAME_GetUIVarState(9))
    {
        ESCMENU_CloseMenus(1);
        return;
    }
    if (UI_CloseUIVars(0, 1))
        return;
    WARDENCLIENT_ToggleEscMenuUIState(1, 0);
}

// 0x00469100
void __cdecl CMDTBL_HotkeyPrevSkill()
{
    if (GAME_IsExitPending())
        return;
    if (CUNIT_IsPlayerDeadOrMissing())
        return;
    SPELLSEL_CycleHotkey(-1);
}

// 0x00469120
void __cdecl CMDTBL_HotkeyNextSkill()
{
    if (GAME_IsExitPending())
        return;
    if (CUNIT_IsPlayerDeadOrMissing())
        return;
    SPELLSEL_CycleHotkey(1);
}

// 0x00469140
void __cdecl CMDTBL_HotkeyResetSounds()
{
    if (GAME_GetUIVarState(0xC))
        return;
    if (GAME_GetUIVarState(0x17))
        return;
    if (GAME_GetUIVarState(0x19))
        return;
    INV_ResetEquipSounds();
}

// 0x00469170
void __cdecl CMDTBL_HotkeyPetUi()
{
    if (!GAME_IsExpansion())
        return;
    if (ROSTERPETS_FindPetIdByOwner(CUNIT_GetPlayerUnit(), 7, 0) == -1)
        return;
    if (!FOG_IsExpansion())
        return;
    UI_SetUIVar(0x24, 2, 1);
}

// 0x004691B0
void __cdecl CMDTBL_HotkeyClearMessages()
{
    TEXT_ClearListFlags();
}

// 0x004691C0
void __cdecl CMDTBL_HotkeyRunOff()
{
    GAME_SetRunKeyHeld(0);
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    if (!pPlayer)
        return;
    if (GAME_GetAlwaysRun())
        return;
    if (pPlayer->dwUnitType != UNIT_PLAYER)
        return;
    if (pPlayer->dwAnimMode != PLRMODE_RUN)
        return;
    UNITMODE_SetUnitMode(pPlayer, 2);
    MSG_SendHeaderOnly(0x54);
}

// 0x00469200
void __cdecl CMDTBL_HotkeyStandStillRelease()
{
    GAME_SetStandStillHeld(0);
}

HOTKEYCOMMANDFN gpfnXButton2UpCommand; // 0x007A6F8C

int gnHotkeyMode; // 0x007A7418

int gbHotkeyUpHandlersSet; // 0x007A7424

int gbHotkeyHandlersRegistered; // 0x007A7428

// 0x00469210
void __cdecl CMDTBL_HotkeyUiVarOn()
{
    UI_SetUIVar(0xD, 1, 0);
    SELECT_ClearSelection();
}

// 0x00469230
void __cdecl CMDTBL_RunMButtonDown()
{
    if (gpfnMButtonDownCommand)
    {
        D2_ASSERT(!IsBadCodePtr((FARPROC)gpfnMButtonDownCommand), 0x339);
        gpfnMButtonDownCommand();
    }
}

// 0x00469270
void __cdecl CMDTBL_RunMButtonUp()
{
    if (gpfnMButtonUpCommand)
    {
        D2_ASSERT(!IsBadCodePtr((FARPROC)gpfnMButtonUpCommand), 0x345);
        gpfnMButtonUpCommand();
    }
}

// 0x004692B0
void __cdecl CMDTBL_RunXButton1Down()
{
    if (gpfnXButton1DownCommand)
    {
        D2_ASSERT(!IsBadCodePtr((FARPROC)gpfnXButton1DownCommand), 0x350);
        gpfnXButton1DownCommand();
    }
}

// 0x004692F0
void __cdecl CMDTBL_RunXButton1Up()
{
    if (gpfnXButton1UpCommand)
    {
        D2_ASSERT(!IsBadCodePtr((FARPROC)gpfnXButton1UpCommand), 0x35D);
        gpfnXButton1UpCommand();
    }
}

// 0x00469330
void __cdecl CMDTBL_RunXButton2Down()
{
    if (gpfnXButton2DownCommand)
    {
        D2_ASSERT(!IsBadCodePtr((FARPROC)gpfnXButton2DownCommand), 0x369);
        gpfnXButton2DownCommand();
    }
}

// 0x00469370
void __cdecl CMDTBL_CallBoundCommand()
{
    if (gpfnXButton2UpCommand)
    {
        D2_ASSERT(!IsBadCodePtr((FARPROC)gpfnXButton2UpCommand), 0x375);
        gpfnXButton2UpCommand();
    }
}

static inline int HOTKEY_CheckWheelKey(int nCommand, int nKey)
{
    switch (nKey)
    {
    case KEY_WHEEL_UP:
    case KEY_WHEEL_DOWN:
        if (gaHotkeyCommands[nCommand].pfnUnk0x04)
        {
            return 0;
        }
        break;
    }
    return 1;
}

typedef int (__stdcall* D2FarProcFn)();


// 0x004693B0
void __fastcall CUNIT_DispatchMouseWheel(int nSteps)
{
    if (nSteps > 0)
    {
        if (gpfnWheelUp)
        {
            D2_ASSERT(!IsBadCodePtr((D2FarProcFn)gpfnWheelUp), 0x383);
            gpfnWheelUp();
        }
    }
    else if (nSteps < 0)
    {
        if (gpfnWheelDown)
        {
            D2_ASSERT(!IsBadCodePtr((D2FarProcFn)gpfnWheelDown), 0x38B);
            gpfnWheelDown();
        }
    }
}

struct D2SortEntryStrc;


struct D2SortEntryStrc
{
    int nKey;
    unsigned char unk0x04[2];
    unsigned char nFlag[4];
};


extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey); // 0x006CC45C



// 0x00469420
static int CMDTBL_CheckWheelKey(int nId, unsigned short nKey, unsigned short* pKey)
{
    switch (nKey)
    {
    case KEY_WHEEL_UP:
    case KEY_WHEEL_DOWN:
        if (gaHotkeyCommands[nId].pfnUnk0x04)
        {
            if (pKey)
            {
                *pKey = 0xF8A;
            }
            return 0;
        }
        break;
    }
    return 1;
}

// 0x00469450
int __cdecl SCMD_CompareSortEntries(const void* pA, const void* pB)
{
    const D2SortEntryStrc* pLeft = (const D2SortEntryStrc*)pA;
    const D2SortEntryStrc* pRight = (const D2SortEntryStrc*)pB;
    if (pLeft->nKey < pRight->nKey)
    {
        return -1;
    }
    if (pLeft->nKey > pRight->nKey)
    {
        return 1;
    }
    if (*(const int*)pLeft->nFlag)
    {
        return *(const int*)pRight->nFlag ? 0 : -1;
    }
    return *(const int*)pRight->nFlag ? 1 : 0;
}

// 0x004694A0
void __cdecl CMDTBL_BindMouseHotkeys()
{
    gpfnWheelUp = 0;
    gpfnWheelDown = 0;
    gpfnMButtonDownCommand = 0;
    gpfnMButtonUpCommand = 0;
    gpfnXButton1DownCommand = 0;
    gpfnXButton1UpCommand = 0;
    gpfnXButton2DownCommand = 0;
    gpfnXButton2UpCommand = 0;
    for (int i = 0; i < NUM_HOTKEYS; ++i)
    {
        if (gtHotkeys_007A6F90[i].nKey > 0xDF && gtHotkeys_007A6F90[i].nCommand < NUM_HOTKEY_COMMANDS)
        {
            switch (gtHotkeys_007A6F90[i].nKey)
            {
            case 0x100:
                if (HOTKEY_CheckWheelKey(gtHotkeys_007A6F90[i].nCommand, gtHotkeys_007A6F90[i].nKey))
                {
                    gpfnMButtonDownCommand = gaHotkeyCommands[gtHotkeys_007A6F90[i].nCommand].pfnCommand;
                    gpfnMButtonUpCommand = gaHotkeyCommands[gtHotkeys_007A6F90[i].nCommand].pfnUnk0x04;
                    break;
                }
                gtHotkeys_007A6F90[i].nKey = 0xFFFF;
                break;
            case 0x101:
                if (HOTKEY_CheckWheelKey(gtHotkeys_007A6F90[i].nCommand, gtHotkeys_007A6F90[i].nKey))
                {
                    gpfnXButton1DownCommand = gaHotkeyCommands[gtHotkeys_007A6F90[i].nCommand].pfnCommand;
                    gpfnXButton1UpCommand = gaHotkeyCommands[gtHotkeys_007A6F90[i].nCommand].pfnUnk0x04;
                    break;
                }
                gtHotkeys_007A6F90[i].nKey = 0xFFFF;
                break;
            case 0x102:
                if (HOTKEY_CheckWheelKey(gtHotkeys_007A6F90[i].nCommand, gtHotkeys_007A6F90[i].nKey))
                {
                    gpfnXButton2DownCommand = gaHotkeyCommands[gtHotkeys_007A6F90[i].nCommand].pfnCommand;
                    gpfnXButton2UpCommand = gaHotkeyCommands[gtHotkeys_007A6F90[i].nCommand].pfnUnk0x04;
                    break;
                }
                gtHotkeys_007A6F90[i].nKey = 0xFFFF;
                break;
            case KEY_WHEEL_UP:
                if (HOTKEY_CheckWheelKey(gtHotkeys_007A6F90[i].nCommand, gtHotkeys_007A6F90[i].nKey))
                {
                    gpfnWheelUp = gaHotkeyCommands[gtHotkeys_007A6F90[i].nCommand].pfnCommand;
                    break;
                }
                gtHotkeys_007A6F90[i].nKey = 0xFFFF;
                break;
            case KEY_WHEEL_DOWN:
                if (HOTKEY_CheckWheelKey(gtHotkeys_007A6F90[i].nCommand, gtHotkeys_007A6F90[i].nKey))
                {
                    gpfnWheelDown = gaHotkeyCommands[gtHotkeys_007A6F90[i].nCommand].pfnCommand;
                    break;
                }
                gtHotkeys_007A6F90[i].nKey = 0xFFFF;
                break;
            }
        }
    }
}


struct D2HotkeyFileStrc
{
    unsigned short nVersion;
    D2HotkeyStrc aKeys[114];
};

struct D2KeyConfigHeaderStrc
{
    unsigned short f_0;
    unsigned short nVersion;
    unsigned short nSize;
};

#define HOTKEY_FILE_VERSION 0x25

#define HOTKEY_NUM_COMMANDS 0x39

#define INVALID_HANDLE_VALUE ((void*)-1)

#define GENERIC_READ 0x80000000

#define OPEN_EXISTING 3

#define FILE_ATTRIBUTE_NORMAL 0x80




// 0x00469650
static void* CMDTBL_OpenKeyFile(unsigned long dwDesiredAccess, unsigned long dwCreationDisposition)
{
    char szSavePath[0x104] = { 0 };
    char szFileName[0x104] = { 0 };
    char szDir[0x104] = { 0 };
    FOG_GetSavePath(szSavePath, sizeof(szSavePath));
    if (gszRealm[0])
    {
        SStrPrintf(szDir, sizeof(szDir), "%s%s\\", szSavePath, gszRealm);
        FOG_CreatePathHierarchy(szDir);
        SStrPrintf(szFileName, sizeof(szFileName), "%s%s.key", szDir, gszClientCharName);
        void* hFile = FOG_CreateFileA(szFileName, dwDesiredAccess, 0, 0, dwCreationDisposition, FILE_ATTRIBUTE_NORMAL, 0);
        if (hFile != INVALID_HANDLE_VALUE)
        {
            return hFile;
        }
    }

    SStrPrintf(szFileName, sizeof(szFileName), "%s%s.key", szSavePath, gszClientCharName);
    return FOG_CreateFileA(szFileName, dwDesiredAccess, 0, 0, dwCreationDisposition, FILE_ATTRIBUTE_NORMAL, 0);
}

// 0x00469780
void __cdecl CMDTBL_SaveHotkeyFile()
{
    void* hFile = CMDTBL_OpenKeyFile(GENERIC_WRITE, CREATE_ALWAYS);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        return;
    }

    D2HotkeyFileStrc tFile = { 0 };
    unsigned long nWritten = 0;
    tFile.nVersion = HOTKEY_FILE_VERSION;
    for (int i = 0; i < NUM_HOTKEYS; ++i)
    {
        tFile.aKeys[i].nKey = HOTKEY_UNBOUND;
    }
    memcpy(tFile.aKeys, gtHotkeys_007A6F90, sizeof(tFile.aKeys));
    FOG_WriteFile(hFile, &tFile, sizeof(tFile), &nWritten, 0);
    FOG_CloseFile(hFile);

    char szPath[0x104];
    FOG_GetInstallPath(szPath, 0xDC);
    strcat(szPath, "default.key");
    hFile = FOG_CreateFileA(szPath, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        return;
    }

    D2KeyConfigHeaderStrc tHeader;
    tHeader.f_0 = 0x5357;
    tHeader.nVersion = HOTKEY_FILE_VERSION;
    tHeader.nSize = 0x47A;
    FOG_WriteFile(hFile, &tHeader, sizeof(tHeader), &nWritten, 0);
    FOG_WriteFile(hFile, gtHotkeys_007A6F90, sizeof(gtHotkeys_007A6F90), &nWritten, 0);
    FOG_CloseFile(hFile);
}

// 0x004698D0
void __stdcall CMDTBL_LoadKeyConfig(int bInstallDir)
{
    char szLang[4];
    char szPath[0x104];
    D2KeyConfigFileStrc tFile;
    STRTABLE_GetLanguageInfoField(szLang, 0);
    void* pData;
    int bLoaded = 0;
    if (bInstallDir)
    {
        FOG_GetInstallPath(szPath, 0xDC);
        strcat(szPath, "default.key");
        void* hFile = FOG_CreateFileA(szPath, 0x80000000, 0, 0, 3, 0x80, 0);
        if (hFile != (void*)-1)
        {
            unsigned long nRead;
            FOG_ReadFile(hFile, &tFile, sizeof(tFile), &nRead, 0);
            FOG_CloseFile(hFile);
            if (nRead == sizeof(tFile))
            {
                pData = FOG_AllocPool(0, sizeof(tFile), ".\\UI\\CmdTbl.cpp", 0x50F, 0);
                memcpy(pData, &tFile, sizeof(tFile));
                bLoaded = 1;
            }
        }
    }
    if (!bLoaded)
    {
        sprintf(szPath, "%s\\CMD\\%s\\default.key", gszDataLocal, szLang);
        pData = ARCHIVE_AllocateBufferAndReadFile(D2Win_GetArchive(), szPath, 0, ".\\UI\\CmdTbl.cpp", 0x51E);
    }
    if (!pData)
        return;
    D2KeyConfigFileStrc* pFile = (D2KeyConfigFileStrc*)pData;
    if (pFile->wTag == 0x5357 && pFile->wVersion == 0x25 && pFile->wSize == sizeof(D2KeyConfigFileStrc))
    {
        memcpy(gaKeyTable, pFile->aBody, sizeof(gaKeyTable));
        FOG_Free(pData, ".\\UI\\CmdTbl.cpp", 0x52C, 0);
        return;
    }
    FOG_Free(pData, ".\\UI\\CmdTbl.cpp", 0x531, 0);
}

// 0x00469A50
static inline void CMDTBL_LoadKeyConfigInline(int bInstallDir)
{
    CMDTBL_LoadKeyConfig(bInstallDir);
}

// 0x00469A60
void __fastcall CMDTBL_ResetKeyConfig(int bInstallDir)
{
    CMDTBL_LoadKeyConfig(bInstallDir);
    for (int i = 0; i < NUM_HOTKEYS; ++i)
    {
        gtHotkeys_007A6F90[i].nKey = HOTKEY_UNBOUND;
    }
    memcpy(gtHotkeys_007A6F90, gaKeyTable, sizeof(gtHotkeys_007A6F90));
    CMDTBL_BindMouseHotkeys();
}

// 0x00469AE0
int __fastcall CMDTBL_IsValidKey(unsigned short nKey)
{
    switch (nKey)
    {
    case 0x08: case 0x09: case 0x0C: case 0x0D: case 0x10: case 0x11:
    case 0x12: case 0x13: case 0x14: case 0x20: case 0x21: case 0x22:
    case 0x23: case 0x24: case 0x2A: case 0x2C: case 0x2D: case 0x2E:
    case 0x2F: case 0x60: case 0x61: case 0x62: case 0x63: case 0x64:
    case 0x65: case 0x66: case 0x67: case 0x68: case 0x69: case 0x6A:
    case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: case 0x70:
    case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76:
    case 0x77: case 0x78: case 0x79: case 0x7A: case 0x7B: case 0x7C:
    case 0x7D: case 0x7E: case 0x7F: case 0x80: case 0x81: case 0x82:
    case 0x83: case 0x84: case 0x85: case 0x86: case 0x87: case 0x91:
    case 0xBA: case 0xBB: case 0xBC: case 0xBD: case 0xBE: case 0xBF:
    case 0xC0: case 0xDB: case 0xDC: case 0xDD: case 0xDE: case 0x100:
    case 0x101: case 0x102: case 0x103: case 0x104:
        return 1;
    case 0x01: case 0x02: case 0x03: case 0x04: case 0x15: case 0x17:
    case 0x18: case 0x19: case 0x1B: case 0x1C: case 0x1D: case 0x1E:
    case 0x1F: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29:
    case 0x2B: case 0x5B: case 0x5C: case 0x5D: case 0x90:
        return 0;
    }
    if (isalpha(nKey) || isdigit(nKey))
    {
        return 1;
    }
    return 0;
}

// 0x00469C20
int __fastcall CMDTBL_QueryKey(int nId, int nMode, int nCommand, unsigned short* pKey)
{
    const unsigned short nKey = (unsigned short)nCommand;
    if (pKey)
    {
        *pKey = 0;
    }
    if (nId > HOTKEY_COMMAND_LIMIT || nId == HOTKEY_COMMAND_LIMIT)
    {
        return 0;
    }

    int bError = 1;
    if (CMDTBL_IsValidKey(nKey))
    {
        if (!CMDTBL_CheckWheelKey(nId, nKey, pKey))
        {
            return 0;
        }
        bError = nKey == 0x2C && gaHotkeyCommands[nId].pfnCommand;
    }
    if (bError)
    {
        if (pKey)
        {
            *pKey = 0xF8B;
        }
        return 0;
    }

    int nFree = NUM_HOTKEYS;
    for (int i = 0; i < NUM_HOTKEYS; ++i)
    {
        if (gtHotkeys_007A6F90[i].nKey == nKey)
        {
            gtHotkeys_007A6F90[i].nKey = 0xFFFF;
            nFree = i;
            break;
        }
    }
    for (int i = 0; i < NUM_HOTKEYS; ++i)
    {
        if (gtHotkeys_007A6F90[i].nCommand == nId && gtHotkeys_007A6F90[i].nMode == nMode)
        {
            gtHotkeys_007A6F90[i].nKey = nKey;
            return 1;
        }
    }
    if (nFree != NUM_HOTKEYS)
    {
        gtHotkeys_007A6F90[nFree].nKey = nKey;
    }
    return 0;
}

// 0x00469D20
void __cdecl CMDTBL_SaveHotkeys()
{
    memcpy(gaHotkeysSaved, gtHotkeys_007A6F90, sizeof(gtHotkeys_007A6F90));
    CMDTBL_BindMouseHotkeys();
}

// 0x00469D70
void __fastcall CUNIT_ClearHotkeyBinding(int nId, int nB)
{
    for (int i = 0; i < NUM_HOTKEYS; ++i)
    {
        if (nId == gtHotkeys_007A6F90[i].nCommand && nB == gtHotkeys_007A6F90[i].nMode)
        {
            gtHotkeys_007A6F90[i].nKey = 0xFFFF;
        }
    }
}

// 0x00469D90
int __fastcall CUNIT_HasHotkeyBinding(int nA, int nB)
{
    return CUNIT_GetHotkeyBinding(nA, nB) != 0xFFFF;
}

// 0x0046A840
void __stdcall SCMD_HandleHotkeyMessage(SMSGHANDLER_PARAMS* pMsg)
{
    if (pMsg->lParam & 0x40000000)
    {
        return;
    }

    for (int i = 0; i < NUM_HOTKEYS; ++i)
    {
        if (gtHotkeys_007A6F90[i].nKey == pMsg->wParam && gtHotkeys_007A6F90[i].nCommand != 0xFFFF
            && gtHotkeys_007A6F90[i].nCommand < NUM_HOTKEY_COMMANDS && gtHotkeys_007A6F90[i].nCommand <= 0xDF
            && gaHotkeyCommands[gtHotkeys_007A6F90[i].nCommand].pfnCommand)
        {
            if (gtHotkeys_007A6F90[i].nKey == VK_F4 && (GetKeyState(VK_MENU) & 0x8000))
            {
                return;
            }

            if (gnHotkeyMode == 2 && !gaHotkeyCommands[gtHotkeys_007A6F90[i].nCommand].nModeFlag)
            {
                return;
            }

            D2_ASSERT(!IsBadCodePtr((FARPROC)gaHotkeyCommands[gtHotkeys_007A6F90[i].nCommand].pfnCommand), 2038);
            gaHotkeyCommands[gtHotkeys_007A6F90[i].nCommand].pfnCommand();
            pMsg->bReturn = 1;
            pMsg->lResult = 0;
            SMsgBreakHandlerChain(pMsg);
            return;
        }
    }
}

// 0x0046AA20
void __fastcall CMDTBL_SetHotkeyHandlers(int bEnable, int bFlag)
{
    gnHotkeyMode = bEnable;
    if (bEnable)
    {
        if (gbHotkeyHandlersRegistered == 0)
        {
            gbHotkeyHandlersRegistered = 1;
            if (bFlag && gbHotkeyUpHandlersSet != 0)
            {
                AUTOMAP_UnregisterHandlerTable(WINDOW_GetWindow(), gaHotkeyUpHandlers, 2);
                gbHotkeyUpHandlersSet = 0;
            }
            SCMD_RegisterMsgHandlers(WINDOW_GetWindow(), gaHotkeyHandlers, 4);
        }
    }
    else
    {
        if (gbHotkeyHandlersRegistered == 1)
        {
            gbHotkeyHandlersRegistered = 0;
            AUTOMAP_UnregisterHandlerTable(WINDOW_GetWindow(), gaHotkeyHandlers, 4);
            if (bFlag && gbHotkeyUpHandlersSet == 0)
            {
                SCMD_RegisterMsgHandlers(WINDOW_GetWindow(), gaHotkeyUpHandlers, 2);
                gbHotkeyUpHandlersSet = 1;
            }
        }
    }
}

// 0x0046AAE0
void __cdecl CMDTBL_LoadHotkeyFile()
{
    void* hFile = CMDTBL_OpenKeyFile(GENERIC_READ, OPEN_EXISTING);
    if (hFile != INVALID_HANDLE_VALUE)
    {
        D2HotkeyFileStrc tFile = { 0 };
        unsigned long nRead = 0;
        FOG_ReadFile(hFile, &tFile, sizeof(tFile), &nRead, 0);
        FOG_CloseFile(hFile);
        if (nRead != sizeof(tFile) || tFile.nVersion != HOTKEY_FILE_VERSION)
        {
            goto LOAD_DEFAULT;
        }

        for (int nCommand = 0; nCommand < HOTKEY_NUM_COMMANDS; ++nCommand)
        {
            int bFound = 0;
            for (int i = 0; i < NUM_HOTKEYS && !bFound; ++i)
            {
                if (tFile.aKeys[i].nCommand == nCommand)
                {
                    bFound = 1;
                }
            }

            if (!bFound)
            {
                goto LOAD_DEFAULT;
            }
        }

        for (int i = 0; i < NUM_HOTKEYS; ++i)
        {
            for (int j = 0; j < NUM_HOTKEYS; ++j)
            {
                if (tFile.aKeys[i].nKey != HOTKEY_UNBOUND && i != j && tFile.aKeys[i].nKey == tFile.aKeys[j].nKey)
                {
                    goto LOAD_DEFAULT;
                }
            }
        }

        for (int i = 0; i < NUM_HOTKEYS; ++i)
        {
            gtHotkeys_007A6F90[i].nKey = HOTKEY_UNBOUND;
        }
        memcpy(gtHotkeys_007A6F90, tFile.aKeys, sizeof(gtHotkeys_007A6F90));
        CMDTBL_BindMouseHotkeys();
        return;
    }

LOAD_DEFAULT:
    CMDTBL_LoadKeyConfigInline(1);
    for (int i = 0; i < NUM_HOTKEYS; ++i)
    {
        gtHotkeys_007A6F90[i].nKey = HOTKEY_UNBOUND;
    }
    memcpy(gtHotkeys_007A6F90, gaKeyTable, sizeof(gtHotkeys_007A6F90));
    CMDTBL_BindMouseHotkeys();
    CMDTBL_SaveHotkeyFile();
}

// 0x0046AC70
void __cdecl CMDTBL_EnableHotkeyHandlers()
{
    CMDTBL_LoadHotkeyFile();
    gnHotkeyMode = 1;
    if (gbHotkeyHandlersRegistered == 0)
    {
        gbHotkeyHandlersRegistered = 1;
        SCMD_RegisterMsgHandlers(WINDOW_GetWindow(), gaHotkeyHandlers, 4);
    }
}

// 0x00469AA0
inline unsigned short __fastcall CUNIT_GetHotkeyBinding(int nA, int nB)
{
    for (int i = 0; i < NUM_HOTKEYS; ++i)
    {
        if (gtHotkeys_007A6F90[i].nCommand == nA && gtHotkeys_007A6F90[i].nMode == nB)
        {
            return gtHotkeys_007A6F90[i].nKey;
        }
    }

    return 0xFFFF;
}

// 0x0046ACB0
void __cdecl CMDTBL_DisableHotkeyHandlers()
{
    gnHotkeyMode = 0;
    if (gbHotkeyHandlersRegistered == 1)
    {
        gbHotkeyHandlersRegistered = 0;
        AUTOMAP_UnregisterHandlerTable(WINDOW_GetWindow(), gaHotkeyHandlers, 4);
    }
}

static inline unsigned short FindHotkeyKey_Inline(int nId, int nMode)
{
    for (int i = 0; i < NUM_HOTKEYS; ++i)
    {
        if (gtHotkeys_007A6F90[i].nCommand == nId && gtHotkeys_007A6F90[i].nMode == nMode)
        {
            return gtHotkeys_007A6F90[i].nKey;
        }
    }
    return 0xFFFF;
}

// 0x00469D40
void __cdecl CMDTBL_SaveAndBindHotkeys()
{
    CMDTBL_SaveHotkeyFile();
    CMDTBL_BindMouseHotkeys();
}

D2HotkeyStrc gtHotkeys_007A6F90[NUM_HOTKEYS]; // 0x007A6F90

// 0x00469D50
void __cdecl CMDTBL_RestoreHotkeys()
{
    memcpy(gtHotkeys_007A6F90, gaHotkeysSaved, sizeof(gtHotkeys_007A6F90));
    CMDTBL_BindMouseHotkeys();
}

// 0x00469DE0
const Unicode* __fastcall CMDTBL_GetKeyText(int nA, int nB)
{
    const unsigned short nKey = CUNIT_GetHotkeyBinding(nA, nB);
    if (nKey == 0xFFFF)
    {
        return D2LANG_GetStringFromTblIndex(0xEB2);
    }

    if (nKey > 0xDF)
    {
        switch (nKey)
        {
        case 0x103:
            return D2LANG_GetStringFromTblIndex(0xEB9);

        case 0x104:
            return D2LANG_GetStringFromTblIndex(0xEBA);

        case 0x100:
            return D2LANG_GetStringFromTblIndex(0xEB6);

        case 0x101:
            return D2LANG_GetStringFromTblIndex(0xEB7);

        case 0x102:
            return D2LANG_GetStringFromTblIndex(0xEB8);
        }
    }
    else
    {
        switch (nKey)
        {
        case 0x1:
            return D2LANG_GetStringFromTblIndex(0xEB3);

        case 0x2:
            return D2LANG_GetStringFromTblIndex(0xEB4);

        case 0x3:
            return D2LANG_GetStringFromTblIndex(0xEB5);

        case 0x4:
            return D2LANG_GetStringFromTblIndex(0xEB6);

        case 0x15:
            return D2LANG_GetStringFromTblIndex(0xEBB);

        case 0x17:
            return D2LANG_GetStringFromTblIndex(0xEBC);

        case 0x18:
            return D2LANG_GetStringFromTblIndex(0xEBD);

        case 0x19:
            return D2LANG_GetStringFromTblIndex(0xEBE);

        case 0x1B:
            return D2LANG_GetStringFromTblIndex(0xEBF);

        case 0x1C:
            return D2LANG_GetStringFromTblIndex(0xEC0);

        case 0x1D:
            return D2LANG_GetStringFromTblIndex(0xEC1);

        case 0x1E:
            return D2LANG_GetStringFromTblIndex(0xEC2);

        case 0x1F:
            return D2LANG_GetStringFromTblIndex(0xEC3);

        case 0x25:
            return D2LANG_GetStringFromTblIndex(0xEC4);

        case 0x26:
            return D2LANG_GetStringFromTblIndex(0xEC5);

        case 0x27:
            return D2LANG_GetStringFromTblIndex(0xEC6);

        case 0x28:
            return D2LANG_GetStringFromTblIndex(0xEC7);

        case 0x29:
            return D2LANG_GetStringFromTblIndex(0xEC8);

        case 0x2B:
            return D2LANG_GetStringFromTblIndex(0xEC9);

        case 0x5B:
            return D2LANG_GetStringFromTblIndex(0xECA);

        case 0x5C:
            return D2LANG_GetStringFromTblIndex(0xECB);

        case 0x5D:
            return D2LANG_GetStringFromTblIndex(0xECC);

        case 0x90:
            return D2LANG_GetStringFromTblIndex(0xECD);

        case 0x8:
            return D2LANG_GetStringFromTblIndex(0xECE);

        case 0x9:
            return D2LANG_GetStringFromTblIndex(0xECF);

        case 0xC:
            return D2LANG_GetStringFromTblIndex(0xED0);

        case 0xD:
            return D2LANG_GetStringFromTblIndex(0xED1);

        case 0x10:
            return D2LANG_GetStringFromTblIndex(0xED2);

        case 0x11:
            return D2LANG_GetStringFromTblIndex(0xED3);

        case 0x12:
            return D2LANG_GetStringFromTblIndex(0xED4);

        case 0x13:
            return D2LANG_GetStringFromTblIndex(0xED5);

        case 0x14:
            return D2LANG_GetStringFromTblIndex(0xED6);

        case 0x20:
            return D2LANG_GetStringFromTblIndex(0xED7);

        case 0x21:
            return D2LANG_GetStringFromTblIndex(0xED8);

        case 0x22:
            return D2LANG_GetStringFromTblIndex(0xED9);

        case 0x23:
            return D2LANG_GetStringFromTblIndex(0xEDA);

        case 0x24:
            return D2LANG_GetStringFromTblIndex(0xEDB);

        case 0x2A:
            return D2LANG_GetStringFromTblIndex(0xEDC);

        case 0x2C:
            return D2LANG_GetStringFromTblIndex(0xEDD);

        case 0x2D:
            return D2LANG_GetStringFromTblIndex(0xEDE);

        case 0x2E:
            return D2LANG_GetStringFromTblIndex(0xEDF);

        case 0x2F:
            return D2LANG_GetStringFromTblIndex(0xEE0);

        case 0x60:
            return D2LANG_GetStringFromTblIndex(0xEE1);

        case 0x61:
            return D2LANG_GetStringFromTblIndex(0xEE2);

        case 0x62:
            return D2LANG_GetStringFromTblIndex(0xEE3);

        case 0x63:
            return D2LANG_GetStringFromTblIndex(0xEE4);

        case 0x64:
            return D2LANG_GetStringFromTblIndex(0xEE5);

        case 0x65:
            return D2LANG_GetStringFromTblIndex(0xEE6);

        case 0x66:
            return D2LANG_GetStringFromTblIndex(0xEE7);

        case 0x67:
            return D2LANG_GetStringFromTblIndex(0xEE8);

        case 0x68:
            return D2LANG_GetStringFromTblIndex(0xEE9);

        case 0x69:
            return D2LANG_GetStringFromTblIndex(0xEEA);

        case 0x6A:
            return D2LANG_GetStringFromTblIndex(0xEEB);

        case 0x6B:
            return D2LANG_GetStringFromTblIndex(0xEEC);

        case 0x6C:
            return D2LANG_GetStringFromTblIndex(0xEED);

        case 0x6D:
            return D2LANG_GetStringFromTblIndex(0xEEE);

        case 0x6E:
            return D2LANG_GetStringFromTblIndex(0xEEF);

        case 0x6F:
            return D2LANG_GetStringFromTblIndex(0xEF0);

        case 0x70:
            return D2LANG_GetStringFromTblIndex(0xEF1);

        case 0x71:
            return D2LANG_GetStringFromTblIndex(0xEF2);

        case 0x72:
            return D2LANG_GetStringFromTblIndex(0xEF3);

        case 0x73:
            return D2LANG_GetStringFromTblIndex(0xEF4);

        case 0x74:
            return D2LANG_GetStringFromTblIndex(0xEF5);

        case 0x75:
            return D2LANG_GetStringFromTblIndex(0xEF6);

        case 0x76:
            return D2LANG_GetStringFromTblIndex(0xEF7);

        case 0x77:
            return D2LANG_GetStringFromTblIndex(0xEF8);

        case 0x78:
            return D2LANG_GetStringFromTblIndex(0xEF9);

        case 0x79:
            return D2LANG_GetStringFromTblIndex(0xEFA);

        case 0x7A:
            return D2LANG_GetStringFromTblIndex(0xEFB);

        case 0x7B:
            return D2LANG_GetStringFromTblIndex(0xEFC);

        case 0x7C:
            return D2LANG_GetStringFromTblIndex(0xEFD);

        case 0x7D:
            return D2LANG_GetStringFromTblIndex(0xEFE);

        case 0x7E:
            return D2LANG_GetStringFromTblIndex(0xEFF);

        case 0x7F:
            return D2LANG_GetStringFromTblIndex(0xF00);

        case 0x80:
            return D2LANG_GetStringFromTblIndex(0xF01);

        case 0x81:
            return D2LANG_GetStringFromTblIndex(0xF02);

        case 0x82:
            return D2LANG_GetStringFromTblIndex(0xF03);

        case 0x83:
            return D2LANG_GetStringFromTblIndex(0xF04);

        case 0x84:
            return D2LANG_GetStringFromTblIndex(0xF05);

        case 0x85:
            return D2LANG_GetStringFromTblIndex(0xF06);

        case 0x86:
            return D2LANG_GetStringFromTblIndex(0xF07);

        case 0x87:
            return D2LANG_GetStringFromTblIndex(0xF08);

        case 0x91:
            return D2LANG_GetStringFromTblIndex(0xF09);

        case 0xBA:
            return D2LANG_GetStringFromTblIndex(0xF0A);

        case 0xBB:
            return D2LANG_GetStringFromTblIndex(0xF0B);

        case 0xBC:
            return D2LANG_GetStringFromTblIndex(0xF0C);

        case 0xBD:
            return D2LANG_GetStringFromTblIndex(0xF0D);

        case 0xBE:
            return D2LANG_GetStringFromTblIndex(0xF0E);

        case 0xBF:
            return D2LANG_GetStringFromTblIndex(0xF0F);

        case 0xC0:
            return D2LANG_GetStringFromTblIndex(0xF10);

        case 0xDB:
            return D2LANG_GetStringFromTblIndex(0xF11);

        case 0xDC:
            return D2LANG_GetStringFromTblIndex(0xF12);

        case 0xDD:
            return D2LANG_GetStringFromTblIndex(0xF13);

        case 0xDE:
            return D2LANG_GetStringFromTblIndex(0xF14);
        }
    }

    memset(gwszKeyText_007A741C, 0, sizeof(gwszKeyText_007A741C));
    gwszKeyText_007A741C[0].wChar = (unsigned char)nKey;
    return gwszKeyText_007A741C;
}

// 0x0046A530
const Unicode* __fastcall CMDTBL_GetKeyName(int nA, int nB)
{
    switch (FindHotkeyKey_Inline(nA, nB))
    {
    case 0x100:
        return D2LANG_GetStringFromTblIndex(0xF15);
    case 0x101:
        return D2LANG_GetStringFromTblIndex(0xF16);
    case 0x102:
        return D2LANG_GetStringFromTblIndex(0xF17);
    case 0x103:
        return D2LANG_GetStringFromTblIndex(0xF18);
    case 0x104:
        return D2LANG_GetStringFromTblIndex(0xF19);
    case 0x11:
        return D2LANG_GetStringFromTblIndex(0xF30);
    case 0x21:
        return D2LANG_GetStringFromTblIndex(0xF34);
    case 0x22:
        return D2LANG_GetStringFromTblIndex(0xF35);
    case 0x1B:
        return D2LANG_GetStringFromTblIndex(0xF1E);
    case 0x90:
        return D2LANG_GetStringFromTblIndex(0xF2B);
    case 0x8:
        return D2LANG_GetStringFromTblIndex(0xF2C);
    case 0x10:
        return D2LANG_GetStringFromTblIndex(0xF2F);
    case 0x60:
        return D2LANG_GetStringFromTblIndex(0xF3B);
    case 0x61:
        return D2LANG_GetStringFromTblIndex(0xF3C);
    case 0x62:
        return D2LANG_GetStringFromTblIndex(0xF3D);
    case 0x63:
        return D2LANG_GetStringFromTblIndex(0xF3E);
    case 0x64:
        return D2LANG_GetStringFromTblIndex(0xF3F);
    case 0x65:
        return D2LANG_GetStringFromTblIndex(0xF40);
    case 0x66:
        return D2LANG_GetStringFromTblIndex(0xF41);
    case 0x67:
        return D2LANG_GetStringFromTblIndex(0xF42);
    case 0x68:
        return D2LANG_GetStringFromTblIndex(0xF43);
    case 0x69:
        return D2LANG_GetStringFromTblIndex(0xF44);
    case 0x6A:
        return D2LANG_GetStringFromTblIndex(0xF45);
    case 0x6B:
        return D2LANG_GetStringFromTblIndex(0xF46);
    case 0x6C:
        return D2LANG_GetStringFromTblIndex(0xF48);
    case 0x6D:
        return D2LANG_GetStringFromTblIndex(0xF47);
    case 0x6F:
        return D2LANG_GetStringFromTblIndex(0xF49);
    case 0x91:
        return D2LANG_GetStringFromTblIndex(0xF4A);
    case 0x2C:
        return D2LANG_GetStringFromTblIndex(0xF37);
    case 0x2D:
        return D2LANG_GetStringFromTblIndex(0xF38);
    case 0x2E:
        return D2LANG_GetStringFromTblIndex(0xF39);
    }
    return CMDTBL_GetKeyText(nA, nB);
}

// 0x0046A940
void __stdcall CMDTBL_DispatchHotkey(SMSGHANDLER_PARAMS* pMsg)
{
    int nKey = pMsg->wParam;
    for (int i = 0; i < 114; ++i)
    {
        if (gtHotkeys_007A6F90[i].nKey != nKey)
            continue;
        int nAction = gtHotkeys_007A6F90[i].nCommand;
        if (nAction != 0xFFFF && nAction < 0x39 && nAction <= 0xDF && gaHotkeyCommands[nAction].pfnUnk0x04)
        {
            if (gnHotkeyMode == 2 && !gaHotkeyCommands[gtHotkeys_007A6F90[i].nCommand].nModeFlag)
                return;
            D2_ASSERT(!IsBadCodePtr((FARPROC)gaHotkeyCommands[gtHotkeys_007A6F90[i].nCommand].pfnUnk0x04), 0x81C);
            gaHotkeyCommands[gtHotkeys_007A6F90[i].nCommand].pfnUnk0x04();
            pMsg->bReturn = 1;
            pMsg->lResult = 0;
            SMsgBreakHandlerChain(pMsg);
            return;
        }
    }
}

void __stdcall D2Win_10168_WINMAIN_CreateScreenshot(void); // 0x004FA7A0
extern "C" void __cdecl SCMD_ShowHelpOnce(); // 0x004689D0
void __cdecl HIREABLES_TogglePetIconPopup(void); // 0x00493840

#pragma pack(push, 1)
struct d2data_007121E0_t
{
    const void* p0;
    const void* p1;
    const void* p2;
    const void* p3;
    const void* p4;
    const void* p5;
    const void* p6;
    const void* p7;
    const void* p8;
    const void* p9;
    const void* p10;
    const void* p11;
    const void* p12;
    const void* p13;
    const void* p14;
    unsigned char b15[4];
};
#pragma pack(pop)

extern "C" struct d2data_007121E0_t gData_007121E0; // 0x007121E0

extern "C" struct d2data_007121E0_t gData_007121E0 = {
    (const void*)"English",
    (const void*)"Spanish",
    (const void*)"German",
    (const void*)"French",
    (const void*)"Portuguese",
    (const void*)"Italian",
    (const void*)"Japanese",
    (const void*)"Korean",
    (const void*)"Simplified Chinese",
    (const void*)"Traditional Chinese",
    (const void*)"Polish",
    (const void*)"Russian",
    (const void*)"English with Korean Chat",
    (const void*)"Unknown",
    (const void*)"14",
    { 0x72 }
}; // 0x007121E0

extern unsigned char gaKeyTable[0x474] = {
    0, 0, 0, 0, 0x41, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0x43, 0,
    0, 0, 0, 0, 1, 0, 0, 0, 0x42, 0, 0, 0, 0, 0, 1, 0,
    0, 0, 0x49, 0, 1, 0, 0, 0, 2, 0, 0, 0, 0x50, 0, 1, 0,
    0, 0, 2, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 3, 0, 0, 0,
    0x4D, 0, 1, 0, 0, 0, 3, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0,
    4, 0, 0, 0, 0x51, 0, 1, 0, 0, 0, 4, 0, 0, 0, 0xFF, 0xFF,
    0, 0, 0, 0, 5, 0, 0, 0, 0xD, 0, 1, 0, 0, 0, 5, 0,
    0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 6, 0, 0, 0, 0x48, 0, 1, 0,
    0, 0, 6, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 7, 0, 0, 0,
    9, 0, 1, 0, 0, 0, 7, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    8, 0, 0, 0, 0x78, 0, 1, 0, 0, 0, 8, 0, 0, 0, 0xFF, 0xFF,
    0, 0, 0, 0, 9, 0, 0, 0, 0x79, 0, 1, 0, 0, 0, 9, 0,
    0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0xA, 0, 0, 0, 0x7A, 0, 1, 0,
    0, 0, 0xA, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0xB, 0, 0, 0,
    0x7B, 0, 1, 0, 0, 0, 0xB, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0,
    0xC, 0, 0, 0, 0x54, 0, 1, 0, 0, 0, 0xC, 0, 0, 0, 0xFF, 0xFF,
    0, 0, 0, 0, 0xD, 0, 0, 0, 0x53, 0, 1, 0, 0, 0, 0xD, 0,
    0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0xE, 0, 0, 0, 0x70, 0, 1, 0,
    0, 0, 0xE, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0xF, 0, 0, 0,
    0x71, 0, 1, 0, 0, 0, 0xF, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0,
    0x10, 0, 0, 0, 0x72, 0, 1, 0, 0, 0, 0x10, 0, 0, 0, 0xFF, 0xFF,
    0, 0, 0, 0, 0x11, 0, 0, 0, 0x73, 0, 1, 0, 0, 0, 0x11, 0,
    0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x12, 0, 0, 0, 0x74, 0, 1, 0,
    0, 0, 0x12, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x13, 0, 0, 0,
    0x75, 0, 1, 0, 0, 0, 0x13, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0,
    0x14, 0, 0, 0, 0x76, 0, 1, 0, 0, 0, 0x14, 0, 0, 0, 0xFF, 0xFF,
    0, 0, 0, 0, 0x16, 0, 0, 0, 0xC0, 0, 1, 0, 0, 0, 0x16, 0,
    0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x17, 0, 0, 0, 0x31, 0, 1, 0,
    0, 0, 0x17, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x18, 0, 0, 0,
    0x32, 0, 1, 0, 0, 0, 0x18, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0,
    0x19, 0, 0, 0, 0x33, 0, 1, 0, 0, 0, 0x19, 0, 0, 0, 0xFF, 0xFF,
    0, 0, 0, 0, 0x1A, 0, 0, 0, 0x34, 0, 1, 0, 0, 0, 0x1A, 0,
    0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x1B, 0, 0, 0, 0x60, 0, 1, 0,
    0, 0, 0x1B, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x1C, 0, 0, 0,
    0x61, 0, 1, 0, 0, 0, 0x1C, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0,
    0x1D, 0, 0, 0, 0x62, 0, 1, 0, 0, 0, 0x1D, 0, 0, 0, 0xFF, 0xFF,
    0, 0, 0, 0, 0x1E, 0, 0, 0, 0x63, 0, 1, 0, 0, 0, 0x1E, 0,
    0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x1F, 0, 0, 0, 0x64, 0, 1, 0,
    0, 0, 0x1F, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x20, 0, 0, 0,
    0x65, 0, 1, 0, 0, 0, 0x20, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0,
    0x21, 0, 0, 0, 0x66, 0, 1, 0, 0, 0, 0x21, 0, 0, 0, 0xFF, 0xFF,
    0, 0, 0, 0, 0x22, 0, 0, 0, 0x11, 0, 1, 0, 0, 0, 0x22, 0,
    0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x23, 0, 0, 0, 0x52, 0, 1, 0,
    0, 0, 0x23, 0, 0, 0, 2, 1, 0, 0, 0, 0, 0x24, 0, 0, 0,
    0x10, 0, 1, 0, 0, 0, 0x24, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0,
    0x25, 0, 0, 0, 0x12, 0, 1, 0, 0, 0, 0x25, 0, 0, 0, 1, 1,
    0, 0, 0, 0, 0x26, 0, 0, 0, 0x20, 0, 1, 0, 0, 0, 0x26, 0,
    0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x27, 0, 0, 0, 3, 1, 1, 0,
    0, 0, 0x27, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x28, 0, 0, 0,
    4, 1, 1, 0, 0, 0, 0x28, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0,
    0x29, 0, 0, 0, 0x4E, 0, 1, 0, 0, 0, 0x29, 0, 0, 0, 0xFF, 0xFF,
    0, 0, 0, 0, 0x2A, 0, 0, 0, 0x2C, 0, 1, 0, 0, 0, 0x2A, 0,
    0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x2B, 0, 0, 0, 0x5A, 0, 1, 0,
    0, 0, 0x2B, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x2C, 0, 0, 0,
    0x57, 0, 1, 0, 0, 0, 0x2C, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0,
    0x2D, 0, 0, 0, 0x56, 0, 1, 0, 0, 0, 0x2D, 0, 0, 0, 0xFF, 0xFF,
    0, 0, 0, 0, 0x15, 0, 0, 0, 0x77, 0, 1, 0, 0, 0, 0x15, 0,
    0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x2E, 0, 0, 0, 0xFF, 0xFF, 1, 0,
    0, 0, 0x2E, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x2F, 0, 0, 0,
    0xFF, 0xFF, 1, 0, 0, 0, 0x2F, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0,
    0x30, 0, 0, 0, 0xFF, 0xFF, 1, 0, 0, 0, 0x30, 0, 0, 0, 0xFF, 0xFF,
    0, 0, 0, 0, 0x31, 0, 0, 0, 0xFF, 0xFF, 1, 0, 0, 0, 0x31, 0,
    0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x32, 0, 0, 0, 0xFF, 0xFF, 1, 0,
    0, 0, 0x32, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x33, 0, 0, 0,
    0xFF, 0xFF, 1, 0, 0, 0, 0x33, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0,
    0x34, 0, 0, 0, 0xFF, 0xFF, 1, 0, 0, 0, 0x34, 0, 0, 0, 0xFF, 0xFF,
    0, 0, 0, 0, 0x35, 0, 0, 0, 0xFF, 0xFF, 1, 0, 0, 0, 0x35, 0,
    0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x36, 0, 0, 0, 0x4F, 0, 1, 0,
    0, 0, 0x36, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0x37, 0, 0, 0,
    0x67, 0, 1, 0, 0, 0, 0x37, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0,
    0x38, 0, 0, 0, 0x1B, 0, 1, 0, 0, 0, 0x38, 0, 0, 0, 0xFF, 0xFF
}; // 0x00712220

extern D2MsgHandlerEntryStrc gaHotkeyHandlers[4] = {
    { 0, 256, (void (__stdcall *)(SMSGHANDLER_PARAMS *))&SCMD_HandleHotkeyMessage },
    { 0, 260, (void (__stdcall *)(SMSGHANDLER_PARAMS *))&SCMD_HandleHotkeyMessage },
    { 0, 257, (void (__stdcall *)(SMSGHANDLER_PARAMS *))&CMDTBL_DispatchHotkey },
    { 0, 261, (void (__stdcall *)(SMSGHANDLER_PARAMS *))&CMDTBL_DispatchHotkey }
}; // 0x00712944

extern D2MsgHandlerEntryStrc gaHotkeyUpHandlers[2] = {
    { 0, 257, (void (__stdcall *)(SMSGHANDLER_PARAMS *))&CMDTBL_DispatchHotkey },
    { 0, 261, (void (__stdcall *)(SMSGHANDLER_PARAMS *))&CMDTBL_DispatchHotkey }
}; // 0x00712974

extern D2HotkeyCommandStrc gaHotkeyCommands[57] = {
    { (void (__cdecl *)())&CMDTBL_SetUIVar2 },
    { (void (__cdecl *)())&CMDTBL_SetUIVar1 },
    { (void (__cdecl *)())&CMDTBL_SetUIVar22 },
    { (void (__cdecl *)())&CMDTBL_SetUIVar24 },
    { (void (__cdecl *)())&CMDTBL_OpenMode1 },
    { (void (__cdecl *)())&CMDTBL_SetUIVar5, 0, 1 },
    { (void (__cdecl *)())&SCMD_ShowHelpOnce },
    { (void (__cdecl *)())&CMDTBL_SetUIVar10 },
    { (void (__cdecl *)())&CMDTBL_Force },
    { (void (__cdecl *)())&CMDTBL_CycleSetting },
    { (void (__cdecl *)())&CMDTBL_ToggleSetting },
    { (void (__cdecl *)())&CMDTBL_ToggleAutomapPartyNames },
    { (void (__cdecl *)())&CMDTBL_SetUIVar4 },
    { (void (__cdecl *)())&CMDTBL_SetUIVar3 },
    { (void (__cdecl *)())&CMDTBL_Hotkey0 },
    { (void (__cdecl *)())&CMDTBL_Hotkey1 },
    { (void (__cdecl *)())&CMDTBL_Hotkey2 },
    { (void (__cdecl *)())&CMDTBL_Hotkey3 },
    { (void (__cdecl *)())&CMDTBL_Hotkey4 },
    { (void (__cdecl *)())&CMDTBL_Hotkey5 },
    { (void (__cdecl *)())&CMDTBL_Hotkey6 },
    { (void (__cdecl *)())&CMDTBL_Hotkey7 },
    { (void (__cdecl *)())&CMDTBL_ShowBelt, 0, 1 },
    { (void (__cdecl *)())&CMDTBL_BeltHotkey0 },
    { (void (__cdecl *)())&CMDTBL_BeltHotkey1 },
    { (void (__cdecl *)())&CMDTBL_BeltHotkey2 },
    { (void (__cdecl *)())&CMDTBL_BeltHotkey3 },
    { (void (__cdecl *)())&CMDTBL_Phrase19, 0, 1 },
    { (void (__cdecl *)())&CMDTBL_Phrase1A, 0, 1 },
    { (void (__cdecl *)())&CMDTBL_Phrase1B, 0, 1 },
    { (void (__cdecl *)())&CMDTBL_Phrase1C, 0, 1 },
    { (void (__cdecl *)())&CMDTBL_Phrase1D, 0, 1 },
    { (void (__cdecl *)())&CMDTBL_Phrase1E, 0, 1 },
    { (void (__cdecl *)())&CMDTBL_Phrase1F, 0, 1 },
    { (void (__cdecl *)())&CMDTBL_HotkeyRunOn, (void (__cdecl *)())&CMDTBL_HotkeyRunOff },
    { (void (__cdecl *)())&CMDTBL_ToggleAlwaysRun },
    { (void (__cdecl *)())&CMDTBL_HotkeySetValue, (void (__cdecl *)())&CMDTBL_HotkeyStandStillRelease },
    { (void (__cdecl *)())&CMDTBL_HotkeyUiVarOff, (void (__cdecl *)())&CMDTBL_HotkeyUiVarOn },
    { (void (__cdecl *)())&CMDTBL_HotkeyClearScreen },
    { (void (__cdecl *)())&CMDTBL_HotkeyPrevSkill },
    { (void (__cdecl *)())&CMDTBL_HotkeyNextSkill },
    { (void (__cdecl *)())&CMDTBL_HotkeyClearMessages, 0, 1 },
    { 0, (void (__cdecl *)())&D2Win_10168_WINMAIN_CreateScreenshot, 1 },
    { (void (__cdecl *)())&HIREABLES_TogglePetIconPopup },
    { (void (__cdecl *)())&CMDTBL_HotkeyResetSounds, 0, 1 },
    { (void (__cdecl *)())&CMDTBL_ToggleAutomapLeft, 0, 1 },
    { (void (__cdecl *)())&CMDTBL_Hotkey8 },
    { (void (__cdecl *)())&CMDTBL_Hotkey9 },
    { (void (__cdecl *)())&CMDTBL_Hotkey10 },
    { (void (__cdecl *)())&CMDTBL_Hotkey11 },
    { (void (__cdecl *)())&CMDTBL_Hotkey12 },
    { (void (__cdecl *)())&CMDTBL_Hotkey13 },
    { (void (__cdecl *)())&CMDTBL_Hotkey14 },
    { (void (__cdecl *)())&CMDTBL_Hotkey15 },
    { (void (__cdecl *)())&CMDTBL_HotkeyPetUi },
    { (void (__cdecl *)())&CMDTBL_Phrase20, 0, 1 },
    { (void (__cdecl *)())&CMDTBL_HotkeyEscape }
}; // 0x00712698
