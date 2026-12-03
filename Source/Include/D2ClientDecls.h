#pragma once
// D2Client's exports that the other modules call; included only by the units that use it.

struct D2ActiveRoomStrc;
struct D2BitBufferStrc;
struct D2CelFileStrc;
struct D2CellBlockStrc;
struct D2ClientCacheNodeStrc;
struct D2ClientDialogStrc;
struct D2ClientInterfaceStrc;
struct D2ClientSkillArgsStrc;
struct D2ClientSoundStrc;
struct D2ClientStateStrc;
struct D2CltUnitEventStrc;
struct D2CompArgStrc;
struct D2CompEntryListStrc;
struct D2ConfigStrc;
struct D2DrlgActStrc;
struct D2GSPacketSrv50;
struct D2GSPacketSrv5A;
struct D2GSPacketSrv5D;
struct D2GSPacketSrv91;
struct D2GfxDataStrc;
struct D2GfxMotionStrc;
struct D2HoverTextPacketStrc;
struct D2InventoryGridInfoStrc;
struct D2InventoryStrc;
struct D2ItemsTxt;
struct D2MonCommandStrc;
struct D2MonCompInfoStrc;
struct D2MonLvlTxt;
struct D2MsgHandlerEntryStrc;
struct D2PacketSize06Strc;
struct D2PetTypeTxt;
struct D2R01LightStrc;
struct D2Record42Strc;
struct D2RectStrc;
union D2SeedStrc;
struct D2SkillStrc;
struct D2SkillsTxt;
struct D2SlotStrc;
struct D2SplittedTextStrc;
struct D2StatListStrc;
struct D2StoredUnitRecordStrc;
struct D2TextBoxStrc;
struct D2TextPanelListStrc;
struct D2TextPanelStrc;
struct D2UnitOverlayStrc;
struct D2UnitSpawnStrc;
struct D2UnitStrc;
struct D2UnitTargetStrc;
struct D2ViewCellStrc;
struct D2ViewStrc;
struct SMSGHANDLER_PARAMS;
struct Unicode;

