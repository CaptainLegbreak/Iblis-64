#pragma once

// D2Client functions that many of the module's files call, declared once here.
// D2Client.h holds the module's records and globals; it has to come first.
//
// Eight units keep their own private declarations of these instead and don't include this header:
// GAME/Msg.cpp, UI/inv.cpp, UI/inv_004886C0.cpp, UI/inv_0048BC10.cpp, UI/inv_0048DD90.cpp,
// UI/UseItem.cpp, UNIT/Item.cpp and UNIT/UnitSnd.cpp. Their code depends on how many declarations
// precede it, and a header that grows changes that.

struct D2PoolSystemStrc;
struct D2ClientEntryStrc;
struct D2GSPacketSrv26;
struct D2GfxListNodeStrc;
struct D2HashedFileEntryStrc;
struct D2HashedFileStrc;
struct D2LoadingTimerStrc;
struct D2OptionEntryStrc;
struct D2OptionHeaderStrc;
struct D2SetItemsTxt;
struct D2SetsTxt;
struct D2SoundsTxt;
struct D2TextBoxStrc;
struct D2TextNodeStrc;
struct D2MonStats2Txt;
struct D2UniqueItemsTxt;
struct D2RosterInfoStrc;
struct D2MissileStrc;
struct D2MonTypeTxt;
union D2SeedStrc;
struct D2SkillDescTxt;
struct D2SoundEnvironTxtStrc;
struct D2UnitTargetStrc;
struct D2MissilesTxt;
struct D2UnitStrc;
struct D2GSPacketSrv61;
struct D2GSPacketSrv98;
struct D2GSPacketSrv42;
struct D2GSPacketSrv5E;
struct D2GSPacketSrv7D;
struct D2GSPacketSrv9C;
struct D2GSPacketSrv9D;
struct D2HirelingInfoStrc;
struct D2ItemStatCostTxt;
struct D2GSPacketSrv47;
struct D2GSPacketSrv48;
struct D2GSPacketSrv40;
struct D2GSPacketSrv5D;
struct D2GSPacketSrv8A;
struct D2GSPacketSrv58;
struct D2GSPacketSrv3F;
struct D2SkillsTxt;
struct D2TileLightCtxStrc;

