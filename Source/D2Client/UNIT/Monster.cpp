#include "D2MissileIds.h"
#include "D2StateIds.h"
#include "D2MonsterIds.h"
#include "D2LevelIds.h"
#include "D2StatIds.h"
#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2Txt.h"
#include "D2Constants.h"
#include "D2DataTbls.h"
#include "D2Path.h"
#include "D2UnitData.h"
#include "D2GameTypes.h"
#include "D2LevelTxt.h"
#include "D2MonModes.h"
#include "D2Structs.h"
#include "D2SkillIds.h"
#include "D2Unicode.h"
#include "D2ClientTypes.h"
#include "D2ClientGame.h"
#include "FogApi.h"
#include "D2LangApi.h"
#include "D2ClientApi.h"
#include "D2WinApi2.h"
#include "D2ClientHireling.h"
#include "D2CommonApi.h"
#include "D2CommonApi3.h"

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

#define STAT_LEVEL 12

#define STAT_ARMORCLASS_VS_HTH 33

#define H12_OFFSET(s, m) ((unsigned int)&((s*)0)->m)

struct D2PoolSystemStrc;
struct D2R01LightStrc;

struct Unicode;


struct D2HirelingTxt;

struct D2MonStats2Txt;

struct D2MonStatsTxt;

struct D2MonsterDataStrc;

struct D2MonCmdRecordStrc;

struct D2MissileStrc;

union D2SeedStrc;

struct D2StaticPathStrc;

struct D2SkillsTxt;

struct D2DirectionArgStrc;

struct D2ClientStringListStrc;

struct D2CoordStrc;

struct D2HirelingInitStrc;

struct D2UnitStrc;

struct D2DataTablesStrc;

struct D2MonStatsInitStrc;

struct D2MonAnimRecStrc;


extern "C" const char gszEmptyAssertText; // 0x006CC837



extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize); // 0x00681EF0

int __cdecl GAME_GetLadderFlag(); // 0x0044DCA0



int __stdcall DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom); // 0x0061A1B0


int __fastcall sub_00451F30_TestUnitFlag(D2UnitStrc* pUnit, int nFlag); // 0x00451F30

D2R01LightStrc* __fastcall DLIGHTMAP_MakeLightEntry(D2UnitStrc* pUnit, int nArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6); // 0x00474160


void __stdcall SKILLS_AssignSkill(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bRemove, const char* szFile, int nLine); // 0x00647280

void __fastcall DLIGHTMAP_ReleaseLight(D2R01LightStrc* pLight); // 0x004743D0


D2R01LightStrc* __stdcall SKILLS_SwapSkillListLight(D2UnitStrc* pUnit, void* pValue); // 0x00643A00

void __stdcall PATH_RemoveCollisionFootprint(D2UnitStrc* pUnit); // 0x00649F50

void __stdcall UNITROOM_RemoveUnitFromRoom(D2UnitStrc* pUnit); // 0x0064C370

extern const unsigned int gdwBitMasks[]; // 0x006CE268



typedef char H12_check_unit_a[(H12_OFFSET(D2UnitStrc, dwAnimMode) == 0x10 && H12_OFFSET(D2UnitStrc, pSeed) == 0x20) ? 1 : -1];

typedef char H12_check_unit_b[(H12_OFFSET(D2UnitStrc, pDynamicPath) == 0x2C && H12_OFFSET(D2UnitStrc, nActionFrame) == 0x4E) ? 1 : -1];

typedef char H12_check_unit_c[(H12_OFFSET(D2UnitStrc, dwFlags) == 0xC4 && H12_OFFSET(D2UnitStrc, nSeqCurrentFramePrecise) == 0x44) ? 1 : -1];

typedef char H12_check_txt_a[(H12_OFFSET(D2MonStatsTxt, nSplClientEnd) == 0x1A7 && H12_OFFSET(D2MonStats2Txt, nInfernoRollback) == 0x10A) ? 1 : -1];

typedef char H12_check_txt_b[(sizeof(D2SkillsTxt) == 0x23C && H12_OFFSET(D2DataTablesStrc, nSkillsTxtRecordCount) == 0xBA0) ? 1 : -1];

typedef char H12_check_txt_c[(H12_OFFSET(D2DataTablesStrc, pSkillsTxt) == 0xB98 && sizeof(D2MissileStrc) == 0x5C) ? 1 : -1];

typedef char H12_check_unit_d[(H12_OFFSET(D2UnitStrc, dwFlagEx) == 0xC8) ? 1 : -1];

typedef char H12_check_misc[(H12_OFFSET(D2MissileStrc, nSkillLevel) == 0x30 && sizeof(D2MonAnimRecStrc) == 12) ? 1 : -1];

extern D2MonAnimRecStrc gaMonAnimRecords[]; // 0x00725220

extern D2MonAnimRecStrc gaMonAnimRecordsMoving[16]; // 0x007252E0



D2MonStatsTxt* __fastcall DATATBLS_GetMonStatsTxtRecord(int nMonsterId); // 0x00451F80



unsigned int __fastcall SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax); // 0x0045C390







void __stdcall MONSTER_SpawnQuillRatMissiles(D2UnitStrc* pUnit, int nMissile, int nX, int nY); // 0x004AF1B0



D2UnitStrc* __fastcall MISSILE_SubmitMissileRequest(D2UnitStrc* pUnit, int nRequest, int nX, int nY, int nA, int nB); // 0x004CDB40



void __stdcall SKILLS_SetFlags(D2SkillStrc* pSkill, int nValue); // 0x00644660

void __stdcall PATH_SetPathingFlag(D2DynamicPathStrc* pPath, int nArg); // 0x00648750

extern "C" void __stdcall PATH_SetPathTarget(D2DynamicPathStrc* pDynamicPath, D2UnitStrc* pUnit); // 0x00648B90

void __stdcall PATH_SetDirectionToPoint(D2DynamicPathStrc* pPath, int nX, int nY, int bSetBothDirections); // 0x00649EF0

typedef char I07_check_unit_a[(I07_OFFSET(D2UnitStrc, pSeed) == 0x20 && I07_OFFSET(D2UnitStrc, pDynamicPath) == 0x2C) ? 1 : -1];

typedef char I07_check_unit_b[(I07_OFFSET(D2UnitStrc, dwFlagEx) == 0xC8 && I07_OFFSET(D2StaticPathStrc, nYPos) == 0x10) ? 1 : -1];

void __stdcall PATH_SetDirection(D2DynamicPathStrc* pPath, D2DirectionArgStrc tDirection); // 0x006488A0

extern const int gaBloodOffsetY[]; // 0x006DA5F0

extern const int gaBloodOffsetX[]; // 0x006DA610


extern int gdwGlobal_007C0E54; // 0x007C0E54



int __stdcall ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int nLine, const char* szFile); // 0x006280A0

#include "D2ClientNpcMenu.h"
#include "D2Packets.h"
#include "D2LangDecls.h"



void __stdcall sub_M103_EmitSink(int nValue);

typedef char I20_check_unit_a[(I20_OFFSET(D2UnitStrc, dwAnimMode) == 0x10 && I20_OFFSET(D2UnitStrc, pSeed) == 0x20) ? 1 : -1];

typedef char I20_check_unit_b[(I20_OFFSET(D2UnitStrc, pDynamicPath) == 0x2C && I20_OFFSET(D2UnitStrc, nActionFrame) == 0x4E) ? 1 : -1];

typedef char I20_check_unit_c[(I20_OFFSET(D2UnitStrc, dwFlags) == 0xC4 && I20_OFFSET(D2UnitStrc, nSeqCurrentFramePrecise) == 0x44) ? 1 : -1];

typedef char I20_check_txt_a[(I20_OFFSET(D2MonStatsTxt, nSplClientEnd) == 0x1A7 && I20_OFFSET(D2MonStats2Txt, nInfernoRollback) == 0x10A) ? 1 : -1];

typedef char I20_check_txt_b[(sizeof(D2SkillsTxt) == 0x23C && I20_OFFSET(D2DataTablesStrc, nSkillsTxtRecordCount) == 0xBA0) ? 1 : -1];

typedef char I20_check_txt_c[(I20_OFFSET(D2DataTablesStrc, pSkillsTxt) == 0xB98 && sizeof(D2MissileStrc) == 0x5C) ? 1 : -1];

typedef char I20_check_unit_d[(I20_OFFSET(D2UnitStrc, dwFlagEx) == 0xC8) ? 1 : -1];

typedef char I20_check_misc[(I20_OFFSET(D2MissileStrc, nSkillLevel) == 0x30 && sizeof(D2MonAnimRecStrc) == 12) ? 1 : -1];


static D2MonAnimRecStrc* MONSTER_GetAnimRecord(D2UnitStrc* pUnit); // 0x004AF400

static void MONSTER_HandleSkillEvent(D2UnitStrc* pUnit); // 0x004AF2E0

static void MONSTER_ReplaySequence(D2UnitStrc* pUnit); // 0x004AFB60

static int MONSTER_HasMonStatsFlag(D2UnitStrc* pUnit, D2MonCmdRecordStrc* pRecord); // 0x004AFBC0

static void MONSTER_CreateDeathMissiles(D2UnitStrc* pUnit); // 0x004AFC10

static inline void MONSTER_SetNpcMenuState(int nState); // 0x004B17D0

static inline void MONSTER_SetNpcMenuUnit(D2UnitStrc* pUnit); // 0x004B17E0

static inline void MONSTER_SetNpcMenuValue(unsigned short wValue); // 0x004B17F0

static inline bool MONSTER_IsStringUnused(unsigned short wString); // 0x004B1800


struct D2RoomStrc;

struct D2DifficultyLevelsTxt;

unsigned char __stdcall INVENTORY_GetEightWayDirection(unsigned char nIndex); // 0x0063E7A0

unsigned char __stdcall PATH_GetDirection(D2DynamicPathStrc* pPath); // 0x006487F0

int __stdcall UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode); // 0x00624690

void __stdcall STATLIST_AllocStatListEx(D2UnitStrc* pUnit, int nFlags, void* pCallback, void* pGame); // 0x00626D40

D2InventoryStrc* __stdcall INVENTORY_AllocInventory(D2PoolSystemStrc* pMemPool, D2UnitStrc* pOwner); // 0x0063ABD0

void __stdcall PATH_SetVelocity(D2DynamicPathStrc* pDynamicPath, int nVelocity, const char* szFile, int nLine); // 0x00648690

void __stdcall PATH_SetDirection(D2DynamicPathStrc* pDynamicPath, unsigned char nDirection); // 0x006488A0

static void MONSTER_HandleMonsterEvent(D2UnitStrc* pUnit, int nEvent); // 0x004AE4F0

extern const char gszMonsterSourceFile[]; // 0x006DA5C8

void __stdcall PATH_AllocDynamicPath(void*, D2RoomStrc*, int, int, D2UnitStrc*, int); // 0x00649D00

int __stdcall MONSTERS_IsDead(D2UnitStrc*); // 0x0063EA40

void __stdcall PATH_SetFootprintCollisionMask(D2DynamicPathStrc*, int); // 0x00648C30

void __stdcall D2COMMON_11062_Return(D2UnitStrc*, int); // 0x0063EBC0


int __fastcall MONSTER_CheckMonsterFacing(D2UnitStrc*, D2UnitStrc*, int, int); // 0x004AE7B0

int __fastcall GFXUTIL_ForEachUnitInAdjacentRooms(D2UnitStrc*, int, int, int (__fastcall*)(D2UnitStrc*,D2UnitStrc*,int,int)); // 0x0046C570

extern Unicode gwszNameSeparator[2];                                                                // 0x007C0C58


extern "C" unsigned short* __fastcall sub_005267E0(unsigned short* pDst, const unsigned short* pSrc);     // 0x005267E0

void __fastcall MONSTER_HandleMonsterCommand(int nCommand, D2UnitStrc* pUnit, D2MonCommandStrc* pCommand); // 0x004AFF60

enum { CASE_BOUND = 0x100 };

static void MONSTER_HandleAttackEvent(D2UnitStrc* pUnit); // 0x004AF6A0

int __fastcall UNITS_CanSwitchAI(int nMonsterId); // 0x00623470

extern D2MonCmdRecordStrc gaMonCmdRecords[];                                                        // 0x006DA4D8



void __cdecl GAME_ResetMouseState(); // 0x0044DA40














void __fastcall sub_004AC840(D2UnitStrc* pUnit, int nFlag);                                                 // 0x004AC840




void __fastcall MONSTER_SpawnBloodMissiles(D2UnitStrc* pUnit, int nArg1, int nArg2);                   // 0x004AF890

int __fastcall SOUNDINST_PlaySound(int nSoundId, D2UnitStrc* pUnit, int nDelay, int nArg3, int nArg4); // 0x004B9A00


void __fastcall SKILLS_StartSkillOnUnit(D2UnitStrc* pUnit, D2MonCommandStrc* pCommand);              // 0x004C6EB0

void __fastcall SKILLS_StartSkillAtPos(D2UnitStrc* pUnit, D2MonCommandStrc* pCommand);                                // 0x004C6F40


void __stdcall UNITS_SetUsedSkill(D2UnitStrc* pUnit, D2SkillStrc* pUsedSkill);                              // 0x00620210

void __stdcall STATLIST_DeactivateTemporaryStates(D2UnitStrc* pUnit);                                       // 0x006272E0

int __stdcall STATES_CheckStateMaskShatterOnUnit(D2UnitStrc* pUnit);                                       // 0x0063A6F0

