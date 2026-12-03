#pragma once
// Client: the hireling name and seed MONSTER_InitHireling takes to rebuild a mercenary's name and stats.

#include "D2Check.h"

struct D2HirelingInfoStrc
{
    unsigned short wNameId; // 0x00
    unsigned short unused0x02; // 0x02
    int nSeed; // 0x04
    int unused0x08[2]; // 0x08
};
D2_CHECK_SIZE(D2HirelingInfoStrc, 0x10);
