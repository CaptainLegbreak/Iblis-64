#pragma once
// D2Multi's exports that the other modules call; included only by the units that use it.

struct D2CelFileStrc;
struct D2ChatMessageStrc;
struct D2ConfigStrc;
struct D2LaunchLoginStrc;
struct D2LaunchNameNodeStrc;
struct D2MultiChannelUserStrc;
struct D2WinControlStrc;
struct SMSGHANDLER_PARAMS;
struct Unicode;

void __cdecl CHATDLG_ActivateChatEdit(); // 0x0043D990
int __fastcall CHATDLG_SetMainControlState(int bSet); // 0x0043DAD0
int __fastcall CHATDLG_PrintText(Unicode* pText, int nColor); // 0x0043E610
int __fastcall CHATDLG_ShowChannelText(Unicode* pText); // 0x0043E630
void __fastcall CHATDLG_DisableControl(D2WinControlStrc* pControl); // 0x0043F560
int __fastcall CHATDLG_WriteUserData(int nA, int nB, int nC, int nD); // 0x0043F5F0
int __fastcall CHATDLG_SetupLogin(D2LaunchLoginStrc* pLogin, const char* szText0x37); // 0x0043FE40
int __stdcall CHATDLG_OnResetCallback(int nArg); // 0x004403E0
int __stdcall CHATDLG_ShowStandardLadder(int nArg); // 0x00440C10
int __stdcall CHATDLG_ShowExpansionLadder(int nArg); // 0x00440C40
int __stdcall CHATDLG_ShowExpansionHardcoreLadder(int nArg); // 0x00440C70
int __fastcall MAINMENUS_RequestProfile(int nA, int nB, int nC, int nD); // 0x00440CA0
int __fastcall CHATDLG_StartChat(D2ConfigStrc* pInfo); // 0x00442150
int __stdcall CHATDLG_OpenLadderScreen(int nArg); // 0x00442350
int __fastcall CHATDLG_IsCharOverLimit(const unsigned char* pChar); // 0x00442B20
void __cdecl MAINMENUS_LoadMaxPlayers(); // 0x004431B0
int __stdcall CHATDLG_IncrementMaxPlayers(int nArg); // 0x004433C0
int __stdcall CHATDLG_DecrementMaxPlayers(int nArg); // 0x00443420
int __stdcall CHATDLG_IncrementLevelRange(int nArg); // 0x00443480
int __stdcall CHATDLG_DecrementLevelRange(int nArg); // 0x004434E0
int __stdcall CHATDLG_IsPrintableChar(D2WinControlStrc* pControl, int nArg, const char* pChar); // 0x00443600
int __stdcall CHATDLG_CheckStartAdvResult(int nUnused); // 0x00443840
int __stdcall CHATDLG_OnCreateCancel(int nArg); // 0x004438C0
int __stdcall sub_00443C10_AlwaysOne(int nArg); // 0x00443C10
int __stdcall CHATDLG_SelectNormal(int nArg); // 0x00443C20
int __stdcall CHATDLG_SelectNightmare(int nArg); // 0x00443C70
int __stdcall CHATDLG_SelectHell(int nArg); // 0x00443CC0
void __cdecl CHATDLG_CreateProfileControls(); // 0x00443D50
int __stdcall CHATDLG_OnLadderSelect(int nArg); // 0x00443EF0
int __stdcall CHATDLG_OnRefresh(int nArg); // 0x00443F70
int __stdcall CHARSEL_SubmitProfile(int nArg); // 0x00443F80
int __stdcall CHATDLG_JoinNameKey(D2WinControlStrc* pControl, int nArg, const char* pChar); // 0x004450A0
int __stdcall CHATDLG_JoinNameEnter(int nArg); // 0x004450C0
int __stdcall CHATDLG_OnGameListEvent(SMSGHANDLER_PARAMS* pMsg); // 0x004450D0
void __cdecl CHATDLG_UpdateLevelControls(); // 0x004451C0
void __cdecl CHATDLG_LoadLevelRestriction(); // 0x00445300
int __stdcall CHATDLG_ResetBuildPanel(int nArg); // 0x00445530
int __stdcall CHATDLG_OnLevelRestrictToggle(int nArg); // 0x00445550
int __stdcall CHATDLG_OnCreateNameEnter(int nArg); // 0x004456A0
int __stdcall CHATDLG_OnMaxPlayersEnter(int nArg); // 0x004456B0
int __stdcall CHATDLG_OnLevelDiffEnter(int nArg); // 0x004456C0
void __fastcall CHATDLG_ShowProfileDialog(const char* szText, int nA, int nB); // 0x00445A80
void __fastcall CHATDLG_ShowUserInfoDialog(const char* szUser, const char* szText, int nA, int nB); // 0x00445C70
int __stdcall COMCALLBACK_OpenJoinScreen(int nArg); // 0x00446780
int __stdcall COMCALLBACK_OpenCreateScreen(int nArg); // 0x004467D0
int __stdcall COMCALLBACK_SendChatLine(int nUnused); // 0x004468F0
int __stdcall COMCALLBACK_OnChatPanelClick(int nArg); // 0x00446950
int __stdcall COMCALLBACK_SendEmoteLine(int nUnused); // 0x00446970
void* __cdecl GAME_GetChannelName(); // 0x00446CF0
int __cdecl COMCALLBACK_PumpMessages(); // 0x00447A10
int __stdcall COMCALLBACK_OnActivate(SMSGHANDLER_PARAMS* pMsg); // 0x00447A90
void __fastcall COMCALLBACK_PrintOwnLine(const char* szText); // 0x004481F0
int __stdcall COMCALLBACK_ButtonCallback(D2ChatMessageStrc* pMsg); // 0x00448C70
int __stdcall COMCALLBACK_SquelchSelectedUser(int nUnused); // 0x00448E30
int __stdcall COMCALLBACK_UnsquelchSelectedUser(int nUnused); // 0x00448F60
D2MultiChannelUserStrc* __stdcall COMCALLBACK_AddChannelUser(const char* szName, const unsigned char* pStat, unsigned int nFlags); // 0x00449050
void __cdecl COMCALLBACK_ClearChannel(); // 0x004495A0
extern "C" extern unsigned char gData_0070CD84[16]; // 0x0070CD84
extern "C" extern unsigned char gData_0070CD94[8]; // 0x0070CD94
extern void* gpInstance; // 0x0077AD68
extern D2WinControlStrc* gapChatButtons[11]; // 0x0077AD78
extern void* gpLaunchContext; // 0x0077B0A4
extern char gszLastWhisperer[256]; // 0x0077B0D0
extern D2CelFileStrc* gpBnetJoinGameScrollBarsCelFile; // 0x0077BC20
extern D2WinControlStrc* gpChatControl_0077BC44; // 0x0077BC44
extern D2CelFileStrc* gpJoinGameBckgCelFile; // 0x0077BC50
extern D2CelFileStrc* gpGameButtonBlankCelFile; // 0x0077BC5C
extern D2CelFileStrc* gpJoinGameClickBoxCelFile; // 0x0077BC60
extern D2CelFileStrc* gpGreyLevelBoxCelFile; // 0x0077BC64
extern D2CelFileStrc* gpRadioButtonCelFile; // 0x0077BC68
extern D2CelFileStrc* gpNumberArrowsCelFileA; // 0x0077BCC0
extern D2CelFileStrc* gpNumberArrowsCelFileB; // 0x0077BCC4
extern D2CelFileStrc* gpNumberArrowsCelFileC; // 0x0077BCC8
extern D2CelFileStrc* gpNumberArrowsCelFileD; // 0x0077BCCC
extern D2CelFileStrc* gpNumberGreyArrowsCelFile; // 0x0077BCD0
extern D2WinControlStrc* gpNamesButton; // 0x0077BD08
extern D2CelFileStrc* gpCreateGameBckgCelFile; // 0x0077BD0C
extern D2CelFileStrc* gpBnetWideButtonBlankCelFile; // 0x0077BD18
extern D2CelFileStrc* gpBnetCancelButtonBlankCelFileB; // 0x0077BD2C
extern D2CelFileStrc* gpLadderChoiceExpCelFile; // 0x0077BD34
extern D2CelFileStrc* gpPlayerProfileBckgCelFileA; // 0x0077BD3C
extern D2CelFileStrc* gpPlayerProfileBckgCelFileB; // 0x0077BD40
extern int gbShowJoinLeave; // 0x0077BD54
extern int gbCheck; // 0x0077BD58
extern D2LaunchNameNodeStrc* gpNameList; // 0x0077BDB4
extern D2WinControlStrc* gpJoinGameBckgImage; // 0x00798BC8
extern D2WinControlStrc* gpControl_00798BD0; // 0x00798BD0
extern D2WinControlStrc* gpJoinPassword; // 0x00798BD8
extern D2WinControlStrc* gpJoinGameTitle; // 0x00798BDC
extern D2WinControlStrc* gpJoinNameLabel; // 0x00798BE0
extern D2WinControlStrc* gpJoinPasswordLabel; // 0x00798BE4
extern D2WinControlStrc* gpControl_00798BE8; // 0x00798BE8
extern D2WinControlStrc* gpPanelBackground; // 0x00798BEC
extern D2WinControlStrc* gpCreatePasswordLabel; // 0x00798BF8
extern D2WinControlStrc* gpCreateDescLabel; // 0x00798BFC
extern D2WinControlStrc* gpMaxPlayersLabel; // 0x00798C00
extern D2WinControlStrc* gpLevelDiffLabel; // 0x00798C04
extern D2WinControlStrc* gpControl_00798C08; // 0x00798C08
extern D2WinControlStrc* gpMaxPlayersBoxImage; // 0x00798C0C
extern D2WinControlStrc* gpControl_00798C10; // 0x00798C10
extern D2WinControlStrc* gpMaxPlayersUpButton; // 0x00798C14
extern D2WinControlStrc* gpMaxPlayersDownButton; // 0x00798C18
extern D2WinControlStrc* gpLevelDiffUpButton; // 0x00798C1C
extern D2WinControlStrc* gpLevelDiffDownButton; // 0x00798C20
extern D2WinControlStrc* gpLevelDiffGreyArrows; // 0x00798C24
extern D2WinControlStrc* gpCreatePassword; // 0x00798C30
extern D2WinControlStrc* gpCreateDesc; // 0x00798C34
extern D2WinControlStrc* gpLevelDiffEdit; // 0x00798C3C
extern D2WinControlStrc* gpLevelDiffCheck; // 0x00798C40
extern D2WinControlStrc* gpLevelDiffBoxImage; // 0x00798C44
extern D2WinControlStrc* gpNormalRadio; // 0x00798C4C
extern D2WinControlStrc* gpNightmareRadio; // 0x00798C50
extern D2WinControlStrc* gpHellRadio; // 0x00798C54
extern D2WinControlStrc* gpNormalLabel; // 0x00798C58
extern D2WinControlStrc* gpNightmareLabel; // 0x00798C5C
extern D2WinControlStrc* gpHellLabel; // 0x00798C60
extern D2WinControlStrc* gpProfileViewBckg; // 0x00798C64
extern D2WinControlStrc* gpControl_00798C68; // 0x00798C68
extern D2WinControlStrc* gpControl_00798C6C; // 0x00798C6C
extern D2WinControlStrc* gpControl_00798C70; // 0x00798C70
extern D2WinControlStrc* gpControl_00798C74; // 0x00798C74
extern D2WinControlStrc* gpProfileEditBckg; // 0x00798C78
extern D2WinControlStrc* gpControl_00798C7C; // 0x00798C7C
extern D2WinControlStrc* gpRefreshButton; // 0x00798C8C
extern D2WinControlStrc* gpSubmitButton; // 0x00798CA0
extern D2WinControlStrc* gpSelectButton; // 0x00798CA4
extern D2WinControlStrc* gpControl_00798CB0; // 0x00798CB0
extern D2WinControlStrc* gpControl_00798CB4; // 0x00798CB4
extern D2WinControlStrc* gpControl_00798CB8; // 0x00798CB8
extern D2WinControlStrc* gpHelpBckgImage; // 0x00798CBC
extern int gfGameListControlsCreated; // 0x00798CC0
extern int gfCreateGameCancelled; // 0x00798CC4
extern int gnDiffSelect; // 0x00798CD0
extern char gszPendingEntryName[16]; // 0x00798CD4
extern int gnPendingValueA; // 0x00798CE4
extern int gnPendingValueB; // 0x00798CE8
extern unsigned long gdwGameListLastClickTick; // 0x00798CEC
extern unsigned long gdwLastRefresh; // 0x00798CF0
extern int gnChannelUserCount; // 0x00798F40
extern int gnChannelScroll; // 0x00798F44
extern D2MultiChannelUserStrc* gpSelectedChannelUser; // 0x00798F48