void __stdcall PATH_ClearPathingFlagAndPoints(D2DynamicPathStrc* pDynamicPath);                                // 0x00648730

void __stdcall D2COMMON_10160_PathUpdateDirection(D2DynamicPathStrc* pDynamicPath, unsigned char bDir); // 0x00648820

void __stdcall PATH_SetTargetPos(D2DynamicPathStrc* pDynamicPath, unsigned short nX, unsigned short nY); // 0x00648AD0

void __stdcall PATH_SetUnitDeadCollision(D2UnitStrc* pUnit, int bForGameLogic);                             // 0x00649F70

void __stdcall PATH_AddCollisionFootprintForOptionalUnit(D2UnitStrc* pUnit);                                // 0x0064A0E0


static void MONSTER_RefreshMonsterMode(D2UnitStrc* pUnit);                                             // 0x004AE1D0

static void MONSTER_UpdateCollisionForMode(D2UnitStrc* pUnit, int nMode);                              // 0x004AFCE0

static void MONSTER_UpdateFrame(D2UnitStrc* pUnit); // 0x004AF4C0

static void MONSTER_HandleAttackEvent(D2UnitStrc* pUnit);

static void MONSTER_CastRandomCurse(D2UnitStrc* pUnit); // 0x004AE400

int gpEventUnit; // 0x007C0C5C

int gnDialogCount; // 0x007C0E5C

void* __cdecl sub_004E03B0(); // 0x004E03B0

void* __cdecl sub_004E03E0(); // 0x004E03E0

void* __cdecl sub_004E0410(); // 0x004E0410

inline D2MonStatsTxt* __fastcall DATATBLS_GetMonStatsTxtRecord_Inl(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        return &sgptDataTables->pMonStatsTxt[nMonsterId];
    }

    return 0;
}

static inline int sub_n5b_Distance(int nDelta);
static inline int sub_n5b_IsTypeFlag1(D2UnitStrc* pUnit);
static inline D2MonStatsTxt* sub_n5b_GetMonStatsTxtRecord(int nMonsterId);
static inline D2MonStats2Txt* sub_n5b_GetMonStats2TxtRecord(int nMonsterId);
static inline void sub_b1_WalkTo(D2UnitStrc* pUnit, D2MonCommandStrc* pCommand, int nMode);


void __fastcall MONSTER_GetMonsterName(D2UnitStrc* pUnit, Unicode* wszName, int nLength, unsigned short nNameId); // 0x004ADEA0

static inline D2MonStatsTxt* CLIENT_GetMonStatsTxtRecord(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        return &sgptDataTables->pMonStatsTxt[nMonsterId];
    }
    return 0;
}

// 0x004AE080
extern "C" int __fastcall NPCMENU_GetMonsterTypeFlags(D2UnitStrc* pUnit, unsigned short nMask)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
    {
        D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
        if (pMonsterData)
            return pMonsterData->nClientFlags & nMask;
    }
    return 0;
}



// 0x004AE0A0
void __fastcall MONSTER_SetClientFlags(D2UnitStrc* pUnit, unsigned short wFlags)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
    {
        D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
        if (pMonsterData)
        {
            pMonsterData->nClientFlags = wFlags;
            pMonsterData->pMonstatsTxt = CLIENT_GetMonStatsTxtRecord(pUnit->dwClassId);
        }
    }
}

// 0x004AE0E0
void __fastcall MONSTER_FreeMonsterName(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
    {
        D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
        if (pMonsterData && pMonsterData->wszMonName)
        {
            FOG_Free(pMonsterData->wszMonName, gszMonsterSourceFile, 0x66, 0);
            pMonsterData->wszMonName = 0;
        }
    }
}

// 0x004AE110
extern "C" unsigned int* __fastcall MONSTER_GetMonInteractPtr(D2UnitStrc* pUnit) {
    D2MonsterDataStrc* pMonsterData = (pUnit && pUnit->dwUnitType == UNIT_MONSTER) ? pUnit->pMonsterData : 0;
    if (!pMonsterData) {
        return 0;
    }
    return (unsigned int*)&pMonsterData->pMonInteract;
}

static inline D2MonsterDataStrc* CLIENT_GetMonsterDataInline(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
    {
        return pUnit->pMonsterData;
    }

    return 0;
}

// 0x004AE130
int __fastcall MONSTER_GetOwnerGUID(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pMonsterData = CLIENT_GetMonsterDataInline(pUnit);
    if (!pMonsterData)
    {
        return -1;
    }

    return pMonsterData->nOwnerGUID;
}

// 0x004AE150
extern "C" void __fastcall MONSTER_SetOwnerGUID(D2UnitStrc* pUnit, int nValue) {
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData) {
        pUnit->pMonsterData->nOwnerGUID = nValue;
    }
}

// 0x004AE170
extern "C" int* __fastcall MONSTER_GetAiValuePtr(D2UnitStrc* pUnit) {
    D2MonsterDataStrc* pMonsterData = (pUnit && pUnit->dwUnitType == UNIT_MONSTER) ? pUnit->pMonsterData : 0;
    if (!pMonsterData) {
        return 0;
    }
    return &pMonsterData->nAiValue;
}

// 0x004AE190
void __fastcall MONSTER_SetMinionSpawnClassId(D2UnitStrc* pUnit, int nValue)
{
    D2MonsterDataStrc* pMonsterData = CLIENT_GetMonsterDataInline(pUnit);
    if (pMonsterData)
    {
        pMonsterData->nMinionSpawnClassId = nValue;
    }
}

// 0x004AE1B0
int __fastcall MONSTER_GetMinionSpawnClassId(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pMonsterData = CLIENT_GetMonsterDataInline(pUnit);
    if (!pMonsterData)
    {
        return -1;
    }

    return pMonsterData->nMinionSpawnClassId;
}

// 0x004AE1D0
static void MONSTER_RefreshMonsterMode(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
    {
        const unsigned int nMode = pUnit->dwAnimMode;
        if (nMode < 0x10 && nMode && nMode != 0xC)
        {
            CUNIT_SetPathTargetToTargetUnit(pUnit, 0);
            UNITMODE_RecacheUnitPath(pUnit);
            UNITMODE_SetUnitMode(pUnit, 1);
        }
    }
}

// 0x004AE210
void __fastcall MONSTER_SetMonsterLight(D2UnitStrc* pUnit)
{
    const int nType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nType != UNIT_MONSTER)
    {
        return;
    }

    D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord_Inl(pUnit->dwClassId);
    if (!pMonStatsTxtRecord)
    {
        return;
    }

    D2MonStats2Txt* pMonStats2TxtRecord = UNITS_GetMonStats2TxtRecordFromMonsterId(pUnit->dwClassId);
    if (!pMonStats2TxtRecord)
    {
        return;
    }

    unsigned char nLight = MONSTERS_GetMaximalLightRadius(pUnit);
    if (nLight < pMonStats2TxtRecord->nLightRadius)
    {
        nLight = pMonStats2TxtRecord->nLightRadius;
    }

    if (DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit)) == LEVEL_DENOFEVIL && INV_GetTableByte(0, 1) && !sub_00451F30_TestUnitFlag(pUnit, 0x200000)
        && pMonStatsTxtRecord->nAlign != 1 && pMonStatsTxtRecord->nAlign != 2)
    {
        nLight = 3;
    }
    else if (!nLight)
    {
        return;
    }

    D2R01LightStrc* pLight = DLIGHTMAP_MakeLightEntry(pUnit, 0, nLight, 0xFF, pMonStats2TxtRecord->nLight_R, pMonStats2TxtRecord->nLight_G, pMonStats2TxtRecord->nLight_B);
    if (pUnit->pLight)
    {
        CUNIT_FreeLight(pUnit);
    }

    pUnit->pLight = pLight;
    CUNIT_SetStartLight(pUnit, nLight);
}

// 0x004AE320
int __fastcall MONSTER_IsChampionMonster(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
        return MONUNIQUE_CheckMonTypeFlag(pUnit, 0x04);
    return 0;
}

// 0x004AE340
int __fastcall MONSTER_IsGhostlyMonster(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
        return MONUNIQUE_CheckMonTypeFlag(pUnit, 0x40);
    return 0;
}

// 0x004AE360
int __fastcall MONSTER_IsUniqueMonster(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
        return MONUNIQUE_CheckMonTypeFlag(pUnit, 0x08);
    return 0;
}

// 0x004AE380
int __fastcall MONSTER_IsMinionMonster(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
        return MONUNIQUE_CheckMonTypeFlag(pUnit, 0x10);
    return 0;
}

// 0x004AE3A0
int __fastcall MONSTER_IsSuperUniqueMonster(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER)
        return MONUNIQUE_CheckMonTypeFlag(pUnit, 0x02);
    return 0;
}

// 0x004AE3C0
void __fastcall MONSTER_OwnerMissileHit(D2UnitStrc* pUnit)
{
    D2UnitStrc* pOwner = CUNIT_GetOwnerUnit(pUnit);
    if (pOwner)
    {
        D2_ASSERT(pOwner->dwUnitType == UNIT_MISSILE, 353);
        MISSILE_CltMissileHit(pOwner, 0, 0);
    }
}

static inline unsigned int sub_H12_SeedStep(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = pSeed->nHighSeed + 0x6AC690C5i64 * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

static inline int sub_H12_UnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetXPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

static inline int sub_H12_UnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetYPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

// 0x004AE400
static void MONSTER_CastRandomCurse(D2UnitStrc* pUnit)
{
    const int nIndex = sub_H12_SeedStep(&pUnit->pSeed) % 5;
    D2_ASSERT(nIndex < 5, 0x174);

    const int nSkill = gaRandomCurseSkills[nIndex];
    D2UnitStrc* pMissile = MISSILE_SubmitMissileRequest(pUnit, nSkill, sub_H12_UnitX(pUnit), sub_H12_UnitY(pUnit), 0, 1);
    if (pMissile)
    {
        UNITS_StoreOwner(pMissile, pUnit);
        UNITS_StoreOwner(pUnit, pMissile);
        PARTICLE_ResetGfxMotion(pMissile);
        GFXUTIL_SetMotionFlag10(pMissile, 1);
        pMissile->dwFlagEx |= 0x40000;
    }
}

static inline unsigned __int64 sub_I07_SeedRoll(D2SeedStrc* pSeed)
{
    const unsigned int nLowSeed = pSeed->nLowSeed;
    const unsigned int nHighSeed = pSeed->nHighSeed;
    unsigned __int64 lSeed = nHighSeed + 0x6AC690C5i64 * nLowSeed;
    pSeed->lSeed = lSeed;
    return lSeed;
}

// 0x004AE4F0
static void MONSTER_HandleMonsterEvent(D2UnitStrc* pUnit, int nEvent)
{
    switch (nEvent)
    {
    case 0x14B:
    {
        D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
        if (pPlayer)
        {
            UNITS_SetTargetUnitForDynamicUnit(pUnit, pPlayer);
            CUNIT_SetPathTargetToTargetUnit(pUnit, 0);
        }
        break;
    }
    case 0x9D:
    case 0x9E:
    case 0x13F:
        PATH_SetUnitCollisionPattern(pUnit, 5);
        PATH_SetMoveTestCollisionMask(pUnit->pDynamicPath, 0);
        break;
    case 0x96:
        gpEventUnit_007C0C5C = pUnit;
        break;
    case 0x158:
    {
        D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
        D2DirectionArgStrc tDirection;
        tDirection.nDirection = sub_I07_SeedRoll(&pPlayer->pSeed) & 0x3F;
        D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
        D2COMMON_10203_PATH_SetRotateFlag(pPath, 1);
        PATH_SetDirection(pPath, tDirection);
        D2COMMON_10203_PATH_SetRotateFlag(pPath, 0);
        break;
    }
    case 0x1F1:
    case 0x1F2:
    case 0x1F3:
    case 0x1F4:
        MONSTER_CastRandomCurse(pUnit);
        break;
    case 0x19D:
    {
        D2UnitStrc* pMissile = MISSILE_SubmitMissileRequest(pUnit, 0x188, CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit), 0, 1);
        if (pMissile)
        {
            UNITS_StoreOwner(pMissile, pUnit);
        }
        break;
    }
    case 0x23A:
        MISSILE_SubmitMissileRequest(pUnit, 0x265, CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit), 0, 1);
        break;
    }
}

static inline D2MonStatsTxt* FACING_GetMonStatsTxtRecordInline(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        return &sgptDataTables->pMonStatsTxt[nMonsterId];
    }
    return 0;
}

static inline int FACING_GetBaseIdInline(int nClassId)
{
    D2MonStatsTxt* pMonStatsTxtRecord = FACING_GetMonStatsTxtRecordInline(nClassId);
    if (pMonStatsTxtRecord)
    {
        return pMonStatsTxtRecord->nBaseId;
    }
    return nClassId;
}

// 0x004AE7B0
int __fastcall MONSTER_CheckMonsterFacing(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg3, int nArg4)
{
    const int nUnitType = pTarget ? pTarget->dwUnitType : UNIT_INVALID;
    if (nUnitType != 1)
    {
        return 0;
    }

    const int nBaseId = FACING_GetBaseIdInline(pTarget->dwClassId);
    if (nBaseId < 0 || nBaseId >= sgptDataTables->nMonStatsTxtRecordCount || nBaseId != MONSTER_VILEMOTHER1)
    {
        return 0;
    }

    if (DRLG_UnitEdgeDistance(pUnit, pTarget) > 1)
    {
        return 0;
    }

    const unsigned char nDirection = PATH_GetDirection(pTarget->pDynamicPath);
    unsigned char aDirections[8] = { 6, 7, 0, 1, 2, 3, 4, 5 };
    const unsigned char nNewDirection = aDirections[INVENTORY_GetEightWayDirection(nDirection)];
    int nOffsetX;
    int nOffsetY;
    INVENTORY_GetDirectionDelta(nNewDirection, &nOffsetX, &nOffsetY);
    const int nX = CLIENTS_GetUnitX(pTarget) + 3 * nOffsetX;
    const int nY = CLIENTS_GetUnitY(pTarget) + 3 * nOffsetY;
    if (nX == CLIENTS_GetUnitX(pUnit) && nY == CLIENTS_GetUnitY(pUnit))
    {
        return nDirection;
    }

    return 0;
}

