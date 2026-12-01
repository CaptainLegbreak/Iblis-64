#include "Storm.h"
#include "D2GameTypes.h"
#include "D2StormLink.h"

struct HWND__;
struct D2StormLinkStrc;
struct D2CriticalSectionStrc;
struct D2SLogStrc;
struct D2Field14Strc;
struct D2UnitStrc;

typedef int (__stdcall* SMSGHANDLER)(void* pParams);

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
inline void* operator new(D2_SIZE_T, void* pWhere) throw()
{
    return pWhere;
}

#include "D2StormBigBuffer.h"

// 0x00420E70
int* __fastcall MONSTERMODE_GetTargetTimerPtr(D2Field14Strc* pRecord)
{
    return &pRecord->nField14;
}

static inline int MONSTERMODE_IsActionFrame(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwAnimMode == 14)
        return (pUnit->dwFlags >> 6) & 1;
    return pUnit->nActionFrame == 1;
}

static int BigIsEven(const BigBuffer& a)
{
    return !a.Count() || !(a[0] & 1);
}
