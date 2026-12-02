// The engine runner: binds the replay functions to the engine's own definitions. See docs/REPLAY.md.
#include "entry_points.h"
#include "crt_points.h"

// The engine runtime's addresses of the functions in crt_list.h, in its order (engine_crt.c).
extern "C" void* const gReplayEngineCrt[];

void __fastcall SEED_InitLowSeed(D2SeedStrc* pSeed, unsigned int nLowSeed);
unsigned __int64 __fastcall SEED_RollRandomNumber(D2SeedStrc* pSeed);
unsigned int __fastcall SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);
void __stdcall BITMANIP_Initialize(D2BitBufferStrc* pBuffer, unsigned char* pBitStream, int nSize);
extern "C" int __stdcall BITMANIP_GetSize(D2BitBufferStrc* pBuffer);
void __stdcall BITMANIP_Write(D2BitBufferStrc* pBuffer, int nValue, int nBits);
unsigned int __stdcall BITMANIP_ReadBits(D2BitBufferStrc* pBuffer, int nBits);
int __stdcall BITMANIP_ReadSigned(D2BitBufferStrc* pBuffer, int nBits);
void __stdcall BITMANIP_GoToNextByte(D2BitBufferStrc* pBuffer);
int __stdcall FOG_ComputeChecksum(unsigned char* pData, int nSize);
int __stdcall SFileOpenArchive(const char* szMpqName, int nPriority, unsigned int dwFlags, void** phMpq);
int __stdcall SFileOpenFileEx(void* hMpq, const char* szFileName, unsigned int dwFlags, void** phFile);
int __stdcall SFileGetFileSize(void* hFile, unsigned int* pdwFileSizeHigh);
int __stdcall SFileReadFile(void* hFile, void* pBuffer, int nToRead, int* pnRead, void* pOverlapped);
int __stdcall SFileCloseFile(void* hFile);
void __stdcall DataTablesInitAll(void* hArchive, int bLoadFiles, int extra);   // 0x00619300 (Codex's name)
static auto& DATATBLS_LoadAllTxts = DataTablesInitAll;
extern D2DataTablesStrc sgtDataTables;
void __fastcall FOG_SetLogPrefix(const char* szLogPrefix);
void __fastcall FOG_InitErrorMgr(const char* szProgramName, const char* szVersion, int bLogToFile);
void __fastcall MAINMENUS_InitStorm(int nDirectFlags, int nValue);
void __fastcall FOG_AsyncDataInitialize(int bEnable, int nUnused);
void __cdecl FOG_InitHuffman();
int __cdecl STRTABLE_GetLanguage();
int __fastcall STRTABLE_LoadStringTables(D2PoolSystemStrc* pMemPool, const char* szLanguage, int bExpansion);
D2DrlgActStrc* __stdcall DUNGEON_AllocAct(unsigned char nAct, unsigned int nInitSeed, int bClient, D2GameStrc* pGame,
                                          unsigned char nDifficulty, D2PoolSystemStrc* pMemPool, int nTownLevelId,
                                          void(__stdcall* pfAutoMap)(void*),
                                          void(__stdcall* pfTownAutoMap)(int, int, int, int));
void __stdcall DUNGEON_FreeAct(D2DrlgActStrc* ptAct);
D2DrlgLevelStrc* __stdcall DRLG_GetLevel(D2DrlgStrc* pDrlg, int nLevelId);
void __stdcall DRLG_InitLevel(D2DrlgLevelStrc* pLevel);
// Storm's big numbers, declared as the eax case calls them (the engine's own declarations name D2StormBigStrc).
struct D2StormBigStrc;
void __stdcall SBigNew(D2StormBigStrc** ppBig);
void __stdcall SBigDel(D2StormBigStrc* pBig);
void __stdcall SBigFromUnsigned(D2StormBigStrc* pBig, unsigned int nValue);
void __stdcall SBigToUnsigned(D2StormBigStrc* pBig, unsigned int* pnResult);
void __stdcall SBigAdd(D2StormBigStrc* pResult, D2StormBigStrc* pA, D2StormBigStrc* pB);
void __stdcall SBigSub(D2StormBigStrc* pResult, D2StormBigStrc* pA, D2StormBigStrc* pB);
void __stdcall SBigShl(D2StormBigStrc* pResult, D2StormBigStrc* pA, unsigned int nShift);
void __stdcall SBigMod(D2StormBigStrc* pResult, D2StormBigStrc* pA, D2StormBigStrc* pB);
void __stdcall SBigDiv(D2StormBigStrc* pResult, D2StormBigStrc* pA, D2StormBigStrc* pB);
void __stdcall SBigFromBinary(D2StormBigStrc* pBig, const void* pData, unsigned int nSize);