static inline D2MonStatsTxt* sub_F4B0_GetMonStatsTxt(int nId)
{
    if (nId >= 0 && nId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        return &sgptDataTables->pMonStatsTxt[nId];
    }

    return 0;
}

static inline D2MonStats2Txt* sub_F4B0_GetMonStats2TxtFromMonsterId(int nMonsterId)
{
    D2MonStatsTxt* pMonStatsTxtRecord = sub_F4B0_GetMonStatsTxt(nMonsterId);
    if (pMonStatsTxtRecord)
    {
        const int nId = pMonStatsTxtRecord->wMonStatsEx;
        if (nId >= 0 && nId < sgptDataTables->nMonStats2TxtRecordCount)
        {
            return &sgptDataTables->pMonStats2Txt[nId];
        }
    }

    return 0;
}

static inline unsigned int MONSTERS_GetFlagInline(D2UnitStrc* pUnit, int nFlag)
{
    D2MonStatsTxt* pRecord=sub_F4B0_GetMonStatsTxt(pUnit->dwClassId);
    if (pRecord) return pRecord->nMonStatsFlags[nFlag>>3]&gdwBitMasks[nFlag&7];
    return 0;
}

static inline int MONSTERS_GetBaseIdInline(int nClassId)
{
    D2MonStatsTxt* pRecord=sub_F4B0_GetMonStatsTxt(nClassId);
    if (!pRecord) return nClassId;
    return pRecord->nBaseId;
}

static __forceinline int MONSTERS_GetUnitBaseIdInline(D2UnitStrc* pUnit)
{
    if(pUnit->dwUnitType==UNIT_MONSTER)
    {
        int nId=MONSTERS_GetBaseIdInline(pUnit->dwClassId);
        if(nId>=0 && nId<sgptDataTables->nMonStatsTxtRecordCount) return nId;
    }
    return -1;
}

// 0x004AE8D0
void __fastcall MONSTER_InitMonster(D2UnitStrc* pUnit, D2RoomStrc* pRoom, int nX, int nY, int nClassId, int nMode)
{
    D2MonStatsTxt* pMonStats = sub_F4B0_GetMonStatsTxt(nClassId);
    if (!pMonStats) return;
    D2MonStats2Txt* pMonStats2 = sub_F4B0_GetMonStats2TxtFromMonsterId(nClassId);
    if (!pMonStats2) return;
    int nDifficulty = GAME_GetDifficulty();
    D2_ASSERT(nDifficulty < 3, 0x1F0);
    STATLIST_AllocStatListEx(pUnit,0,0,0);
    STATLIST_SetUnitStat(pUnit,STAT_LEVEL,pMonStats->nLevel[nDifficulty],0);
    STATLIST_SetUnitStat(pUnit,STAT_ATTACKRATE,100,0);
    STATLIST_SetUnitStat(pUnit,STAT_VELOCITYPERCENT,75,0);
    STATLIST_SetUnitStat(pUnit,STAT_OTHER_ANIMRATE,100,0);
    STATLIST_SetUnitStat(pUnit,STAT_DAMAGERESIST,pMonStats->wResDm[nDifficulty],0);
    STATLIST_SetUnitStat(pUnit,STAT_MAGICRESIST,pMonStats->wResMa[nDifficulty],0);
    STATLIST_SetUnitStat(pUnit,STAT_FIRERESIST,pMonStats->wResFi[nDifficulty],0);
    STATLIST_SetUnitStat(pUnit,STAT_LIGHTRESIST,pMonStats->wResLi[nDifficulty],0);
    STATLIST_SetUnitStat(pUnit,STAT_COLDRESIST,pMonStats->wResCo[nDifficulty],0);
    STATLIST_SetUnitStat(pUnit,STAT_POISONRESIST,pMonStats->wResPo[nDifficulty],0);
    MONSTERS_ApplyClassicScaling(pUnit,GAME_IsExpansion(),GAME_GetDifficulty());
    STATLIST_SetUnitStat(pUnit,STAT_MAXHP,0x6400,0);
    STATLIST_SetUnitStat(pUnit,STAT_HITPOINTS,0x6400,0);
    PATH_AllocDynamicPath(0,pRoom,nX,nY,pUnit,1);
    D2DynamicPathStrc* pPath=pUnit->pDynamicPath;
    PATH_SetVelocity(pPath,pMonStats->nVelocity<<8,gszMonsterSourceFile,0x208);
    if (!pUnit->pInventory && ((pMonStats->nMonStatsFlags[1]&gdwBitMasks[1]) || nClassId==0x123 || nClassId==0x165 || nClassId==0x1A1 || nClassId==0x1A2))
        pUnit->pInventory=INVENTORY_AllocInventory(0,pUnit);
    UNITS_ChangeAnimMode(pUnit,nMode);
    if (MONSTERS_IsDead(pUnit) && !(pMonStats2->nFlags[2]&gdwBitMasks[3]))
    {
        PATH_RemoveCollisionFootprintForUnit(pUnit,1);
        PATH_SetUnitCollisionPattern(pUnit,5);
        PATH_SetFootprintCollisionMask(pUnit->pDynamicPath,0x8000);
    }
    pUnit->nSeqCurrentFramePrecise=ITEMS_RollLimitedRandomNumber(&pUnit->pSeed,pUnit->dwFrameCountPrecise);
    if(pMonStats2->nFlags[0]&gdwBitMasks[3]) pUnit->dwFlags|=2; else pUnit->dwFlags&=~2;
    if(!(pMonStats2->nFlags[1]&gdwBitMasks[6])) pUnit->dwFlags|=0x20; else pUnit->dwFlags&=~0x20;
    pUnit->dwFlags|=8;
    if(pMonStats2->nFlags[1]&gdwBitMasks[1]) pUnit->dwFlags|=4; else pUnit->dwFlags&=~4;
    MONSTER_SetClientFlags(pUnit,0);
    MONSTER_HandleMonsterEvent(pUnit,nClassId);
    MONSTER_SetMonsterLight(pUnit);
    pUnit->pSkills=SKILLS_AllocSkillList(0);
    MONUNIQUE_ApplyUMods(pUnit);
    D2DifficultyLevelsTxt* pDiff=DATATBLS_GetDifficultyLevelsTxtRecord(nDifficulty);
    int nSkillBonus=pDiff->dwMonsterSkillBonus;
    for (int i=0;i<8;++i)
    {
        if(pMonStats->nSkill[i]>=0 && pMonStats->nSkLvl[i]>0)
        {
            SKILLS_AssignSkill(pUnit,pMonStats->nSkill[i],pMonStats->nSkLvl[i]+nSkillBonus,1,gszMonsterSourceFile,0x23F);
            SKILLS_SetSkillMode(SKILLS_GetHighestLevelSkillFromUnitAndId(pUnit,pMonStats->nSkill[i]),(char)pMonStats->nSkillMode[i]);
        }
    }
    D2COMMON_11062_Return(pUnit,nSkillBonus);
    if(MONSTERS_GetFlagInline(pUnit,8)) return;
    D2DirectionArgStrc tDirection; tDirection.nDirection=0;
    int nBaseId=MONSTERS_GetUnitBaseIdInline(pUnit);
    if(MONSTERUNIQUE_TestMonModeFlag(pUnit->dwClassId,2)) tDirection.nDirection=sub_I07_SeedRoll(&pUnit->pSeed)&0x3F;
    if(nBaseId==MONSTER_MUMMY1) tDirection.nDirection=7;
    else if(nBaseId==MONSTER_VILECHILD1) tDirection.nDirection=GFXUTIL_ForEachUnitInAdjacentRooms(pUnit,0,0,MONSTER_CheckMonsterFacing);
    if(nClassId==0x15F) tDirection.nDirection=0x18;
    else if(nClassId==0x160) tDirection.nDirection=0;
    else if(nClassId==0x161) tDirection.nDirection=0x28;
    else if(nClassId==0x165 || nClassId==0x158) tDirection.nDirection=0;
    PATH_SetDirection(pPath,tDirection);
}

// 0x004AED30
void __fastcall MONSTER_FreeClientUnit(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return;
    }

    GFX_FreeGfxData(pUnit);
    CUNIT_RemoveInventoryUnits(pUnit, 1);
    INVENTORY_FreeInventory(pUnit->pInventory);
    pUnit->pInventory = 0;

    if (gpAct)
    {
        PATH_RemoveCollisionFootprint(pUnit);
        UNITROOM_RemoveUnitFromRoom(pUnit);
        CUNIT_FreeLight(pUnit);
    }

    PATH_FreeDynamicPath(0, pUnit->pDynamicPath);
    pUnit->pDynamicPath = 0;

    D2R01LightStrc* pResource = SKILLS_SwapSkillListLight(pUnit, 0);
    if (pResource)
    {
        DLIGHTMAP_ReleaseLight(pResource);
    }

    if (pUnit->dwUnitType == UNIT_MONSTER)
    {
        D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
        if (pMonsterData && pMonsterData->wszMonName)
        {
            FOG_Free(pMonsterData->wszMonName, gszMonsterSourceFile, 102, 0);
            pMonsterData->wszMonName = 0;
        }
    }
}

// 0x004AEDD0
void __fastcall MONSTER_ChangeMonsterClass(D2UnitStrc* pUnit, int nClassId)
{
    D2MonStatsTxt* pMonStatsTxtRecord = sub_F4B0_GetMonStatsTxt(nClassId);
    if (!pMonStatsTxtRecord)
    {
        return;
    }

    D2MonStats2Txt* pMonStats2TxtRecord = sub_F4B0_GetMonStats2TxtFromMonsterId(nClassId);
    if (!pMonStats2TxtRecord)
    {
        return;
    }

    GFX_FreeGfxData(pUnit);
    CUNIT_RemoveInventoryUnits(pUnit, 0);
    INVENTORY_FreeInventory(pUnit->pInventory);
    pUnit->pInventory = 0;
    CUNIT_FreeLight(pUnit);
    D2R01LightStrc* pLight = SKILLS_SwapSkillListLight(pUnit, 0);
    if (pLight)
    {
        DLIGHTMAP_ReleaseLight(pLight);
    }

    const int nUnitType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nUnitType == 1)
    {
        D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
        if (pMonsterData && pMonsterData->pAiParam)
        {
            FOG_Free(pMonsterData->pAiParam, ".\\UNIT\\Monster.cpp", 0x66, 0);
            pMonsterData->pAiParam = 0;
        }
    }

    pUnit->nPaletteIndex = 0;
    pUnit->dwClassId = nClassId;
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
    {
        return;
    }

    PATH_SetVelocity(pPath, pMonStatsTxtRecord->nVelocity << 8, ".\\UNIT\\Monster.cpp", 0x2B8);
    PATH_SetUnitAliveCollision(pUnit, 0);
    if ((pMonStatsTxtRecord->nMonStatsFlags[9 >> 3] & gdwBitMasks[9 & 7]) && !pUnit->pInventory)
    {
        pUnit->pInventory = INVENTORY_AllocInventory(0, pUnit);
    }

    STATLIST_AllocStatListEx(pUnit, 0, 0, 0);
    STATLIST_SetUnitStat(pUnit, STAT_ATTACKRATE, 100, 0);
    STATLIST_SetUnitStat(pUnit, STAT_VELOCITYPERCENT, 100, 0);
    STATLIST_SetUnitStat(pUnit, STAT_OTHER_ANIMRATE, 100, 0);
    const int nDifficulty = GAME_GetDifficulty();
    STATLIST_SetUnitStat(pUnit, STAT_DAMAGERESIST, pMonStatsTxtRecord->wResDm[nDifficulty], 0);
    STATLIST_SetUnitStat(pUnit, STAT_MAGICRESIST, pMonStatsTxtRecord->wResMa[nDifficulty], 0);
    STATLIST_SetUnitStat(pUnit, STAT_FIRERESIST, pMonStatsTxtRecord->wResFi[nDifficulty], 0);
    STATLIST_SetUnitStat(pUnit, STAT_LIGHTRESIST, pMonStatsTxtRecord->wResLi[nDifficulty], 0);
    STATLIST_SetUnitStat(pUnit, STAT_COLDRESIST, pMonStatsTxtRecord->wResCo[nDifficulty], 0);
    STATLIST_SetUnitStat(pUnit, STAT_POISONRESIST, pMonStatsTxtRecord->wResPo[nDifficulty], 0);
    STATLIST_SetUnitStat(pUnit, STAT_MAXHP, 0x8000, 0);
    STATLIST_SetUnitStat(pUnit, STAT_HITPOINTS, 0x8000, 0);
    UNITS_ChangeAnimMode(pUnit, 1);
    pUnit->nSeqCurrentFramePrecise = ITEMS_RollLimitedRandomNumber(&pUnit->pSeed, pUnit->dwFrameCountPrecise);

    if (pMonStats2TxtRecord->nFlags[3 >> 3] & gdwBitMasks[3 & 7])
    {
        pUnit->dwFlags |= 2;
    }
    else
    {
        pUnit->dwFlags &= ~2;
    }

    pUnit->dwFlagEx &= ~0x40000;
    if (!(pMonStats2TxtRecord->nFlags[14 >> 3] & gdwBitMasks[14 & 7]))
    {
        pUnit->dwFlags |= 0x20;
    }
    else
    {
        pUnit->dwFlags &= ~0x20;
    }

    pUnit->dwFlags |= 8;
    if (pMonStats2TxtRecord->nFlags[9 >> 3] & gdwBitMasks[9 & 7])
    {
        pUnit->dwFlags |= 4;
    }
    else
    {
        pUnit->dwFlags &= ~4;
    }

    MONSTER_SetClientFlags(pUnit, 0);
    MONSTER_HandleMonsterEvent(pUnit, nClassId);
    MONSTER_SetMonsterLight(pUnit);
    MONUNIQUE_ApplyUMods(pUnit);
    pUnit->pSkills = SKILLS_AllocSkillList(0);
    for (int i = 0; i < 8; ++i)
    {
        if (pMonStatsTxtRecord->nSkill[i] >= 0)
        {
            SKILLS_AssignSkill(pUnit, pMonStatsTxtRecord->nSkill[i], pMonStatsTxtRecord->nSkLvl[i], 0, ".\\UNIT\\Monster.cpp", 0x2EA);
        }
    }

    if (!(pMonStatsTxtRecord->nMonStatsFlags[8 >> 3] & gdwBitMasks[8 & 7]))
    {
        PATH_SetDirection(pPath, (unsigned int)sub_I07_SeedRoll(&pUnit->pSeed) & 0x3F);
    }

    PLAYERLIST_InitGfxData(pUnit);
    int nMode = 2;
    if (pMonStatsTxtRecord->nTransLvl < 8)
    {
        nMode = pMonStatsTxtRecord->nTransLvl + 2;
    }

    const int nId = (pUnit->dwClassId >= 0 && pUnit->dwClassId < sgptDataTables->nMonStatsTxtRecordCount) ? pUnit->dwClassId : -1;
    switch (nId)
    {
    case 0x9C:
    case 0xD3:
    case 0xF2:
    case 0xF3:
        switch (GAME_GetDifficulty())
        {
        case 0:
            nMode = 2;
            break;

        case 1:
            nMode = 3;
            break;

        case 2:
            nMode = 4;
            break;
        }
        break;

    case 0x14D:
        nMode = 5;
        break;

    case 0x20F:
        GFX_AddUnitOverlay(pUnit, 0xE3, 5, 0, 0, 0, 0, 0);
        break;
    }

    if (nMode >= 8)
    {
        nMode = 2;
    }

    CUNIT_SetBasePalShiftIndex(pUnit, nMode);
    CUNIT_SetPalShiftIndex(pUnit, nMode);
}

