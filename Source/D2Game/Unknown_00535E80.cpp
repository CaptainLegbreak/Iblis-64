#include "D2Game.h"
#include "D2UnitData.h"

// 0x00535E80
D2MonsterInteractStrc* __fastcall MONSTER_GetMonInteract(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData)
    {
        return pUnit->pMonsterData->pMonInteract;
    }
    return 0;
}