void __stdcall GAME_InitGameDataTable(struct D2GameDataTableStrc* pGameDataTbl, void* pGameList);
int __stdcall GAME_Initialize();
void __stdcall SERVER_Initialize(int nState, int bDisableNt);
void __stdcall GAME_SetInitSeed(int nInitSeed);
int __stdcall SrvCreateNewEmptyGame(char* szGameName, const char* szPassword, const char* szGameDescription,
                                    unsigned int nFlags, unsigned char nArenaTemplate, unsigned char nMaxLevelDifference,
                                    unsigned char nMaxPlayers, unsigned short* pGameId);
int __fastcall GAME_GetGameGUIDFromGameId(unsigned short nGameId);
D2GameStrc* __fastcall GAME_LockGame(int nGameGUID);
void __fastcall SrvFreeGame(int nGameGUID, D2GameStrc* pGame);
int __stdcall DUNGEON_GetTownLevelIdFromActNo(unsigned char nAct);
D2ActiveRoomStrc* __stdcall DUNGEON_FindActSpawnLocationEx(D2DrlgActStrc* ptAct, int nLevelId, int nTileIndex, int* pX,
                                                           int* pY, int nUnitSize);
D2UnitStrc* __fastcall D2GAME_SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId,
                                           int nAnimMode, int nMaxSearchRings, short nFlags);
void __fastcall ITEMS_DropTreasureClassById(D2GameStrc* pGame, D2UnitStrc* pMonster, D2UnitStrc* pPlayer, int nTCId,
                                            int nQuality, int nItemLevel, int bIgnoreNoDrop, D2UnitStrc** ppItems,
                                            int* pnItemsDropped, int nMaxItems);
struct D2ClientStrc;
D2ClientStrc* __fastcall ClientAddToGame(D2GameStrc* pGame, int nClientId, unsigned char nClassIdOrCharTemplate,
                                         const char* szClientName, const char* szAccount, int nCharSaveTransactionToken,
                                         unsigned char nLocale, int nUnused1, int nUnused2);
int __fastcall D2GAME_SAVE_GetUnitDataFromFile(D2GameStrc* pGame, D2ClientStrc* pClient, const char* szName, int bLoadSave,
                                               D2UnitStrc** ppPlayer, D2ActiveRoomStrc* pRoomArg, int nXArg, int nYArg);
int __fastcall PLRSAVE2_CreateSaveFile(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char* pData, unsigned int* pSize,
                                       unsigned int nMaxSize, int bUseTradeInventory, int nUnused);
void __fastcall CLIENTS_SpawnPlayer(D2ClientStrc* pClient, D2UnitStrc* pPlayer, D2GameStrc* pGame, D2ActiveRoomStrc* hRoom,
                                    int nXArg, int nYArg);
void __fastcall GAME_UpdateProgress(D2GameStrc* pGame);
int __fastcall D2GAME_PACKETCALLBACK_Rcv0x01_Walk(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pPacket, int nSize);
int __fastcall D2GAME_PACKETCALLBACK_Rcv0x03_Run(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pPacket, int nSize);
int __fastcall D2GAME_PACKETCALLBACK_Rcv0x08_ShiftLeftSkillHold(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pPacket, int nSize);
int __fastcall D2GAME_PACKETCALLBACK_Rcv0x06_LeftSkillOnUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pPacket, int nSize);
int __fastcall D2GAME_PACKETCALLBACK_Rcv0x0D_RightSkillOnUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pPacket, int nSize);
extern "C" void __fastcall CLIENTS_SetPlayerUnitAlive(D2ClientStrc* pClient);
struct D2SaveHeaderStrc;
int __fastcall PLRSAVE_ReadSaveData(D2GameStrc* pGame, D2ClientStrc* pClient, D2SaveHeaderStrc* pSave, unsigned int nSize,
                                    D2UnitStrc** ppPlayer, D2ActiveRoomStrc* pRoom, int nX, int nY);
D2UnitStrc* __fastcall SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);
int __stdcall STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);
struct D2GameDataTableStrc;
extern D2GameDataTableStrc gtGameDataTable;
extern char gtGameList[4];
struct D2FogSystemInfoStrc;
D2FogSystemInfoStrc* __cdecl FOG_GetSystemInfo();

bool replay::Bind(Functions* f, int, char**)
{
#define REPLAY_BIND(name, va, type) f->name = (Type<type>)&::name;
    REPLAY_FUNCTIONS(REPLAY_BIND)
#undef REPLAY_BIND
#define REPLAY_GLOBAL_BIND(name, va, type) f->name = (type*)&::name;
    REPLAY_GLOBALS(REPLAY_GLOBAL_BIND)
#undef REPLAY_GLOBAL_BIND
    int i = 0;
#define REPLAY_CRT_BIND(field, va, sym) gCrt.field = gReplayEngineCrt[i++];
    REPLAY_CRT(REPLAY_CRT_BIND)
#undef REPLAY_CRT_BIND
    return true;
}

void ReplayInstallCrashReport();                 // engine_crash.cpp

int replay::Start(int, void (*pfnCase)())
{
    ReplayInstallCrashReport();
    pfnCase();
    return 0;
}