static __forceinline D2MonStatsTxt* GetMonStatsTxtRecord(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        return &sgptDataTables->pMonStatsTxt[nMonsterId];
    }
    return 0;
}

static inline int GetBaseId(int nMonsterId)
{
    D2MonStatsTxt* pMonStatsTxtRecord = GetMonStatsTxtRecord(nMonsterId);
    if (!pMonStatsTxtRecord)
    {
        return nMonsterId;
    }
    return pMonStatsTxtRecord->nBaseId;
}

static inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = pSeed->nHighSeed + 0x6AC690C5i64 * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

// 0x004AF1B0
void __stdcall MONSTER_SpawnQuillRatMissiles(D2UnitStrc* pUnit, int nMissile, int nX, int nY)
{
    if ((!pUnit ? 6 : pUnit->dwUnitType) != 1)
    {
        return;
    }

    const int nBaseId = GetBaseId(pUnit->dwClassId);
    if (nBaseId < 0 || nBaseId >= sgptDataTables->nMonStatsTxtRecordCount || nBaseId != MONSTER_QUILLRAT1)
    {
        return;
    }
    else
    {

        D2MonStatsTxt* pMonStatsTxtRecord = GetMonStatsTxtRecord(pUnit->dwClassId);
        if (!pMonStatsTxtRecord)
        {
            return;
        }

        int nOffsetX = 5;
        int nOffsetY = 5;
        D2SeedStrc tSeed;
        SEED_InitSeed(&tSeed);
        SEED_InitLowSeed(&tSeed, 'SEIS');
        tSeed.nHighSeed = pUnit->dwUnitId;

        for (int nCount = pMonStatsTxtRecord->wAiParam[2][GAME_GetDifficulty()]; nCount > 0; --nCount)
        {
            if (SEED_RollRandomNumber(&tSeed) & 1)
            {
                nOffsetX = -nOffsetX;
            }

            if (SEED_RollRandomNumber(&tSeed) & 1)
            {
                nOffsetY = -nOffsetY;
            }

            MISSILE_SubmitOwnerRequest(pUnit, nMissile, nX + nOffsetX, nY + nOffsetY, 0, 1);
        }
    }
}

// 0x004AF2E0
static void MONSTER_HandleSkillEvent(D2UnitStrc* pUnit)
{
    const int nType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nType != 1)
    {
        return;
    }

    const int nMissile = MONSTERS_GetModeMissile(pUnit, 1);
    if (nMissile == -1)
    {
        return;
    }

    D2MissileStrc tMissile;
    memset(&tMissile, 0, sizeof(tMissile));
    tMissile.dwFlags = 0x20;
    switch (nMissile)
    {
    case MISSILE_MUMMY1:
    case MISSILE_MUMMY2:
    case MISSILE_MUMMY3:
    case MISSILE_MUMMY4:
        tMissile.dwFlags = 0x34;
        tMissile.nVelocity = 2;
        break;
    }
    tMissile.pOwner = pUnit;
    tMissile.pOrigin = pUnit;
    tMissile.nMissile = nMissile;
    tMissile.nSkillLevel = 1;

    D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
    if (!pTarget)
    {
        D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
        if (!pPath)
        {
            return;
        }
        tMissile.nTargetX = D2COMMON_10175_PathGetFirstPointX(pPath);
        tMissile.nTargetY = D2COMMON_10176_PathGetFirstPointY(pPath);
    }
    else
    {
        tMissile.nTargetX = CLIENTS_GetUnitX(pTarget);
        tMissile.nTargetY = CLIENTS_GetUnitY(pTarget);
    }

    if (nMissile == MISSILE_PANTHERPOTORANGE || nMissile == MISSILE_PANTHERPOTGREEN)
    {
        if (pTarget)
        {
            MISSILE_SubmitOffsetRequest(pUnit, nMissile, 0, 0, 0, 0, 0, 1, 0);
        }
    }
    else if (nMissile == MISSILE_CATAPULTCHARGEDBALL_ON)
    {
        MONSTER_OwnerMissileHit(pUnit);
        MONSTER_CastRandomCurse(pUnit);
    }
    else
    {
        MISSILE_CreateClientMissile(&tMissile);
    }

    MONSTER_SpawnQuillRatMissiles(pUnit, nMissile, tMissile.nTargetX, tMissile.nTargetY);
}

void __fastcall sub_M103_Emit_004B1000(D2UnitStrc* pItem, int nArg)
{
    if (MONSTER_IsStringUnused((unsigned short)nArg))
    {
        sub_M103_EmitSink(1);
    }
    MONSTER_SetNpcMenuState(nArg);
    MONSTER_SetNpcMenuUnit(pItem);
    MONSTER_SetNpcMenuValue((unsigned short)nArg);
}

static inline D2SkillsTxt* sub_J20_GetSkillsTxt(int nSkillId)
{
    if (nSkillId >= 0 && nSkillId < sgptDataTables->nSkillsTxtRecordCount)
    {
        return &sgptDataTables->pSkillsTxt[nSkillId];
    }
    return 0;
}

static inline unsigned int sub_J20_GetAnimMode(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        return pUnit->dwAnimMode;
    }

    return 0;
}

static inline int sub_J20_HasUnitFlagBit(D2UnitStrc* pUnit)
{
    int bResult = 0;
    if (pUnit)
    {
        bResult = (pUnit->dwFlags >> 0x15) & 1;
    }
    return bResult;
}

// 0x004AF400
static D2MonAnimRecStrc* MONSTER_GetAnimRecord(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }

    if (pUnit->dwUnitType != UNIT_MONSTER)
    {
        return 0;
    }

    const int nMode = pUnit->dwAnimMode;
    if (nMode >= 0x10)
    {
        return 0;
    }

    if (pUnit->dwClassId == 0xF3 && nMode == 0xB || pUnit->dwClassId == 0x14D && nMode == 0xB)
    {
        return &gaMonAnimRecordsMoving[6];
    }

    if (pUnit->dwClassId == 0x21F && nMode == 0xA || pUnit->dwClassId == 0x220 && nMode == 0xA || pUnit->dwClassId == 0x23A && nMode == 0xA)
    {
        return &gaMonAnimRecordsMoving[7];
    }

    D2MonStats2Txt* pMonStats2Txt = UNITS_GetMonStats2TxtRecordFromMonsterId(pUnit->dwClassId);
    if (!pMonStats2Txt)
    {
        return 0;
    }

    if (pMonStats2Txt->nModeEnabledWhenMovingFlags[nMode >> 3] & gdwBitMasks[nMode & 7])
    {
        return &gaMonAnimRecordsMoving[nMode];
    }

    if (!nMode && MONSTERS_IsSandLeaper(pUnit, nMode))
    {
        return &gaMonAnimRecordsMoving[0];
    }

    return &gaMonAnimRecords[pUnit->dwAnimMode];
}

// 0x004AF4C0
static void MONSTER_UpdateFrame(D2UnitStrc* pUnit)
{
    D2MonStats2Txt* pMonStats2Txt;

    const int nType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nType != 1)
    {
        return;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return;
    }

    D2SkillsTxt* pSkillsTxt = sub_J20_GetSkillsTxt(SKILLS_GetSkillIdFromSkill(pSkill, gszMonsterSourceFile, 0x3B5));
    if (!pSkillsTxt)
    {
        return;
    }

    int nFlags = SKILLS_GetFlags(pSkill);
    int bCheckFrame = 1;
    if ((nFlags & 1) && sub_004807C0(pUnit))
    {
        if (pSkillsTxt->wSrvDoFunc != 0x43)
        {
            nFlags |= 2;
            SKILLS_SetFlags(pSkill, nFlags);
        }
        SKILLS_DoUsedSkill(pUnit);
        bCheckFrame = 0;
    }

    const int nActionFrame = pUnit->nActionFrame;
    if (nActionFrame != 4)
    {
        if (!bCheckFrame || sub_00451F30_TestUnitFlag(pUnit, 0x40) || nActionFrame != 1 && nActionFrame != 2 && nActionFrame != 3)
        {
            switch (pSkillsTxt->wSrvDoFunc)
            {
            case 0x5F:
            {
                pMonStats2Txt = UNITS_GetMonStats2TxtRecordFromMonsterId(pUnit->dwClassId);
                if (!pMonStats2Txt)
                {
                    return;
                }

                SKILLS_DoUsedSkill(pUnit);
                if ((pUnit->nSeqCurrentFramePrecise >> 8) > pMonStats2Txt->nInfernoAnim)
                {
                    pUnit->nSeqCurrentFramePrecise = pMonStats2Txt->nInfernoRollback << 8;
                }
                return;
            }

            case 0x7E:
                SKILLS_DoUsedSkill(pUnit);
                if ((pUnit->nSeqCurrentFramePrecise & ~0xFF) >= 0xC00)
                {
                    pUnit->nSeqCurrentFramePrecise = 0x800;
                }
                return;

            case 0x98:
            {
                pMonStats2Txt = UNITS_GetMonStats2TxtRecordFromMonsterId(!pUnit ? -1 : pUnit->dwClassId);
                if (pMonStats2Txt && STATES_CheckState(pUnit, STATE_INFERNO))
                {
                    const int nFrame = pUnit->nSeqCurrentFramePrecise >> 8;
                    if (nFrame >= pMonStats2Txt->nInfernoAnim)
                    {
                        SKILLS_DoUsedSkill(pUnit);
                    }

                    if (nFrame >= pMonStats2Txt->nInfernoRollback)
                    {
                        pUnit->nSeqCurrentFramePrecise = (SEED_RollLimitedRandomNumber(&pUnit->pSeed, 4) + pMonStats2Txt->nInfernoRollback - 4) << 8;
                    }
                }
                return;
            }
            }
            return;
        }
    }

    SKILLS_DoUsedSkill(pUnit);
}