void __cdecl sub_00405A50_Nop(); // 0x00405A50
void __cdecl sub_00405A60_Nop(); // 0x00405A60
void __fastcall AUTOMAP_InitCharSaveHeader(const char* szName, unsigned char nClass, unsigned char* pStream, unsigned short wFlags); // 0x0043C540
D2ClientInterfaceStrc* __fastcall WINMAIN_InitInterface(void* hInstance); // 0x0044B400
void __cdecl WINMAIN_ShutdownInterface(); // 0x0044B420
void __fastcall WINMAIN_PushStateValue(int nValue); // 0x0044B440
int __stdcall WINMAIN_ProcessCommandLine(void* pArg); // 0x0044B6B0
D2ConfigStrc* __cdecl WINMAIN_GetClientInfo(); // 0x0044B7A0
void __fastcall WINMAIN_SetExitApplication(int nValue); // 0x0044B880
int __fastcall GAME_GetUnitTypeOrInvalid(D2UnitStrc* pUnit); // 0x0044BE50
extern "C" void __cdecl GAME_ConfigureEnvironmentOrDefer(); // 0x0044C820
void __fastcall GAME_SetCinematicExit(int nValue); // 0x0044C860
void __fastcall GAME_DrawGameView(int bNoCursor); // 0x0044C990
int __cdecl GAME_GetPing(); // 0x0044CE60
unsigned int __cdecl GAME_GetPingAverage(); // 0x0044CE70
void __cdecl GAME_SetCinematicPlayed(); // 0x0044D510
void __cdecl GAME_RequestExit(); // 0x0044D520
void __fastcall GAME_SetPlayCinematic(int nValue); // 0x0044D530
struct D2ComInterfaceStrc* __cdecl GAME_GetComInterface(); // 0x0044D540
int __cdecl GAME_IsExitPending(); // 0x0044DA30
void __cdecl GAME_ResetMouseState(); // 0x0044DA40
void __cdecl GAME_ResetMouseButtons(); // 0x0044DA70
unsigned int __cdecl GAME_GetInteractDeadline(); // 0x0044DAC0
int __cdecl GAME_GetConnectionType(); // 0x0044DB30
int __cdecl GAME_GetColorFlag(); // 0x0044DC60
int __cdecl GAME_GetLadderFlag(); // 0x0044DCA0
int __cdecl GAME_IsExpansion(); // 0x0044DCC0
unsigned char __cdecl GAME_GetDifficulty(); // 0x0044DCD0
extern "C" void __cdecl GAME_UnregisterMouseHandlers(); // 0x0044DCE0
extern "C" void __cdecl GAME_RegisterMouseHandlers(); // 0x0044DD20
void __cdecl GAME_ExitForCinematic(); // 0x0044DD60
void __cdecl GAME_FreeLngModule(); // 0x00451290
int __cdecl GAME_LoadLngModule(); // 0x00451330
void __cdecl RECORD_FreeMsgRecordChunks(); // 0x00451850
int __cdecl RECORD_IsRecordingEnabled(); // 0x00451910
int __cdecl RECORD_IsPlaybackEnabled(); // 0x00451980
void __cdecl RECORD_ReplayRecords(); // 0x004519C0
int __stdcall SCMD_WindowProc(void* hWnd, unsigned int uMessage, unsigned int wParam, int lParam); // 0x00451B30
void __fastcall SCMD_RegisterMsgHandlers(void* hWnd, D2MsgHandlerEntryStrc* pTable, unsigned int nCount); // 0x00451DB0
void __fastcall AUTOMAP_UnregisterHandlerTable(void* hWnd, D2MsgHandlerEntryStrc* pTable, unsigned int nCount); // 0x00451E10
D2CelFileStrc* __fastcall GAME_LoadUiCelFile(const char* szFile); // 0x004520C0
Unicode* __fastcall sub_00452170_ReturnText(Unicode* pText); // 0x00452170
void __fastcall GAME_StrToUpper(Unicode* pText); // 0x00452180
Unicode* __fastcall INV_PrefixColorCode(Unicode* pText, int nDigit); // 0x004521C0
Unicode* __fastcall SCMD_StripColorCodes(Unicode* pString); // 0x00452300
void __fastcall GAME_SetHoverLine(const Unicode* pText, int nColor); // 0x00452520
int __fastcall AUTOMAP_GetHoverMonsterName(D2UnitStrc* pUnit, unsigned short nArg); // 0x00452580
void __fastcall UI_BuildItemHoverName(D2UnitStrc* pUnit, Unicode* pOut, int nMaxLength); // 0x004527D0
void __fastcall UI_DrawRectangleBorder(D2RectStrc* pRect); // 0x00452E50
int __fastcall GAME_GetUIVarState(unsigned int nUIVar); // 0x004538D0
int __fastcall UI_GetUIVarUnchecked(int nUIVar); // 0x00453A90
D2CelFileStrc* __cdecl UI_GetPentspinCel(); // 0x00453AA0
D2CelFileStrc* __cdecl UI_GetFocusCel(); // 0x00453AB0
void __cdecl UI_SendMouseMove(); // 0x00453B00
const Unicode* __fastcall UI_GetLevelName(int nLevelId); // 0x00453E70
void __cdecl UI_CancelCursorItemUse(); // 0x00453EC0
void __fastcall UI_OpenGoldPanel(int nMode); // 0x00454150
D2CelFileStrc* __cdecl GAME_GetBuySellButtonCells(); // 0x00454600
void __fastcall UI_SetLoadingAct(int nValue); // 0x00454790
void __cdecl UI_ToggleListDialog(); // 0x004549B0
int __fastcall UI_CloseUIVars(int bArg1, int nArg2); // 0x00456300
void __fastcall UI_DrawUIPanels(D2ViewStrc* pView); // 0x00456EE0
void __stdcall AUTOMAP_RevealRoomCallback(D2ActiveRoomStrc* pRoom); // 0x00459150
void __stdcall AUTOMAP_AddTownCelsCallback(int nLevelId, int nPickedFile, int nX, int nY); // 0x004591A0
int __cdecl UI_GetPanelSlideMode(); // 0x0045AE90
void __fastcall PLAYER_SetPanelSlide(int nMode); // 0x0045AEA0
void __cdecl AUTOMAP_UpdateAutomapOrigin(); // 0x0045B440
unsigned __int64 __fastcall SEED_RollRandomNumber(D2SeedStrc* pSeed); // 0x0045C370
void __fastcall sub_0045D0A0_UnitPacketNop(D2UnitStrc* pUnit, const unsigned char* pPacket); // 0x0045D0A0
void __fastcall sub_0045D0B0_UnitPacketNop(D2UnitStrc* pUnit, const unsigned char* pPacket); // 0x0045D0B0
void __fastcall sub_0045D0C0_UnitPacketNop(D2UnitStrc* pUnit, const unsigned char* pPacket); // 0x0045D0C0
void __fastcall sub_0045D0D0_UnitPacketNop(D2UnitStrc* pUnit, const unsigned char* pPacket); // 0x0045D0D0
void __fastcall sub_0045D0E0_UnitPacketNop(D2UnitStrc* pUnit, const unsigned char* pPacket); // 0x0045D0E0
void __fastcall sub_0045D130_PacketNop(const unsigned char* pPacket); // 0x0045D130
void __fastcall sub_0045D140_PacketNop(const unsigned char* pPacket); // 0x0045D140
void __fastcall sub_0045D150_PacketNop(const unsigned char* pPacket); // 0x0045D150
void __fastcall SCMD_HandleQuestEvent(const D2GSPacketSrv5D* pPacket); // 0x0045E540
void __fastcall AUTOMAP_ProcessUnitPacketBuffer(D2UnitStrc* pUnit); // 0x0045FA40
int __cdecl INV_IsPopupDismissed(); // 0x0045FDD0
void __fastcall PLAYER_SetCinematicExpansion(int bExpansion); // 0x00460480
int __cdecl UI_RunPopup(); // 0x00460500
int __cdecl UI_RunPopup2(); // 0x004605A0
int __cdecl UI_RunOkCancel(); // 0x00460680
void __fastcall PLAYER_SetPlayerMode(int nMode, D2UnitStrc* pUnit, int nArg1, int nArg2); // 0x00460780
void __cdecl PLAYER_ClearCommandPending(); // 0x00462920
void __fastcall AUTOMAP_UpdatePathAndMove(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nPathX, int nPathY); // 0x00463180
int __fastcall PLAYER_GetBaseIdFromMonsterId(int nMonsterId); // 0x00463830
int __fastcall CUNIT_GetMonsterBaseId(D2UnitStrc* pUnit); // 0x00463860
int __cdecl CUNIT_IsPlayerDeadOrMissing(); // 0x00463DF0
int __fastcall CUNIT_CanUseSkill(D2UnitStrc* pUnit, D2SkillStrc* pSkill); // 0x00464600
const Unicode* __fastcall CUNIT_GetUnitName(D2UnitStrc* pUnit); // 0x00464A60
unsigned short __fastcall CUNIT_GetPlayerPartyId(D2UnitStrc* pUnit); // 0x00465400
D2UnitStrc* __fastcall CUNIT_AddClientMonster(D2UnitSpawnStrc* pSpawn, void* pArg2, unsigned char* pArg3, int nArg4, int nArg5, int nArg6); // 0x00466360
void __fastcall CUNIT_RemoveInventoryUnits(D2UnitStrc* pUnit, int bCheckOwner); // 0x00466CB0
void __fastcall VIEW_SetPetEntryValue(D2UnitStrc* pOwner, D2UnitStrc* pPet, int nValue); // 0x00467410
void __fastcall SELECT_SetSelectionRect(D2RectStrc* pRect); // 0x00467430
D2UnitStrc* __fastcall SELECT_GetSkillTarget(D2SkillStrc* pSkill, D2UnitStrc* pUnit, int* pnX, int* pnY, unsigned char nFlags, int bArg); // 0x00467880
void __cdecl SELECT_ResetHoverClassIds(); // 0x00467A00
D2UnitStrc* __cdecl SELECT_GetSelectedUnit(); // 0x00467A10
void __cdecl SELECT_UpdateHoverUnit(); // 0x00467AC0
void __stdcall CURSOR_MsgHandler(SMSGHANDLER_PARAMS* pMsg); // 0x00467EF0
void __stdcall CURSOR_HandleButtonUp(SMSGHANDLER_PARAMS* pMsg); // 0x00467FA0
void __fastcall CURSOR_SetState(int nValue, int nArg); // 0x00468010
void __fastcall CURSOR_ResetCursorState(int nArg, int nArg2); // 0x00468040
void __fastcall CURSOR_SetCursorItemState(D2UnitStrc* pItem); // 0x00468070
D2UnitStrc* __cdecl CURSOR_GetCursorItem(); // 0x004680A0
int __fastcall CURSOR_InitCursor(int nArg); // 0x004680B0
int __cdecl sub_00468730(); // 0x00468730
int __cdecl sub_00468740(); // 0x00468740
void __fastcall sub_00468820_Nop(int nArg1, int nArg2); // 0x00468820
int __cdecl CURSOR_GetCursorState(); // 0x00468830
void __cdecl CMDTBL_ShowBelt(); // 0x00468F00
void __cdecl CMDTBL_RunMButtonDown(); // 0x00469230
void __cdecl CMDTBL_RunMButtonUp(); // 0x00469270
void __cdecl CMDTBL_RunXButton1Down(); // 0x004692B0
void __cdecl CMDTBL_RunXButton1Up(); // 0x004692F0
void __cdecl CMDTBL_RunXButton2Down(); // 0x00469330
void __cdecl CMDTBL_CallBoundCommand(); // 0x00469370
void __fastcall CUNIT_DispatchMouseWheel(int nSteps); // 0x004693B0
void __fastcall CMDTBL_ResetKeyConfig(int bInstallDir); // 0x00469A60
int __fastcall CMDTBL_QueryKey(int nId, int nMode, int nCommand, unsigned short* pKey); // 0x00469C20
const Unicode* __fastcall CMDTBL_GetKeyText(int nA, int nB); // 0x00469DE0
const Unicode* __fastcall CMDTBL_GetKeyName(int nA, int nB); // 0x0046A530
D2InventoryStrc* __fastcall GFX_GetCompInventory(D2UnitStrc* pUnit, int* pOut); // 0x0046DB30
void __fastcall GFX_FreeGfxData(D2UnitStrc* pUnit); // 0x0046EC10
int __fastcall GFX_DrawItemCel(D2UnitStrc* pItem, int nX, int nY); // 0x0046EE80
void __fastcall AUTOMAP_DrawFramedBox(int nX, int nY, int nWidth, int nHeight, int nArg5, int nArg6); // 0x0046EFD0
void __fastcall GFX_FillGfxEntries(D2UnitStrc* pUnit, unsigned char nValue); // 0x0046F020
D2GfxMotionStrc* __fastcall GFX_GetGfxMotion(D2UnitStrc* pUnit); // 0x0046F060
void __fastcall GFX_RequeuePlayerMode(D2UnitStrc* pUnit); // 0x0046F950
void __fastcall GFX_AddUnitOverlay(D2UnitStrc* pUnit, int nOverlay, int nType, int nArg4, int nArg5, int nArg6, int nArg7, int nArg8); // 0x00470390
void __fastcall GFX_PreloadForce(int nAct); // 0x00470B10
void __fastcall GFX_InitLevelWeather(int nLevelId); // 0x00472890
float __cdecl GFX_GetWeatherPhaseLevel(); // 0x00473C80
void __cdecl GFX_UpdateWeather(); // 0x00473F50
D2R01LightStrc* __fastcall DLIGHTMAP_MakeLightEntry(D2UnitStrc* pUnit, int nMode, int nRadius, unsigned char nIntensity, unsigned char nRed, unsigned char nGreen, unsigned char nBlue); // 0x00474160
void __fastcall DLIGHTMAP_SetLightSize(D2R01LightStrc* pLight, int nSize); // 0x00474290
void __fastcall DLIGHTMAP_ResetLightSize(D2R01LightStrc* pLight, int nSize); // 0x004742D0
int __fastcall DLIGHTMAP_GetLightSize(D2R01LightStrc* pLight); // 0x00474350
void __fastcall DLIGHTMAP_FadeOutLight(D2R01LightStrc* pLight); // 0x00474470
void __cdecl DLIGHTMAP_ClearLightGrid(); // 0x00474790
void __fastcall SCMD_ReadGridCell(int nX, int nY, unsigned char* pValue0, unsigned char* pValue1, unsigned char* pValue2, unsigned char* pValue3); // 0x00475AA0
void __cdecl DLIGHTMAP_InitLightTables(); // 0x00475B40
void __cdecl DLIGHTMAP_BuildLerpTables(); // 0x00475DF0
void __fastcall VIEW_GetViewRect(D2ViewStrc* pView, int* pValue04, int* pValue08, int* pValue0C, int* pValue10); // 0x00476070
void __fastcall VIEW_SetViewPos(D2ViewStrc* pView, int nX, int nY); // 0x004760A0
void __fastcall VIEW_PrepareView(D2ViewStrc* pView, int nArg); // 0x00476140
D2ViewStrc* __cdecl VIEW_CreateView(); // 0x00476B10
void __fastcall VIEW_AdjustViewPos(int* pX, int* pY); // 0x00476D40
unsigned char* __cdecl DLIGHTMAP_GetLocalBloodPalette(); // 0x00477680
void __fastcall VIEW_SetGamma(int nGamma); // 0x004776C0
void __cdecl sub_004776E0_SetModeValuesOne(); // 0x004776E0
void __cdecl INV_SetRenderModeGlide(); // 0x004776F0
void __cdecl INV_SetRenderModeOpenGL(); // 0x00477700
void __cdecl INV_SetRenderModeDirect3D(); // 0x00477710
void __cdecl INV_SetRenderModeRave(); // 0x00477720
int __cdecl DLIGHTMAP_GetRenderMode(); // 0x00477730
void __fastcall VIEW_DrawFpsStats(); // 0x00477980
void __fastcall INV_SendPacket67(const char* szName); // 0x00477CA0
void __cdecl sub_00477DD0(); // 0x00477DD0
void __cdecl INV_SendLeaveGame(); // 0x00477EE0
void __fastcall INV_SendGameLogon(unsigned short wJoinId, int nServerHash); // 0x00477F70
void __fastcall MSG_SetProgress(int nValue, int nDivisor); // 0x00478130
void __fastcall MSG_UploadSaveFile(int bAnimate); // 0x004781D0
void __fastcall MSG_SendHeaderOnly(char nValue); // 0x00478590
void __fastcall MSG_SendWord(unsigned char nCmd, unsigned short nArg); // 0x004785B0
void __fastcall MSG_SendShorts(char nHeader, short nArg1, short nArg2, short nArg3); // 0x00478600
void __fastcall MSG_SendDword(char nHeader, int nArg); // 0x00478680
void __fastcall MSG_SendTwoDwords(unsigned char nHeader, unsigned int d1, unsigned int d5); // 0x004786A0
void __fastcall MSG_SendDwords3(unsigned char nHeader, unsigned int d1, unsigned int d5, unsigned int d9); // 0x004786D0
void __fastcall MSG_SendFourDwords(char nCommand, int nUnitId, int nArg1, int nArg2, int nArg3); // 0x00478700
void __fastcall MSG_SendWardenPacket(const void* pData, unsigned int nLength); // 0x00478830
D2CelFileStrc* __fastcall ARCHIVE_LoadClientCellFile(const char* szFile, int nType); // 0x004788B0
void __fastcall ARCHIVE_FreeClientCellFile(void* pCel); // 0x00478A00
extern "C" D2PetTypeTxt* __fastcall ROSTERPETS_GetPetTypeTxtRecord(int nPetType); // 0x00478A20
void __cdecl ROSTERPETS_FreeRosterPets(); // 0x00478A50
int __fastcall ROSTERPETS_FindPetIdByOwner(D2UnitStrc* pUnit, int nType, int bAny); // 0x00478F20
int __fastcall ROSTER_GetPetLife(int nUnitId); // 0x00479080
int __fastcall ROSTERPETS_GetHirelingClassId(int nUnitId); // 0x00479120
void __cdecl ROSTER_FreeRosterLists(); // 0x004794B0
int __fastcall ROSTER_GetKillCount(D2StoredUnitRecordStrc* pEntry); // 0x00479B80
char* __fastcall ROSTER_GetUnitName(D2UnitStrc* pUnit); // 0x0047A210
int __cdecl ROSTER_IsAnyoneHostile(); // 0x0047A560
int __cdecl DLIGHTMAP_GetClientFlags(); // 0x0047A990
void __fastcall ROSTER_SetPrimaryClientFlag(int bClear); // 0x0047A9B0
void __fastcall ROSTER_SetCTemp(int nValue); // 0x0047AA10
int __cdecl CHAT_HasClassOverride(); // 0x0047AA30
void __cdecl sub_0047B4D0_Nop(); // 0x0047B4D0
int __stdcall CHAT_ParseChatCommand(const char** ppText, char* pCode, char* szArgument); // 0x0047BAD0
bool __fastcall CHAT_IsNarrowText(const Unicode* pText); // 0x0047BD00
void __cdecl CHAT_ResetChatHistory(); // 0x0047BD30
int __cdecl CHAT_HandleBnetChatMessage(); // 0x0047BDF0
int __cdecl sub_0047EC40_IsSet(); // 0x0047EC40
void __cdecl WARDENCLIENT_ActivatePendingModule(); // 0x00480230
void __fastcall WARDENCLIENT_ProcessWardenRequest(int nArg1, int nArg2); // 0x004802E0
void __fastcall WARDENCLIENT_TickModule(int nArg); // 0x00480320
extern "C" int __fastcall UNITMODE_UpdateUnitPath(D2UnitStrc* unit); // 0x004807C0
void __fastcall UNITMODE_InteractWithUnit(unsigned short nType, int nUnitId); // 0x00480930
int __fastcall UNITMODE_DispatchUnitCommand(int nCommand, D2UnitStrc* pUnit, D2UnitTargetStrc* pTarget, int nArg); // 0x00480C10
void __fastcall UNITMODE_RunPendingAction(D2UnitStrc* pPlayer); // 0x00481600
unsigned int __cdecl DLIGHTMAP_GetSoundTick(); // 0x00481820
void __cdecl UNITMODE_StopAllSounds(); // 0x00481830
void __fastcall INV_UpdateAuxBattleNetAddress(int nIndex); // 0x00482CA0
void __fastcall INV_PlayCinematic(int nIndex); // 0x00482EF0
extern "C" void __cdecl INV_StopCinematic(); // 0x00483300
void __cdecl INV_ResetCinematicFlags(); // 0x00483310
extern "C" void __cdecl INV_ChainCinematic(); // 0x00483340
const Unicode* __fastcall INV_SkipBracketTag(const Unicode* pString); // 0x004834A0
void __cdecl INV_LoadUiRecords(); // 0x004835B0
int __fastcall INV_IsInPlayerInvRect(int nX, int nY); // 0x00483AB0
void __stdcall INV_DrawItemSockets(D2UnitStrc* item, D2InventoryGridInfoStrc* grid, int x, int y); // 0x00483E40
void __stdcall INV_DrawUnitInventory(D2UnitStrc* pUnit); // 0x00483FF0
void __cdecl INV_DrawEquippedItems(); // 0x004845A0
void __stdcall INV_BuildItemDamageText(D2UnitStrc* pItem, Unicode* pBuffer); // 0x00485410
void __stdcall INV_AppendDefense(D2UnitStrc* pUnit, D2UnitStrc* pItem, Unicode* pText); // 0x00485EE0
int __fastcall INV_IsInNpcPanelRect(int nX, int nY); // 0x00486E10
void __stdcall INV_NpcPanelMouseMove(SMSGHANDLER_PARAMS* pMsg); // 0x00486EF0
void __stdcall INV_UpdateInventoryHover(SMSGHANDLER_PARAMS* pMsg); // 0x004873A0
void __cdecl INV_ResetHover(); // 0x00487990
void __stdcall INV_SelectItemPageTab(unsigned char nTab); // 0x00487A10
void __cdecl INV_SetNpcStateTrade(); // 0x00487B80
void __cdecl INV_SetupPanelButtons(); // 0x00487ED0
void __fastcall INV_DrawGold(int nType); // 0x00488100
void __cdecl INV_DrawNpcShopPanel(); // 0x00488400
void __cdecl INV_DrawButtonHoverText(); // 0x004886C0
void __stdcall INV_NpcShopMouseMoveMsg(SMSGHANDLER_PARAMS* pMsg); // 0x004889D0
void __cdecl INV_RestoreSelectedShopButton(); // 0x00488F10
int __stdcall INV_InvRectClickMsg(SMSGHANDLER_PARAMS* pMsg); // 0x00489060
int __stdcall ROSTERPETS_HandleRectClick(SMSGHANDLER_PARAMS* pMsg); // 0x004890B0
void __stdcall INV_TradeMouseMoveMsg(SMSGHANDLER_PARAMS* pMsg); // 0x004894D0
void __stdcall INV_TradePanelMsg(SMSGHANDLER_PARAMS* pMsg); // 0x00489580
int __cdecl INV_IsInvPanelTradeMode(); // 0x00489840
void __fastcall CUNIT_DisableGoldButton(int nMode); // 0x004898A0
void __stdcall INV_StashMouseMoveMsg(SMSGHANDLER_PARAMS* pMsg); // 0x00489A30
void __stdcall INV_StashClickMsg(SMSGHANDLER_PARAMS* pMsg); // 0x00489AC0
void __cdecl INV_CloseCubePanel(); // 0x0048A050
void __stdcall INV_CubeClickMsg(SMSGHANDLER_PARAMS* pMsg); // 0x0048A190
void __fastcall INV_QuestCodeUpdate(int nCode); // 0x0048A540
int __cdecl INV_HasHoverItem(); // 0x0048A690
int __stdcall INV_IsCursorInRect(int nLeft, int nTop, int nRight, int nBottom); // 0x0048A790
void __stdcall INV_DrawUnitName(D2UnitStrc* pUnit); // 0x0048A7D0
void __cdecl INV_DrawPanelLabels(); // 0x0048A890
void __fastcall INV_DrawMercEquipHighlights(D2UnitStrc* pUnit); // 0x0048B3F0
void __stdcall INV_MercPanelClickMsg(SMSGHANDLER_PARAMS* pMsg); // 0x0048B680
void __stdcall INV_MercPanelHoverMsg(SMSGHANDLER_PARAMS* pMsg); // 0x0048BA50
void __fastcall INV_OpenRecipeScroll(const Unicode* wszName, int nUnused, int nArg); // 0x0048BBE0
void __stdcall INV_DrawRecipeScroll(); // 0x0048BC10
void __cdecl INV_FormatArgs(Unicode* pDest, const Unicode* pFormat, ...); // 0x0048BE80
void __fastcall INV_BuildItemName(D2UnitStrc* pItem, Unicode* pOut, int nMaxLen); // 0x0048C060
void __cdecl INV_DrawBookTooltip(); // 0x0048CFF0
void __fastcall INV_DrawSetItemTooltip(D2UnitStrc* pUnit); // 0x0048D1D0
void __cdecl INV_DrawTransmogrifyTooltip(); // 0x0048DB80
void __stdcall INV_HandlePanelClick(SMSGHANDLER_PARAMS* pMsg); // 0x004912A0
void __stdcall INV_GridClickMsg(SMSGHANDLER_PARAMS* pMsg); // 0x004917C0
int __stdcall WARDENCLIENT_HandlePanelAreaClick(SMSGHANDLER_PARAMS* pMsg); // 0x004922A0
void __fastcall VIEW_InitLifeColors(int nMode); // 0x00492F40
void __cdecl VIEW_DrawHelpFrameLowRes(); // 0x004943B0
void __cdecl VIEW_DrawHelpFrameHighRes(); // 0x004944F0
void __cdecl ROSTERPETS_DrawHelpColumn(); // 0x00494620
void __cdecl VIEW_DrawHelpLinesLowRes(); // 0x00494680
void __cdecl VIEW_DrawHelpLinesHighRes(); // 0x00494A00
void __cdecl VIEW_DrawHelpPanelCel(); // 0x00494E40
void __cdecl HIREABLES_CloseHelpUi(); // 0x00494FC0
void __cdecl HIREABLES_DrawHelpText(); // 0x00495410
void __cdecl HIREABLES_DrawHelpText2(); // 0x00495DC0
int __cdecl HIREABLES_AreBeltRowsShown(); // 0x004979E0
int __fastcall INV_CheckState(int nUnused, D2ClientStateStrc* pState, D2UnitStrc* pUnit, int nArg2); // 0x00498A20
void __fastcall VIEW_SetBeltSlotValue(int nX, int nArg); // 0x00498D50
void __cdecl VIEW_ResetBeltHover(); // 0x00498D60
int __fastcall AUTOMAP_IsCursorOverMiniPanelButton(SMSGHANDLER_PARAMS* pMsg); // 0x00498DC0
void __cdecl TEXT_LoadWaypointPanelCels(); // 0x0049C580
extern "C" void __cdecl TEXT_FreeWaypointCels(); // 0x0049C650
void __stdcall TEXT_FreeTextList(D2TextPanelListStrc* pList); // 0x0049D4D0
void __fastcall TEXT_PrintChatLine(const Unicode* wszText, char nColor); // 0x0049E3A0
void __fastcall TEXT_PrintPartyText(const Unicode* wszText, char nColor); // 0x0049E5C0
void __fastcall TEXT_HandleEventMessage(D2GSPacketSrv5A* pPacket); // 0x0049EB10
void __fastcall TEXT_ClearHoverText(D2PacketSize06Strc* pPacket); // 0x0049F8C0
struct D2TextHeaderStrc* __cdecl DLIGHTMAP_GetTextHeader(); // 0x0049F900
const Unicode* __fastcall TEXT_GetTextString(unsigned short nId); // 0x0049F910
void __fastcall TEXT_AcceptWordPacket(D2GSPacketSrv50* pPacket); // 0x0049FF60
void __fastcall TEXT_OpenTextData(D2UnitStrc* pUnit, D2ItemsTxt* pTextData); // 0x0049FF90
D2SplittedTextStrc* __stdcall TEXT_BuildTextLines(const unsigned short* wszText, int* pLineCount, unsigned short* pMaxLines); // 0x004A0320
void __fastcall TEXT_HandleNpcTextPacket(D2HoverTextPacketStrc* pPacket); // 0x004A1600
void __cdecl TEXT_ClearTextPanel(); // 0x004A1730
void __stdcall TEXT_KeyUpMsg(SMSGHANDLER_PARAMS* pMsg); // 0x004A1770
void __fastcall QUESTLOG_AcceptShortPacket(D2GSPacketSrv50* pPacket); // 0x004A28A0
int __stdcall QUESTLOG_IsMouseOnQuestButton(int nX, int nY); // 0x004A2970
void __stdcall TEXT_LoadQuestPage(int nPage, int bReset); // 0x004A3220
void __stdcall TEXT_QuestLButtonDownMsg(SMSGHANDLER_PARAMS* pMsg); // 0x004A3E40
void __fastcall QUESTLOG_SetQuestRecord(const D2Record42Strc* pRecord); // 0x004A40D0
void __stdcall TEXT_QuestLButtonUpMsg(SMSGHANDLER_PARAMS* pMsg); // 0x004A42A0
void __fastcall TEXT_MoveKeyConfigSelection(int nStep); // 0x004A45C0
int __stdcall TEXT_GetChanceToHit(int nAttackRate); // 0x004A7340
int __fastcall TEXT_SplitAtNewline(Unicode* wszText, Unicode** ppNext); // 0x004A7660
void* __fastcall SPELLSEL_GetSkillIconCel(D2SkillsTxt* pSkillsTxt); // 0x004A8C80
void __fastcall SPELLSEL_DrawSkillInfoBase(void* cell,D2SkillsTxt* skills,int owner,int charges,int state,int x,int y,int left); // 0x004A9690
void __cdecl SPELLSEL_UpdateSkillIcons(); // 0x004A9DF0
void __fastcall SPELLSEL_BuildSkillRows(D2UnitStrc* pUnit, int nStartX, int bLeft, int bNoSlots, int bNoDraw); // 0x004AA3A0
void __fastcall MONSTER_GetMonsterName(D2UnitStrc* pUnit, Unicode* wszName, int nLength, unsigned short nNameId); // 0x004ADEA0
int __fastcall MONSTER_IsSuperUniqueMonster(D2UnitStrc* pUnit); // 0x004AE3A0
void __fastcall MONSTER_HandleMonsterCommand(int nCommand, D2UnitStrc* pUnit, D2MonCommandStrc* pCommand); // 0x004AFF60
D2UnitStrc* __cdecl NPCMENU_GetInteractNpc(); // 0x004B1620
int __cdecl NPCMENU_GetUseItemMode(); // 0x004B1670
void __fastcall NPCMENU_SendNpcAction(int nArg); // 0x004B2370
void __fastcall NPCMENU_OnNpcPacketStoreSubId(D2GSPacketSrv50* pPacket); // 0x004B25C0
void __fastcall NPCMENU_CopyQuestBuffer(unsigned char* pBuffer); // 0x004B2620
void __fastcall NPCMENU_SetInvRequest(D2UnitStrc* pUnit); // 0x004B2640
void __fastcall NPCMENU_FinishPendingAction(int nUnitId); // 0x004B29E0
void __fastcall sub_004B2A00_FinishPendingAction(int nUnitId); // 0x004B2A00
void __fastcall sub_004B2A20_FinishPendingAction(int nUnitId); // 0x004B2A20
void __fastcall sub_004B2A40_FinishPendingAction(int nUnitId); // 0x004B2A40
void __fastcall sub_004B2A60_FinishPendingAction(int nUnitId); // 0x004B2A60
void __fastcall NPCMENU_ResetHoverForItem(int nUnitId); // 0x004B2A80
int __fastcall NPCMENU_GetTradeCostText(D2UnitStrc* pItem, int bService, int* pCost, Unicode* pText, int nMaxLength); // 0x004B2AD0
int __cdecl NPCMENU_IsNpcMenuActive(); // 0x004B2E20
int __fastcall NPCMENU_GetInteractNpcId(int* pLow); // 0x004B3230
D2BitBufferStrc* __cdecl MONSTER_GetQuestFlags(); // 0x004B32D0
int __cdecl NPCMENU_IsAnyDialogOpen(); // 0x004B34A0
int __cdecl NPCMENU_IsGambleShop(); // 0x004B3500
void __fastcall NPCMENU_FlagNpcEntries(D2GSPacketSrv91* pPacket); // 0x004B3510
extern "C" void __fastcall NPCMENU_ClearNpcInventoryAndSound(int nUnitId); // 0x004B3830
int __fastcall NPCMENU_HandleTradeClick(D2UnitStrc* pPlayer, D2UnitStrc* pItem, int nMode, int nX, int nY, int nArg, int bCheckTick, int bRepairAll); // 0x004B3870
void __fastcall sub_004B3C00_FinishPendingAction(int nUnitId); // 0x004B3C00
void __fastcall NPCMENU_CancelNpcAndFlag(int nUnitId); // 0x004B3D10
void __cdecl NPCMENU_CloseNpcShop(); // 0x004B3ED0
void __cdecl NPCMENU_CloseNpc2(); // 0x004B3FB0
void __cdecl NPCMENU_CloseNpcMenu(); // 0x004B3FE0
void __fastcall DIALOG_AddWidget(D2ClientDialogStrc* pDialog, void* pWidget, int nArg8, int nArgC); // 0x004B7C00
void __fastcall DIALOG_DestroyDialog(void* pRes); // 0x004B8020
void __fastcall DIALOG_DrawDialog(D2ClientDialogStrc* pDialog); // 0x004B8100
void __fastcall ROSTER_SetCtrlState(D2ClientDialogStrc* pCtrl, int nState); // 0x004B8370
void __cdecl MONSTER_BeginTradeWait(); // 0x004B8CB0
void __fastcall MONSTER_HandleTradePacket(const unsigned char* pPacket); // 0x004B8CF0
Unicode* __cdecl MONSTER_GetTradePartnerName(); // 0x004B9060
extern "C" void __cdecl MONSTER_SendState(); // 0x004B90B0
void __fastcall MONSTER_SetValue(unsigned long nValue, bool bFirst); // 0x004B90D0
int __cdecl MONSTER_GetSecondaryTradeGold(); // 0x004B90F0
int __cdecl MONSTER_GetPrimaryTradeGold(); // 0x004B9100
int __fastcall SOUNDINST_IsTypeOneSound(int nKey); // 0x004B9590
int __fastcall SOUNDINST_FindSoundHandle(int nHintId); // 0x004B9610
int __fastcall SOUNDINST_PlaySound(int nSoundId, D2UnitStrc* pUnit, int nDelay, int nArg3, int nArg4); // 0x004B9A00
void __fastcall SOUNDINST_SetValue(int nKey, int nValue); // 0x004B9B50
int __fastcall SOUNDINST_HasActiveHint(int nKey); // 0x004B9BE0
int __fastcall SOUNDINST_GetSoundIdByHandle(int nKey); // 0x004B9CA0
int __fastcall SOUNDINST_GetPosition(int nKey); // 0x004B9D50
int __fastcall SOUNDINST_CompareSounds(D2ClientSoundStrc* pA, D2ClientSoundStrc* pB, int bCompareFloat, int bCompareValue); // 0x004B9DA0
int __fastcall SOUNDINST_IsNearPlayer(D2UnitStrc* pUnit); // 0x004B9E10
int __fastcall SOUNDINST_HasUnitSound(D2UnitStrc* pUnit); // 0x004B9E90
void __fastcall SOUNDINST_UpdateSounds(unsigned int nTick); // 0x004BA020
void __fastcall SOUNDINST_UpdateUnitHint(int nSfxHandle, D2UnitStrc* pUnit, int bForce); // 0x004BA790
void __fastcall SOUNDINST_StopSound(int nHandle); // 0x004BA840
int __fastcall PANEL_CountLinesInView(D2TextPanelStrc* pPanel); // 0x004BE340
int __cdecl sub_004BF9B0_Return0(); // 0x004BF9B0
void __cdecl sub_004BF9C0_Nop(); // 0x004BF9C0
int __fastcall ITEM_GetDropSound(D2UnitStrc* pItem); // 0x004C1D60
int __fastcall ITEM_GetItemUseSound(D2UnitStrc* pItem); // 0x004C1E20
void __fastcall ITEM_SetUninterruptableState(D2UnitStrc* pUnit); // 0x004C21F0
int __fastcall ITEM_IsItemActionBlocked(D2UnitStrc* pUnit); // 0x004C2240
void __fastcall SKILLS_ClearUnitActionState(D2PacketSize06Strc* pPacket); // 0x004C51B0
void __fastcall SKILLS_ScaleUpDirection(int* pX, int* pY); // 0x004C5390
D2UnitStrc* __fastcall SKILLS_ScanFindUnit(D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nArg, int* pOut); // 0x004C5EB0
int __stdcall sub_004C6020_AlwaysOne(int nArg); // 0x004C6020
int __fastcall SKILLS_StartSkillOnUnit(D2UnitStrc* pUnit, D2ClientSkillArgsStrc* pArgs); // 0x004C6EB0
int __fastcall SKILLS_StartSkillAtPos(D2UnitStrc* pUnit, D2ClientSkillArgsStrc* pArgs); // 0x004C6F40
int __fastcall MISSILE_DoSkillWithTempTarget(D2UnitStrc* pUnit, int nSkillId, int nArg, D2UnitStrc* pTarget, int nX, int nY, unsigned short nMode); // 0x004CA060
void __fastcall UNITSND_PlayPlayerSpeech(D2UnitStrc* pUnit, unsigned short nStringId); // 0x004CB9C0
int __fastcall MISSILE_RollRange(D2SeedStrc* pSeed, int nMin, int nMax); // 0x004CC790
void __fastcall MISSILE_InitFromOwner(D2UnitStrc* pMissile, int nInitArg); // 0x004CC870
int __fastcall MISSILE_CltHitFlagOwner(D2UnitStrc* pMissile, D2UnitStrc* pUnit); // 0x004CCCA0
int __fastcall MISSILE_CltHitClearGlobals(D2UnitStrc* pMissile, D2UnitStrc* pUnit); // 0x004CCF00
void __fastcall MISSILE_InitMissileUnit(D2UnitStrc* pMissile, D2ActiveRoomStrc* pRoom, int nTargetX, int nTargetY, int nUnused); // 0x004CD0A0
D2UnitStrc* __fastcall MISSILE_SubmitMissileRequest(D2UnitStrc* pUnit, int nRequest, int nX, int nY, int nA, int nB); // 0x004CDB40
void __fastcall MISSILE_CreateBurstAt(D2UnitStrc* pUnit, int nX, int nY, int nCount, int nMissile, int nSkill, int nLevel, int nPerStep, int nMult); // 0x004CED60
D2StatListStrc* __fastcall PLRSKILLS_SetStateStat(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int nState, int nStatId, int nValue, int nLayer); // 0x004D9D70
extern "C" int __fastcall PLRSKILLS_GetSkillUseState(D2UnitStrc* unit,D2SkillStrc* skill); // 0x004D9FC0
extern "C" int __stdcall PARTICLE_GetGfxOffsetX(D2UnitStrc* pUnit); // 0x004DA0B0
int __fastcall GFXUTIL_GetCofLayerOverrideTransLvl(unsigned char* pData, int nComponent); // 0x004DB050
unsigned char* __fastcall GFXUTIL_GetLayerOrder(D2CellBlockStrc* pBlock, int nX, int nY); // 0x004DB110
int __fastcall GFXUTIL_GetCofLayerNewTransLvl(unsigned char* pData, int nComponent); // 0x004DB140
void __fastcall GFXUTIL_GetLayerInfo(D2UnitStrc* pUnit, int nUnitType, int nClassId, int nMode, unsigned int* pDirection, int* pIndex, int* pDirCount, int nSrcDirCount, int bSet); // 0x004DB2E0
int __fastcall GFXUTIL_GetBodyLocItemShift(D2UnitStrc* pUnit, int nBodyLoc, int nDefault); // 0x004DB570
int __fastcall GFXUTIL_InitMonsterCelContext(D2GfxDataStrc* pToken, int nArg40, int nArg0, unsigned char nComponent, int nMode, unsigned int dwCode0, D2CompEntryListStrc* pList, D2MonCompInfoStrc* pClassInfo, D2CompArgStrc* pArgRec, int nRow); // 0x004DBCF0
int __fastcall GFXUTIL_GetOverlayFrameCount(D2UnitStrc* pUnit, D2UnitOverlayStrc* pOverlay); // 0x004DBE20
void __fastcall GFXUTIL_GetUnitCelSize(D2UnitStrc* pUnit, int nArg40, int nArg0, unsigned int* pWidth, unsigned int* pHeight); // 0x004DBEA0
void __cdecl GFXUTIL_ClearFadeTimer(); // 0x004DC0A0
D2CltUnitEventStrc* __fastcall CUNITEVENT_AddCltUnitEvent(D2UnitStrc* pUnit, int nType, int nParam1, int nParam2, int nParam3, int nParam4, int nParam5); // 0x004DC110
int __fastcall CUNITEVENT_RunCltUnitEvents(int nType, D2UnitStrc* pUnit, D2UnitStrc* pOther, int nArg2); // 0x004DC210
void __fastcall sub_004DC7B0_DrawUnitByType(D2UnitStrc* pUnit, int nColor, int bForce); // 0x004DC7B0
void __fastcall SOUNDHDR_UpdateLevelSong(unsigned int dwTick); // 0x004DCAA0
void __fastcall ITEM_ShowTimedHint(int nSoundId, int nDelayA, int nDelayC, unsigned int nIndex, int nArgE, int nDelayF, int nArgG); // 0x004DCD40
void __stdcall DWALL_DrawCellTiles(D2ViewCellStrc* pCell, int nPass, D2ViewStrc* pView); // 0x004DEF80
void __fastcall WALL2_UpdateFadingTileLights(D2ViewStrc* pCtx); // 0x004DF1C0
int __cdecl SOUNDINST_IsSoundSystemInit2(); // 0x004DF870
void __cdecl SOUNDINST_ReleaseFinishedSlots(); // 0x004DF890
unsigned int __fastcall SOUNDINST_GetSlotSampleCount(D2SlotStrc* pSlot); // 0x004DF900
void __cdecl sub_004DF920_Nop(); // 0x004DF920
void __cdecl sub_004DF930_Nop(); // 0x004DF930
int __fastcall SOUNDINST_IsSlotPlaying(D2SlotStrc* pSlot); // 0x004DFA40
void __fastcall SOUNDINST_UpdateSoundSlot(D2SlotStrc* pSlot); // 0x004DFC20
D2SlotStrc* __fastcall SOUNDINST_PlaySlotSound(D2ClientSoundStrc* pObject); // 0x004E01B0
void __fastcall SKILLDESC_UpdateEnvironSounds(unsigned int dwTick); // 0x004E42E0
void __fastcall TEXT_AppendUndeadDamageBonus(D2UnitStrc* pUnused, Unicode* wszOut, int nUnused); // 0x004E48B0
void __fastcall SKILLDESC_AddSetPropText(D2UnitStrc* pUnit, Unicode* pOut, int nUnused, int bQuantity, int nState, int nState2, int nFlag, int bNewline); // 0x004E60A0
void __fastcall SKILLDESC_BuildPropText(D2UnitStrc* pItem, Unicode* wszText, int nUnused, int bFlag, const Unicode* wszExtra); // 0x004E6410
void __fastcall WARDENCLIENT_SetItemPropTexts(D2UnitStrc* pPlayer, D2UnitStrc* pItem, Unicode* nArg1, int nArg2); // 0x004E6560
void __fastcall MISSILE_AddSetStatePropText(D2UnitStrc* pUnit, D2UnitStrc* pItem, Unicode* nArg1, int nArg2); // 0x004E6680
void __fastcall TEXT_BuildItemPropTextB(D2UnitStrc* pItem, int nArg, int nArg2, Unicode* wszText, int nArg3, const Unicode* nArg4); // 0x004E6720
void __fastcall SKILLDESC_BuildItemPropText(D2UnitStrc* pItem, int nArg, int nArg2, Unicode* wszText, int nArg3, const Unicode* nArg4); // 0x004E67D0
void __fastcall SKILLDESC_BuildSocketFillerText(D2UnitStrc* pItem, Unicode* pBuffer, int nSize); // 0x004E6850
void __fastcall SKILLDESC_DrawTwoTexts(const Unicode* wszText1, const Unicode* wszText2, int nLeft, int nY, int nRight, int nColor1, int nColor2); // 0x004E9870
void __fastcall SKILLDESC_DrawSkillWeaponLine(D2UnitStrc* pUnit, D2SkillStrc* pSkill, D2SkillsTxt* pSkillsTxt, int nSkillLevel, int nLeft, int nY, int nRight); // 0x004EA010
void __fastcall SKILLDESC_ToggleStateOff(D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList); // 0x004F2440
void __cdecl OBJECTS_InitFunction70_Unused(); // 0x00587830
extern "C" D2MonLvlTxt* __fastcall MISSILES_GetMonLvlTxtRecord(int nLevel); // 0x005A0000
extern "C" int __fastcall SKILLS_GetSkillsTxtParam7(int nSkillId); // 0x005C8BC0
void __cdecl ITEMS_Nop(); // 0x0063A800
extern int gpFreeBlockSweep; // 0x007788C8
extern int gbBattleNetConnected; // 0x0077AC08
extern char gszModulePath[260]; // 0x007A0320
extern void* ghLaunchInstance; // 0x007A043C
extern int gnLaunchResult; // 0x007A0440
extern const char* gpszCaption_007A0450; // 0x007A0450
extern int gbConnectFailed; // 0x007A0460
extern char gszRealm[32]; // 0x007A0500
extern unsigned char gnCharClass; // 0x007A0522
extern int gdwUnloadCompleteTick; // 0x007A0524
extern int gbGameServerReady; // 0x007A0618
extern int gbPositionalSound; // 0x007A061C
extern int gbLeavingGame; // 0x007A0620
extern D2DrlgActStrc* gpAct; // 0x007A0634
extern int gnTownLevelId; // 0x007A063C
extern int gnViewDeltaX; // 0x007A0678
extern int gnViewDeltaY; // 0x007A067C
extern void* ghAccelerators; // 0x007A0708
extern int gbPlaybackRequested; // 0x007A277C
extern int gbRecordHandlerInstalled; // 0x007A2780
extern int gbRecordPlaying; // 0x007A2788
extern int gbLoadingAfterUnload; // 0x007A27B8
extern int gaUIVarStates[0x26]; // 0x007A27C0
extern int gnPanelOffsetX; // 0x007A2858
extern int gnPanelOffsetY; // 0x007A285C
extern int gbLoadingScreenActive; // 0x007A2868
extern D2CelFileStrc* gpLoadingScreen; // 0x007A2888
extern int gnLoadingFrame; // 0x007A2A6C
extern int gnPopUpTextX; // 0x007A2D20
extern int gnPopUpTextY; // 0x007A2D24
extern int gnHoverTextColor; // 0x007A2F30
extern int gnBeltUiRecordRow; // 0x007A5218
extern int gnAutomapWidth; // 0x007A5220
extern int gnSentBytes; // 0x007A6AF8
extern int gnSentPackets; // 0x007A6B00
extern void* gppRampTable; // 0x007B954C
extern void* gpBloodRemap; // 0x007BB384
extern int* gpSongTable; // 0x007BC99C
extern D2ClientCacheNodeStrc* gpCacheList; // 0x007BC9B8
extern unsigned int gdwCacheUsed; // 0x007BC9D0
extern int gnInvMouseX; // 0x007BCA4C
extern unsigned char gabInvHighlightColors[5]; // 0x007BCAD8
extern D2CelFileStrc* gpTradePanelCel; // 0x007BCB04
extern int gnInvMouseY; // 0x007BCBD8
extern unsigned char gnSelectedTab; // 0x007BCC04
extern int gdwNpcPanelDelayTick; // 0x007BCC08
extern int gbQuestTimerActive; // 0x007BCC10
extern unsigned int gnQuestTimerValue; // 0x007BCC14
extern unsigned long gdwQuestTimerTicks; // 0x007BCC18
extern D2CelFileStrc* gpHoradricCel; // 0x007BCC1C
extern D2CelFileStrc* gpMiniConvertCel; // 0x007BCC28
extern int gnSelectedShopButton; // 0x007BCC40
extern int gbNpcButtonHandled; // 0x007BCC48
extern int gbTradeAcceptedSelf; // 0x007BCD34
extern int gbTradeAcceptedOther; // 0x007BCE14
extern void* gpCelInvArmor; // 0x007BCE68
extern void* gpCelInvBelt; // 0x007BCE6C
extern void* gpCelInvBoots; // 0x007BCE70
extern void* gpCelInvHelmGlove; // 0x007BCE74
extern void* gpCelInvRingAmulet; // 0x007BCE78
extern void* gpCelInvWeapons; // 0x007BCE7C
extern void* gpCelInvChar6Tab; // 0x007BCE84
extern void* gpCelNpcInv; // 0x007BCE88
extern int gbPanelButtonDown; // 0x007BCE90
extern int gbBuySellPressed; // 0x007BCEA0
extern void** gpHirelingRecords; // 0x007BEEAC
extern D2CelFileStrc* gapHirelingIcons[7]; // 0x007BEEB0
extern int gbHelpUiOpened; // 0x007BEF00
extern void* gpPopBeltCel; // 0x007BEF10
extern void* gpBtnCel; // 0x007BEF7C
extern void* gpWaypointBackgroundCel; // 0x007BF071
extern void* gpWaypointActTabsCel; // 0x007BF075
extern void* gpWaypointIconCel; // 0x007BF079
extern char gbSent; // 0x007BF085
extern int gnWaypointCount; // 0x007BF08A
extern int gnWaypointEnabledCount; // 0x007BF08E
extern D2TextBoxStrc* gpTextBox; // 0x007BF0A4
extern int gnKeyConfigSelected; // 0x007C02B0
extern void* gpKeyConfigSliderCel; // 0x007C02BC
extern unsigned long gdwMessageTick; // 0x007C02C8
extern int gaHotkeySkills[16]; // 0x007C06C8
extern int gaHotkeyOwners[16]; // 0x007C0768
extern int gaHotkeyLeft[16]; // 0x007C07B8
extern int gbSkillSelectRight; // 0x007C07FC
extern int gnDialogCount; // 0x007C0E5C
extern void* gpListBoxSliderCel; // 0x007C546C
extern int gnEnvironLevelId; // 0x007C8C7C
extern int gnEnvironSoundHandle; // 0x007C8C80
extern int gnWeatherSoundHandle; // 0x007C8C84
extern int gnEnvironSoundId; // 0x007C8C88
extern int gnWeatherSoundId; // 0x007C8C8C
extern int gnEnvironAmbientId; // 0x007C8C90
extern unsigned int gnAmbientDelay; // 0x007C8C94
extern unsigned int gnAmbientTick; // 0x007C8C98
