#include "D2Game.h"
#include "D2UnitData.h"

struct D2MonStatsTxt;

// 0x0055B7E0
D2MonStatsTxt* __fastcall MONSTER_GetMonStatsTxtFromUnit(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData)
    {
        return (D2MonStatsTxt*)pUnit->pMonsterData->pMonstatsTxt;
    }
    return 0;
}