// 0x004AF6A0
static void MONSTER_HandleAttackEvent(D2UnitStrc* pUnit)
{
    const int nType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nType != 1)
    {
        return;
    }

    const unsigned int nMode = pUnit->dwAnimMode;
    if (nMode >= 0x10)
    {
        return;
    }

    const int nId = CUNIT_GetMonsterBaseId(pUnit);
    const int nMonsterId = (nId >= 0 && nId < sgptDataTables->nMonStatsTxtRecordCount) ? nId : -1;

    if (nMode == 0xD && nMonsterId != MONSTER_SANDLEAPER1)
    {
        D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
        if (pPath)
        {
            PATH_RecacheRoomIfNeeded(pPath);
            PATH_SetPathingFlag(pPath, 0);
            PATH_ResetToPreviousType(pPath);
            UNITMODE_SetUnitMode(pUnit, 3);
        }
        return;
    }

    if (CUNIT_GetPathTargetUnit(pUnit))
    {
        CUNIT_SetPathTargetToTargetUnit(pUnit, 0);
    }

    D2MonStatsTxt* pMonStatsTxt = DATATBLS_GetMonStatsTxtRecord(nMonsterId);
    if (!pMonStatsTxt)
    {
        return;
    }

    if (pMonStatsTxt->nSplClientEnd)
    {
        switch (sub_J20_GetAnimMode(pUnit))
        {
        case 8:
            if (nMonsterId == MONSTER_VULTURE1)
            {
                return;
            }
        case 5:
        case 9:
            if (nMonsterId == MONSTER_TRAPPEDSOUL1 || nMonsterId == MONSTER_TRAPPEDSOUL2)
            {
                UNITMODE_SetUnitMode(pUnit, 8);
                UNITS_SetAnimStartFrame(pUnit);
                return;
            }
            break;

        case 10:
            if (nMonsterId == MONSTER_BATDEMON1)
            {
                UNITMODE_SetUnitMode(pUnit, 0xB);
                UNITS_SetAnimStartFrame(pUnit);
                return;
            }
            break;

        case 11:
            if (nMonsterId == MONSTER_BATDEMON1)
            {
                return;
            }
            break;

        case 2:
            if (nMonsterId == MONSTER_ICEGLOBE || nMonsterId == MONSTER_WILLOWISP1)
            {
                return;
            }
            break;

        case 4:
            if (nMonsterId == MONSTER_TRAPPEDSOUL1 || nMonsterId == MONSTER_TRAPPEDSOUL2)
            {
                UNITMODE_SetUnitMode(pUnit, 8);
                UNITS_SetAnimStartFrame(pUnit);
                return;
            }
            if (nMonsterId == MONSTER_CATAPULT1)
            {
                MONSTER_OwnerMissileHit(pUnit);
                MONSTER_CastRandomCurse(pUnit);
            }
            break;

        case 14:
            if (nMonsterId == MONSTER_FROGDEMON1)
            {
                return;
            }
            break;

        case 12:
            if (nMonsterId == MONSTER_MAGGOTQUEEN1)
            {
                return;
            }
            break;
        }
    }

    if (sub_J20_HasUnitFlagBit(pUnit))
    {
        UNITMODE_SetUnitMode(pUnit, 1);
        UNITS_SetAnimStartFrame(pUnit);
        return;
    }

    if (!ITEMS_CheckUnitFlagEx(pUnit, 0x2000))
    {
        UNITMODE_SetUnitMode(pUnit, 1);
        UNITS_SetAnimStartFrame(pUnit);
    }
}

static inline unsigned int sub_M165_SeedStep(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = pSeed->nHighSeed + 0x6AC690C5i64 * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

static __forceinline unsigned int sub_M165_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
    {
        return 0;
    }

    if ((nMax - 1) & nMax)
    {
        return sub_M165_SeedStep(pSeed) % nMax;
    }

    return sub_M165_SeedStep(pSeed) & (nMax - 1);
}

static inline D2MonStats2Txt* sub_M165_GetMonStats2Txt(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        if (pUnit->dwClassId >= 0 && pUnit->dwClassId < sgptDataTables->nMonStatsTxtRecordCount)
        {
            const int nMonStatsEx = sgptDataTables->pMonStatsTxt[pUnit->dwClassId].wMonStatsEx;
            if (nMonStatsEx >= 0 && nMonStatsEx < sgptDataTables->nMonStats2TxtRecordCount)
            {
                return &sgptDataTables->pMonStats2Txt[nMonStatsEx];
            }
        }
    }

    return 0;
}

static inline int sub_M165_UnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetXPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

static inline int sub_M165_UnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetYPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

// 0x004AF890
void __fastcall MONSTER_SpawnBloodMissiles(D2UnitStrc* pUnit, int nDefaultCount, int bRandomChance)
{
    if (bRandomChance && sub_M165_SeedStep(&pUnit->pSeed) % 25)
    {
        return;
    }

    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER && pUnit->dwAnimMode == MONMODE_GETHIT && sub_M165_SeedStep(&pUnit->pSeed) % 3)
    {
        return;
    }

    int nCount = nDefaultCount;
    const int nExtraBlood = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, STAT_ITEM_EXTRABLOOD, 0);
    if (nExtraBlood)
    {
        nCount = nExtraBlood;
    }

    D2MonStats2Txt* pMonStats2Txt = sub_M165_GetMonStats2Txt(pUnit);
    if (!pMonStats2Txt || pMonStats2Txt->nBleed <= 0)
    {
        return;
    }

    for (int i = 0; i < nCount; ++i)
    {
        int nDirection;
        if (PATH_GetVelocity(pUnit->pDynamicPath))
        {
            const int nUnitDirection = UNITS_GetDirection(pUnit) >> 3;
            nDirection = (nUnitDirection + sub_M165_SeedStep(&pUnit->pSeed) % 7 - 3) & 7;
        }
        else
        {
            nDirection = sub_M165_RollLimited(&pUnit->pSeed, 8);
        }

        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        int nDir = nDirection;
        const int nLastDirection = (nDirection - 1) & 7;
        int nX;
        int nY;
        if (nDir == nLastDirection)
        {
            return;
        }

        do
        {
            nX = gaBloodOffsetX[nDir] + sub_M165_UnitX(pUnit);
            nY = gaBloodOffsetY[nDir] + sub_M165_UnitY(pUnit);
            if (!COLLISION_CheckMask(pRoom, nX, nY, 1))
            {
                goto SPAWN_BLOOD;
            }

            nDir = (nDir + 1) & 7;
        }
        while (nDir != nLastDirection);

        return;

SPAWN_BLOOD:
        MISSILE_SubmitOwnerRequest(pUnit, 0x12 + sub_M165_RollLimited(&pUnit->pSeed, 2 * pMonStats2Txt->nBleed), nX, nY, 0, 1);
    }
}

// 0x004AFB60
static void MONSTER_ReplaySequence(D2UnitStrc* pUnit)
{
    D2AnimSeqTxt* pSequenceRecord = DATATBLS_GetMonSeqTxtRecordFromUnit(pUnit);
    const int nCount = DATATBLS_GetSeqFramePointsCount(pUnit) >> 8;
    for (int i = 0; i < nCount; ++i)
    {
        int nMode;
        int nFrame;
        int nDirection;
        int nEvent;
        DATATBLS_ComputeSequenceAnimation(pSequenceRecord, i << 8, i << 8, &nMode, &nFrame, &nDirection, &nEvent);
        pUnit->dwAnimMode = nMode;
        GFX_RefreshUnitGfx(pUnit, 0);
    }
}

// 0x004AFBC0
static int MONSTER_HasMonStatsFlag(D2UnitStrc* pUnit, D2MonCmdRecordStrc* pRecord)
{
    if (!pUnit || !pRecord)
        return 0;

    if (pRecord->bSet)
    {
        const int nIndex = pRecord->nIndex;
        if (nIndex < 0x10)
        {
            D2MonStats2Txt* pMonStats2Txt = UNITS_GetMonStats2TxtRecordFromMonsterId(pUnit->dwClassId);
            if (pMonStats2Txt)
                return pMonStats2Txt->nModeEnabledWhenMovingFlags[nIndex >> 3] & gdwBitMasks[nIndex & 7];
        }
    }
    return 0;
}

// 0x004AFC10
static void MONSTER_CreateDeathMissiles(D2UnitStrc* pUnit)
{
    const int nType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nType != 1)
        return;

    D2MissileStrc tMissile;
    if (STATES_CheckState(pUnit, STATE_UBERMINION) && !STATES_CheckState(pUnit, STATE_FREEZE))
    {
        memset(&tMissile, 0, sizeof(tMissile));
        tMissile.dwFlags = 0x2020;
        tMissile.pOwner = pUnit;
        tMissile.pOrigin = pUnit;
        tMissile.nSkillLevel = 1;
        tMissile.nMissile = MISSILE_SUICIDEFIREEXPLODE;
        MISSILE_CreateClientMissile(&tMissile);
        tMissile.nMissile = MISSILE_SUICIDECORPSEEXPLODE;
        MISSILE_CreateClientMissile(&tMissile);
        return;
    }

    const int nMissile = (unsigned char)UNITS_GetMonStats2TxtRecordFromMonsterId(pUnit->dwClassId)->nHeight + 0x10F;
    memset(&tMissile, 0, sizeof(tMissile));
    tMissile.dwFlags = 0x2020;
    tMissile.pOwner = pUnit;
    tMissile.pOrigin = pUnit;
    tMissile.nSkillLevel = 1;
    tMissile.nMissile = nMissile;
    MISSILE_CreateClientMissile(&tMissile);
    tMissile.nMissile = MISSILE_ICEBREAKSMOKE;
    MISSILE_CreateClientMissile(&tMissile);
}

static inline int sub_J10_UnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetXPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

static inline int sub_J10_UnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetYPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

// 0x004AFCE0
static void MONSTER_UpdateCollisionForMode(D2UnitStrc* pUnit, int nMode)
{
    if (nMode == 12)
    {
        if (pUnit)
        {
            pUnit->dwFlags &= ~14;
        }
        COLLISION_ResetMask(UNITS_GetRoom(pUnit), sub_J10_UnitX(pUnit), sub_J10_UnitY(pUnit), 0x1000);
        COLLISION_ResetMask(UNITS_GetRoom(pUnit), sub_J10_UnitX(pUnit), sub_J10_UnitY(pUnit), 0x100);
        PATH_SetUnitCollisionPattern(pUnit, 5);
        PATH_SetMoveTestCollisionMask(pUnit->pDynamicPath, 0);
        if (PARTICLE_GetGfxClientZ(pUnit))
        {
            return;
        }
        PARTICLE_ResetGfxMotion(pUnit);
        GFXUTIL_ReplaceMotionFlag1With8(pUnit);
        GFXUTIL_SetMotionFlagMask(pUnit, 1);
        GFXUTIL_SetMotionVectorB(pUnit, 0, 0, 2, 1);
        GFXUTIL_SetMotionVectorC(pUnit, 0, 0, 0xA0, 0);
    }
    else if (nMode == 14 || nMode == 10)
    {
        if (pUnit)
        {
            pUnit->dwFlags |= 14;
        }
        COLLISION_SetMask(UNITS_GetRoom(pUnit), sub_J10_UnitX(pUnit), sub_J10_UnitY(pUnit), 0x1000);
        COLLISION_SetMask(UNITS_GetRoom(pUnit), sub_J10_UnitX(pUnit), sub_J10_UnitY(pUnit), 0x100);
        PATH_SetUnitCollisionPattern(pUnit, 1);
        PATH_SetMoveTestCollisionMask(pUnit->pDynamicPath, 0x3C01);
        if (!PARTICLE_GetGfxClientZ(pUnit))
        {
            return;
        }
        GFXUTIL_ReplaceMotionFlag1With8(pUnit);
        GFXUTIL_SetMotionFlagMask(pUnit, 0);
        GFXUTIL_SetMotionVectorB(pUnit, 0, 0, -8, 1);
        GFXUTIL_SetMotionVectorC(pUnit, 0, 0, 0, 0);
    }
}

int __fastcall MONSTER_HandleSequenceStop(D2UnitStrc* pUnit, D2MonAnimRecStrc* pRecord); // 0x004B1280

