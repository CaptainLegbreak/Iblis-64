// The 1.14d functions the replay cases call: their addresses in the stock Game.exe and their signatures.
// Facts about 1.14d (from Iblis Codex's build/functions.json, copied here), not bytes of it. The engine runner
// calls the same functions by name.
#pragma once

#include "../../../Source/Include/D2Structs.h"
#include "../../../Source/Include/D2Primitives.h"
#include "../../../Source/Include/D2DataTbls.h"
#include "../../../Source/Include/D2Drlg.h"
#include "../../../Source/Include/D2DrlgRooms.h"
#include "../../../Source/Include/D2GameStrc.h"
#include "../../../Source/Include/D2ItemsWorld.h"

struct D2ClientStrc;

namespace replay
{
// A function of the game: its 1.14d address and its type, for both runners.
#define REPLAY_FUNCTIONS(X)                                                                                   \
    X(SEED_InitLowSeed, 0x00650E40, void(__fastcall*)(D2SeedStrc*, unsigned int))                             \
    X(SEED_RollRandomNumber, 0x0045C370, unsigned __int64(__fastcall*)(D2SeedStrc*))                          \
    X(SEED_RollLimitedRandomNumber, 0x0045C390, unsigned int(__fastcall*)(D2SeedStrc*, int))                  \
    X(BITMANIP_Initialize, 0x00410E40, void(__stdcall*)(D2BitBufferStrc*, unsigned char*, int))               \
    X(BITMANIP_GetSize, 0x00410E90, int(__stdcall*)(D2BitBufferStrc*))                                        \
    X(BITMANIP_Write, 0x00410EB0, void(__stdcall*)(D2BitBufferStrc*, int, int))                               \
    X(BITMANIP_ReadBits, 0x00410F60, unsigned int(__stdcall*)(D2BitBufferStrc*, int))                     \
    X(BITMANIP_ReadSigned, 0x00411030, int(__stdcall*)(D2BitBufferStrc*, int))                                \
    X(BITMANIP_GoToNextByte, 0x00411070, void(__stdcall*)(D2BitBufferStrc*))                                  \
    X(FOG_ComputeChecksum, 0x00411130, int(__stdcall*)(unsigned char*, int))                                 \
    X(SFileOpenArchive, 0x0041BA60, int(__stdcall*)(const char*, int, unsigned int, void**))                  \
    X(SFileOpenFileEx, 0x004192F0, int(__stdcall*)(void*, const char*, unsigned int, void**))                 \
    X(SFileGetFileSize, 0x00416370, int(__stdcall*)(void*, unsigned int*))                                    \
    X(SFileReadFile, 0x0041B050, int(__stdcall*)(void*, void*, int, int*, void*))                             \
    X(SFileCloseFile, 0x004198D0, int(__stdcall*)(void*))                                                     \
    X(DATATBLS_LoadAllTxts, 0x00619300, void(__stdcall*)(void*, int, int))                                    \
    X(FOG_SetLogPrefix, 0x00407960, void(__fastcall*)(const char*))                                           \
    X(FOG_InitErrorMgr, 0x00408CE0, void(__fastcall*)(const char*, const char*, int))                         \
    X(MAINMENUS_InitStorm, 0x00406870, void(__fastcall*)(int, int))                                           \
    X(FOG_AsyncDataInitialize, 0x0040A390, void(__fastcall*)(int, int))                                       \
    X(FOG_InitHuffman, 0x0040B0C0, void(__cdecl*)())                                                          \
    X(STRTABLE_GetLanguage, 0x00525150, int(__cdecl*)())                                                      \
    X(STRTABLE_LoadStringTables, 0x005259C0, int(__fastcall*)(D2PoolSystemStrc*, const char*, int))          \
    X(DUNGEON_AllocAct, 0x006194A0,                                                                           \
      D2DrlgActStrc*(__stdcall*)(unsigned char, unsigned int, int, D2GameStrc*, unsigned char, D2PoolSystemStrc*, \
                                 int, void(__stdcall*)(void*), void(__stdcall*)(int, int, int, int)))         \
    X(DUNGEON_FreeAct, 0x0061AFD0, void(__stdcall*)(D2DrlgActStrc*))                                          \
    X(DRLG_GetLevel, 0x00642BB0, D2DrlgLevelStrc*(__stdcall*)(D2DrlgStrc*, int))                              \
    X(DRLG_InitLevel, 0x006424A0, void(__stdcall*)(D2DrlgLevelStrc*))                                         \
    X(SBigNew, 0x00423950, void(__stdcall*)(void**))                                                          \
    X(SBigDel, 0x00424E40, void(__stdcall*)(void*))                                                           \
    X(SBigFromUnsigned, 0x004238B0, void(__stdcall*)(void*, unsigned int))                                    \
    X(SBigToUnsigned, 0x00421550, void(__stdcall*)(void*, unsigned int*))                                     \
    X(SBigAdd, 0x00423790, void(__stdcall*)(void*, void*, void*))                                             \
    X(SBigSub, 0x00423AC0, void(__stdcall*)(void*, void*, void*))                                             \
    X(SBigShl, 0x00423A80, void(__stdcall*)(void*, void*, unsigned int))                                      \
    X(SBigMod, 0x00424ED0, void(__stdcall*)(void*, void*, void*))                                             \
    X(SBigDiv, 0x00424E70, void(__stdcall*)(void*, void*, void*))                                             \
    X(SBigFromBinary, 0x00423850, void(__stdcall*)(void*, const void*, unsigned int))                         \
    X(FOG_GetSystemInfo, 0x00407360, int*(__cdecl*)())                                                       \
    X(SERVER_Initialize, 0x0052B7A0, void(__stdcall*)(int, int))                                              \
    X(GAME_InitGameDataTable, 0x0052C0A0, void(__stdcall*)(void*, void*))                                    \
    X(GAME_Initialize, 0x00530690, int(__stdcall*)())                                                         \
    X(GAME_SetInitSeed, 0x0052C320, void(__stdcall*)(int))                                                    \
    X(SrvCreateNewEmptyGame, 0x00530930,                                                                      \
      int(__stdcall*)(char*, const char*, const char*, unsigned int, unsigned char, unsigned char, unsigned char, \
                      unsigned short*))                                                                       \
    X(GAME_GetGameGUIDFromGameId, 0x0052C060, int(__fastcall*)(unsigned short))                               \
    X(GAME_LockGame, 0x0052E860, D2GameStrc*(__fastcall*)(int))                                              \
    X(SrvFreeGame, 0x0052C7F0, void(__fastcall*)(int, D2GameStrc*))                                               \
    X(DUNGEON_GetTownLevelIdFromActNo, 0x0061AB70, int(__stdcall*)(unsigned char))                            \
    X(DUNGEON_FindActSpawnLocationEx, 0x0061B060,                                                             \
      D2ActiveRoomStrc*(__stdcall*)(D2DrlgActStrc*, int, int, int*, int*, int))                               \
    X(D2GAME_SpawnMonster, 0x005B2F20,                                                                        \
      D2UnitStrc*(__fastcall*)(D2GameStrc*, D2ActiveRoomStrc*, int, int, int, int, int, short))               \
    X(ITEMS_DropTreasureClassById, 0x0055AFA0,                                                                \
      void(__fastcall*)(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, int, int, int, D2UnitStrc**, int*, int))   \
    X(ClientAddToGame, 0x00539A30,                                                                            \
      D2ClientStrc*(__fastcall*)(D2GameStrc*, int, unsigned char, const char*, const char*, int, unsigned char, int, int)) \
    X(D2GAME_SAVE_GetUnitDataFromFile, 0x005345A0,                                                            \
      int(__fastcall*)(D2GameStrc*, D2ClientStrc*, const char*, int, D2UnitStrc**, D2ActiveRoomStrc*, int, int)) \
    X(PLRSAVE2_CreateSaveFile, 0x00569AD0,                                                                    \
      int(__fastcall*)(D2GameStrc*, D2UnitStrc*, unsigned char*, unsigned int*, unsigned int, int, int))   \
    X(CLIENTS_SpawnPlayer, 0x005394A0,                                                                        \
      void(__fastcall*)(D2ClientStrc*, D2UnitStrc*, D2GameStrc*, D2ActiveRoomStrc*, int, int))                \
    X(GAME_UpdateProgress, 0x0052D870, void(__fastcall*)(D2GameStrc*))                                        \
    X(D2GAME_PACKETCALLBACK_Rcv0x01_Walk, 0x005497E0, int(__fastcall*)(D2GameStrc*, D2UnitStrc*, void*, int)) \
    X(D2GAME_PACKETCALLBACK_Rcv0x03_Run, 0x005498D0, int(__fastcall*)(D2GameStrc*, D2UnitStrc*, void*, int))  \
    X(D2GAME_PACKETCALLBACK_Rcv0x08_ShiftLeftSkillHold, 0x00549E80,                                           \
      int(__fastcall*)(D2GameStrc*, D2UnitStrc*, void*, int))                                                   \
    X(D2GAME_PACKETCALLBACK_Rcv0x06_LeftSkillOnUnit, 0x00549D80,                                              \
      int(__fastcall*)(D2GameStrc*, D2UnitStrc*, void*, int))                                                 \
    X(D2GAME_PACKETCALLBACK_Rcv0x0D_RightSkillOnUnit, 0x0054A040,                                             \
      int(__fastcall*)(D2GameStrc*, D2UnitStrc*, void*, int))                                                 \
    X(CLIENTS_SetPlayerUnitAlive, 0x00537970, void(__fastcall*)(D2ClientStrc*))                              \
    X(PLRSAVE_ReadSaveData, 0x00534330,                                                                       \
      int(__fastcall*)(D2GameStrc*, D2ClientStrc*, void*, unsigned int, D2UnitStrc**, D2ActiveRoomStrc*, int, int)) \
    X(SUNIT_GetServerUnit, 0x00552F60, D2UnitStrc*(__fastcall*)(D2GameStrc*, int, int))                        \
    X(STATLIST_UnitGetStatValue, 0x00625480, int(__stdcall*)(D2UnitStrc*, int, unsigned short))

// The game's globals the cases read: their 1.14d addresses, for both runners.
#define REPLAY_GLOBALS(X) X(sgtDataTables, 0x0096BC30, D2DataTablesStrc) X(gtGameDataTable, 0x007A0690, char) \
    X(gtGameList, 0x007A0630, char)

template <class T> using Type = T;     // lets a function-pointer type be written before its name

struct Functions
{
#define REPLAY_MEMBER(name, va, type) Type<type> name;
    REPLAY_FUNCTIONS(REPLAY_MEMBER)
#undef REPLAY_MEMBER
#define REPLAY_GLOBAL_MEMBER(name, va, type) type* name;
    REPLAY_GLOBALS(REPLAY_GLOBAL_MEMBER)
#undef REPLAY_GLOBAL_MEMBER
};

// The address of WinMain in 1.14d: the oracle's startup stops there (see Start).
const unsigned int kWinMain = 0x004066E0;

// Fills f for the runner this is compiled into; returns false (with a message on stderr) if it can't.
bool Bind(Functions* f, int argc, char** argv);

// Runs pfnCase with the game's process set up to nLevel (docs/REPLAY.md). Level 0: nothing. Level 1: the game's
// C runtime started as at a stock start (the oracle runs Game.exe's entry point and takes over at WinMain;
// the engine runner has its own runtime). Returns the exit code.
int Start(int nLevel, void (*pfnCase)());
}
