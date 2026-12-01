#pragma once
// D2Game's exports that the other modules call; included only by the units that use it.

struct D2StoredUnitRecordStrc;

extern "C" const char* __fastcall ROSTER_GetEntryName(D2StoredUnitRecordStrc* pEntry); // 0x004795C0
void __cdecl TEXT_FreeTextSliderCel(); // 0x004A51E0
int __cdecl GAME_GetAbortFlag(); // 0x00520AE0
void __fastcall GAME_DeleteBigNum(void* pArg); // 0x0052A600
void __stdcall GAME_SetInitSeed(int nInitSeed); // 0x0052C320
void __fastcall GAME_ProcessNetworkMessages(); // 0x0052CFE0
void __stdcall GAME_CloseAllGames(); // 0x0052E9C0
int __stdcall GAME_UpdateClients(int bForceUpdate1, int bForceUpdate2); // 0x0052FD90
int __stdcall GAME_Initialize(); // 0x00530690
void __fastcall PLAYER_SetVirtualPlayerCount(int nPlayers); // 0x00535780

struct D2GameDataTableStrc;
int __stdcall GAME_Shutdown(); // 0x0052C030
void __stdcall GAME_InitGameDataTable(D2GameDataTableStrc* pGameDataTbl, void* pGameList); // 0x0052C0A0

struct D2GameStrc;
struct D2ModeChangeStrc;
struct D2UnitStrc;
D2UnitStrc* __stdcall SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit); // 0x00553540
void __fastcall SUNIT_SetCombatMode(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode); // 0x00553570
int __fastcall SKILLS_StartBasicAttack(D2GameStrc* ptGame, D2UnitStrc* pUnit, D2UnitStrc* hTarget); // 0x0056E230
int __stdcall D2GAME_ModeChange(D2GameStrc* pGame, D2ModeChangeStrc* pModeChange, int bClearUsedSkill); // 0x005A7C20
void __stdcall MONSTERMODE_GetModeChangeInfo(D2UnitStrc* pUnit, int nMode, D2ModeChangeStrc* pModeChange); // 0x005A7E60

struct D2ServerCallbackFunctions;
extern int gdwGlobal_00882D14; // 0x00882D14
extern int gnGamesGUIDs[1024]; // 0x00882D38
extern D2ServerCallbackFunctions* gpD2EventCallbackTable; // 0x00883D50
extern int gbD2ServerCallbackFunctionsInitialized; // 0x00883D54
void __fastcall QUESTS_ObjectEvents(D2GameStrc* pGame, D2UnitStrc* pUnit); // 0x005449E0
int __stdcall OBJECTS_SpawnNothing(int nArg); // 0x00551FF0

void __stdcall TileSetHardwareFreeCallback(void* pfnCallback); // 0x00604A30

int __fastcall SKILLS_GetMonsterClassFromChain(int nMonsterId, int nNoInChain); // 0x0054DA60

int __cdecl GAME_GetCreateAccountResult(); // 0x00520B10
int __cdecl GAME_GetChangePasswordResult(); // 0x00520B20