// 0x004AFF60
void __fastcall MONSTER_HandleMonsterCommand(int nCommand, D2UnitStrc* pUnit, D2MonCommandStrc* pCommand)
{
    int nMonId;
    D2MonStats2Txt* pMonStats2Txt;
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (pUnit->dwAnimMode == 0xD)
    {
        PATH_RecacheRoomIfNeeded(pPath);
        PATH_ResetToPreviousType(pPath);
    }

    if (!CUNIT_IsDeadOrDying(pUnit))
    {
        PATH_AddCollisionFootprintForOptionalUnit(pUnit);
    }
    else if (nCommand != 8 && nCommand != 9)
    {
        PATH_SetUnitAliveCollision(pUnit, 0);
        MONSTER_SetMonsterLight(pUnit);
        pUnit->dwFlagEx &= ~0x40000;
    }

    int bUpdateVelocity = 0;
    if (nCommand != 0x13 && nCommand != 0x16 && nCommand != 0x15 && pCommand)
    {
        bUpdateVelocity = 1;
        if (pCommand->nPathValue > 0)
        {
            PATH_SetType(pPath, pCommand->nPathValue);
            if (nCommand == 0x14)
            {
                PATH_SetNewDistance(pPath, (unsigned char)pCommand->nPathByte);
                PATH_SetStepNum(pPath, (unsigned char)pCommand->nZero);
            }
        }
        UNITS_SetUsedSkill(pUnit, 0);
        MONSTER_RunUModCommandCallbacks(pUnit);
    }

    if (!sub_n5b_GetMonStatsTxtRecord(pUnit->dwClassId))
        return;

    pMonStats2Txt = sub_n5b_GetMonStats2TxtRecord(pUnit->dwClassId);
    if (!pMonStats2Txt)
        return;

    const int nMonStatsCount = sgptDataTables->nMonStatsTxtRecordCount;
    const int nBaseId = CUNIT_GetMonsterBaseId(pUnit);
    if (nBaseId >= 0 && nBaseId < nMonStatsCount)
        nMonId = nBaseId;
    else
        nMonId = -1;

    int nValue;
    D2MonCmdRecordStrc* pRecord = &gaMonCmdRecords[nCommand];
    switch (nCommand)
    {
    case 1:
    case 0x17:
        D2_ASSERT(pCommand, 0x6E2);
        D2COMMON_10212_PATH_SetMoveFlags(pUnit, 1);
        if (NPCMENU_GetMonsterTypeFlags(pUnit, 1) || !UNITMODE_SetPathTargetPos(pUnit, pCommand->nX, pCommand->nY))
        {
            MONSTER_RefreshMonsterMode(pUnit);
            break;
        }

        if (nCommand == 1)
            UNITMODE_SetUnitMode(pUnit, 2);
        else
            UNITMODE_SetUnitMode(pUnit, 0xF);
        break;

    case 0:
    case 0x18:
    {
        D2_ASSERT(pCommand, 0x6F7);
        D2COMMON_10212_PATH_SetMoveFlags(pUnit, 1);
        nValue = pCommand->nX;
        CUNIT_SetTargetByGUID(pUnit, nValue, pCommand->nY);
        if (NPCMENU_GetMonsterTypeFlags(pUnit, 1) || !UNITMODE_SetPathTargetUnit(pUnit, nValue, pCommand->nY))
        {
            MONSTER_RefreshMonsterMode(pUnit);
            break;
        }

        if (nCommand == 0)
            UNITMODE_SetUnitMode(pUnit, 2);
        else
            UNITMODE_SetUnitMode(pUnit, 0xF);
        break;
    }

    case 5:
    case 0xA:
    case 0xD:
    case 0xF:
    case 0x10:
    case 0x1B:
    case 0x1D:
    {
        D2_ASSERT(pCommand, 0x70F);
        D2COMMON_10212_PATH_SetMoveFlags(pUnit, 0);
        nValue = pCommand->nX;
        if (nMonId == MONSTER_ICEGLOBE)
            break;

        CUNIT_SetTargetByGUID(pUnit, nValue, pCommand->nY);
        if (nMonId == MONSTER_FINGERMAGE1 && nCommand == 0xA)
        {
            D2UnitStrc* pTargetUnit = CUNIT_GetPathTargetUnit(pUnit);
            CUNIT_SetOverlayWithSound(pTargetUnit, 0xA9, 0);
        }

        CUNIT_SetPathTargetToTargetUnit(pUnit, 0);
        if (nMonId == MONSTER_VULTURE1)
            MONSTER_UpdateCollisionForMode(pUnit, nCommand);
        else if (nMonId == MONSTER_CHARSI && nCommand == 0xD)
            D2COMMON_10160_PathUpdateDirection(pUnit->pDynamicPath, 0x38);

        if ((!pUnit ? -1 : pUnit->dwClassId) == 0x195 && nCommand == 0xD)
            D2COMMON_10160_PathUpdateDirection(pUnit->pDynamicPath, 0x34);

        if (pUnit->dwClassId == 0x195 && nCommand == 0xF)
            D2COMMON_10160_PathUpdateDirection(pUnit->pDynamicPath, 0x30);

        if (nMonId == MONSTER_WARRIV1)
        {
            if (nCommand == 0xD)
                D2COMMON_10160_PathUpdateDirection(pUnit->pDynamicPath, 0x34);
        }
        else if (nMonId == MONSTER_FARA && nCommand == 0xD)
        {
            D2COMMON_10160_PathUpdateDirection(pUnit->pDynamicPath, 4);
        }

        UNITMODE_SetUnitMode(pUnit, pRecord->nIndex);
        if (MONSTER_HasMonStatsFlag(pUnit, pRecord))
            UNITMODE_SetPathTargetUnit(pUnit, nValue, pCommand->nY);
        break;
    }

    case 4:
    case 0xB:
    case 0xC:
    case 0xE:
    case 0x11:
    case 0x1A:
    case 0x1C:
        D2_ASSERT(pCommand, 0x741);
        D2COMMON_10212_PATH_SetMoveFlags(pUnit, 0);
        UNITS_SetTargetUnitForDynamicUnit(pUnit, 0);
        if ((pCommand->nX || pCommand->nY)
            && (pCommand->nX != CLIENTS_GetUnitX(pUnit) || pCommand->nY != CLIENTS_GetUnitY(pUnit)))
        {
            UNITS_UpdateDirectionAndSpeed(pUnit, pCommand->nX, pCommand->nY);
        }

        UNITMODE_SetUnitMode(pUnit, pRecord->nIndex);
        if (MONSTER_HasMonStatsFlag(pUnit, pRecord))
            UNITMODE_SetPathTargetPos(pUnit, pCommand->nX, pCommand->nY);

        if (nMonId == MONSTER_VULTURE1)
            MONSTER_UpdateCollisionForMode(pUnit, nCommand);
        break;

    case 6:
    {
        if (!pCommand)
            break;

        sub_004AC840(pUnit, pCommand->nZero & 0x80);
        pCommand->nZero &= 0x7F;
        if (pCommand->nZero > 1)
            ++pCommand->nZero;

        int bBlood = 1;
        if (pCommand->nZero)
        {
            const int nOldValue = STATLIST_UnitGetStatValue(pUnit, STAT_HITPOINTS, 0) >> 8;
            if (nOldValue == pCommand->nZero)
                bBlood = 0;
            else
                STATLIST_SetUnitStat(pUnit, STAT_HITPOINTS, pCommand->nZero << 8, 0);
        }

        D2COMMON_10212_PATH_SetMoveFlags(pUnit, 0);
        pUnit->dwLastHitClass = pCommand->nParam18;
        PATH_RecacheRoomIfNeeded(pPath);
        UNITMODE_SetUnitMode(pUnit, 3);
        if (bBlood)
            MONSTER_SpawnBloodMissiles(pUnit, 1, 0);

        CUNIT_SetDrawDelay(pUnit);
        MONSTER_RunUModHitCallbacks(pUnit);
        break;
    }

    case 0x13:
        D2_ASSERT(pCommand, 0x781);
        sub_004AC840(pUnit, pCommand->nY & 0x80);
        pCommand->nY &= 0x7F;
        if (pCommand->nY > 1)
            ++pCommand->nY;

        if (pCommand->nY)
            STATLIST_SetUnitStat(pUnit, STAT_HITPOINTS, pCommand->nY << 8, 0);

        pUnit->dwLastHitClass = pCommand->nX;
        MONSTER_SpawnBloodMissiles(pUnit, 1, 1);
        CUNIT_SetDrawDelay(pUnit);
        UNITMODE_SetModeOverlay(pUnit, 0xD);
        UNITSND_UpdateUnitSound(pUnit, 0xD, 1);
        MONSTER_RunUModHitCallbacks(pUnit);
        break;

    case 0x14:
        D2_ASSERT(pCommand, 0x79A);
        if (pCommand->nPathByte)
            STATLIST_SetUnitStat(pUnit, STAT_HITPOINTS, pCommand->nPathByte << 8, 0);

        pUnit->dwLastHitClass = pCommand->nParam18;
        D2COMMON_10212_PATH_SetMoveFlags(pUnit, 0);
        PATH_RecacheRoomIfNeeded(pPath);
        PATH_SetType(pPath, 0xB);
        PATH_SetDist(pPath, (unsigned char)pCommand->nZero);
        PATH_SetTargetPos(pPath, (unsigned short)pCommand->nX, (unsigned short)pCommand->nY);
        PATH_CalculatePath(pPath, pUnit, 0);
        UNITMODE_SetUnitMode(pUnit, 0xD);
        break;

    case 0x12:
        D2_ASSERT(pCommand, 0x7B0);
        D2COMMON_10212_PATH_SetMoveFlags(pUnit, 0);
        PATH_RecacheRoomIfNeeded(pPath);
        CUNIT_SetTargetByGUID(pUnit, pCommand->nX, pCommand->nY);
        CUNIT_SetPathTargetToTargetUnit(pUnit, 0);
        UNITMODE_SetUnitMode(pUnit, 6);
        break;

    case 8:
    {
        D2COMMON_10212_PATH_SetMoveFlags(pUnit, 0);
        pUnit->dwLastHitClass = pCommand->nParam18;
        if (SELECT_GetSelectedUnit() == pUnit)
        {
            if (!(GAME_GetLeftClickState() & 8) && !(GAME_GetRightClickState() & 8))
            {
                SELECT_ClearSelection();
            }
            else
            {
                GAME_ResetMouseState();
                SELECT_RefreshHoverUnit(0);
            }
        }

        STATLIST_SetUnitStat(pUnit, STAT_HITPOINTS, 0, 0);
        if (STATES_CheckStateMaskHideOnUnit(pUnit))
        {
            pUnit->dwFlagEx |= 0x40000;
            pUnit->dwFlags &= ~2;
            pUnit->dwFlags |= 0x20;
        }

        if (STATES_CheckStateMaskShatterOnUnit(pUnit))
        {
            MONSTER_CreateDeathMissiles(pUnit);
            pUnit->dwLastHitClass = (pUnit->dwLastHitClass & 0xF) | 0xA0;
        }

        if (!(pMonStats2Txt->nFlags[2] & gdwBitMasks[3]))
            PATH_SetUnitDeadCollision(pUnit, 0);

        nValue = pUnit->dwClassId;
        D2MonStatsTxt* pDeadMonStatsTxt = DATATBLS_GetMonStatsTxtRecord(nValue);
        if (!pDeadMonStatsTxt)
            return;

        switch (pDeadMonStatsTxt->nSplEndDeath)
        {
        case 1:
            if (pDeadMonStatsTxt->wMinion[0] >= 0 && pDeadMonStatsTxt->wMinion[0] < sgptDataTables->nMonStatsTxtRecordCount)
            {
                D2UnitStrc* pSpawned = CUNIT_SpawnPresetUnit(nValue, CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit), 1, 0);
                if (pSpawned)
                    pSpawned->dwFlags &= ~2;

                pSpawned->dwLastHitClass = pUnit->dwLastHitClass;
                UNITMODE_SetUnitMode(pSpawned, 0);
                MONSTER_ChangeMonsterClass(pUnit, pDeadMonStatsTxt->wMinion[0]);
            }
            break;
        }

        switch (nMonId)
        {
        case MONSTER_THORNHULK1:
            CUNIT_SetOverlayWithSound(pUnit, 0x4F, 0);
        SET_NEUTRAL_MODE:
            UNITMODE_SetUnitMode(pUnit, 0);
        CLEAR_LIGHT:
            pUnit->dwFlags &= ~2;
            CUNIT_FreeLight(pUnit);
            break;

        case MONSTER_MAGGOTEGG1:
            if (pUnit->dwAnimMode == 0xE)
            {
                UNITMODE_SetUnitModeNoOverlay(pUnit, 0);
                pUnit->dwFlags &= ~2;
                pUnit->nSeqCurrentFramePrecise = 0xE00;
                CUNIT_FreeLight(pUnit);
            }
            else
            {
                UNITMODE_SetUnitMode(pUnit, 0);
                pUnit->dwFlags &= ~2;
                CUNIT_FreeLight(pUnit);
            }
            break;

        case MONSTER_CANTOR1:
            CUNIT_SetOverlayWithSound(pUnit, 0x4E, 0);
            goto SET_NEUTRAL_MODE;

        case MONSTER_FROGDEMON1:
            CUNIT_SetOverlayWithSound(pUnit, 0x52, 0);
            goto SET_NEUTRAL_MODE;

        case MONSTER_VULTURE1:
            CUNIT_SetOverlayWithSound(pUnit, 0x92, 0);
            UNITMODE_SetUnitMode(pUnit, 0);
            if (!PARTICLE_GetGfxClientZ(pUnit))
                goto CLEAR_LIGHT;

            GFXUTIL_ReplaceMotionFlag1With8(pUnit);
            GFXUTIL_SetMotionFlagMask(pUnit, 0);
            GFXUTIL_SetMotionVectorB(pUnit, 0, 0, -0x10, 1);
            GFXUTIL_SetMotionVectorC(pUnit, 0, 0, 0, 0);
            pUnit->dwFlags &= ~2;
            CUNIT_FreeLight(pUnit);
            break;

        case MONSTER_TENTACLE1:
        case MONSTER_TENTACLEHEAD1:
            CUNIT_SetOverlayWithSound(pUnit, 0x9D, 0);
            goto SET_NEUTRAL_MODE;

        case MONSTER_DOPPLEZON:
            AUTOMAP_RequestAtTarget(pUnit, 0x148, 0, 1);
            goto SET_NEUTRAL_MODE;

        case MONSTER_HYDRA1:
        case MONSTER_HYDRA2:
        case MONSTER_HYDRA3:
            GFX_RemoveOverlays(pUnit);
            CUNIT_SetOverlayWithSound(pUnit, (!pUnit ? -1 : pUnit->dwClassId) - 0xAD, 0);
            goto SET_NEUTRAL_MODE;

        case MONSTER_MAGGOTQUEEN1:
        {
            D2MonCommandStrc tCommand = {};
            tCommand.nX = 0xD8;
            tCommand.nArg = 1;
            MONSTER_HandleMonsterCommand(0x15, pUnit, &tCommand);
            pUnit->dwFlags &= ~2;
            CUNIT_FreeLight(pUnit);
            break;
        }

        case MONSTER_WILLOWISP1:
            CUNIT_SetOverlayWithSound(pUnit, 0xB8, 0);
            goto SET_NEUTRAL_MODE;

        case MONSTER_DOOMKNIGHT1:
        case MONSTER_DOOMKNIGHT2:
        case MONSTER_DOOMKNIGHT3:
            CUNIT_SetOverlayWithSound(pUnit, 0xBB, 0);
            goto SET_NEUTRAL_MODE;

        case MONSTER_BONEFETISH1:
            CUNIT_SetOverlayWithSound(pUnit, 0xBC, 0);
            CUNIT_SetOverlayWithSound(pUnit, 0xBD, 0);
            goto SET_NEUTRAL_MODE;

        case MONSTER_SHADOWWARRIOR:
        case MONSTER_SHADOWMASTER:
            CUNIT_SetOverlayWithSound(pUnit, 0x10F, 0);
            goto SET_NEUTRAL_MODE;

        case MONSTER_MEGADEMON1:
        case MONSTER_VENOMLORD:
            CUNIT_SetOverlayWithSound(pUnit, 0xB9, 0);
            goto SET_NEUTRAL_MODE;

        case MONSTER_MINION1:
        {
            unsigned char nDirection = UNITS_GetDirection(pUnit);
            switch (INVENTORY_GetEightWayDirection(nDirection) % 4)
            {
            case 0:
                SOUNDINST_PlaySound(0x51C, pUnit, 0, 0, 0);
                break;
            case 1:
                SOUNDINST_PlaySound(0x51F, pUnit, 0, 0, 0);
                break;
            case 2:
                SOUNDINST_PlaySound(0x522, pUnit, 0, 0, 0);
                break;
            case 3:
                SOUNDINST_PlaySound(0x525, pUnit, 0, 0, 0);
                break;
            }
            UNITMODE_SetUnitMode(pUnit, 0);
            pUnit->dwFlags &= ~2;
            CUNIT_FreeLight(pUnit);
            break;
        }

        case MONSTER_SUICIDEMINION1:
            CUNIT_SetOverlayWithSound(pUnit, 0xCC, 0);
            SOUNDINST_PlaySound(0x973, pUnit, 0, 0, 0);
            goto SET_NEUTRAL_MODE;

        case MONSTER_PLAGUEPOPPY:
        case MONSTER_CYCLEOFLIFE:
        case MONSTER_VINECREATURE:
            MISSILE_SubmitMissileRequest(pUnit, 0x1D6, CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit), 0, 1);
            UNITMODE_SetUnitMode(pUnit, 0);
            SOUNDINST_PlaySound(0x316, pUnit, 0, 0, 0);
            pUnit->dwFlags &= ~2;
            CUNIT_FreeLight(pUnit);
            break;

        case MONSTER_CATAPULT1:
        {
            int nOverlay;
            switch (pUnit->dwClassId)
            {
            case 0x1F1:
            case 0x1F3:
                nOverlay = 0xE1;
                break;
            case 0x1F2:
                nOverlay = 0xE2;
                break;
            default:
                goto SET_NEUTRAL_MODE;
            }
            CUNIT_SetOverlayWithSound(pUnit, nOverlay, 0);
            goto SET_NEUTRAL_MODE;
        }

        case MONSTER_SUCCUBUS1:
        case MONSTER_SUCCUBUSWITCH1:
            CUNIT_SetOverlayWithSound(pUnit, 0xE5, 0);
            goto SET_NEUTRAL_MODE;

        case MONSTER_SIEGEBEAST1:
        {
            D2DynamicPathStrc* pDeadPath = pPath;
            D2COMMON_10160_PathUpdateDirection(pDeadPath, (PATH_GetDirection(pDeadPath) + 0x20) % 0x40);
            goto SET_NEUTRAL_MODE;
        }

        case MONSTER_BAALCLONE:
            MISSILE_SubmitMissileRequest(pUnit, 0x266, CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit), 0, 1);
        case MONSTER_BAALCRABSTAIRS:
            pUnit->dwFlagEx |= 0x40000;
            pUnit->dwFlags |= 0x20;
            UNITMODE_SetUnitMode(pUnit, 0xC);
            pUnit->dwFlags &= ~2;
            CUNIT_FreeLight(pUnit);
            break;

        default:
            goto SET_NEUTRAL_MODE;
        }
        break;
    }

    case 9:
    {
        D2COMMON_10212_PATH_SetMoveFlags(pUnit, 0);
        D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
        if (!(pMonStats2Txt->nFlags[2] & gdwBitMasks[3]))
            PATH_SetUnitDeadCollision(pUnit, 0);

        STATLIST_SetUnitStat(pUnit, STAT_HITPOINTS, 0, 0);
        if (CUNIT_GetPathTargetUnit(pPlayer) == pUnit)
            UNITS_SetTargetUnitForDynamicUnit(pPlayer, 0);

        if (nMonId == MONSTER_MAGGOTQUEEN1 && pUnit->dwAnimMode == 0xE)
        {
            UNITS_SetUsedSkill(pUnit, SKILLS_GetHighestLevelSkillFromUnitAndId(pUnit, SKILL_QUEENDEATH));
        }
        else
        {
            UNITMODE_SetUnitMode(pUnit, 0xC);
            CUNIT_MarkUnitDead(pUnit);
        }

        if (pUnit->dwClassId != 0xD3 && nMonId != MONSTER_CATAPULT1 && nMonId != MONSTER_SHADOWWARRIOR && nMonId != MONSTER_SHADOWMASTER)
            GFX_RemoveOverlays(pUnit);

        if (nMonId == MONSTER_BARRICADETOWER)
            CUNIT_MarkUnitDead(MISSILE_SubmitMissileRequest(pUnit, 0x1A8, CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit), 0, 1));

        switch (nMonId)
        {
        case MONSTER_BONEWALL:
        case MONSTER_BAALCRABSTAIRS:
        case MONSTER_BAALCLONE:
            pUnit->dwFlagEx |= 0x40000;
            break;
        }

        pUnit->dwFlags &= ~2;
        pUnit->dwFlags |= 0x20;
        if (STATES_CheckStateMaskHideOnUnit(pUnit))
        {
            pUnit->dwFlagEx |= 0x40000;
            pUnit->dwFlags &= ~4;
            pUnit->dwFlags |= 0x20;
        }

        CUNIT_FreeLight(pUnit);
        break;
    }

    case 7:
    {
        D2COMMON_10212_PATH_SetMoveFlags(pUnit, 0);
        if (pCommand && pCommand->nZero)
            STATLIST_SetUnitStat(pUnit, STAT_HITPOINTS, pCommand->nZero << 8, 0);

        if (sub_00451F30_TestUnitFlag(pUnit, 0x200))
            pUnit->dwFlags |= 2;
        else
            AUTOMAP_SetUnitFlag(pUnit, 2, pMonStats2Txt->nFlags[0] & gdwBitMasks[3]);

        AUTOMAP_SetUnitFlag(pUnit, 0x20, !(pMonStats2Txt->nFlags[1] & gdwBitMasks[6]));
        CUNIT_UpdateAttackableFlag(pUnit);
        if (!pCommand)
        {
            MONSTER_RefreshMonsterMode(pUnit);
            break;
        }

        UNITMODE_SetPosition(pUnit, (unsigned short)pCommand->nX, (unsigned short)pCommand->nY, 0, 0, 0);
        if (sub_n5b_Distance(CLIENTS_GetUnitX(pUnit) - pCommand->nX) <= 1 && sub_n5b_Distance(CLIENTS_GetUnitY(pUnit) - pCommand->nY) <= 1)
        {
            MONSTER_RefreshMonsterMode(pUnit);
            break;
        }

        sub_b1_WalkTo(pUnit, pCommand, 2);
        break;
    }

    case 0x16:
    {
        D2_ASSERT(pCommand, 0x911);
        D2COMMON_10212_PATH_SetMoveFlags(pUnit, 0);
        nValue = pCommand->nX;
        SKILLS_AssignSkill(pUnit, nValue, pCommand->nArg, 0, gszMonsterSourceFile, 0x914);
        D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromUnitAndId(pUnit, nValue);
        UNITS_SetUsedSkill(pUnit, pSkill);
        nValue = SKILLS_GetSkillModeFromUnit(pUnit, pSkill);
        if (nValue == 0xE)
            MONSTER_ReplaySequence(pUnit);

        pCommand->nY = -1;
        UNITMODE_SetUnitMode(pUnit, nValue);
        SKILLS_StartSkillOnUnit(pUnit, pCommand);
        break;
    }

    case 0x15:
    {
        D2_ASSERT(pCommand, 0x924);
        D2COMMON_10212_PATH_SetMoveFlags(pUnit, 0);
        UNITS_SetTargetUnitForDynamicUnit(pUnit, 0);
        nValue = pCommand->nX;
        SKILLS_AssignSkill(pUnit, nValue, pCommand->nArg, 0, gszMonsterSourceFile, 0x929);
        D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromUnitAndId(pUnit, nValue);
        UNITS_SetUsedSkill(pUnit, pSkill);
        nValue = SKILLS_GetSkillModeFromUnit(pUnit, pSkill);
        if (nValue == 0xE)
            MONSTER_ReplaySequence(pUnit);

        pCommand->nY = -1;
        UNITMODE_SetUnitMode(pUnit, nValue);
        SKILLS_StartSkillAtPos(pUnit, pCommand);
        break;
    }

    default:
        D2COMMON_10212_PATH_SetMoveFlags(pUnit, 0);
        MONSTER_RefreshMonsterMode(pUnit);
        break;
    }

    if (bUpdateVelocity && pCommand && pCommand->nArg)
    {
        const int nVelocity = STATLIST_UnitGetStatValue(pUnit, STAT_VELOCITYPERCENT, 0);
        if (nVelocity != pCommand->nArg)
        {
            STATLIST_DeactivateTemporaryStates(pUnit);
            STATLIST_AddUnitStat(pUnit, STAT_VELOCITYPERCENT, pCommand->nArg - nVelocity, 0);
            UnitUpdateAnimRateAndVel(pUnit, gszMonsterSourceFile, 0x946);
        }
    }

    MONSTER_RunUModUpdateCallbacks(pUnit);
    if (sub_n5b_IsTypeFlag1(pUnit))
    {
        if (pUnit->dwAnimMode != 1)
            MONSTER_RefreshMonsterMode(pUnit);

        if (pPath)
            PATH_ClearPathingFlagAndPoints(pPath);
    }
}