void __fastcall GAME_CalcCdKeyChecksum(char* szKey, unsigned int* pChecksum); // 0x00449890
int __cdecl WINMAIN_PollMcpConnection(); // 0x00449B70
void __stdcall CHATDLG_SetCharLogonReceived(int nValue); // 0x00449C40
void __stdcall CHATDLG_SetCharDeleteReceived(int nValue); // 0x00449C60
void __stdcall CHATDLG_SetCharUpgradeReceived(int nValue); // 0x00449C80
void __stdcall CHATDLG_SetMcpPacket0BReceived(int nValue); // 0x00449C90
void __stdcall CHATDLG_SetMcpPacket0CReceived(int nValue); // 0x00449CC0
void __stdcall CHATDLG_SetMcpTexts(int nResult, const char* szText1, const char* szText2); // 0x00449D10
void __stdcall CHATDLG_SetMcpPacket0DReceived(int nValue); // 0x00449D90
void __stdcall CHATDLG_SetMcpPacket0FReceived(int nValue); // 0x00449DB0
void __stdcall CHATDLG_SetMcpServerAddressReceived(int nValue); // 0x00449DD0
void __stdcall CHATDLG_SetMcpCharLevel(int nValue); // 0x00449E30
void __stdcall CHATDLG_SetMcpCreateQueued(int nValue); // 0x00449E50
void __stdcall MCPCONNECT_SetPacket(const char* pData, int nSize); // 0x00449E70
int __fastcall WINMAIN_SendMcpJoinGame(const char* szName, const char* szRealm, unsigned short wRequestId); // 0x0044A4E0
int __fastcall WINMAIN_SendMcpPacket08(const char* szText, unsigned short wRequestId); // 0x0044A680
int __fastcall WINMAIN_SendMcpPacket09(const char* szText, unsigned short wRequestId); // 0x0044A710
int __fastcall WINMAIN_SendMcpPacket0B(const char* szText1, const char* szText2); // 0x0044A870
int __fastcall WINMAIN_SendMcpPacket0C(const char* szText); // 0x0044A900
int __fastcall WINMAIN_SendMcpCharRank(const char* szName, int nB, int nC); // 0x0044AAE0
void __fastcall GAME_SetMcpChatCallback(void (__fastcall* pfnCallback)(void* pArg)); // 0x0044B220
int __stdcall WINMAIN_PollSystemPackets(int nUnused); // 0x0044BAD0
int __cdecl GAME_GetConnectFailed(); // 0x0044BBA0
int __stdcall WINMAIN_WaitConnect(int nUnused); // 0x0044BBB0
int __stdcall WINMAIN_PumpSystemPackets(int nUnused); // 0x0044BD20
int __cdecl GAME_GetAlwaysRun(); // 0x0044BE90
void __fastcall GAME_SetStandStillHeld(int nValue); // 0x0044BEA0
unsigned short __cdecl GAME_GetClickFlags(); // 0x0044BEC0
int __cdecl GAME_GetLeftClickState(); // 0x0044BF00
int __cdecl GAME_GetRightClickState(); // 0x0044BF10
int __cdecl GAME_IsLeftClickRepeating(); // 0x0044BFE0
void __cdecl GAME_StartClick(); // 0x0044C000
void __cdecl GAME_ResetLeftClick(); // 0x0044C060
void __cdecl GAME_StartRightClick(); // 0x0044C2C0
void __cdecl GAME_InitRooms(); // 0x0044C750
void __cdecl GAME_UpdateGameState(); // 0x0044C790
void __stdcall GAME_DestroyWindowAndGfx(int nArg1, int nArg2, int nArg3); // 0x0044C850
void __fastcall GAME_SetCinematicExit(int nValue); // 0x0044C860
void __cdecl GAME_FreeWeather(); // 0x0044C880
void __cdecl GAME_ReleaseGameState(); // 0x0044C890
void __cdecl GAME_AverageFrameCounters(); // 0x0044CCE0
void __cdecl GAME_TickKeepAlive(); // 0x0044CD70
void __cdecl GAME_UpdateKeyState(); // 0x0044CE90
void __cdecl GAME_SetCinematicPlayed(); // 0x0044D510
void __cdecl GAME_RequestExit(); // 0x0044D520
void __fastcall GAME_SetPlayCinematic(int nValue); // 0x0044D530
int __fastcall GAME_RunInitHandlers(void* pArg); // 0x0044D9F0
int __cdecl GAME_IsExitPending(); // 0x0044DA30
void __cdecl GAME_ResetMouseButtons(); // 0x0044DA70
int __cdecl GAME_GetSkippedFrames(); // 0x0044DAF0
int __cdecl GAME_GetTickCounter2(); // 0x0044DB00
int __cdecl GAME_GetConnectionType(); // 0x0044DB30
void __fastcall GAME_ExtendDelay(int nDelay); // 0x0044DB40
void __cdecl GAME_ReadColorFlag(); // 0x0044DBE0
int __cdecl GAME_GetColorFlag(); // 0x0044DC60
void __fastcall GAME_SetDifficulty(unsigned char nDifficulty); // 0x0044DC70
void __fastcall GAME_SetExpansion(unsigned char nValue); // 0x0044DC80
void __fastcall GAME_SetLadderFlag(int nValue); // 0x0044DC90
unsigned char __cdecl GAME_GetDifficulty(); // 0x0044DCD0
void __cdecl GAME_ExitForCinematic(); // 0x0044DD60
int __fastcall GAME_IsTimerExpired(D2LoadingTimerStrc* pTimer); // 0x0044DFF0
void __cdecl GAME_InitGameState(); // 0x0044E200
void __fastcall GAME_ShowLoadingMessage(int nError); // 0x0044E380
void __cdecl GAME_SetDifficultyFlags(); // 0x0044EC80
int __stdcall COMCALLBACK_LoadLngString(int nId, char* szBuffer, unsigned int nSize); // 0x004512C0
int __cdecl GAME_LoadLngModule(); // 0x00451330
void __cdecl RECORD_WriteRecordFile(); // 0x00451620
void __cdecl RECORD_StartPlayback(); // 0x004518E0
void __stdcall RECORD_RecordHandler(int nArg1, int nArg2, int nArg3); // 0x00451920
void __cdecl RECORD_InstallRecordHandler(); // 0x00451940
void __cdecl RECORD_SetRecordPlaying(); // 0x00451970
int __cdecl RECORD_IsReplayActive(); // 0x00451990
void __cdecl RECORD_ToggleRecordPlayback(); // 0x004519A0
int __cdecl GAME_PushRegisterState(); // 0x00451F10
void __cdecl GAME_DrawPopUpText(); // 0x00453060
void __cdecl UI_DrawProgressiveStates(); // 0x00453470
int __fastcall UI_GetUIVarUnchecked(int nUIVar); // 0x00453A90
void __cdecl UI_DisableUIVarDelay(); // 0x00453AC0
void __cdecl UI_EnableUIVarDelay(); // 0x00453AD0
void __cdecl UI_StartUIVarDelay(); // 0x00453AE0
void __cdecl UI_FreePlayerUI(); // 0x00453DE0
void __cdecl UI_CancelCursorItemUse(); // 0x00453EC0
void __fastcall UI_OpenGoldPanel(int nMode); // 0x00454150
void __cdecl GAME_LoadLoadingPalette(); // 0x00454740
void __fastcall UICloseLoadScreen(); // 0x004547B0
int __cdecl UI_TickElapsed(); // 0x00454850
void __cdecl UI_RegisterKeyConfigHandlers(); // 0x00454980
void __cdecl GAME_LoadLoadingScreen(); // 0x00456550
void __cdecl UI_ShutdownUI(); // 0x00456D80
void __fastcall SKILLS_InitGfxCaches(D2PoolSystemStrc* pMemPool, int bCelPool); // 0x00457300
void __fastcall AUTOMAP_FreeCaches(int nArg); // 0x00457420
void __fastcall sub_00457440_Nop(int nResolution); // 0x00457440
int __fastcall MONSTERUNIQUE_CheckMonStatsFlag(int nMonsterId, int nFlag); // 0x00457490
void __cdecl AUTOMAP_UpdateAutomapLayout(); // 0x00457520
int __fastcall AUTOMAP_SetAutomapFade(int nFade); // 0x004576F0
int __cdecl AUTOMAP_GetAutomapCenters(); // 0x00457740
int __fastcall AUTOMAP_SaveAutomapCenters(int nValue); // 0x00457750
int __cdecl AUTOMAP_GetAutomapParty(); // 0x004577B0
int __cdecl AUTOMAP_GetAutomapPartyNames(); // 0x004577E0
void __cdecl AUTOMAP_ResetAutomapCells(); // 0x00458680
void __cdecl AutoMapUpdate(); // 0x00459020
void __cdecl AUTOMAP_PaintAutomap(); // 0x00459700
void __cdecl AUTOMAP_DrawGameInfoLines(); // 0x00459E90
void __cdecl AUTOMAP_DrawStringLine(); // 0x00459FF0
void __cdecl AUTOMAP_DrawLevelName(); // 0x0045A050
void __cdecl AUTOMAP_DrawVersionLine(); // 0x0045A0A0
void __cdecl AUTOMAP_DrawLocalIpLine(); // 0x0045A120
void __cdecl AUTOMAP_DrawDifficultyLine(); // 0x0045A190
void __cdecl AUTOMAP_InitAutomapColors(); // 0x0045A620
int __cdecl UI_GetAutomapMode(); // 0x0045A710
void __cdecl AUTOMAP_DrawAutomapUnits(); // 0x0045AC90
int __cdecl UI_GetPanelSlideMode(); // 0x0045AE90
void __fastcall PLAYER_SetPanelSlide(int nMode); // 0x0045AEA0
void __fastcall AUTOMAP_ScreenToMap(int* pX, int* pY); // 0x0045AFF0
void __fastcall GFX_ClearPendingAction(D2UnitStrc* pUnit); // 0x0045C470
void __stdcall UI_DrawCelPair(int bFirst); // 0x0045FBC0
void __fastcall PLAYER_SetCinematicExpansion(int bExpansion); // 0x00460480
int __cdecl UI_RunPopup(); // 0x00460500
int __cdecl UI_RunPopup2(); // 0x004605A0
int __cdecl UI_RunOkCancel(); // 0x00460680
int __fastcall PLAYER_IsInAuraRange(D2SkillStrc* pSkill, D2UnitStrc* pTarget, int* pRange, int* pDistance); // 0x00461AC0
unsigned char __stdcall AUTOMAP_GetItemComponent(D2UnitStrc* pUnit, D2UnitStrc* pItem); // 0x00462EE0
int __fastcall CUNIT_GetMonsterBaseId(D2UnitStrc* pUnit); // 0x00463860
D2UnitStrc* __fastcall CUNIT_FindServerSideUnit(unsigned int nUnitId, int nUnitType); // 0x004639B0
void __cdecl CUNIT_ClearUnitTables(); // 0x00463C70
D2UnitStrc* __cdecl CUNIT_GetPlayerUnit(); // 0x00463DD0
D2UnitStrc* __cdecl CUNIT_GetPlayerUnit2(); // 0x00463DE0
int __cdecl CUNIT_IsPlayerDeadOrMissing(); // 0x00463DF0
int __fastcall CUNIT_GetBasePalShiftIndex(D2UnitStrc* pUnit); // 0x00463E50
int __fastcall CUNIT_GetPalShiftIndex(D2UnitStrc* pUnit); // 0x00463EB0
void __fastcall CUNIT_SetTargetByGUID(D2UnitStrc* pUnit, int nUnitType, unsigned int nUnitId); // 0x004643F0
D2ActiveRoomStrc* __cdecl CUNIT_GetPlayerRoom(); // 0x004646A0
void __cdecl CUNIT_UpdateObjectsForPeriod(); // 0x004646C0
void __fastcall CUNIT_MarkUnitDead(D2UnitStrc* pUnit); // 0x00464810
int __fastcall CUNIT_IsDeadOrDying(D2UnitStrc* pUnit); // 0x00464820
void __fastcall CUNIT_FreeLight(D2UnitStrc* pUnit); // 0x00464930
void __fastcall CUNIT_SetOverlayWithSound(D2UnitStrc* pUnit, int nOverlay, int nArg); // 0x00464E50
void __fastcall CUNIT_SetUnitPosition(D2UnitStrc* pUnit, int nX, int nY, int nFlags); // 0x004654C0
void __cdecl CUNIT_FreeAllUnits(); // 0x004659C0
void __cdecl CUNIT_ResetUnitTables(); // 0x00465AA0
void __fastcall CUNIT_RemoveClientSideUnit(unsigned int nUnitId, int nUnitType); // 0x00465EE0
void __fastcall CUNIT_RemoveServerSideUnit(unsigned int nUnitId, int nUnitType); // 0x00465F00
D2UnitStrc* __fastcall CUNIT_AllocClientUnit(unsigned int nUnitId, int nClassId, int nX, int nY, int nUnitType, int nArg5); // 0x004661C0
D2UnitStrc* __fastcall CUNIT_CreatePlayerUnit(unsigned int nUnitId, int nClassId, int nX, int nY, char* szName); // 0x00466200
D2UnitStrc* __fastcall CUNIT_CreateObjectUnit(unsigned int nUnitId, int nClassId, int nX, int nY, int nUnitType, int nArg5, int nArg6, unsigned char nInteractType); // 0x00466300
void __fastcall VIEW_SpawnRoomPresets(D2ActiveRoomStrc* pRoom); // 0x00466820
int __cdecl SELECT_GetHoverMonClassId(); // 0x00466DC0
int __cdecl SELECT_GetHoverClassId(); // 0x00466DD0
void __cdecl SELECT_ClearSelection(); // 0x00466FE0
void __cdecl SELECT_UnlockHover(); // 0x00466FF0
void __fastcall CURSOR_ResetCursorState(int nArg, int nArg2); // 0x00468040
void __fastcall CURSOR_SetCursorItemState(D2UnitStrc* pItem); // 0x00468070
void __cdecl CURSOR_ShutdownCursor(); // 0x00468170
void __cdecl CURSOR_DrawCursor(); // 0x004684C0
int __cdecl sub_00468730(); // 0x00468730
int __cdecl sub_00468740(); // 0x00468740
int __cdecl CURSOR_GetCursorState(); // 0x00468830
void __cdecl CMDTBL_ShowBelt(); // 0x00468F00
void __fastcall CMDTBL_ResetKeyConfig(int nArg); // 0x00469A60
unsigned short __fastcall CUNIT_GetHotkeyBinding(int nA, int nB); // 0x00469AA0
void __cdecl CMDTBL_SaveHotkeys(); // 0x00469D20
void __cdecl CMDTBL_SaveAndBindHotkeys(); // 0x00469D40
int __fastcall CUNIT_HasHotkeyBinding(int nA, int nB); // 0x00469D90
void __fastcall VIEW_StartTimedBox(int nFadeIn, int nHold, int nFadeOut, int nLevelId, int bForce); // 0x0046AE50
int __stdcall ROSTERPETS_GetPulseColor(unsigned char* pRed, unsigned char* pGreen, unsigned char* pBlue); // 0x0046BD50
void __fastcall VIEW_ApplyDenOfEvilRoom(D2ActiveRoomStrc* pRoom); // 0x0046BE60
void __cdecl VIEW_UpdateTimers(); // 0x0046BEB0
void __fastcall VIEW_CheckThroneLevel(D2ActiveRoomStrc* pRoom); // 0x0046BF30
void __cdecl VIEW_ResetLevelEffects(); // 0x0046BF90
void __fastcall VIEW_StartTimerDelay(int nDelay); // 0x0046BFD0
void __cdecl CUNIT_DrawCountdown(); // 0x0046C060
void __fastcall VIEW_PopulateRoom(D2ActiveRoomStrc* pRoom); // 0x0046C460
void __fastcall GFX_RemoveAiTargetUnit(D2UnitStrc* pUnit); // 0x0046C700
void __cdecl CUNIT_ClearAiTargets(); // 0x0046D750
int __fastcall GFX_GetConvertedUnitType(D2UnitStrc* pUnit); // 0x0046D9F0
D2HashedFileEntryStrc* __stdcall GFX_FindHashedEntry(D2HashedFileStrc* pTable, const char* szPath); // 0x0046DC40
void __fastcall GFX_DrawProgressiveStateOverlays(D2UnitStrc* pUnit, int nOverlay, int nX, int nY); // 0x0046E1B0
D2GfxListNodeStrc* __fastcall GFXUTIL_FindGfxListNode(D2UnitStrc* pUnit, int nId, int nMode); // 0x0046E5A0
void __fastcall GFX_FreeGfxData(D2UnitStrc* pUnit); // 0x0046EC10
void __fastcall GFX_FreeGfxNodes(D2UnitStrc* pUnit); // 0x0046EC80
void __fastcall GFX_PruneGfxNodes(D2UnitStrc* pUnit); // 0x0046ECE0
int __fastcall GFX_DrawItemCel(D2UnitStrc* pItem, int nX, int nY); // 0x0046EE80
D2GfxMotionStrc* __fastcall GFX_GetGfxMotion(D2UnitStrc* pUnit); // 0x0046F060
void __fastcall AUTOMAP_RemoveUnitOverlay(D2UnitStrc* pUnit, int nArg, int nValue); // 0x0046F0C0
void __fastcall GFX_ClearGfxBytes(D2UnitStrc* pUnit, int nComponent); // 0x0046F280
int __cdecl UI_GetGfxMemory(); // 0x0046F980
int __cdecl UI_GetCofMemoryUsed(); // 0x0046F990
int __cdecl UI_GetCofMemoryLimit(); // 0x0046F9A0
void __fastcall GFX_AddUnitOverlay(D2UnitStrc* pUnit, int nOverlay, int nArg3, int nArg4, int nArg5, int nArg6, int nArg7, int nArg8); // 0x00470390
void __fastcall GFX_RefreshUnitGfx(D2UnitStrc* pUnit, int nArg); // 0x00470610
void __cdecl GFX_InitWeather(); // 0x00472320
void __cdecl GFX_FreeWeather(); // 0x004723C0
void __cdecl GFX_FreeWeatherCels(); // 0x00472BD0
void __fastcall sub_00473C90_SetGlobal(int nValue); // 0x00473C90
void __cdecl sub_00473CE0_Nop(); // 0x00473CE0
void __cdecl sub_00473CF0_Nop(); // 0x00473CF0
void __fastcall GFX_SetWeatherPhase(int nPhase); // 0x00473D00
int __fastcall DLIGHTMAP_GetDistance(int nDX, int nDY); // 0x00474080
void __cdecl DLIGHTMAP_ScanGridCollision(); // 0x004756D0
void __cdecl DLIGHTMAP_FreeAllLights(); // 0x004758D0
unsigned char* __stdcall GFX_BuildLerpTable(unsigned int nCount, int nSteps); // 0x00475B80
unsigned char** __stdcall GFX_BuildLerpRowTable(unsigned int nCount, int nSteps); // 0x00475C40
unsigned char** __stdcall SCMD_BuildRampTable(unsigned int nSize, int nSteps); // 0x00475D30
void __cdecl VIEW_FreeLerpTables(); // 0x00475EF0
void __fastcall VIEW_FreeView(D2ViewStrc* pView); // 0x00475FD0
void __fastcall VIEW_GetViewOffset(D2ViewStrc* pView, int* pX, int* pY); // 0x004760C0
int __fastcall VIEW_GetViewShift(int* pX, int* pY); // 0x00476AC0
void __fastcall ViewDraw2(D2ViewStrc* pView); // 0x00476BC0
void __cdecl PALSHIFT_AllocPalShiftEntries(); // 0x00476EA0
void __cdecl PALSHIFT_FreePalShifts(); // 0x00476FB0
void __cdecl VIEW_ToggleCacheStats(); // 0x00477C00
void __cdecl INV_CheckCacheStats(); // 0x00477C60
void __fastcall MSG_ShowProgressSteps(int nDone, int nTotal); // 0x00478160
void __fastcall MSG_SendHeaderOnly(char nValue); // 0x00478590
void __fastcall MSG_SendWord(unsigned char nCmd, unsigned short nArg); // 0x004785B0
void __fastcall MSG_SendTwoWords(char nHeader, short nArg1, short nArg2); // 0x004785D0
void __fastcall MSG_SendShorts(char nHeader, short nArg1, short nArg2, short nArg3); // 0x00478600
void __fastcall MSG_SendDword(char nHeader, int nArg); // 0x00478680
void __fastcall MSG_SendStrings(const unsigned char* pData); // 0x004787B0
void __fastcall ROSTERPETS_SetRosterEntry(int nKey, int nArg, int nType, int nValue); // 0x00478B10
D2ClientEntryStrc* __fastcall ROSTERPETS_FindEntry(int nKey); // 0x00478E40
int __fastcall ROSTERPETS_CountPets(D2UnitStrc* pOwner, int nPetType); // 0x00478EE0
int __fastcall ROSTER_GetPetLife(int nUnitId); // 0x00479080
int __fastcall ROSTERPETS_GetHirelingClassId(int nUnitId); // 0x00479120
int __fastcall ROSTER_GetPetType(int nUnitId); // 0x00479180
int __fastcall ROSTERPETS_IsOwnedByPlayer(D2UnitStrc* pUnit); // 0x004791B0
D2StoredUnitRecordStrc* __fastcall ROSTER_GetNextStoredUnit(D2StoredUnitRecordStrc* pEntry); // 0x004795A0
void __fastcall ROSTER_SetKillCount(int nUnitId, unsigned short nValue); // 0x00479B10
int __fastcall ROSTER_GetLevel(D2StoredUnitRecordStrc* pEntry); // 0x00479B90
D2StoredUnitRecordStrc* __fastcall ROSTER_FindRosterUnitById(int nUnitId); // 0x00479BB0
unsigned short __fastcall ROSTER_GetEntryIndex(D2StoredUnitRecordStrc* pEntry); // 0x00479BC0
unsigned short __fastcall ROSTER_LookupPartyNumber(D2UnitStrc* pUnit); // 0x00479C00
int __fastcall ROSTER_TestLootFlag(D2StoredUnitRecordStrc* pEntry); // 0x00479C20
int __fastcall ROSTER_TestMuteFlag(D2StoredUnitRecordStrc* pEntry); // 0x00479C60
int __fastcall ROSTER_TestSquelchFlag(D2StoredUnitRecordStrc* pEntry); // 0x00479CA0
int __fastcall ROSTER_TestHostileFlag(D2StoredUnitRecordStrc* pEntry); // 0x00479CE0
void __fastcall ROSTER_HandlePartyButton(D2StoredUnitRecordStrc* pEntry); // 0x00479EB0
void __cdecl ROSTER_SendLeaveParty(); // 0x00479FC0
int __fastcall ROSTER_IsHostileRelation(int nUnitId1, int nUnitId2); // 0x0047A070
int __fastcall ROSTER_GetRecordUnitId(D2StoredUnitRecordStrc* pRecord); // 0x0047A0C0
void __fastcall ROSTER_SetLifeAndLevel(int nUnitId, int nLife, unsigned short wLevelId); // 0x0047A0D0
void __fastcall ROSTER_SetPosition(int nUnitId, int nX, int nY); // 0x0047A100
int __fastcall ROSTER_GetPartyLife(int nUnitId); // 0x0047A150
int __fastcall ROSTER_IsNotSquelched(int nUnitId); // 0x0047A170
char* __fastcall ROSTER_GetUnitName(D2UnitStrc* pUnit); // 0x0047A210
void __fastcall ROSTER_SetPartyId(int nUnitId, unsigned short wPartyId); // 0x0047A330
void __fastcall ROSTER_SetPartyFlags(int nUnitId, unsigned char nFlags); // 0x0047A350
void __fastcall ROSTER_SetPvpFlags(int nUnitId1, int nUnitId2, unsigned short wFlags); // 0x0047A370
void __fastcall ROSTER_AddCorpse(int nUnitId, int nCorpseId); // 0x0047A3D0
void __fastcall ROSTER_DropCorpseEntry(int nUnitId, int nCorpseId); // 0x0047A490
int __fastcall ROSTER_CanLoot(int nUnitId1, int nUnitId2); // 0x0047A4F0
int __cdecl ROSTER_IsAnyoneHostile(); // 0x0047A560
int __fastcall ROSTER_IsHostileToPlayer(D2StoredUnitRecordStrc* pEntry); // 0x0047A5B0
int __fastcall ROSTER_IsPlayerHostile(D2StoredUnitRecordStrc* pEntry); // 0x0047A5E0
int __fastcall ROSTER_AllowsPlayerLoot(D2StoredUnitRecordStrc* pEntry); // 0x0047A610
int __fastcall ROSTER_PlayerAllowsLoot(D2StoredUnitRecordStrc* pEntry); // 0x0047A640
void __fastcall ROSTER_UpdateRosterUnit(int nUnitId, unsigned short wPartyId, unsigned short wLevel, int nUnused, int nPartyFlags); // 0x0047A850
int __cdecl CHAT_IsNumberDisplayEnabled(); // 0x0047A980
int __cdecl CHAT_HasClassOverride(); // 0x0047AA30
bool __cdecl CHAT_IsImeLanguage(); // 0x0047B010
void __stdcall CHAT_StepChatIndex(int nDelta); // 0x0047BA80
void __fastcall ESCMENU_LoadOptionCels(D2OptionHeaderStrc* pHeader, D2OptionEntryStrc* pEntries); // 0x0047DBB0
void __fastcall WARDENCLIENT_ToggleEscMenuUIState(int bSaveState, int nMenu); // 0x0047E090
int __cdecl MINIPANEL_IsAnyPanelOpen(); // 0x0047EA60
int __cdecl MINIPANEL_IsAnyLeftPanelOpen(); // 0x0047EB50
void __cdecl MINIPANEL_LoadResolution(); // 0x0047F1D0
int __cdecl ESCMENU_IsMouseInSlots(); // 0x0047F210
void __fastcall MINIPANEL_ShowPage2(D2OptionEntryStrc* pEntry, SMSGHANDLER_PARAMS* pMsg); // 0x0047F310
void __fastcall MINIPANEL_ShowPage3(D2OptionEntryStrc* pEntry, SMSGHANDLER_PARAMS* pMsg); // 0x0047F340
void __fastcall MINIPANEL_ShowPage4(D2OptionEntryStrc* pEntry, SMSGHANDLER_PARAMS* pMsg); // 0x0047F3A0
void __fastcall MINIPANEL_OpenPanel(D2OptionEntryStrc* pEntry, SMSGHANDLER_PARAMS* pMsg); // 0x0047F400
void __fastcall MINIPANEL_ShowPage0(D2OptionEntryStrc* pEntry, SMSGHANDLER_PARAMS* pMsg); // 0x0047F430
void __cdecl WARDENCLIENT_ActivatePendingModule(); // 0x00480230
void __fastcall GFX_RefreshPathTarget(D2UnitStrc* pUnit); // 0x00480420
void __cdecl UNITMODE_StopAllSounds(); // 0x00481830
void __cdecl sub_00481850_Nop(); // 0x00481850
void __cdecl SOUNDHDR_TickSound(); // 0x00482C20
void __fastcall INV_UpdateAuxBattleNetAddress(int nIndex); // 0x00482CA0
unsigned char __cdecl INV_IsCinematicBusy(); // 0x00483350
D2SetsTxt* __fastcall DATATBLS_GetSetsTxtRecord(int nSetId); // 0x00483410
D2SetItemsTxt* __fastcall DATATBLS_GetSetItemsTxtRecord(int nIndex); // 0x00483440
void __cdecl INV_LoadUiRecords(); // 0x004835B0
void __cdecl INV_InitColorTable(); // 0x00483960
int __fastcall INV_IsInPlayerInvRect(int nX, int nY); // 0x00483AB0
int __cdecl INV_GetPanelX(); // 0x00486AE0
int __cdecl INV_CheckTradeClickDelay(); // 0x00486D10
int __fastcall INV_IsInNpcPanelRect(int nX, int nY); // 0x00486E10
void __cdecl INV_ResetHover(); // 0x00487990
void __stdcall INV_SelectItemPageTab(unsigned char nTab); // 0x00487A10
int __cdecl INV_ResetNpcButtons(); // 0x00487BE0
int __cdecl INV_CanUseCursor(); // 0x004888C0
void __fastcall CUNIT_SetDialogState(int nState); // 0x004898D0
void __cdecl INV_CloseCubePanel(); // 0x0048A050
int __stdcall INV_IsCursorInRect(int nLeft, int nTop, int nRight, int nBottom); // 0x0048A790
void __stdcall INV_DrawUnitName(D2UnitStrc* pUnit); // 0x0048A7D0
void __cdecl INV_DrawPanelLabels(); // 0x0048A890
void __fastcall INV_DrawMercEquipHighlights(D2UnitStrc* pUnit); // 0x0048B3F0
void __stdcall INV_DrawIconNumber(int nValue, int nX); // 0x00493100
void __cdecl TEXT_LoadPopupHireling(); // 0x004939B0
int __cdecl HIREABLES_GetHelpMenuSetting(); // 0x004942D0
void __cdecl VIEW_DrawHelpFrameLowRes(); // 0x004943B0
void __cdecl VIEW_DrawHelpFrameHighRes(); // 0x004944F0
void __cdecl ROSTERPETS_DrawHelpColumn(); // 0x00494620
void __cdecl VIEW_DrawHelpLinesLowRes(); // 0x00494680
void __cdecl VIEW_DrawHelpLinesHighRes(); // 0x00494A00
void __cdecl VIEW_DrawHelpPanelCel(); // 0x00494E40
void __cdecl HIREABLES_CloseHelpUi(); // 0x00494FC0
void __fastcall WARDENCLIENT_DrawSkillInfo(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nX, int nY, int nArg); // 0x00496BE0
int __cdecl HIREABLES_AreBeltRowsShown(); // 0x004979E0
int __cdecl HIREABLES_GetBeltRowCount(); // 0x004979F0
void __cdecl PANEL_DrawDurabilityIcons(); // 0x00497FE0
void __cdecl PANEL_BeltHotkeyFirst(); // 0x00498C50
void __cdecl PANEL_BeltHotkeySecond(); // 0x00498C90
void __cdecl PANEL_BeltHotkeyThird(); // 0x00498CD0
void __cdecl PANEL_BeltHotkeyFourth(); // 0x00498D10
void __cdecl PANEL_SetBlackColour(); // 0x00499E30
void __cdecl PARTY_FreeRosterUnits(); // 0x0049A020
void __cdecl PARTY_RebuildRosterUnits(); // 0x0049A640
int __stdcall TEXT_IsMouseInRect(int nX, int nY, int nWidth, int nHeight); // 0x0049AA50
int __fastcall TEXT_GetCenteredStringX(unsigned short nStringIndex, int nCenterX); // 0x0049AAA0
void __cdecl TEXT_SendWaypointClose(); // 0x0049C6C0
void __fastcall TEXT_SaveTextDisplaySetting(unsigned long nValue); // 0x0049D570
void __fastcall TEXT_DrawTextList(D2TextBoxStrc* pTextBox, int nX, int nY); // 0x0049D8E0
void __fastcall TEXT_AddToHistory(D2TextNodeStrc* pSource); // 0x0049DBC0
void __cdecl TEXT_DrawMessageList(); // 0x0049DC40
void __cdecl TEXT_FreeMainTextBox(); // 0x0049E300
void __fastcall TEXT_HandleChatPacket(D2GSPacketSrv26* pPacket); // 0x0049F490
void __cdecl TEXT_DrawPanelFrame(); // 0x0049FA10
void __cdecl TEXT_FreeTextPanelCels(); // 0x0049FE10
void __fastcall GAME_SetResolution(int nResolution); // 0x0044BA20
int __fastcall GAME_GetUnitTypeOrInvalid(D2UnitStrc* pUnit); // 0x0044BE50
void __fastcall GAME_SetAlwaysRun(int bAlwaysRun); // 0x0044BE80
void __fastcall GAME_SetSkillDelayUntil(int nValue); // 0x0044CE40
int __fastcall GAME_IsTimerRunning(D2LoadingTimerStrc* pTimer); // 0x0044E040
int __fastcall GAME_GetUnitGUID(D2UnitStrc* pUnit); // 0x00451F50
D2MonStats2Txt* __fastcall UNITS_GetMonStats2TxtRecordFromMonsterId(int nMonsterId); // 0x00451FE0
int __fastcall UI_CloseUIVars(int bArg1, int nArg2); // 0x00456300
void __fastcall UIDrawLoadScreen(int bAdvanceFrame); // 0x004565E0
void __fastcall AUTOMAP_ResetBaseOffset(int bForce); // 0x00457640
int __fastcall CLIENTS_GetUnitX(D2UnitStrc* pUnit); // 0x0045ADF0
int __fastcall CLIENTS_GetUnitY(D2UnitStrc* pUnit); // 0x0045AE20
void __fastcall SCMD_HandleSystemPacket(unsigned char* pPacket, int nSize); // 0x0045C850
int __fastcall MONSTERREGION_CheckMonStats2Flag(int nMonsterId, int nFlag); // 0x004638A0
D2UnitStrc* __fastcall CUNIT_GetOwnerUnit(D2UnitStrc* pUnit); // 0x004639D0
int __fastcall CUNIT_IsPointInTileRect(D2UnitStrc* pUnit, int nX, int nY); // 0x00463EE0
void __fastcall CUNIT_UpdateAttackableFlag(D2UnitStrc* pUnit); // 0x004647D0
D2UnitStrc* __fastcall CUNIT_GetPathTargetUnit(D2UnitStrc* pUnit); // 0x004648F0
D2UnitStrc* __fastcall CUNIT_SpawnPresetUnit(int nClassId, int nX, int nY, int nUnitType, int nArg); // 0x00466730
void __fastcall CUNIT_RemoveInventoryUnits(D2UnitStrc* pUnit, int bCheckOwner); // 0x00466CB0
void __fastcall SELECT_RefreshHoverUnit(D2UnitStrc* pUnit); // 0x00467A70
void __stdcall CURSOR_HandleButtonDown(SMSGHANDLER_PARAMS* pMsg); // 0x00467F20
int __fastcall MONSTERUNIQUE_TestMonModeFlag(int nMonsterId, int nMode); // 0x0046C140
void __stdcall GFX_DrawUnitOverlays(D2UnitStrc* pUnit, unsigned int nColor, int bFront, int nX, int nY, int bLift); // 0x0046E300
void __fastcall GFX_LoadGlobalHashedFile(unsigned char nIndex); // 0x0046F310
void* __fastcall GFX_LoadUnitGfxNode(D2UnitStrc* pUnit, int nWeaponClassId, int nIndex); // 0x0046FA80
void __fastcall GFX_PreloadTick(int bAsync); // 0x00470350
void __fastcall SCMD_GetRoomLight(D2ActiveRoomStrc* pRoom, int* pIntensity, unsigned char* pRed, unsigned char* pGreen, unsigned char* pBlue, int bLevelLight); // 0x00474550
unsigned char* __fastcall PALSHIFT_GetPalShift(D2UnitStrc* pUnit); // 0x00477530
void __fastcall MSG_SendDwords3(unsigned char nHeader, unsigned int d1, unsigned int d5, unsigned int d9); // 0x004786D0
void __fastcall MSG_SendFourDwords(char nCommand, int nUnitId, int nArg1, int nArg2, int nArg3); // 0x00478700
int __fastcall ROSTERPETS_FindPetIdByOwner(D2UnitStrc* pUnit, int nType, int bAny); // 0x00478F20
int __fastcall ROSTERPETS_FindRosterIndex(int nUnitId); // 0x00479150
void __fastcall ROSTER_SetPortalIds(int nUnitId, int nA, int nB); // 0x0047A270
void __fastcall ESCMENU_CloseMenus(int bRestore); // 0x0047E200
int __fastcall WARDENCLIENT_InitWarden(int nValue); // 0x004803C0
int __fastcall UNITMODE_SetPathTargetPos(D2UnitStrc* pUnit, int nX, int nY); // 0x004804A0
void __fastcall UNITMODE_SetPosition(D2UnitStrc* pUnit, unsigned short nX, unsigned short nY, int nMode, int nTargetX, int nTargetY); // 0x004804E0
int __fastcall UNITMODE_SetPathTargetUnit(D2UnitStrc* pUnit, int nUnitType, int nUnitId); // 0x00480780
void __fastcall UNITMODE_SetModeOverlay(D2UnitStrc* pUnit, int nMode); // 0x00480D20
void __fastcall UNITMODE_SetUnitMode(D2UnitStrc* pUnit, int nMode); // 0x00480E70
D2UniqueItemsTxt* __fastcall DATATBLS_GetUniqueItemsTxtRecord(int nIndex); // 0x00483470
int __fastcall AUTOMAP_IsCursorOverMiniPanelButton(SMSGHANDLER_PARAMS* pMsg); // 0x00498DC0
int __fastcall UI_SetUIVar(unsigned int nUIVar, unsigned int nState, int nArg); // 0x00455F20
D2UnitStrc* __fastcall CUNIT_FindClientUnit(unsigned int nUnitId, int nUnitType); // 0x00463990
int __fastcall GAME_GetUIVarState(unsigned int nUIVar); // 0x004538D0
int __cdecl GAME_IsExpansion(); // 0x0044DCC0
void __fastcall MSG_SendTwoDwords(unsigned char nHeader, unsigned int d1, unsigned int d5); // 0x004786A0
D2CelFileStrc* __fastcall GAME_LoadUiCelFile(const char* szFile); // 0x004520C0
int __fastcall SCMD_RunMessageLoop(int (__stdcall* pfnIdle)(int)); // 0x00451BB0
void __cdecl TEXT_ResetTextBox(); // 0x0049F960
void __fastcall GAME_SetInteractDeadline(int nValue); // 0x0044DAD0
void __fastcall GFX_FillGfxEntries(D2UnitStrc* pUnit, unsigned char nValue); // 0x0046F020
int __cdecl GAME_GetCurrentTime(); // 0x0044DAA0
D2UnitStrc* __cdecl CURSOR_GetCursorItem(); // 0x004680A0
int __cdecl AUTOMAP_GetAutomapFade(); // 0x004576C0
D2RosterInfoStrc** __fastcall ROSTER_GetRosterInfoList(int nUnitId); // 0x0047A310
void __cdecl GAME_SetClickHandled(); // 0x0044BEF0
int __fastcall GAME_DispatchMcpPacket(const unsigned char* pPacket, unsigned int nSize); // 0x0044B190
int __cdecl GAME_GetSkillDelayUntil(); // 0x0044CE50
void __fastcall CUNIT_ClearHotkeyBinding(int nId, int nB); // 0x00469D70
void __fastcall VIEW_UnitRequest25A(D2UnitStrc* pUnit); // 0x0046B3C0
void __fastcall VIEW_SpawnMissileAtObject(D2UnitStrc* pUnit); // 0x0046B530
void __fastcall VIEW_SpawnBrDeathControl(D2UnitStrc* pUnit); // 0x0046B680
void __fastcall VIEW_SpawnMephistoDeath(D2UnitStrc* pUnit); // 0x0046B9A0
void __fastcall VIEW_SpawnAndarielDeath(D2UnitStrc* pUnit); // 0x0046BA50
void __fastcall VIEW_PlayerRequestAtUnit15B(D2UnitStrc* pUnit); // 0x0046BA90
void __fastcall VIEW_PlayerRequestAtUnit161(D2UnitStrc* pUnit); // 0x0046BB10
void __fastcall VIEW_PlayerRequestAtUnit16B(D2UnitStrc* pUnit); // 0x0046BB90
void __fastcall VIEW_SpawnIzualDeath(D2UnitStrc* pUnit); // 0x0046BC10
int __fastcall UI_SetTimerUnitId(D2UnitStrc* pUnit); // 0x0046BC70
void __fastcall VIEW_RequestAtMonster220(D2UnitStrc* pUnit); // 0x0046BC90
void __fastcall GFX_RemoveOverlays(D2UnitStrc* pUnit); // 0x0046F170
void __fastcall GFX_GetUnitCelOffsets(D2UnitStrc* pUnit, int nComponent, int* pOffsetX, int* pOffsetY); // 0x004706E0
void __fastcall GFX_StartLightning(int nArg); // 0x00472C50
void __cdecl VIEW_ClearGlobals(); // 0x00476AF0
int __cdecl DLIGHTMAP_GetRenderMode(); // 0x00477730
int __cdecl UNITMODE_GetPlayerLevelId(); // 0x00481780
int __cdecl SOUNDHDR_GetSongMin(); // 0x004817F0
int __cdecl SOUNDHDR_GetSongMax(); // 0x00481800
int __cdecl sub_00481810(); // 0x00481810
D2SoundEnvironTxtStrc* __fastcall SOUNDHDR_GetSoundEnvironTxtRecord(int nEnvironId); // 0x00481920
int __cdecl TEXT_CloseMessageLogCallback(); // 0x004A0030
void __cdecl TEXT_CloseTextUnit(); // 0x004A0880
void __fastcall TEXT_DrawUnitHoverText(D2UnitStrc* pUnit); // 0x004A0B30
void __fastcall TEXT_DrawObjectHoverText(D2UnitStrc* pUnit); // 0x004A0D20
void __fastcall WARDENCLIENT_OpenTextPanel(unsigned short nStringId, int bSide, int bSound); // 0x004A1320
void __fastcall TEXT_ShowTextBox(unsigned short nStringId); // 0x004A1510
int __cdecl TEXT_Forward(); // 0x004A1760
void __cdecl QUESTLOG_UpdateQuestPage(); // 0x004A2300
void __cdecl QUESTLOG_LoadQuestPanelCels(); // 0x004A23D0
int __stdcall QUESTLOG_OpenQuestPanel(int nArg); // 0x004A26B0
int __fastcall QUESTLOG_CloseQuestText(void* pContext, int nArg, int nValue); // 0x004A27B0
int __stdcall QUESTLOG_IsMouseOnQuestButton(int nX, int nY); // 0x004A2970
void __fastcall QUESTLOG_SelectQuestPage(int nCondition); // 0x004A2C30
void __fastcall QUESTLOG_ClearCainFlag(D2UnitStrc* pUnit); // 0x004A2C70
void __fastcall QUESTLOG_ClearNihlathakFlag(D2UnitStrc* pUnit); // 0x004A2C90
void __fastcall QUESTLOG_ToggleQuestLog(int nMode); // 0x004A3FE0
int __fastcall TEXT_TestQuestCondition(int nCondition); // 0x004A4180
int __cdecl TEXT_GetMaxFirstEntry(); // 0x004A44C0
void __fastcall TEXT_ScrollKeyConfigList(int nStep); // 0x004A4500
int __stdcall TEXT_IsAbovePanelLine(int nX); // 0x004A4780
void __stdcall TEXT_UnregisterKeyConfigHandlers(int bReset); // 0x004A5D70
int __cdecl TEXT_IsMouseOnStatButton(); // 0x004A65E0
int __cdecl TEXT_IsMouseOnSkillButton(); // 0x004A6690
bool __stdcall TEXT_IsStatButtonHidden(int nArg); // 0x004A6A00
bool __stdcall TEXT_IsSkillButtonHidden(int nArg); // 0x004A6D50
D2SkillDescTxt* __fastcall TEXT_GetSkillDescTxtRecord(int nSkillId); // 0x004A89D0
int __fastcall SPELLSEL_FindSkill(D2UnitStrc* pUnit, int nSkillId); // 0x004A9A90
int __fastcall sub_004A9AE0_FindSkill(D2UnitStrc* pUnit, int nSkillId); // 0x004A9AE0
int __fastcall sub_004A9B30_FindSkill(D2UnitStrc* pUnit, int nSkillId); // 0x004A9B30
int __fastcall sub_004A9B80_FindSkill(D2UnitStrc* pUnit, int nSkillId); // 0x004A9B80
void __fastcall SPELLSEL_SelectHotkey(int nSlot); // 0x004AA030
void __fastcall SPELLSEL_BuildSkillRows(D2UnitStrc* pUnit, int nStartX, int bLeft, int bNoSlots, int bNoDraw); // 0x004AA3A0
int __cdecl SKILLTREE_IsSkillPointsHighlighted(); // 0x004AA900
void __cdecl SKILLTREE_DrawTabCel(); // 0x004AB530
void __fastcall NPCMENU_StateRequests(D2UnitStrc* pUnit); // 0x004ADCE0
void __fastcall MONSTER_SetClientFlags(D2UnitStrc* pUnit, unsigned short wFlags); // 0x004AE0A0
void __fastcall MONSTER_SetMonsterLight(D2UnitStrc* pUnit); // 0x004AE210
int __fastcall MONSTER_IsMinionMonster(D2UnitStrc* pUnit); // 0x004AE380
D2UnitStrc* __cdecl NPCMENU_GetInteractNpc(); // 0x004B1620
int __cdecl NPCMENU_FindNpcEntry(); // 0x004B1D70
void __cdecl TEXT_InitNpcMenu(); // 0x004B23E0
void __cdecl NPCMENU_FreeNpcMenu(); // 0x004B24A0
int __cdecl NPCMENU_IsNpcTalkActive(); // 0x004B3470
void __fastcall NPCMENU_EndNpcInteraction(int nValue); // 0x004B3C20
void __cdecl NPCMENU_CloseNpcShop(); // 0x004B3ED0
void __stdcall NPCMENU_OpenNpcPanel(int nStringIndex, int nEntryIndex); // 0x004B5890
void __stdcall NPCMENU_OpenConfirmDialog(int nStringIndex); // 0x004B5AD0
void __cdecl DIALOG_LoadDialogHotkeys(); // 0x004B7C60
void __fastcall DIALOG_DestroyDialog(void* pRes); // 0x004B8020
void __fastcall DIALOG_SelectLine(D2ClientDialogStrc* pDialog, int nIndex); // 0x004B82F0
int __cdecl DIALOG_GetDialogCount(); // 0x004B85E0
int __stdcall INV_GetTableByte(int nUnused, int nIndex); // 0x004B92E0
int __fastcall SOUNDINST_GetValue(int nHandle); // 0x004B9B20
int __cdecl SOUNDINST_IsSpeechPlaying(); // 0x004B9C20
void __fastcall SOUNDINST_RefreshHintsInRangeA(int nGroupA, int nGroupB); // 0x004BA950
void __fastcall SOUNDINST_RefreshHintsInRangeB(int nGroupA, int nGroupB); // 0x004BA9D0
int __fastcall OBJECTS_RollRandomNumber(D2SeedStrc* pSeed, int nMin, int nMax); // 0x004BC500
void __fastcall OBJECT_HandleObjectCommand(int nCommand, D2UnitStrc* pUnit, D2UnitTargetStrc* pTarget); // 0x004BD6D0
char __fastcall OBJECT_RunClientFunction(D2UnitStrc* pUnit); // 0x004BDEE0
void __fastcall ITEM_RefreshUnitEquipment(D2UnitStrc* pUnit); // 0x004C1C10
int __fastcall ITEM_GetDropSound(D2UnitStrc* pItem); // 0x004C1D60
void __fastcall ITEM_ClearUninterruptableState(D2UnitStrc* pItem); // 0x004C2180
void __fastcall ITEM_GetAdjacentPosition(D2UnitStrc* pUnit, int* pX, int* pY); // 0x004C51E0
int __fastcall ITEM_GetTargetPosition(D2UnitStrc* pUnit, int* pX, int* pY); // 0x004C52E0
void __fastcall SKILLS_ScaleDownDirection(int* pX, int* pY); // 0x004C53D0
int __fastcall SKILLS_CanThrow(D2UnitStrc* pUnit); // 0x004C54F0
void __fastcall SKILLS_StartUnitEffect(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nEffect, int nArg4, int nArg5, int nStatValue, int nVelocity); // 0x004C70D0
void __fastcall SKILLS_RunStateActiveFuncs(D2UnitStrc* pUnit); // 0x004C72F0
void __fastcall SKILLS_SpawnMissileRing(D2UnitStrc* pUnit, D2MissileStrc* pMissileParams, int nArg1, int nArg2); // 0x004C7480
void __fastcall SKILLS_ScaleFramePrecise(D2UnitStrc* pUnit, int nPercent); // 0x004C76D0
int __fastcall SKILLS_ScatterRequestsAroundTarget(D2UnitStrc* pMissile, int nMissile, int nCount, int nRange, int nSkill, int nSkillLevel); // 0x004C7700
int __fastcall SKILLS_IsTargetPosClear(D2UnitStrc* pUnit, int nMissile); // 0x004C7B20
void __fastcall SKILLS_ApplyClientSkillCalc(D2UnitStrc* pUnit, int nValue); // 0x004C7BE0
int __fastcall SKILLS_CallClientStateEvent(void* pArg1, int nArg2, int nArg3, int nArg4, unsigned int nIndex, int nArg6, int nArg7); // 0x004C7C40
void __fastcall SKILLSBAR_RotateUnitDirection(D2UnitStrc* pUnit, int nArg, int bForward); // 0x004C9060
void __fastcall SKILLS_EndLoopSoundSkill(D2UnitStrc* pUnit, int nSkillId); // 0x004C9420
int __fastcall SKILLS_GetFirstSkillParam(int nSkillId); // 0x004C9460
void __fastcall SKILLS_EndCharge(D2UnitStrc* pUnit, int nSkillId); // 0x004CA000
int __fastcall UNITSND_GetDirectionRate(D2UnitStrc* pUnit, unsigned int nDirection); // 0x004CA4C0
unsigned int __fastcall UNITSND_GetAnimRate(D2UnitStrc* pUnit, unsigned int nDirection); // 0x004CA500
int __fastcall UNITSND_FindUnitSfxInRange(D2UnitStrc* pUnit, int nId); // 0x004CA900
void __fastcall UNITSND_ReleaseSkillSfx(D2UnitStrc* pUnit); // 0x004CB190
void __fastcall UNITSND_UpdateModeSound(D2UnitStrc* pUnit); // 0x004CB460
int __fastcall MISSILE_RollRange(D2SeedStrc* pSeed, int nMin, int nMax); // 0x004CC790
void __fastcall MISSILE_CltDoDefault(D2UnitStrc* pMissile); // 0x004CD390
D2UnitStrc* __fastcall MISSILE_SubmitOwnerRequest(D2UnitStrc* pUnit, int nArg0, int nArg5, int nArg6, int nArg3, int nArg4); // 0x004CDBA0
D2UnitStrc* __fastcall MISSILE_SubmitOffsetRequest(D2UnitStrc* pUnit, int nArg0, int nOffsetX, int nOffsetY, int nTargetX, int nTargetY, int nArg3, int nArg4, int nRange); // 0x004CDC30
void __fastcall MISSILE_CltDoCommon(D2UnitStrc* pMissile); // 0x004D30C0
void __fastcall MISSILE_CltDoRandomTrail(D2UnitStrc* pMissile); // 0x004D3630
void __fastcall PLRSKILLS_SkillSeqDoBackward(D2UnitStrc* pUnit, int nArg); // 0x004D85C0
void __stdcall PARTICLE_ResetGfxMotion(D2UnitStrc* pUnit); // 0x004DA000
void __stdcall PARTICLE_FreeGfxMotion(D2UnitStrc* pUnit); // 0x004DA080
int __stdcall PARTICLE_GetGfxClientZ(D2UnitStrc* pUnit); // 0x004DA0F0
int __stdcall GFXUTIL_GetMotionAX(D2UnitStrc* pUnit); // 0x004DA110
int __stdcall GFXUTIL_GetMotionAY(D2UnitStrc* pUnit); // 0x004DA130
int __stdcall GFXUTIL_GetMotionAZ(D2UnitStrc* pUnit); // 0x004DA150
void __stdcall GFXUTIL_SetMotionVectorC(D2UnitStrc* pUnit, int nX, int nY, int nZ, int bShift); // 0x004DA2A0
void __fastcall GFXUTIL_ClearMotionFlagTwo(D2UnitStrc* pMissile); // 0x004DA340
void __fastcall GFXUTIL_SetBallistic(D2UnitStrc* pUnit, int nSpeed, int nFrames); // 0x004DA5B0
void __stdcall GFXUTIL_ReplaceMotionFlag1With8(D2UnitStrc* pUnit); // 0x004DA690
void __fastcall GFXUTIL_SetMotionFlagMask(D2UnitStrc* pUnit, int bSet); // 0x004DA6E0
int __fastcall GFXUTIL_HitTestUnitCel(D2UnitStrc* pUnit, int nX, int nY); // 0x004DBF20
void __cdecl GFXUTIL_DrawFadeBox(); // 0x004DC000
void __fastcall CUNITEVENT_RemoveCltUnitEvents(D2UnitStrc* pUnit, int nParam4, int nParam5); // 0x004DC190
unsigned int __fastcall GFXUTIL_TestRelationFlags(int nUnitId1, int nUnitId2, unsigned int nFlags); // 0x004DC440
void __fastcall PLAYERLIST_InitGfxData(D2UnitStrc* pUnit); // 0x004DC510
void __fastcall GFXUTIL_ApplySoundEnviron(int nEnvironId); // 0x004DF6C0
int __cdecl SOUNDINST_IsSoundSystemInit2(); // 0x004DF870
int __cdecl SOUNDINST_IsSoundSystemInit(); // 0x004DF880
void __fastcall SKILLDESC_ToggleStateOffCallback(D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList); // 0x004E3050
D2UnitStrc* __fastcall SKILLDESC_CltDoRandomMissile(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel); // 0x004E31C0
void __fastcall sub_004E4050_Nothing(D2UnitStrc* pUnit, D2UnitStrc* pTarget); // 0x004E4050
float __stdcall GFXUTIL_VectorLengthSquared(float fX, float fY); // 0x004E4160
D2MonTypeTxt* __fastcall SKILLDESC_GetMonTypeTxtRecord(int nMonType); // 0x004E4640
int __fastcall SKILLDESC_GetSkillParamByLevel(int nSkillId, int nSkillLevel); // 0x004E6CA0
int __cdecl SKILLDESC_SumProgressiveBonus(); // 0x004E6FF0
void __stdcall TEXT_DrawHintText(int nArg1, int nStringIndex); // 0x004ED3F0
int __fastcall CUNIT_ValidateMonsterId(int nMonsterId); // 0x00463900
void __fastcall CUNIT_SetPathTargetToTargetUnit(D2UnitStrc* pUnit, int nArg); // 0x00465BF0
D2MissilesTxt* __fastcall VIEW_GetMissilesTxtRecord(int nMissileId); // 0x0046ACE0
int __fastcall TEXT_IsInPanelButton(int nMode, int nX, int nY); // 0x004A6580
void __fastcall MONSTER_UpdateMonsterClient(D2UnitStrc* pUnit); // 0x004B13A0
int __fastcall NPCMENU_GetInteractNpcId(int* pLow); // 0x004B3230
int __fastcall OBJECT_UpdateEnvObject(D2UnitStrc* pUnit, int bNoRefresh); // 0x004BC5E0
void __fastcall OBJECT_UpdateObject(D2UnitStrc* pUnit); // 0x004BDFF0
D2UnitStrc* __fastcall AUTOMAP_RequestAtTarget(D2UnitStrc* pUnit, int nRequest, int nArg3, int nArg4); // 0x004C5420
int __fastcall SKILLS_ScanCount(D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags); // 0x004C5E30
int __fastcall SKILLS_CallStartSkill(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nOwnerGUID); // 0x004C6660
int __fastcall SKILLS_RaiseTargetUnitEvent(D2UnitStrc* pUnit, D2UnitStrc* pTarget); // 0x004C7630
void __fastcall SKILLS_AttachMoveSkillEndList(D2UnitStrc* pUnit); // 0x004C7950
int __fastcall SKILLS_GetExtendedMeleeRange(D2UnitStrc* pUnit); // 0x004C7BD0
void __fastcall MISSILE_AddMissileEffect(D2UnitStrc* pMissile, int nMissile, int nOuterStep, int nInnerStep, int nLoops); // 0x004CEFE0
void __stdcall GFXUTIL_SetMotionVectorA(D2UnitStrc* pUnit, int nX, int nY, int nZ); // 0x004DA1D0
void __stdcall GFXUTIL_SetMotionVectorB(D2UnitStrc* pUnit, int nX, int nY, int nZ, int bShift); // 0x004DA200
int __fastcall GFXUTIL_InitUnitCelContext(D2GfxDataStrc* pToken, D2UnitStrc* pUnit, int nArg34, int nArg40, int nArg0, int* pItemId, unsigned char nComponent, int nMode); // 0x004DBB50
int __fastcall SOUNDINST_GetStringSound(unsigned short nStringId); // 0x004E0650
void __fastcall SKILLDESC_InitCappedChargedPath(D2UnitStrc* pMissile, int nSeedOffset); // 0x004E2ED0
unsigned short __fastcall SKILLDESC_GetSkillDescStringId(int skillId, int stringIndex); // 0x004E6CE0
void __fastcall SKILLDESC_SetSkillPopUpText(D2UnitStrc* pUnit, int nSkillId, int nArg3, int nArg4, int nArg5, int nX, int nY); // 0x004EF990
int __fastcall SKILLDESC_GetSkillParamTwo(int nSkillId); // 0x004EFC20
int __fastcall SKILLDESC_GetSkillParamSix(int nSkillId); // 0x004F4110

