#include "D2Game.h"
#include "D2EventTimer.h"
#include "D2UnitData.h"


#include "D2GameFuncs.h"

// 0x00541860
D2AiControlStrc* __fastcall AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit) {
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData) {
        return pUnit->pMonsterData->pAiControl;
    }
    return 0;
}
