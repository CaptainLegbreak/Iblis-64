#include "D2MonsterIds.h"
#include "D2Game.h"
#include "D2Structs.h"
#include "D2Path.h"
#include "D2Structs.h"
#include "D2GameTypes.h"
#include "D2CommonApi.h"
#include "D2ClientApi.h"
#include "D2GameDecls.h"
#include "D2GameStrc.h"
struct D2ActiveRoomStrc;
struct D2CoordStrc;
struct D2UnitStrc;

void __fastcall MONSTERAI_CloseNpcInteractions(D2GameStrc* pGame, D2UnitStrc* pMonster, void(__fastcall* pCallback)(D2UnitStrc*), char bClientSide); // 0x00573180
D2QuestDataStrc* __fastcall QUESTS_GetQuestData(D2GameStrc*,int); // 0x00543640
#include "D2GameFuncs.h"
#include "D2CommonApi2.h"


typedef int (__fastcall* SUNIT_ITERATEFN)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* __fastcall SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, SUNIT_ITERATEFN pfIterate); // 0x005537D0
extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize); // 0x00681EF0

// 0x0059F820
void __fastcall GAME_ClearGameBlock(D2GameStrc* pGame)
{
    memset(&pGame->pUnitList[4], 0, 0x7A00);
}