// D2Client from 0x004A0000 up
int __cdecl TEXT_IsTextBoxOpen(); // 0x004A0000
void __cdecl TEXT_FreeTextLists(); // 0x004A0010
void TEXT_OpenMessageLogDialog(); // 0x004A0050
void __cdecl TEXT_CloseMessageLogDialog(); // 0x004A01A0
void __cdecl TEXT_ToggleListDialogUI(); // 0x004A02F0
void __cdecl TEXT_FreeTextResources(); // 0x004A0680
void __fastcall TEXT_UpdateTexts(D2ViewStrc* pView); // 0x004A0E70
void __cdecl QUESTLOG_FreeQuestCels(); // 0x004A2550
void __cdecl QUESTLOG_FreeQuestPanel(); // 0x004A2600
void __cdecl QUESTLOG_ResetQuestButton(); // 0x004A28D0
void __cdecl QUESTLOG_DrawQuestButton(); // 0x004A2A80
void __fastcall TEXT_HandleQuestEvent(int nArg, D2GSPacketSrv5D* pPacket); // 0x004A2CB0
void __cdecl TEXT_ClearQuestFlags(); // 0x004A3020
void __cdecl QUESTLOG_ResetQuestPages(); // 0x004A3050
void __cdecl QUESTLOG_LoadDurielCofsOnce(); // 0x004A30A0
void __cdecl QUESTLOG_LoadAncientsCofsOnce(); // 0x004A30C0
char __cdecl QUESTLOG_HasQuestPacketValue(); // 0x004A3110
char __cdecl QUESTLOG_IsQuestUnitPresent(); // 0x004A3120
void __fastcall QUESTLOG_SpawnQuestUnits(int nX, int nY); // 0x004A3150
void __stdcall TEXT_LoadQuestPage(int nPage, int bReset); // 0x004A3220
void __cdecl TEXT_ResetQuestPanel(); // 0x004A3410
void __cdecl QUESTLOG_DrawQuestPage(); // 0x004A34F0
void __cdecl TEXT_InitKeyConfigEntries(); // 0x004A43E0
void __fastcall TEXT_MoveKeyConfigSelection(int nStep); // 0x004A45C0
void __cdecl TEXT_InitTextSlider(); // 0x004A5190
void __cdecl TEXT_FreeTextSliderCel(); // 0x004A51E0
void __fastcall TEXT_ToggleKeyConfigPanel(int nArg); // 0x004A5200
void __cdecl TEXT_DrawKeyConfigPanel(); // 0x004A5270
void __cdecl TEXT_CloseKeyCaptureHandlers(); // 0x004A5DE0
void __cdecl TEXT_LoadLevelCels(); // 0x004A6460
void __cdecl TEXT_FreeLevelCels(); // 0x004A6480
void __cdecl TEXT_UpdateLevelUpButtons(); // 0x004A64C0
void __cdecl TEXT_DrawLeftPanelButton(); // 0x004A6A70
void __cdecl TEXT_DrawStatButton(); // 0x004A6B30
void __cdecl TEXT_DrawRightPanelButton(); // 0x004A6DA0
void __cdecl TEXT_DrawSkillButton(); // 0x004A6E60
void __cdecl TEXT_SetGoldDialogFlag(); // 0x004A7A90
void __cdecl TEXT_InitTextEntryLengths(); // 0x004A7AA0
void __cdecl sub_004A7AD0_Nop(); // 0x004A7AD0
void __cdecl TEXT_DrawCharStats(); // 0x004A7D00
void __cdecl SPELLSEL_InitSkillIcons(); // 0x004A8A30
void __cdecl SPELLSEL_FreeSkillIcons(); // 0x004A8C00
void __fastcall SPELLSEL_SetSkillSelectRight(int nValue); // 0x004A8CE0
int __fastcall SPELLSEL_GetSkillState(D2UnitStrc* pUnit, D2SkillStrc* pSkill); // 0x004A8D30
void __fastcall SPELLSEL_UpdateSkillButtonHover(short* pId, int nState, int nA, int nB, int nX, int nY); // 0x004A8D50
void __cdecl SPELLSEL_UpdateSkillIcons(); // 0x004A9DF0
void __fastcall SPELLSEL_AssignHotkey(int nHotkey); // 0x004A9E60
void __fastcall SPELLSEL_SetHotkeySkillSlot(int nSlot, int nValueA, int nValueB, int nValueC); // 0x004AA0C0
void __fastcall SPELLSEL_DrawSkillQuantity(short* pId, int nState, int nQuantity, int nX, int nY); // 0x004AA1F0
void __fastcall SPELLSEL_CycleHotkey(int nDelta); // 0x004AA740
void __cdecl SPELLSEL_ResetSkillIcons(); // 0x004AA7E0
void __cdecl SKILLTREE_LoadPanelCel(); // 0x004AA920
void __cdecl SKILLTREE_FreePanelCel(); // 0x004AA980
void __stdcall SKILLTREE_DrawPagedPanel(void* pCellFile, int nPage); // 0x004AAAE0
void __cdecl SKILLTREE_ClearSkillStates(); // 0x004ABF10
void __cdecl SKILLTREE_DrawPanel(); // 0x004AC690
unsigned char* __fastcall MONUNIQUE_GetMonUmods(D2UnitStrc* pUnit); // 0x004AC740
short __fastcall MONUNIQUE_GetBossHcIdx(D2UnitStrc* pUnit); // 0x004AC7C0
void __stdcall MONSTER_RunUModCallbacks(D2UnitStrc* pUnit, D2UnitStrc* pArgument, int nMode); // 0x004ADD90
void __fastcall MONSTER_RunUModCommandCallbacks(D2UnitStrc* pUnit); // 0x004ADE40
void __fastcall MONSTER_RunUModUpdateCallbacks(D2UnitStrc* pUnit); // 0x004ADE50
void __fastcall MONSTER_RunUModFrameCallbacks(D2UnitStrc* pUnit); // 0x004ADE60
void __fastcall MONSTER_RunUModHitCallbacks(D2UnitStrc* pUnit); // 0x004ADE70
void __fastcall MONSTER_RunUModMissileCallbacks(D2UnitStrc* pUnit, D2UnitStrc* pMissile); // 0x004ADE80
int __fastcall MONSTER_IsUniqueMonster(D2UnitStrc* pUnit); // 0x004AE360
void __fastcall MONSTER_FreeClientUnit(D2UnitStrc* pUnit); // 0x004AED30
void __fastcall MONSTER_InitHireling(D2UnitStrc* pUnit, D2HirelingInfoStrc* pInfo); // 0x004B1090
void __fastcall MONSTER_SetMinionSpawnClass(D2GSPacketSrv98* pPacket); // 0x004B1240
void __stdcall NPCMENU_PickNpcChoice(D2NpcEntryStrc* pEntry); // 0x004B1680
int __cdecl sub_004B1DC0_Return0(); // 0x004B1DC0
void __cdecl NPCMENU_ResetSlots(); // 0x004B3290
void __cdecl NPCMENU_ResetNpcMenu(); // 0x004B32F0
void __fastcall NPCMENU_ReloadHirelingPopup(unsigned short nArg); // 0x004B3340
void __fastcall NPCMENU_OnNpcWantsInteract(D2GSPacketSrv8A* pPacket); // 0x004B3380
int __cdecl NPCMENU_IsAnyDialogOpen(); // 0x004B34A0
int __cdecl NPCMENU_IsGambleShop(); // 0x004B3500
int __cdecl NPCMENU_HireMercHandler(); // 0x004B3660
void __fastcall NPCMENU_RefreshNpcEntries(D2UnitStrc* pUnit); // 0x004B3E10
void __cdecl NPCMENU_CloseByState(); // 0x004B3F10
void __cdecl NPCMENU_UpdateNpcInteract(); // 0x004B4380
void __cdecl NPCMENU_BuildNpcMenu(); // 0x004B4830
void __fastcall NPCMENU_OnUnitRemoved(unsigned char nUnitType, int nUnitId); // 0x004B5320
int __cdecl sub_004B5BC0_SelectNpcEntry(); // 0x004B5BC0
int __cdecl NPCMENU_CloseHireDialog(); // 0x004B5C20
int __cdecl NPCMENU_ShowMainMenu(); // 0x004B5C60
void __fastcall NPCMENU_SetNpcMenuState(unsigned short wValue, int nValue); // 0x004B6980
void __cdecl NPCMENU_CloseTrade(); // 0x004B69E0
void __fastcall NPCMENU_NpcInteractPacket(unsigned char nUnitType, int nUnitId, unsigned char* pBuffer, unsigned char nArg); // 0x004B6DD0
void __cdecl DIALOG_InitDialogs(); // 0x004B7B40
void __cdecl DIALOG_FreeDialogs(); // 0x004B7B50
void __cdecl MONSTER_ResetTradeState(); // 0x004B8720
void __cdecl MONSTER_DrawDialogHover(); // 0x004B8730
void __cdecl MONSTER_ClearTradeGold(); // 0x004B8920
void __fastcall MONSTER_CloseWait(int bReopen); // 0x004B8940
int __cdecl CUNIT_IsTrading(); // 0x004B8A10
void __cdecl MONSTER_BeginTradeWait(); // 0x004B8CB0
void __fastcall MONSTER_SendGoldRequest(unsigned long nGold); // 0x004B9110
void __cdecl sub_004B91F0_CloseWait(); // 0x004B91F0
void __fastcall QUEST_StoreIntroFlags(const D2GSPacketSrv5E* pPacket); // 0x004B92B0
void __fastcall QUEST_PlayCinematicFromPacket(const D2GSPacketSrv61* pPacket); // 0x004B9320
float __fastcall sub_004B93A0_ClampFloat(float fValue, float fMin, float fMax); // 0x004B93A0
void __fastcall SOUNDINST_SetValue(int nKey, int nValue); // 0x004B9B50
int __cdecl SOUNDINST_IsSongPlaying(); // 0x004B9C60
void __cdecl SOUNDINST_FreeAllSounds(); // 0x004B9D20
void __fastcall SOUNDINST_UpdateSounds(unsigned int nTick); // 0x004BA020
void __fastcall SOUNDINST_LockSoundsById(int nHintId); // 0x004BA890
void __cdecl SOUNDINST_ToggleHints(); // 0x004BABC0
void __fastcall OBJECT_UpdateObjectOverlay(D2UnitStrc* pUnit); // 0x004BC8D0
void __fastcall OBJECT_ReleaseObjectUnit(D2UnitStrc* pUnit); // 0x004BCA50
void __fastcall OBJECT_SetObjectOwnerName(D2UnitStrc* pUnit, const char* szName); // 0x004BDFE0
void __cdecl TEXT_LoadTextSliderCel(); // 0x004BE020
void __cdecl LISTBOX_FreeSliderCel(); // 0x004BE060
void __cdecl USEITEM_InitUseItemPanel(); // 0x004BF9D0
void __cdecl USEITEM_FreeUseItemPanel(); // 0x004C0100
void __cdecl USEITEM_DrawPanelUnit(); // 0x004C01E0
int __cdecl sub_004C0440_Thunk(); // 0x004C0440
void __fastcall USEITEM_HandleUseItemPacket(D2GSPacketSrv58* pPacket); // 0x004C0550
void __fastcall USEITEM_OpenNpcItemPanel(int nValue); // 0x004C0620
void __cdecl SHOWITEMS_DrawUnitNames(); // 0x004C0810
void __fastcall ITEM_UpdateItemLink(D2UnitStrc* pItem, D2UnitStrc* pUnit, int bForce, int bClamp); // 0x004C0EC0
void __fastcall ITEM_ReleaseItemUnit(D2UnitStrc* pUnit); // 0x004C1A70
void __fastcall ITEM_UpdateItemAnim(D2UnitStrc* pUnit); // 0x004C1AD0
void __fastcall ITEM_HandleItemCommand(int nEvent, D2UnitStrc* pUnit, int bSet, int nMode); // 0x004C1B80
void __fastcall ITEM_RefreshUnitItemsFromPacket(D2GSPacketSrv47* pPacket, int nArg); // 0x004C1BC0
void __fastcall ITEM_RefreshUnitItemsFromRecord(D2GSPacketSrv48* pPacket); // 0x004C1BF0
int __fastcall ITEM_GetItemUseSound(D2UnitStrc* pItem); // 0x004C1E20
void __cdecl ITEM_ResetWeaponClasses(); // 0x004C1E30
void __fastcall ITEM_UpdateItemStat(unsigned int nA, unsigned char nB, unsigned int nC, unsigned int nD, unsigned short nE); // 0x004C1F30
void __fastcall ITEM_SetItemFlagFromPacket(D2GSPacketSrv40* pPacket); // 0x004C2020
void __fastcall ITEM_ClearCursorItemFromPacket(D2GSPacketSrv42* pPacket); // 0x004C2050
void __fastcall ITEM_HandleItemToCursor(D2GSPacketSrv9C* pPacket); // 0x004C20B0
void __fastcall ITEM_SetUninterruptableState(D2UnitStrc* pUnit); // 0x004C21F0
int __fastcall ITEM_IsItemActionBlocked(D2UnitStrc* pUnit); // 0x004C2240
void __fastcall ITEM_HandleItemStatePacket(D2GSPacketSrv7D* pPacket); // 0x004C2270
void __fastcall ITEM_HandleOwnedItemToCursor(D2GSPacketSrv9D* pPacket); // 0x004C2340
void __fastcall ITEM_RemoveEquippedItems(D2UnitStrc* pUnit); // 0x004C23E0
void __fastcall ITEM_HandleGroundToCursor(D2GSPacketSrv9C* pPacket); // 0x004C2650
void __fastcall ITEM_HandleDropToGround(D2GSPacketSrv9C* pPacket); // 0x004C26F0
void __fastcall ITEM_HandleItemOnGround(D2GSPacketSrv9C* pPacket); // 0x004C2810
void __fastcall ITEM_HandleItemToStorage(D2GSPacketSrv9C* pPacket); // 0x004C2AD0
void __fastcall ITEM_HandleItemFromStorage(D2GSPacketSrv9D* pPacket); // 0x004C2C80
void __fastcall ITEM_HandleEquipItem(D2GSPacketSrv9D* pPacket); // 0x004C2E90
void __fastcall ITEM_HandleIndirectSwapBodyItem(D2GSPacketSrv9D* pPacket); // 0x004C3070
void __fastcall ITEM_HandleUnequipItem(D2GSPacketSrv9D* pPacket); // 0x004C3380
void __fastcall ITEM_HandleSwapBodyItem(D2GSPacketSrv9D* pPacket); // 0x004C3920
void __fastcall ITEM_HandleWeaponSwitch(D2GSPacketSrv9D* pPacket); // 0x004C3B00
void __fastcall ITEM_UpdateItemFromPacket(D2GSPacketSrv9C* pPacket); // 0x004C3B30
void __fastcall ITEM_HandleShopItem(D2GSPacketSrv9C* pPacket); // 0x004C3C00
void __fastcall ITEM_HandleCursorBeltSwap(D2GSPacketSrv9C* pPacket); // 0x004C40D0
void __fastcall ITEM_HandlePutInBelt(D2GSPacketSrv9C* pPacket); // 0x004C4130
void __fastcall ITEM_HandleRemoveFromBelt(D2GSPacketSrv9C* pPacket); // 0x004C42A0
void __fastcall ITEM_HandleBeltSwap(D2GSPacketSrv9C* pPacket); // 0x004C45C0
void __fastcall ITEM_HandleUseStackableItem(D2GSPacketSrv3F* pPacket); // 0x004C4620
void __fastcall ITEM_HandleAutoUnequip(D2GSPacketSrv9D* pPacket); // 0x004C4740
void __fastcall ITEM_HandleItemToSocket(D2GSPacketSrv9D* pPacket); // 0x004C4990
void __fastcall ITEM_HandleGridItemToBody(D2GSPacketSrv9D* pPacket); // 0x004C4AA0
D2UnitStrc* __fastcall ITEM_HandleBodyGridSwap(D2GSPacketSrv9D* pPacket); // 0x004C4C70
int __fastcall SKILLS_DoClientSkill(D2UnitStrc* unit,int skillId,int skillLevel,int mode); // 0x004C6680
void __fastcall SKILLS_DoSkillPrgFunc(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel, int nX, int nY, unsigned char nMode); // 0x004C6930
void __fastcall SKILLS_DoSkill(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel, int nX, int nY, int nCharges); // 0x004C6AC0
void __fastcall SKILLS_CreateSpiralMissiles(int nCount, D2MissileStrc* pMissileParams); // 0x004C71F0
void __fastcall SKILLS_ApplySkillLevelBonus(D2UnitStrc* pUnit, int nA, int nB, unsigned char nC); // 0x004C7990
void __fastcall SKILLSBAR_ResetLeapCollision(D2UnitStrc* pUnit); // 0x004C8B80
int __fastcall MISSILE_SkillStartAtTargetPos(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel); // 0x004C95E0
int __fastcall SKILLS_CreateMissileAtTarget(D2UnitStrc* pUnit,int nSkillId,int nSkillLevel); // 0x004C96D0
int __fastcall SKILLS_FindEventFrame(D2UnitStrc* pUnit); // 0x004C9D70
int __fastcall SKILLS_CltDoCharge(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel); // 0x004C9DB0
int __fastcall SKILLS_TickEvent(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel); // 0x004CA030
int __fastcall SKILLS_TriggerSkillOnUnit(void* pArg1, int nArg2, int nArg3, int nArg4, int nArg5); // 0x004CA200
int __fastcall SKILLS_DoSkillAtPosition(void* pArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6); // 0x004CA230
void __cdecl SKILLS_ResetLevelSpeech(); // 0x004CA280
int __fastcall UNITSND_GetLinkFirst(D2UnitStrc* pUnit); // 0x004CA990
void __fastcall UNITSND_ReleaseUnitHints(D2UnitStrc* pUnit, int bForce); // 0x004CA9C0
void __fastcall UNITSND_PlayAttackSound(D2UnitStrc* pUnit, int nMode, int bDelay); // 0x004CB6A0
void __fastcall UNITSND_PlayPlayerSpeech(D2UnitStrc* pUnit, unsigned short nStringId); // 0x004CB9C0
void __fastcall UNITSND_PlayEventSound(int nUnitId, unsigned char nUnitType, unsigned short nEvent); // 0x004CBDE0
void __cdecl UNITSND_CheckLevelSpeech(); // 0x004CC270
void __fastcall UNITSND_PlayInitSound(D2UnitStrc* pUnit); // 0x004CC380
void __fastcall UNITSND_UpdateUnitSound(D2UnitStrc* pUnit, int nMode, int bModeGiven); // 0x004CC5B0
void __fastcall MISSILE_SetMissileLights(int nValue); // 0x004CCF20
int __cdecl MISSILE_GetMissileLights(); // 0x004CCF30
void __fastcall MISSILE_FreeMissileUnit(D2UnitStrc* pMissile); // 0x004CD170
void __fastcall MISSILE_CltDoMissile(D2UnitStrc* pMissile); // 0x004D2C70
void __fastcall MISSILE_CltDoFallingSpawn(D2UnitStrc* pMissile); // 0x004D66E0
void __fastcall PLRSKILLS_SkillSeqDoForward(D2UnitStrc* pUnit, int nArg); // 0x004D8520
void __fastcall PLRSKILLS_CallSkillSeqDoForward(D2UnitStrc* pUnit, int nArg); // 0x004D85B0
void __fastcall PLRSKILLS_CallSkillSeqDoBackward(D2UnitStrc* pUnit, int nArg); // 0x004D8650
void __fastcall PLRSKILLS_BeginState(D2UnitStrc* pUnit, int nState); // 0x004D9B20
void __fastcall PLRSKILLS_EndState(D2UnitStrc* pUnit, int nState); // 0x004D9C30
void __fastcall PLRSKILLS_StartClientState(D2UnitStrc* pUnit, int nState); // 0x004D9E60
void __fastcall PLRSKILLS_EndClientState(D2UnitStrc* pUnit, int nState); // 0x004D9F40
int __stdcall PARTICLE_GetGfxClientY(D2UnitStrc* pUnit); // 0x004DA0D0
int __stdcall GFXUTIL_GetMotionRawAZ(D2UnitStrc* pUnit); // 0x004DA1B0
void __stdcall GFXUTIL_SetMotionParams(D2UnitStrc* pUnit, int nParam0, int nParam1); // 0x004DA2F0
int __stdcall GFXUTIL_GetMotionFirstParam(D2UnitStrc* pUnit); // 0x004DA320
void __stdcall GFXUTIL_UpdateMotion(D2UnitStrc* pUnit); // 0x004DA350
void __stdcall GFXUTIL_SetMotionFlag1(D2UnitStrc* pUnit); // 0x004DA640
int __stdcall GFXUTIL_TestMotionFlags(D2UnitStrc* pUnit); // 0x004DA6B0
void __cdecl GFXUTIL_InitModeTokens(); // 0x004DA790
int __fastcall GFXUTIL_UnitSupportsMode(D2UnitStrc* pUnit, int nMode); // 0x004DAE60
int __fastcall GFXUTIL_GetCofLayerShadow(void* pCof, int nComponent); // 0x004DB090
int __fastcall GFXUTIL_IsPlayerMonsterOrObject(D2UnitStrc* pUnit); // 0x004DB180
unsigned char __fastcall GFXUTIL_GetGfxEntryByte(D2UnitStrc* pUnit, int nIndex); // 0x004DB1A0
int __fastcall GFXUTIL_UpdateUnitGfx(D2UnitStrc* pUnit, int nArg); // 0x004DB670
void __cdecl GFXUTIL_StartFadeTimer(); // 0x004DBFE0
void __cdecl GFXUTIL_ClearFadeTimer(); // 0x004DC0A0
void __fastcall CUNITEVENT_FreeCltUnitEvents(D2UnitStrc* pUnit); // 0x004DC0C0
D2RosterInfoStrc** __cdecl PLAYERLIST_AllocRosterInfoList(); // 0x004DC270
void __fastcall PLAYERLIST_AddRosterInfo(int nUnitId1, int nUnitId2); // 0x004DC320
void __fastcall GFXUTIL_SetRelationFlag(int nUnitId1, int nUnitId2, unsigned int nFlags, int bSet); // 0x004DC3E0
void __fastcall GFXUTIL_SetRelationFlags(int nUnitId1, int nUnitId2, unsigned int nFlags); // 0x004DC4C0
void __fastcall SOUNDHDR_UpdateLevelSong(unsigned int dwTick); // 0x004DCAA0
void __fastcall WALL2_FreeViewCells(D2ViewStrc* pView); // 0x004DCF30
void __fastcall DFLOOR_UpdateFloorView(D2ViewStrc* pView); // 0x004DEA70
void __fastcall WALL2_UpdateView(void* pArg); // 0x004DED10
void __cdecl WALL2_UpdateRoomColor(); // 0x004DED20
void __fastcall WALL2_UpdateAllTileLights(D2ViewStrc* pView); // 0x004DF480
void __cdecl SOUNDINST_StopAllSlots(); // 0x004DF800
void __cdecl SOUNDINST_ReleaseFinishedSlots(); // 0x004DF890
int __cdecl SOUNDINST_IsPositionalSoundEnabled(); // 0x004DF940
int __cdecl SOUNDINST_IsEaxEnabled(); // 0x004DF960
int __cdecl SOUNDINST_IsSoundMode2(); // 0x004DF9B0
void __fastcall SOUNDINST_RestartSound(int nArg); // 0x004E0050
void __cdecl SOUNDINST_CloseSoundChannels(); // 0x004E00C0
int __cdecl SOUNDINST_ToggleSoundMode01(); // 0x004E00D0
int __cdecl SOUNDINST_ToggleSoundMode12(); // 0x004E0140
int __fastcall SOUNDINST_PickNpcSound(D2UnitStrc* pUnit, int nType); // 0x004E0590
void __fastcall SOUNDINST_SetNpcSpeechAudio(int nValue); // 0x004E0690
int __fastcall PLRSKILLS_FireAtTarget(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel); // 0x004E1B10
void __fastcall MISSILE_CltInitDiabWall(D2UnitStrc* pMissile, int nInitSeed); // 0x004E1C80
void __fastcall SKILLS_SetMissileFrames(D2UnitStrc* pMissile, int nDivisor); // 0x004E3170
void __fastcall sub_004E4020_Nop(D2UnitStrc* pUnit); // 0x004E4020
float __stdcall GFXUTIL_VectorLength(float fX, float fY); // 0x004E4130
void __fastcall SKILLDESC_UpdateEnvironSounds(unsigned int dwTick); // 0x004E42E0
int __stdcall SKILLDESC_IsStatGroupUniform(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int nStatId, int nValue, D2ItemStatCostTxt* pRecord, int* pIsSame); // 0x004E4CE0
int __stdcall SKILLDESC_GetElementalDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, D2SkillStrc* pSkill); // 0x004E89A0
void __fastcall SKILLDESC_DrawWeaponPhysElemDamage(D2UnitStrc* pUnit, D2SkillStrc* pSkill, D2SkillsTxt* pSkillsTxt, int nSkillLevel, int nLeft, int nY, int nRight); // 0x004EAD60
void __fastcall SKILLDESC_DrawSkillPanel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nSlot); // 0x004ED570
void __fastcall SKILLDESC_RefreshSkills(D2UnitStrc* pUnit); // 0x004EDA20
int __fastcall SKILLDESC_CallSkillDescFunc(D2UnitStrc* pUnit, int bLeft); // 0x004EDA80
void __fastcall SKILLDESC_ShowSkillPopup(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nArg, int nX, int nY); // 0x004EEF00
void __fastcall SKILLDESC_ShowSkillPopupB(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nArg, int nX, int nY); // 0x004EF410
int __fastcall SKILLSEMON_CltMissileFan(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel); // 0x004F0650
int __fastcall SKILLDESC_IsVineBeastMissile(D2UnitStrc* unit, void* unused); // 0x004F0F10
int __fastcall SKILLDESC_CreateMissileVolley(D2UnitStrc* pUnit, int nCount, int nArg0, int nArg3, int nArg4, int nMissileArg, int bFirst, int bClearPathFlag); // 0x004F16F0
int __fastcall SKILLDESC_GetCltMissileId(D2UnitStrc* pUnit, int nSkillId); // 0x004F21B0
int __fastcall SKILLSMON_StartStateList(D2UnitStrc* pUnit, int nSkillId, int nArg); // 0x004F2450
void __fastcall SKILLDESC_MissileScatter(D2UnitStrc* pUnit, int nSeed, int nMissile, int nX, int nY, int nRadius, int nSkillId, int nSkillLevel); // 0x004F28A0
void __fastcall SKILLDESC_MissileInit(D2UnitStrc* pMissile, int nSeed); // 0x004F2AC0
void __fastcall SKILLDESC_InitCurvingMissilePath(D2UnitStrc* pMissile, int nInitSeed); // 0x004F2BE0
int __fastcall SKILLDESC_CreateCorpseExplosionMissiles(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nX, int nY, int nMonsterId); // 0x004F3A60
int __fastcall SKILLDESC_GetMonSkillSound(D2UnitStrc* pUnit, int nSkillId); // 0x004F4F40

