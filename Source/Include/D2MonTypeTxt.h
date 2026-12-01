#pragma once
// montype.txt: one record per monster type (the type, up to three types it counts as, and the string ids of its
// singular and plural names).

#include "D2Check.h"

struct D2MonTypeTxt
{
    short nType; // 0x00
    short nEquiv[3]; // 0x02
    unsigned short wStrSing; // 0x08
    unsigned short wStrPlur; // 0x0A
};