// 0x004B1020
int __cdecl MONSTER_GetEventUnit()
{
    return gpEventUnit;
}

// 0x004B1030
D2UnitStrc* __fastcall MONSTER_GetLinkedPlayer(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData && pUnit->pMonsterData->nOwnerGUID != -1)
    {
        return CUNIT_FindClientUnit(pUnit->pMonsterData->nOwnerGUID, 0);
    }
    return 0;
}

// 0x004B1050
int __fastcall MONSTER_GetMonsterOwnerGuid(D2UnitStrc* pUnit, char* pNotFound, int* pValue)
{
    *pNotFound = 1;
    *pValue = -1;
    if (pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData && pUnit->pMonsterData->nOwnerGUID != -1)
    {
        *pValue = pUnit->pMonsterData->nOwnerGUID;
        *pNotFound = 0;
        return 1;
    }
    return 0;
}


// 0x004B1090
void __fastcall MONSTER_InitHireling(D2UnitStrc* pUnit, D2HirelingInfoStrc* pInfo)
{
    if (!pUnit || !pInfo)
    {
        return;
    }

    pUnit->dwFlags |= 0x202;
    const int nAct = MONSTERS_GetActFromHirelingTxt(GAME_IsExpansion(), 0, pInfo->wNameId);
    const int nDifficulty = GAME_GetDifficulty();
    D2HirelingInitStrc hirelingInit;
    if (!MONSTERS_HirelingInit(GAME_IsExpansion(), CUNIT_GetPlayerUnit(), pInfo->nSeed, nAct, nDifficulty, &hirelingInit))
    {
        return;
    }

    const int nLevel = hirelingInit.nLevel;
    D2HirelingTxt* pHirelingTxtRecord = DATATBLS_GetHirelingTxtRecordFromIdAndLevel(GAME_IsExpansion(), hirelingInit.nId, nLevel);
    if (!pHirelingTxtRecord)
    {
        return;
    }

    int nLevelUps = nLevel - pHirelingTxtRecord->nHirelingLevel;
    if (nLevelUps < 0)
    {
        nLevelUps = 0;
    }

    for (int i = 0; i < 6; ++i)
    {
        const int nSkillId = pHirelingTxtRecord->dwSkill[i];
        if (nSkillId <= 0 || nSkillId >= sgptDataTables->nSkillsTxtRecordCount)
        {
            break;
        }

        int nSkillLevel = (pHirelingTxtRecord->nSLvlPerLvl[i] * nLevelUps >> 5) + pHirelingTxtRecord->nLevel[i];
        if (nSkillLevel >= 32)
        {
            nSkillLevel = 32;
        }

        const int nMode = pHirelingTxtRecord->nMode[i];
        SKILLS_AssignSkill(pUnit, nSkillId, nSkillLevel, 0, gszMonsterSourceFile, 2504);
        SKILLS_SetSkillMode(SKILLS_GetHighestLevelSkillFromUnitAndId(pUnit, nSkillId), nMode);
    }

    unsigned short wNameId = pInfo->wNameId;
    if (wNameId == 0x421)
    {
        wNameId = 0x2B0D;
    }

    MONSTERS_SetMonsterNameInMonsterData(pUnit, D2LANG_GetStringFromTblIndex(wNameId));
    ITEM_RefreshUnitEquipment(pUnit);
}

void __fastcall CUNIT_SetOverlayWithSound(D2UnitStrc* pUnit, int nOverlay, int nArg);


static inline int sub_n5b_Distance(int nDelta)
{
    if (nDelta < 0)
        nDelta = -nDelta;
    return nDelta;
}