// D2Client globals that several of the module's files use, declared once here.
class ListBoxWrapper;
extern int gnScreenWidth; // 0x0071146C
extern int gbPositionalSound; // 0x007A061C
extern D2DrlgActStrc* gpAct; // 0x007A0634
extern int gnPanelOffsetX; // 0x007A2858
extern int gnPanelOffsetY; // 0x007A285C
extern int gnAutomapHeight; // 0x007A521C
extern int gnAutomapWidth; // 0x007A5220
extern int gnGlobal_007BCAF0; // 0x007BCAF0
extern int gnInvPanelMode; // 0x007BCBF0
extern int gdwNpcPanelDelayTick; // 0x007BCC08
extern int gnSelectedShopButton; // 0x007BCC40
extern int gbRosterButtonDown; // 0x007BF030
extern D2WaypointMenuEntryStrc gaWaypointEntries[9]; // 0x007BF03C
extern char gbSent; // 0x007BF085
extern D2RectStrc gaHoverRects[16]; // 0x007BF0A8
extern D2ClientDialogStrc* gpListDialog; // 0x007BF1B0
extern ListBoxWrapper* gpListBox; // 0x007BF1B4
extern int gbTextBoxDone; // 0x007BF1BC
extern int gnTextActive; // 0x007BF1C0
extern int gbTextBoxShown; // 0x007BF1C8
extern unsigned short gwTextStringId; // 0x007BF212
extern D2ItemsTxt* gpTextData; // 0x007BF228
extern unsigned long gnStartTick; // 0x007BF22C
extern int gbTextSound; // 0x007BF230
extern unsigned char gbTextHoverSet; // 0x007BF23A
extern int gbTextDataOpen; // 0x007BF254
extern void* gpTextCallbackContext; // 0x007BF25C
extern int gnHintId; // 0x007BF260
extern int gnTextLeft; // 0x007BF278
extern int gaQuestPageDefault[5]; // 0x007BF280
extern int gnKeyConfigThumbScale; // 0x007C0278
extern int gaPressed[7]; // 0x007C0288
extern int gbKeyCaptureActive; // 0x007C02B8
extern void* gpLevelCel; // 0x007C02DC
extern void* gpLevelSocketCel; // 0x007C02E0
extern int gbSkillButtonPressed; // 0x007C02E8
extern int gaHotkeySkills[16]; // 0x007C06C8
extern int gaHotkeyOwners[16]; // 0x007C0768
extern int gaHotkeyLeft[16]; // 0x007C07B8
extern int gbGambleShop; // 0x007C0DB0
extern int gbWaitSoundPlayed; // 0x007C0DBC
extern int gbWaitSoundScheduled; // 0x007C0DC0
extern void* gpBuySellCel; // 0x007C0DC8
extern void* gpGoldBtnCel; // 0x007C0DCC
extern D2UnitStrc* gpNpcPlayerUnit; // 0x007C0DD4
extern int gaLevelVisited[]; // 0x007C78B8
extern unsigned int gnNeutralTick; // 0x007C88B8
extern unsigned int gnSfxTick; // 0x007C88BC
extern unsigned int gnNeutralDelay; // 0x007C88C0
extern unsigned int gnLastRequestTick; // 0x007C88C4
extern int gnLastRequestSound; // 0x007C88C8
extern unsigned int gdwFadeTick; // 0x007C89CC
struct D2CharStatsTxt;
struct D2InventoryGridInfoStrc;
int __cdecl WINMAIN_PopStateValue(); // 0x0044B480
int __stdcall WINMAIN_HandleExtraArgument(const char* szArgument); // 0x0044B5C0
int __stdcall WINMAIN_HandleArgumentError(const char* szArgument); // 0x0044B5D0
void __cdecl RECORD_LoadRecordFile(); // 0x00451710
int __fastcall GAME_GetUnitClassId(D2UnitStrc* pUnit); // 0x00451F60
D2SkillsTxt* __fastcall SCMD_GetSkillsTxtRecord(int nSkillId); // 0x0045C4B0
void __fastcall SCMD_ProcessPackets(unsigned char* pData, int nSize); // 0x0045F7B0
D2UnitStrc* __cdecl SELECT_GetSelectedUnit(); // 0x00467A10
void __cdecl sub_00477DD0(); // 0x00477DD0
D2CelFileStrc* __fastcall ARCHIVE_LoadClientCellFile(const char* szFile, int nType); // 0x004788B0
void __fastcall ARCHIVE_FreeClientCellFile(void* pCel); // 0x00478A00
int __fastcall DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor); // 0x00483360
extern "C" D2CharStatsTxt* __fastcall INV_GetCharStatsTxtRecord(int nClass); // 0x004833E0
void __stdcall INV_DrawItemSockets(D2UnitStrc* item, D2InventoryGridInfoStrc* grid, int x, int y); // 0x00483E40
void __stdcall INV_DrawUnitInventory(D2UnitStrc* pUnit); // 0x00483FF0
void __cdecl INV_SetupPanelButtons(); // 0x00487ED0
void __stdcall INV_DrawRecipeScroll(); // 0x0048BC10
void __fastcall TEXT_OpenTextData(D2UnitStrc* pUnit, D2ItemsTxt* pTextData); // 0x0049FF90
int __fastcall NPCMENU_HandleTradeClick(D2UnitStrc* pPlayer, D2UnitStrc* pItem, int nMode, int nX, int nY, int nArg, int bCheckTick, int bRepairAll); // 0x004B3870
extern "C" void __cdecl MONSTER_SendState(); // 0x004B90B0
extern char gszClientCharName[16]; // 0x007A05C4
extern int gbGameServerReady; // 0x007A0618
extern int gbLeavingGame; // 0x007A0620
extern int gnRecordPos; // 0x007A2784
extern int gnBeltUiRecordRow; // 0x007A5218
extern D2ClientCacheNodeStrc* gpCacheList; // 0x007BC9B8
extern unsigned int gdwCacheUsed; // 0x007BC9D0
extern unsigned char gabInvHighlightColors[5]; // 0x007BCAD8
extern int gbHelpUiOpened; // 0x007BEF00
extern void* gpBtnCel; // 0x007BEF7C
extern int gbSkillSelectRight; // 0x007C07FC
extern int gbInSkillPanelDraw; // 0x007C0C44
extern int gbSkillPanelDrawn; // 0x007C0C4C
extern int gbQuestIntroFlagsReady; // 0x007C0ECC
void __fastcall WINMAIN_SetExitApplication(int nValue); // 0x0044B880
void __fastcall CUNIT_TurnTowardPlayer(D2UnitStrc* pUnit); // 0x00464420
void __cdecl INV_ResetNpcButtonsFromPending(); // 0x00487C20
void __cdecl INV_EnterNpcMenuState(); // 0x0048A630
D2UnitStrc* __fastcall MISSILE_CreateClientMissile(D2MissileStrc* pMissileParams); // 0x004CD540
extern "C" void __cdecl GAME_ConfigureEnvironmentOrDefer(); // 0x0044C820
extern "C" void __cdecl GAME_UnregisterMouseHandlers(); // 0x0044DCE0
extern "C" void __cdecl GAME_RegisterMouseHandlers(); // 0x0044DD20
void __fastcall UI_DrawRectangleBorder(D2RectStrc* pRect); // 0x00452E50
void __fastcall CUNIT_PlayerFaceUnit(D2UnitStrc* pUnit); // 0x004644E0
void __fastcall VIEW_FireLevelEvent(int nIndex); // 0x0046B630
void __fastcall VIEW_SpawnMissileAtObject173(D2UnitStrc* pUnit); // 0x0046B710
void __fastcall VIEW_SpawnMissileNearObject(D2UnitStrc* unit); // 0x0046B850
void __fastcall VIEW_SpawnAroundUnit(D2UnitStrc* pUnit, int nMonsterId, int nCount); // 0x0046C320
void __fastcall INV_PlayCinematic(int nIndex); // 0x00482EF0
extern "C" void __cdecl INV_StopCinematic(); // 0x00483300
extern "C" void __cdecl INV_ChainCinematic(); // 0x00483340
void __cdecl INV_SetRequest(); // 0x00487B70
void __cdecl INV_AdvancePendingNpcState(); // 0x00487C60
int __cdecl VIEW_SetNpcMenuMode(); // 0x00487CA0
void __cdecl INV_SelectFirstButton(); // 0x00487CC0
void __cdecl INV_SetNpcStateMenuReturn(); // 0x00487D30
void __cdecl INV_ResetButtonsFromMenuReturn(); // 0x00487D40
int __cdecl DLIGHTMAP_GetNpcButtonHandled(); // 0x00489870
extern "C" void __cdecl TEXT_FreeWaypointCels(); // 0x0049C650
void __cdecl TEXT_DrawOverheadTextList(); // 0x0049DEE0
void __fastcall TEXT_SetTextCallback(D2TextCallback pfnCallback, void* pContext); // 0x0049E7E0
void __stdcall TEXT_OpenTextPanel(int bDraw); // 0x0049FBA0
extern "C" void __fastcall QUESTLOG_SetQuestPacketValue(unsigned int value); // 0x004A3100
void __stdcall TEXT_QuestLButtonDownMsg(SMSGHANDLER_PARAMS* pMsg); // 0x004A3E40
int __stdcall TEXT_GetChanceToHit(int nAttackRate); // 0x004A7340
int __fastcall MONSTER_GetOwnerGUID(D2UnitStrc* pUnit); // 0x004AE130
void __cdecl sub_004B17A0_ProcessNpcEntries(); // 0x004B17A0
extern "C" void __fastcall NPCMENU_ClearNpcInventoryAndSound(int nUnitId); // 0x004B3830
int __fastcall sub_004B8580(D2ClientDialogStrc* pDialog); // 0x004B8580
int __fastcall SKILLDESC_RollPlayerSeed(int nRange); // 0x004E40A0
extern D2ViewStrc* gpClientView; // 0x007A0640
extern void* gpWaypointBackgroundCel; // 0x007BF071
extern void* gpWaypointActTabsCel; // 0x007BF075
extern void* gpWaypointIconCel; // 0x007BF079
extern D2TextCallback gpfnTextCallback; // 0x007BF258
extern int gnEnvironLevelId; // 0x007C8C7C
extern int gnEnvironSoundHandle; // 0x007C8C80
extern int gnWeatherSoundHandle; // 0x007C8C84
extern "C" int __cdecl PLAYER_GetScreenOffsetX(); // 0x0045AFC0
extern "C" int __cdecl PLAYER_GetScreenOffsetY(); // 0x0045AFD0
D2UnitGfxDataStrc* __fastcall CUNIT_GetGfxData(D2UnitStrc* pUnit); // 0x00463E10
struct D2GfxLayerStrc* __fastcall GFX_GetNodeValue(D2UnitStrc* pUnit, int nMode); // 0x0046E570
void __cdecl CHAT_RecallChatLine(); // 0x0047B9C0
extern int gnCofMemoryUsed; // 0x007A8918
struct D2AreaScanStrc;
struct D2MonGfxCacheStrc;
struct WardenModule;
D2MonGfxCacheStrc* __fastcall GFX_GetMonGfxCache(int nMonsterId); // 0x0046F9D0
int __fastcall GFX_IsUnitOnScreen(D2UnitStrc* unit,int x,int y,int unused,int centered); // 0x004709A0
void __stdcall MINIPANEL_DrawSlots(int bDraw); // 0x0047E9A0
int __stdcall HIREABLES_CanEquipHirelingItem(int playSound); // 0x004934D0
int __fastcall SKILLS_ScanFindCallback(D2AreaScanStrc* pScan, D2UnitStrc* pUnit); // 0x004C5E70
int __fastcall GFXUTIL_GetCofLayerValue(const unsigned char* pData, int nCode); // 0x004DB0D0
extern int gbCharArchiveLoaded; // 0x007A8928
extern int gnLanguageId; // 0x007BB5DC
extern unsigned char gbChatInputOpen; // 0x007BB5E1
extern unsigned short gwChatHistoryCount; // 0x007BB5E4
extern int gnChatDrawCount; // 0x007BB5EC
extern void* gpMiniPanelCel; // 0x007BC960
extern WardenModule* gpSlotHolder; // 0x007BC990
extern WardenModule* gpPendingWarden; // 0x007BC994
extern D2ClientServiceStrc* gpService; // 0x007BC998
extern int gnWaypointCount; // 0x007BF08A
extern int gnWaypointEnabledCount; // 0x007BF08E
extern int gnEnvironSoundId; // 0x007C8C88
extern int gnWeatherSoundId; // 0x007C8C8C
extern int gnEnvironAmbientId; // 0x007C8C90
extern unsigned int gnAmbientDelay; // 0x007C8C94
extern unsigned int gnAmbientTick; // 0x007C8C98
const char* __cdecl WINMAIN_GetGameName(); // 0x0044B7C0
const char* __cdecl WINMAIN_GetGameDescription(); // 0x0044B7F0
const char* __cdecl WINMAIN_GetGamePassword(); // 0x0044B820
int __cdecl WINMAIN_IsHardcore(); // 0x0044B850
void __fastcall GAME_SetRunKeyHeld(int nValue); // 0x0044BE60
void __cdecl GAME_CloseAllPanels(); // 0x0044C6B0
int __cdecl AUTOMAP_GetAutomapLeft(); // 0x00457770
int __fastcall AUTOMAP_SaveAutomapLeft(int nValue); // 0x00457780
int __cdecl UI_GetAutomapOffsetX(); // 0x0045AFA0
int __cdecl UI_GetAutomapOffsetY(); // 0x0045AFB0
void __stdcall AUTOMAP_DrawUnitTileRect(D2UnitStrc* pUnit); // 0x0045B1E0
void __cdecl ARCHIVE_FilePrintf(void* hFile, const char* szFormat, ...); // 0x0045B960
void __cdecl UI_DrawCenteredStrings(); // 0x0045FFC0
void __stdcall VIEW_DrawPanelCels(int nFrame1, int nFrame2); // 0x00460060
void __cdecl UI_DrawCenteredStringPair(); // 0x004600F0
int __fastcall PLAYER_ApplyUnitCommand(int nCommand, D2UnitStrc* pUnit, D2UnitTargetStrc* pTarget, int bForce); // 0x00461250
D2PacketListStrc* __fastcall CUNIT_GetPacketList(D2UnitStrc* pUnit); // 0x00464770
void __cdecl GFX_FreeHashedFiles(); // 0x00470290
int __fastcall ROSTERPETS_GetPetRelation(int nUnitId); // 0x00478D90
int __fastcall ROSTERPETS_HasPets(D2UnitStrc* pOwner); // 0x00478F70
extern "C" const char* __fastcall ROSTER_GetEntryName(D2StoredUnitRecordStrc* pEntry); // 0x004795C0
int __fastcall ROSTER_GetClassId(D2StoredUnitRecordStrc* pEntry); // 0x00479BA0
int __fastcall ROSTER_GetPartyFlags(D2StoredUnitRecordStrc* pEntry); // 0x00479D20
void __fastcall ROSTER_GetPosition(D2StoredUnitRecordStrc* pEntry, int* pX, int* pY); // 0x0047A1B0
int __fastcall ROSTER_GetLevelId(D2StoredUnitRecordStrc* pEntry); // 0x0047A1E0
int __fastcall ROSTER_HasPartyMate(D2UnitStrc* pUnit); // 0x0047A2C0
int __fastcall ROSTER_IsMaleClass(D2StoredUnitRecordStrc* pEntry); // 0x0047A670
int __fastcall MINIPANEL_IsInMiniPanelRect(int nX, int nY); // 0x0047F190
void __cdecl INV_ResetEquipSounds(); // 0x0048A730
int __cdecl VIEW_IsPetIconVisible(); // 0x00492C10
void __cdecl TEXT_ClearListFlags(); // 0x004A01E0
extern "C" int __fastcall PLRSKILLS_GetSkillUseState(D2UnitStrc* unit,D2SkillStrc* skill); // 0x004D9FC0
extern "C" int __fastcall SKILLDESC_RandomInRange(int nMin, int nMax); // 0x004E4100
extern char gszRealm[32]; // 0x007A0500
extern D2AutomapRecordStrc* gpAutomapRecord; // 0x007A0638
extern int gaAutomapCellTable[0x800]; // 0x007A3150
extern int gnPanelSlideMode; // 0x007A5210
extern int gnPanelSlideOffsetX; // 0x007A5214
extern int gnPacketRecordSize; // 0x007A5230
extern D2WheelCallbackFn gpfnWheelUp; // 0x007A7404
extern D2WheelCallbackFn gpfnWheelDown; // 0x007A7408
extern unsigned char gnLifeColorHigh; // 0x007BEED0
extern unsigned char gnLifeColorMid; // 0x007BEED1
extern unsigned char gnLifeColorLow; // 0x007BEED2
extern unsigned char gbLifeColorsInit; // 0x007BEED3
extern int gnGlobal_007BEED4; // 0x007BEED4
extern unsigned char gbOpenMercInvPending; // 0x007BEEE4
extern unsigned char gnHelpShadeColor; // 0x007BEEF8
extern int gdwGlobal_007BEEFC; // 0x007BEEFC
extern int gnGlobal_007BEF04; // 0x007BEF04
extern int gbHelpButtonVisible; // 0x007BEF08
extern void* gpBorderFrameCel; // 0x007BEF18
extern void* gpCtrlPnl7Cel; // 0x007BEF1C
extern void* gp800CtrlPnl7Cel; // 0x007BEF74
extern int gbBeltRowsShown; // 0x007BEFA0
extern unsigned char gnTextColorA; // 0x007BEFBB
extern unsigned char gnTextColorB; // 0x007BEFE4
extern void* gpPanelQuadCel; // 0x007BF018
extern void* gpPartyButtonsCel; // 0x007BF01C
extern void* gpInvGoldBtnCel; // 0x007BF024
extern void* gpPartyBarCel; // 0x007BF028
extern int gbRosterMode; // 0x007BF038
extern D2TextBoxStrc* gpMainTextBox; // 0x007BF1A8
extern int gnDialogCount; // 0x007C0E5C
extern char gbTextOffsetInit; // 0x007C8C9C
extern char gbSkillRefreshInit; // 0x007C8CA4
struct D2PartyRowStrc;
void __fastcall GAME_SetClientState(int nState); // 0x0044C930
void __fastcall RECORD_RecordInputMessage(unsigned int uMessage, unsigned int wParam, int lParam); // 0x004514B0
int __cdecl UI_IsGoldPanelOpen(); // 0x004549C0
void __fastcall AUTOMAP_SetAutomapMode(int mode); // 0x0045A720
int __fastcall GFX_DrawUnit(D2UnitStrc* pUnit, unsigned int dwColor, int nX, int nY, int nArg, int bOverlay); // 0x00471EC0
void __fastcall SCMD_ReadGridCell(int nX, int nY, unsigned char* pValue0, unsigned char* pValue1, unsigned char* pValue2, unsigned char* pValue3); // 0x00475AA0
void __fastcall INV_SetTradePanelOpen(int bOpen); // 0x00489360
void __fastcall INV_UpdateTradeAcceptSound(int bFirst, int bSecond); // 0x004897E0
void __cdecl INV_OpenStashPanel(); // 0x00489E00
void __cdecl INV_ResetStashPanel(); // 0x00489F50
void __cdecl INV_OpenCubePanel(); // 0x0048A460
extern "C" void __cdecl INV_SetTradeFlag(); // 0x0048A6E0
void __cdecl INV_ClearTradeFlag(); // 0x0048A6F0
int __cdecl SOUNDINST_IsSoundMode1Or2(); // 0x004DF980
extern void* ghAccelerators; // 0x007A0708
extern int gnAutomapTextY; // 0x007A51BC
extern unsigned int gdwLevelEventBits; // 0x007A7458
extern int gdwGlobal_007BB388; // 0x007BB388
extern unsigned int gnDisplayFps; // 0x007BB390
extern unsigned int gdwFpsCounterTick; // 0x007BB394
extern unsigned int gnFpsCounterFrames; // 0x007BB398
extern unsigned int gnCacheStatsFrames; // 0x007BB39C
extern unsigned int gdwCacheStatsStart; // 0x007BB3A0
extern int gbCacheStats; // 0x007BB3A4
extern int gbCacheStatsChecked; // 0x007BB3AC
extern int gaSlotX[8]; // 0x007BC898
extern int gaSlotY[8]; // 0x007BC8B8
extern int gaSlotKind[8]; // 0x007BC8D8
extern int gaSlotFrame[8]; // 0x007BC918
extern int gbSlotBarBlocked; // 0x007BC970
extern int gdwGlobal_007BC974; // 0x007BC974
extern void* gpSkillPointsCel; // 0x007BEF20
extern D2PartyRowStrc* gpRosterUnits; // 0x007BF014
extern int gnTradePartnerUnitId; // 0x007C0E60
struct D2PalShiftNodeStrc;
int __cdecl GAME_GetPathFrame(); // 0x0044DB10
extern "C" void __fastcall AUTOMAP_SetUnitFlag(D2UnitStrc* pUnit, unsigned int dwMask, int bSet); // 0x00457460
int __fastcall DATATBLS_GetMonStatsTxtRecordCount(); // 0x0045C460
void __fastcall UnitProcessPlayerModeSimulation(D2UnitStrc* pUnit); // 0x00463390
void __fastcall SCMD_HandleMonsterModeChange(D2UnitStrc* pUnit, unsigned char nOldMode, unsigned char nNewMode); // 0x00463C00
int __fastcall CUNIT_IsUnitDead(D2UnitStrc* pUnit); // 0x00464860
D2UnitGfxDataStrc* __cdecl GFX_AllocGfxData(); // 0x0046EBB0
void __fastcall GFX_ResetGfx(D2UnitStrc* pUnit); // 0x0046F000
void __fastcall GFX_UpdateStateOverlays(D2UnitStrc* pUnit); // 0x00470C30
int __cdecl GFX_IsMudLevel(); // 0x00473770
void __cdecl GFX_StepWeather(); // 0x00473910
void __cdecl GFX_DrawWeatherLayers(); // 0x00473C00
void __cdecl DLIGHTMAP_DebugDrawLights(); // 0x00475B20
void __cdecl INV_DrawCacheStats(); // 0x00477760
void __fastcall UNITMODE_DoUnitAction(int nAction, D2UnitStrc* pPlayer, int nArg1, int nArg2, int nArg3); // 0x00481030
void __cdecl HIREABLES_DrawKeyHelp(); // 0x00495030
void __cdecl INV_DrawKeyBindingPopup(); // 0x00497300
extern "C" void __fastcall WALL2_ResetViewCells(D2ViewStrc* pObj); // 0x004DCF10
void __fastcall WALL2_PrepareWallCells(D2ViewStrc* pCtx, int nValue); // 0x004DDB70
void __fastcall sub_004DDDF0_Nop(void* rows, void* data); // 0x004DDDF0
D2UnitStrc* __fastcall SKILLSMON_UpdateSpiderLay(D2UnitStrc* pUnit); // 0x004E2D40
void __fastcall SKILLDESC_CreateBlazeMissile(D2UnitStrc* pUnit); // 0x004E3AB0
extern int gnAutomapOffsetX; // 0x007A5198
extern int gbAutomapLeft; // 0x007A51E0
extern int gbAutomapLeftPrev; // 0x007A51E4
extern int gnAutomapOriginY; // 0x007A5208
extern int gnAutomapOriginX; // 0x007A520C
extern D2ClientTimedBoxStrc gtTimedBox; // 0x007A742C
extern int gbPulseDone; // 0x007A745C
extern unsigned char gabRowTable[49][0x100]; // 0x007B5C10
extern int gnViewEffectMagnitude; // 0x007B9534
extern D2PalShiftNodeStrc* gpPalShiftList; // 0x007B957C
extern void* gpSlotCells; // 0x007BC964
extern void* gpHelpBorderCel; // 0x007BEEEC
extern void* gpHelpWhiteBulletCel; // 0x007BEEF0
extern void* gpHelpYellowBulletCel; // 0x007BEEF4
struct D2SlotStrc;
int __cdecl GAME_GetFramesPerSecond(); // 0x0044DAE0
int __fastcall SCMD_GetLevelLight(D2ActiveRoomStrc* pRoom, unsigned char* pRed, unsigned char* pGreen, unsigned char* pBlue); // 0x0046BDD0
extern "C" void __cdecl SOUNDINST_ResetSoundState(); // 0x004B9D00
int __fastcall SOUNDINST_ReadWaveFormat(D2SoundsTxt* pEntry); // 0x004DF630
D2SlotStrc* __fastcall SoundChannelFind(int nOwner); // 0x004DF9D0
extern "C" void __cdecl SKILLDESC_ResetEnvironSounds(); // 0x004E4280
extern int gbChaosLightEvent; // 0x007A7460
extern unsigned char** gppLerpRows; // 0x007B953C
extern void* gpLerpTable16; // 0x007B9540
extern void* gpLerpTable32; // 0x007B9544
extern void* gpLerpTable40; // 0x007B9550
extern int gdwGlobal_007BB38C; // 0x007BB38C
extern int gnProgress; // 0x007BB3B4
extern unsigned int gdwSoundTick; // 0x007BC9BC
struct D2RangeStrc;
void __fastcall WINMAIN_PushStateValue(int nValue); // 0x0044B440
void __cdecl WINMAIN_RaiseGameWindow(); // 0x0044B780
void __cdecl WINMAIN_SetCharDiedFlag(); // 0x0044B860
void __cdecl WINMAIN_SetLaunchStateOne(); // 0x0044B870
int __stdcall GAME_StartSubsystem(); // 0x0044BB70
extern "C" int __cdecl GAME_ShutdownIfActive(); // 0x0044BB80
int __fastcall GAME_RunClient(int nArg, const char* szAddress); // 0x0044BC10
int __fastcall GAME_GetRangeEnd(D2RangeStrc* pRange); // 0x0044BE10
void __stdcall GAME_HandleLeftButtonUp(SMSGHANDLER_PARAMS* pMsg); // 0x0044C0F0
void __stdcall GAME_HandleRightButtonDown(SMSGHANDLER_PARAMS* pMsg); // 0x0044C180
int __fastcall CUNIT_IsSelectedUnit(D2UnitStrc* pUnit); // 0x00464370
int __fastcall CUNIT_TickDrawDelay(D2UnitStrc* pUnit); // 0x00464C40
void __cdecl GFX_ResetPhaseState(); // 0x00472400
void __cdecl DLIGHTMAP_ClearLightGrid(); // 0x00474790
void __fastcall VIEW_SetViewPos(D2ViewStrc* pView, int nX, int nY); // 0x004760A0
D2ViewStrc* __cdecl VIEW_CreateView(); // 0x00476B10
int __cdecl VIEW_IsAcceleratedRenderMode(); // 0x00477750
void __fastcall MSG_UploadSaveFile(int bAnimate); // 0x004781D0
int __fastcall ROSTERPETS_IsPetFriendly(D2UnitStrc* pPlayer, D2UnitStrc* pUnit); // 0x00478E70
void __cdecl CHAT_ResetChatHistory(); // 0x0047BD30
void __cdecl PARTY_DrawPanelQuad(); // 0x00499E50
void __cdecl PARTY_DrawPartyButtons(); // 0x0049A510
void __cdecl PARTY_DrawPlayerName(); // 0x0049A580
void __cdecl TEXT_DrawPanelCloseButton(); // 0x0049A950
void __cdecl PARTY_RefreshRosterIndices(); // 0x0049A9B0
void __cdecl PARTY_DrawRosterHoverHints(); // 0x0049ABD0
void __cdecl PARTY_DrawRosterButtonHints(); // 0x0049B330
void __cdecl PARTY_DrawPartyRows(); // 0x0049C270
extern "C" int* __fastcall MONSTER_GetAiValuePtr(D2UnitStrc* pUnit); // 0x004AE170
int __fastcall GFXUTIL_GetCompTransparency(D2UnitStrc* pUnit, int nComponent, int* pOut, int nItemId); // 0x004DB360
extern D2McpCallbackFn gpfnMcpPacket08Callback; // 0x007992F8
extern D2McpCallbackFn gpfnMcpPacket09Callback; // 0x007992FC
extern int gnClientState; // 0x007A0480
extern D2ClientCallbackFn gpfnClientCallback; // 0x007A0484
extern D2PoolSystemStrc* gpMemPool; // 0x007A0488
extern unsigned int gdwTickCount; // 0x007A048C
extern int gnTickCounter; // 0x007A0498
extern unsigned int gdwNextKeepAliveTick; // 0x007A049C
extern unsigned long gdwLastPingTick; // 0x007A04A0
extern int gnFramesPerSecond; // 0x007A04A8
extern unsigned long gdwDelayEnd; // 0x007A04BC
extern int gnInteractDeadline; // 0x007A04C8
extern int gbExpansion; // 0x007A04F4
extern int gnSkillDelayUntil; // 0x007A04FC
extern int gdwUnloadCompleteTick; // 0x007A0524
extern int gdwGameStartTick; // 0x007A05F8
extern unsigned char gbEnvironmentPending; // 0x007A060E
extern int gbActUnloaded; // 0x007A0624
extern int gnPlayCinematic; // 0x007A0628
extern int gnCinematicPlayed; // 0x007A062C
extern int gbClickHandled; // 0x007A0658
extern int gbStandStillHeld; // 0x007A0664
extern int gbCinematicExit; // 0x007A0674
extern int gnViewDeltaX; // 0x007A0678
extern int gnViewDeltaY; // 0x007A067C
extern int gbRecordHandlerInstalled; // 0x007A2780
extern int gbRecordPlaying; // 0x007A2788
extern int gaUIVarStates[0x26]; // 0x007A27C0
extern int gnPopUpTextX; // 0x007A2D20
extern int gnPopUpTextY; // 0x007A2D24
extern int gnHoverTextColor; // 0x007A2F30
extern int gdwLastPreloadTick; // 0x007A8910
extern int gnCofMemoryLimit; // 0x007A891C
extern int gbPreloadForce; // 0x007A8920
extern unsigned char gabParticleColorsTwilight[12]; // 0x007A894C
extern int gaWeatherPhaseRange[4]; // 0x007A8958
extern int gaWeatherPhaseOffset[4]; // 0x007A8970
extern unsigned char gabParticleColorsDay[12]; // 0x007A8980
extern unsigned char gabPeriodLightColors[12]; // 0x007A898C
extern int gnBaseWindAngleMax; // 0x007A899C
extern unsigned char gabParticleColorsNight[12]; // 0x007A89A4
extern int gnBaseWindAngleMin; // 0x007A89DC
extern unsigned char gabOutdoorLightColors[12]; // 0x007A89EC
extern int gbPhaseActive; // 0x007A8A1C
extern int gbPhaseBusy; // 0x007A8A20
extern unsigned int gnWeatherTick; // 0x007A8A34
extern void* gpWardenBuffer; // 0x007BC988
extern unsigned int gnWardenBufferSize; // 0x007BC98C
extern void* gpPopBeltCel; // 0x007BEF10
extern unsigned char gabSlots[6]; // 0x007BEFB4
extern void* gpPartyBoxesCel; // 0x007BF020
extern int gbSkillTabPressed; // 0x007C0C38
void __fastcall CUNIT_SetDrawDelay(D2UnitStrc* pUnit); // 0x00464C90
void __fastcall UNITMODE_RecacheUnitPath(D2UnitStrc* pUnit); // 0x00480490
void __fastcall UNITMODE_SetUnitModeNoOverlay(D2UnitStrc* pUnit, int nMode); // 0x00480EC0
int __fastcall SKILLS_DoUsedSkill(D2UnitStrc* pUnit); // 0x004C68F0
extern unsigned long gdwPrimaryTradeGold; // 0x007C0E68
extern unsigned long gdwSecondaryTradeGold; // 0x007C0E78
struct D2StatesTxt;
extern "C" D2StatesTxt* __fastcall GAME_GetStatesTxtRecord(int nStateId); // 0x00452040
void __cdecl GAME_DrawLevelLoadingScreen(); // 0x00455510
void __cdecl AUTOMAP_InitAutomap(); // 0x0045A4C0
void __cdecl AUTOMAP_FreeAutomap(); // 0x0045A5C0
void __cdecl PLAYER_DrawAutomap(); // 0x0045AD60
void __fastcall CURSOR_SetCursorPosition(int nX, int nY); // 0x00468770
void __cdecl CMDTBL_EnableHotkeyHandlers(); // 0x0046AC70
void __cdecl CMDTBL_DisableHotkeyHandlers(); // 0x0046ACB0
void __cdecl VIEW_DrawCountdown(); // 0x0046C130
void __fastcall VIEW_GetViewRect(D2ViewStrc* pView, int* pValue04, int* pValue08, int* pValue0C, int* pValue10); // 0x00476070
int __cdecl DLIGHTMAP_GetProgress(); // 0x00478150
int __fastcall ROSTER_GetKillCount(D2StoredUnitRecordStrc* pEntry); // 0x00479B80
const char* __fastcall ROSTER_GetPortalOwnerName(int nUnitId); // 0x0047A290
void __cdecl CHAT_InitChatIme(); // 0x0047B090
void __cdecl CHAT_CloseChatInput(); // 0x0047B2E0
void __cdecl sub_0047B4D0_Nop(); // 0x0047B4D0
void __cdecl sub_0047B4E0_Nop(); // 0x0047B4E0
void __cdecl CHAT_DrawChatPanel(); // 0x0047B720
void __cdecl CHAT_ClearChatLine(); // 0x0047BDC0
void __cdecl ESCMENU_LoadOptionMenus(); // 0x0047DD70
void __cdecl ESCMENU_FreeOptionMenus(); // 0x0047DFD0
void __cdecl ESCMENU_DrawOptions(); // 0x0047E3D0
void __cdecl ESCMENU_LoadAlwaysRun(); // 0x0047E720
void __cdecl ESCMENU_SaveAlwaysRun(); // 0x0047E750
void __cdecl MINIPANEL_LoadMiniPanel(); // 0x0047F0C0
void __cdecl MINIPANEL_SaveMiniPanel(); // 0x0047F130
void __cdecl MINIPANEL_UpdateSlotBar(); // 0x0047F710
void __cdecl INV_LoadInvPanelCels(); // 0x004868B0
void __cdecl INV_FreeInvPanelCels(); // 0x00486980
void __cdecl INV_LoadShopPanelCels(); // 0x00489220
void __cdecl INV_FreeNpcCels(); // 0x004892F0
extern "C" void __cdecl INV_ReturnToStashState(); // 0x00489880
void __fastcall CUNIT_DisableGoldButton(int nMode); // 0x004898A0
void __cdecl INV_LoadStashPanelCels(); // 0x00489E50
void __cdecl INV_CloseStashPanel(); // 0x00489EE0
void __cdecl INV_LoadCubePanelCel(); // 0x0048A4B0
void __cdecl INV_ShutdownCubePanel(); // 0x0048A500
void __cdecl INV_FreeHoradricCel(); // 0x0048A600
void __cdecl INV_ClearPanelPage(); // 0x0048A680
void __cdecl INV_DrawInventoryPanel(); // 0x0048EDF0
void __cdecl TEXT_ResetNpcPanel(); // 0x00491940
void __cdecl INV_DrawMercPanel(); // 0x004929F0
void __cdecl HIREABLES_LoadHirelingIcons(); // 0x00492C20
void __cdecl HIREABLES_FreeHirelingIcons(); // 0x00492EC0
void __cdecl VIEW_ResetLifeColors(); // 0x00492F90
void __cdecl HIREABLES_UpdateHirelingPanel(); // 0x00493340
void __cdecl HIREABLES_DrawPetIcons(); // 0x00494020
void __cdecl HIREABLES_LoadHelpCels(); // 0x00494320
void __cdecl HIREABLES_DrawHelpShade(); // 0x00494EB0
void __cdecl HIREABLES_FreeHelpCels(); // 0x00494EE0
void __cdecl VIEW_DrawHelpButtons(); // 0x00495180
void __cdecl INV_DrawHelpScreen(); // 0x004966C0
void __cdecl INV_LoadPanelCels(); // 0x004967F0
void __cdecl HIREABLES_FreePanelCels(); // 0x00496990
void __fastcall TEXT_SetSpeechHoverText(D2UnitStrc* pUnit, int nStringId); // 0x004A0200
void __fastcall SOUNDHDR_UpdateTimedHint(int nDelay, int nArg); // 0x004DCE10
int __fastcall SKILLDESC_GetCyclicDistance(int nFrame, int nOffset, int nStepLength); // 0x004E4180
struct D2GSPacketSrv4E;
struct D2GSPacketSrv60;
struct D2GSPacketSrv63;
struct D2GSPacketSrv78;
struct D2GSPacketSrv8F;
struct D2MsgRecordStrc;
struct D2PacketSrv2AStrc;
int __cdecl GAME_IsLeftButtonHeld(); // 0x0044BF30
void __stdcall GAME_HandleActivateApp(SMSGHANDLER_PARAMS* pMessage); // 0x0044C5E0
int __cdecl GAME_IsCinematicExit(); // 0x0044C870
void __fastcall GAME_StorePong(const D2GSPacketSrv8F* pPacket); // 0x0044CDB0
void __fastcall GAME_LoadAct(unsigned char nAct, unsigned int dwGameSeed, unsigned int dwObjectSeed, int nTownLevelId); // 0x0044E100
int __fastcall RECORD_DispatchRecordedMessage(D2MsgRecordStrc* pMsg); // 0x00451880
extern "C" int __fastcall sub_00451F30(D2UnitStrc* pUnit, unsigned int dwMask); // 0x00451F30
void __cdecl UI_LoadPlayerUI(); // 0x00453D90
extern "C" int __cdecl INV_GetScreenHeightMinusPanel(); // 0x00454970
void __cdecl UI_InitUI(); // 0x00456970
void __cdecl AUTOMAP_SkipAutomapReveal(); // 0x00459140
void __fastcall CUNIT_DrawAutomapDiamond(int nX, int nY, unsigned char nColor); // 0x0045B1A0
void __stdcall AUTOMAP_DrawRoomCollision(D2ActiveRoomStrc* pRoom); // 0x0045B4F0
void __cdecl GAME_SaveCharFile(); // 0x0045C520
void __fastcall SCMD_FreePacketBuffer(D2UnitStrc* pUnit); // 0x0045F9F0
void __fastcall AUTOMAP_SetUnitLightRadius(D2UnitStrc* pUnit, int nDelta); // 0x00460930
void __fastcall AUTOMAP_SetUnitLightColor(D2UnitStrc* pUnit, int nColor); // 0x004609A0
void __fastcall CUNIT_SetPacketList(D2UnitStrc* pUnit, D2PacketListStrc* pPacketList); // 0x004647A0
void __fastcall GFX_AddAiTargetUnit(D2UnitStrc* pUnit); // 0x0046C6E0
void __fastcall GFX_RunClientAi(D2UnitStrc* pUnit); // 0x0046D780
int __fastcall GFX_GetGfxBasePalShift(D2UnitGfxDataStrc* pGfxData); // 0x0046F1F0
int __fastcall GFX_GetGfxPalShift(D2UnitGfxDataStrc* pGfxData); // 0x0046F250
void __cdecl sub_0046F360_Empty(); // 0x0046F360
void __fastcall GFX_InitGfxTables(int nValue); // 0x00470200
int __fastcall GFX_HitTestUnitGfx(D2UnitStrc* pUnit, int nOriginX, int nOriginY, int nX, int nY); // 0x00470860
void __fastcall GFX_ResetMonsterModeGfx(D2UnitStrc* pUnit); // 0x00470B70
void __fastcall GFX_OnPlayerMoved(int nArg); // 0x00472C20
void __cdecl sub_00473CA0_Empty(); // 0x00473CA0
void __fastcall VIEW_SetViewDirty(D2ViewStrc* pView); // 0x00475FF0
void __fastcall PALSHIFT_LoadPalShift(int nMonsterId); // 0x00477170
int __fastcall INV_RollUnitValue(D2UnitStrc* pUnit, unsigned short nOffset); // 0x00477620
void __cdecl INV_SendPacket6B(); // 0x00477DA0
void __fastcall MSG_SendPvpCommand(int nCommand, int nUnitId, int bSet); // 0x00478740
void __fastcall MSG_SendPartyCommand(int nCommand, int nUnitId); // 0x00478780
D2CelFileStrc* __fastcall ARCHIVE_LoadCellFileWithFileSize(const char* szFile, unsigned int* pFileSize, int nType); // 0x00478950
void __fastcall ROSTERPETS_AssignMercEntry(int nKey, int nArg, int nType, int nValue, D2Packet81ArgsStrc* pArgs); // 0x00478BB0
void __fastcall ROSTERPETS_DropPetEntry(int nKey); // 0x00478C90
void __cdecl GFX_UpdatePetFlags(); // 0x00478FA0
void __fastcall VIEW_UpdatePetLife(int nUnitId, int nLifePercent, unsigned short nArg); // 0x00479010
void __fastcall WARDENCLIENT_UpdateOwnerPetFlags(int nOwnerId); // 0x00479230
void __fastcall ROSTER_SetPartyLife(int nUnitGUID, unsigned char nLifePct); // 0x0047A690
void __fastcall ROSTER_AddRosterUnit(int nUnitId, int nClassId, const char* szName, unsigned short wLevel, unsigned short wPartyId, int nUnused, int nPartyFlags, unsigned short wGuildFlags, const char* szGuildTag, const char* szGuildName); // 0x0047A6F0
void __fastcall ROSTER_RemoveRosterUnit(int nUnitId); // 0x0047A8B0
void __fastcall CHAT_SetClientFlags(int nFlags); // 0x0047A9A0
void __fastcall UNITMODE_UpdateUnit(D2UnitStrc* unit); // 0x00480810
void __fastcall UNITMODE_InteractWithUnit(unsigned short nType, int nUnitId); // 0x00480930
void __fastcall UNITMODE_MoveToPosition(D2UnitStrc* pUnit, int nX, int nY, int bSetPosition); // 0x00480EF0
void __fastcall SOUNDHDR_SetCacheMax(unsigned int nMax); // 0x00481840
void __fastcall VIEW_ResetSelectionForUnit(D2UnitStrc* pUnit); // 0x004879D0
void __cdecl INV_ToggleWeaponSwitch(); // 0x0048A700
void __fastcall TEXT_OpenWaypointPanel(D2GSPacketSrv63* pPacket); // 0x0049CF90
void __fastcall TEXT_SetHoverUnit(D2UnitStrc* pUnit); // 0x0049DA30
void __cdecl TEXT_ClearHoverUnit(); // 0x0049DA50
D2UnitStrc* __cdecl TEXT_GetTextUnit(); // 0x0049E8B0
extern "C" void __cdecl INV_ClearSkillPointsHighlight(); // 0x004AA8F0
void __fastcall MONUNIQUE_SetBossHcIdx(D2UnitStrc* pUnit, unsigned short wSuperUniqueId); // 0x004AC7A0
extern "C" void __fastcall MONSTER_SetOwnerGUID(D2UnitStrc* pUnit, int nValue); // 0x004AE150
void __fastcall NPCMENU_StoreMessage(const D2GSPacketSrv4E* pPacket); // 0x004B3240
void __fastcall NPCMENU_HandleNpcTransaction(D2PacketSrv2AStrc* pPacket); // 0x004B6390
void __fastcall TEXT_SetNameFromPacket(D2GSPacketSrv78* pPacket); // 0x004B9010
void __fastcall ITEM_ApplyTownPortalState(D2GSPacketSrv60* pPacket); // 0x004BDF30
void __fastcall ITEM_HandleAddToGround(D2GSPacketSrv9C* pPacket); // 0x004C25B0
void __fastcall PLAYERLIST_FreeRosterInfoList(D2RosterInfoStrc** ppRosterInfo); // 0x004DC2B0
extern unsigned char* gpSaveBuffer; // 0x007A5224
extern int gnSentBytes; // 0x007A6AF8
extern int gnSentPackets; // 0x007A6B00
extern int gbCursorVisible; // 0x007A6B08
extern int gnHotkeyMode; // 0x007A7418
extern int gnTimerEnd; // 0x007A7464
extern unsigned int gnPhaseMax; // 0x007A89C0
extern int gnPhase; // 0x007A8A24
extern unsigned int gnPhaseTotal; // 0x007A8A38
extern unsigned int gnPhaseLeft; // 0x007A8A3C
extern int gdwViewEffectStartTick; // 0x007B8D10
extern unsigned char gabGlobalPalShifts[0x1E][0x100]; // 0x007B9580
extern int gbGlobalPalShifts; // 0x007BB380
extern int gnOptionArrowFrame; // 0x007BC944
extern D2CelFileStrc* gpSliderDisabledCel; // 0x007BC950
extern D2CelFileStrc* gpSliderEnabledCel; // 0x007BC954
extern D2CelFileStrc* gpSliderKnobCel; // 0x007BC958
extern int gbAnyLeftPanelOpen; // 0x007BC968
extern int gbAnyPanelOpen; // 0x007BC96C
extern int gnOptionLastX; // 0x007BC980
extern int gnOptionLastY; // 0x007BC984
extern int gbHoverInGrid; // 0x007BCBE4
extern int gnTradeState; // 0x007C0E7C
void __cdecl WARDENCLIENT_DrawHostileIcon(); // 0x00496B10
void __cdecl PANEL_DrawQuantityWarningIcons(); // 0x00497E00
void __cdecl PANEL_DrawLifeManaText(); // 0x00498120
void __cdecl PANEL_ClearPair(); // 0x00498E80
void __cdecl PANEL_SetBeltExpandedMode(); // 0x00498E90
void __cdecl PANEL_DrawControlPanel(); // 0x00499450
void __cdecl PANEL_LoadPartyCels(); // 0x0049C0A0
void __cdecl PANEL_FreePartyCels(); // 0x0049C0F0
void __cdecl PANEL_DrawPartyPanel(); // 0x0049C3D0
void __cdecl TEXT_InitWaypointData(); // 0x0049C6A0
void __cdecl TEXT_CloseWaypointPanel(); // 0x0049C700
void __cdecl TEXT_DrawWaypointPanel(); // 0x0049C9C0
void __cdecl sub_0049CF50_SendWaypointClose(); // 0x0049CF50
void __cdecl TEXT_LoadTextSettings(); // 0x0049D440
void __cdecl sub_0049FF00_Nop(); // 0x0049FF00
void __cdecl TEXT_DispatchTextData(); // 0x0049FF10
extern "C" void __cdecl QUESTLOG_ResetQuestButtonState(); // 0x004A3000
extern "C" void __cdecl INV_ClearGoldDialogFlag(); // 0x004A7A80
extern int gbPlaybackRequested; // 0x007A277C
extern D2CelFileStrc* gpLoadingCell; // 0x007A2794
extern D2CelFileStrc* gpBuySellButton; // 0x007A287C
extern int gnHoverTextState; // 0x007A2C78
extern int gnPopUpTextMode; // 0x007A2D28
extern int gnAutomapMode; // 0x007A5150
D2BitBufferStrc* __cdecl MONSTER_GetQuestFlags(); // 0x004B32D0
