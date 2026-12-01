#include "D2StatIds.h"

#include "D2Client.h"
#include "D2ClientFuncs.h"

#include "D2Structs.h"

#include "D2LevelTxt.h"

#include "D2DataTbls.h"

#include "D2PlayerModes.h"

#include "D2MonModes.h"
#include "D2CommonApi.h"
#include "D2CommonApi2.h"
#include "D2ClientApi.h"

struct D2StatesTxt;




extern const unsigned int gdwBitMasks[]; // 0x006CE268

typedef char check_pointer_width[sizeof(void*)==4?1:-1];

typedef char check_scalar_width[sizeof(unsigned int)==4?1:-1];


// 0x004D9FC0
extern "C" int __fastcall PLRSKILLS_GetSkillUseState(D2UnitStrc* unit,D2SkillStrc* skill)
{
    int status = SKILLS_GetUseState(unit,skill);
    if (status)
        return status;
    if (unit == CUNIT_GetPlayerUnit2())
    {
        unsigned int first = GAME_GetTickCounter();
        unsigned int second = GAME_GetSkillDelayUntil();
        if (first < second)
            return 8;
    }
    return 0;
}