static inline int sub_n5b_IsTypeFlag1(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData)
        return pUnit->pMonsterData->nClientFlags & 1;
    return 0;
}

static inline D2MonStatsTxt* sub_n5b_GetMonStatsTxtRecord(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        return &sgptDataTables->pMonStatsTxt[nMonsterId];
    }
    return 0;
}

static inline D2MonStats2Txt* sub_n5b_GetMonStats2TxtRecord(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        const int nId = sgptDataTables->pMonStatsTxt[nMonsterId].wMonStatsEx;
        if (nId >= 0 && nId < sgptDataTables->nMonStats2TxtRecordCount)
        {
            return &sgptDataTables->pMonStats2Txt[nId];
        }
    }
    return 0;
}

static __forceinline void sub_b1_WalkTo(D2UnitStrc* pUnit, D2MonCommandStrc* pCommand, int nMode)
{
    if (NPCMENU_GetMonsterTypeFlags(pUnit, 1) || !UNITMODE_SetPathTargetPos(pUnit, pCommand->nX, pCommand->nY)
        || STATES_CheckState(pUnit, STATE_ATTACHED) || !MONSTERUNIQUE_TestMonModeFlag(pUnit->dwClassId, nMode))
    {
        MONSTER_RefreshMonsterMode(pUnit);
        return;
    }

    UNITMODE_SetUnitMode(pUnit, nMode);
}

// 0x004B11F0
int __fastcall MONSTER_IsConvertible(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    const int nType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nType != 1)
        return 0;
    if (!UNITS_CanSwitchAI(pUnit->dwClassId))
        return 0;
    if (pUnit->dwUnitType == UNIT_MONSTER)
    {
        if (MONUNIQUE_CheckMonTypeFlag(pUnit, 8))
            return 0;
        if (pUnit->dwUnitType == UNIT_MONSTER && MONUNIQUE_CheckMonTypeFlag(pUnit, 2))
            return 0;
    }
    return 1;
}

// 0x004B1240
void __fastcall MONSTER_SetMinionSpawnClass(D2GSPacketSrv98* pPacket)
{
    D2UnitStrc* pUnit = CUNIT_FindClientUnit(pPacket->nUnitGUID, 1);
    if (pUnit)
    {
        const unsigned short wClassId = pPacket->nMinionSpawnClassId;
        const int nClassId = wClassId == 0xFFFF ? -1 : wClassId;
        if (pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData)
        {
            pUnit->pMonsterData->nMinionSpawnClassId = nClassId;
        }
    }
}


static inline D2MonStatsTxt* MONSTATS_GetRecord(int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < sgptDataTables->nMonStatsTxtRecordCount)
    {
        return &sgptDataTables->pMonStatsTxt[nMonsterId];
    }

    return 0;
}

static inline D2MonStatsTxt* MONSTATS_GetUnitRecord(D2UnitStrc* pUnit, int nType)
{
    if (pUnit && nType == UNIT_MONSTER)
    {
        return MONSTATS_GetRecord(pUnit->dwClassId);
    }

    return 0;
}

// 0x004B1280
int __fastcall MONSTER_HandleSequenceStop(D2UnitStrc* pUnit, D2MonAnimRecStrc* pRecord)
{
    if (!pUnit)
    {
        return 0;
    }

    const int nType = pUnit->dwUnitType;

    if (nType == UNIT_MONSTER)
    {
        D2MonStatsTxt* pMonStatsTxtRecord = MONSTATS_GetUnitRecord(pUnit, nType);
        if (!pMonStatsTxtRecord)
        {
            return 0;
        }

        switch (pMonStatsTxtRecord->nSplEndDeath)
        {
        case 1:
            if (!pUnit->dwAnimMode && UNITS_IsAtEndOfFrameCycle(pUnit))
            {
                D2MonCommandStrc tCommand = {};
                MONSTER_HandleMonsterCommand(9, pUnit, &tCommand);
            }
            break;
        }
    }

    int nResult = 0;
    switch (pRecord->nMode)
    {
    case 0:
        UNITS_StopSequence(pUnit);
        break;

    case 1:
        nResult = UNITS_IsAtEndOfFrameCycle(pUnit);
        if (!nResult)
        {
            UNITS_StopSequence(pUnit);
        }
        break;

    case 2:
        if (!UNITS_IsAtEndOfFrameCycle(pUnit))
        {
            UNITS_StopSequence(pUnit);
            break;
        }

        pUnit->nSeqCurrentFramePrecise = pUnit->dwFrameCountPrecise - 0x100;
        pUnit->wAnimSpeed = 0;
        if (!pUnit->dwAnimMode)
        {
            pUnit->dwFlags |= 0x20;
        }
        break;

    case 3:
        pUnit->nSeqCurrentFramePrecise = 0x100;
        pUnit->wAnimSpeed = 0;
        break;
    }

    return nResult;
}

// 0x004B13A0
void __fastcall MONSTER_UpdateMonsterClient(D2UnitStrc* pUnit)
{
    const int nType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    if (nType != 1)
    {
        return;
    }

    if (STATES_CheckState(pUnit, STATE_FREEZE) && !CUNIT_IsDeadOrDying(pUnit))
    {
        return;
    }

    const int nMode = pUnit->dwAnimMode;
    if (nMode >= 0x10)
    {
        return;
    }

    D2MonAnimRecStrc* pRecord = MONSTER_GetAnimRecord(pUnit);
    if (!pRecord)
    {
        return;
    }

    MONSTER_UpdateFrame(pUnit);

    int bResult = 0;
    switch (pRecord->nType)
    {
    case 1:
        bResult = sub_004807C0(pUnit);
        break;
    }

    if (nMode == 1 && !NPCMENU_GetMonsterTypeFlags(pUnit, nMode))
    {
        D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
        if (pPath && PATH_GetTargetUnit(pPath))
        {
            int nUnitType;
            int nUnitGUID;
            PATH_GetTargetTypeAndGUID(pPath, &nUnitType, &nUnitGUID);
            D2UnitStrc* pTarget = CUNIT_FindClientUnit(nUnitGUID, nUnitType);
            PATH_SetPathTarget(pPath, pTarget);
            if (pTarget)
            {
                D2Common_10213(pUnit);
            }
        }
        else
        {
            D2Common_10213(pUnit);
        }
    }

    const int nClassId = pUnit->dwClassId;
    D2MonStatsTxt* pMonStatsTxt = DATATBLS_GetMonStatsTxtRecord(nClassId);
    if (!pMonStatsTxt)
    {
        return;
    }

    if ((pMonStatsTxt->nMonStatsFlags[9 >> 3] & gdwBitMasks[9 & 7]) && !MONSTERREGION_CheckMonStats2Flag(nClassId, 0xD)
        && pUnit->dwAnimMode == 1 && !sub_00451F30_TestUnitFlag(pUnit, 0x200)
        && nClassId != 0x219 && nClassId != 0x21A && nClassId != 0x21B)
    {
        D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
        if (pPlayer && (unsigned int)UNITS_GetDistanceToOtherUnit(pUnit, pPlayer) < 7)
        {
            D2SeedStrc* pSeed = &pUnit->pSeed;
            if (pSeed && (int)SEED_RollLimitedRandomNumber(pSeed, 0x64) < 0xA)
            {
                D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
                if (pPath)
                {
                    PATH_SetDirectionToPoint(pPath, CLIENTS_GetUnitX(pPlayer), CLIENTS_GetUnitY(pPlayer), 0);
                }
            }
        }
    }

    const int nRet = MONSTER_HandleSequenceStop(pUnit, pRecord);
    int bAttack = 0;
    switch (pRecord->nAction)
    {
    case 1:
        bAttack = bResult;
        break;

    case 2:
    case 3:
        bAttack = nRet;
        break;

    case 4:
        if (bResult && UNITS_IsAtEndOfFrameCycle(pUnit))
        {
            bAttack = 1;
        }
        break;
    }

    MONSTER_HandleSkillEvent(pUnit);
    MONSTER_RunUModFrameCallbacks(pUnit);
    if (pUnit->pDynamicPath)
    {
        D2COMMON_10193_PATH_AdjustDirection(pUnit->pDynamicPath);
    }

    if (bAttack)
    {
        MONSTER_HandleAttackEvent(pUnit);
    }

    if (!pUnit->dwAnimMode && pUnit->dwClassId == 0x210 && sub_00451F30_TestUnitFlag(pUnit, 1))
    {
        pUnit->dwFlags &= ~1;
        CUNIT_SpawnPresetUnit(0x1DE, CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit), 2, 0);
    }

    if (STATES_CheckStateMaskActiveOnUnit(pUnit))
    {
        SKILLS_RunStateActiveFuncs(pUnit);
    }

    UNITSND_UpdateModeSound(pUnit);
    UNITSND_UpdateFootsteps(pUnit);
}

// 0x004B15F0
Unicode Unicode::toLower() const
{
    return Unicode(wChar < CASE_BOUND ? gaCaseTable[wChar] : wChar);
}


// 0x004B17D0
static inline void MONSTER_SetNpcMenuState(int nState)
{
    gtNpcMenu.nMenuState = nState;
}

// 0x004B17E0
static inline void MONSTER_SetNpcMenuUnit(D2UnitStrc* pUnit)
{
    gtNpcMenu.pPlayerUnit = pUnit;
}

// 0x004B17F0
static inline void MONSTER_SetNpcMenuValue(unsigned short wValue)
{
    gtNpcMenu.wGlobal170 = wValue;
}

// 0x004B1800
static inline bool MONSTER_IsStringUnused(unsigned short wString)
{
    for (int i = 0; i < gtNpcMenu.tStringList.wCount; ++i)
    {
        if (gtNpcMenu.tStringList.awStrings[i] == wString)
        {
            return false;
        }
    }
    return true;
}


// 0x004B1D50
void __cdecl MONSTER_CloseNpcResource()
{
    if (gtNpcMenu.pMainMenuDialog)
    {
        DIALOG_DestroyDialog(gtNpcMenu.pMainMenuDialog);
        gtNpcMenu.pMainMenuDialog = 0;
    }
}

// 0x004B1DC0
int __cdecl sub_004B1DC0_Return0()
{
    return 0;
}





// 0x004BF9B0
int __cdecl sub_004BF9B0_Return0()
{
    return 0;
}

// 0x004E4040
void __stdcall sub_004E4040_Nop(int nUnused1)
{
}

#pragma pack(push, 1)
struct d2data_006DA5DB_t
{
    unsigned char b0[1];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct d2data_007251E0_t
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

extern "C" const struct d2data_006DA5DB_t gData_006DA5DB; // 0x006DA5DB
extern "C" struct d2data_007251E0_t gData_007251E0; // 0x007251E0
extern "C" const D2MonCmdRecordStrc gData_006DA4D8[30]; // 0x006DA4D8

extern "C" const struct d2data_006DA5DB_t gData_006DA5DB = {
    { 0x00 }
}; // 0x006DA5DB

extern const int gaRandomCurseSkills[5] = { 406, 410, 415, 418, 421 }; // 0x006DA5DC

extern const int gaBloodOffsetY[8] = { 2, 1, 0, -1, -2, -1, 0, 1 }; // 0x006DA5F0

extern const int gaBloodOffsetX[8] = { 0, -1, -2, -1, 0, 1, 2, 1 }; // 0x006DA610

extern "C" struct d2data_007251E0_t gData_007251E0 = {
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
    { 0x00 }
}; // 0x007251E0

extern D2MonAnimRecStrc gaMonAnimRecords[16] = {
    { 0, 2 },
    { 0 },
    { 1, 0, 1 },
    { 0, 1, 2 },
    { 2, 1, 3 },
    { 2, 1, 3 },
    { 0, 1, 2 },
    { 0, 1, 2 },
    { 0, 1, 2 },
    { 0, 1, 2 },
    { 0, 2 },
    { 0 },
    { 0, 2 },
    { 1, 2, 2 },
    { 2, 1, 2 },
    { 1, 0, 1 }
}; // 0x00725220

extern D2MonAnimRecStrc gaMonAnimRecordsMoving[16] = {
    { 1, 2 },
    { 0, 1, 2 },
    { 0, 1, 2 },
    { 0, 1, 2 },
    { 1, 0, 4 },
    { 1, 0, 4 },
    { 2, 1, 3 },
    { 1, 0, 4 },
    { 1, 0, 4 },
    { 1, 0, 4 },
    { 0, 2 },
    { 1, 2 },
    { 0, 1, 2 },
    { 0, 1, 2 },
    { 0, 1, 2 },
    { 0, 1, 2 }
}; // 0x007252E0

extern "C" const D2MonCmdRecordStrc gData_006DA4D8[30] = {
    { 2 },
    { 2 },
    { 16 },
    { 16 },
    { 7, 1 },
    { 7, 1 },
    { 3 },
    { 1 },
    { 0 },
    { 12 },
    { 4, 1 },
    { 4, 1 },
    { 8, 1 },
    { 8, 1 },
    { 9, 1 },
    { 9, 1 },
    { 5, 1 },
    { 5, 1 },
    { 6 },
    { 16 },
    { 13 },
    { 14 },
    { 14 },
    { 15 },
    { 15 },
    { 8 },
    { 10, 1 },
    { 10, 1 },
    { 11, 1 },
    { 11, 1 }
}; // 0x006DA4D8
#pragma comment(linker, "/alternatename:?gaMonCmdRecords@@3PAUD2MonCmdRecordStrc@@A=_gData_006DA4D8")

extern "C" const char gszMonsterSourceFile[19] = ".\\UNIT\\Monster.cpp"; // 0x006DA5C8
