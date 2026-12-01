#pragma once
// monlvl.txt: armor class, to-hit, hit points, damage and experience per level, each for normal/expansion by
// difficulty. D2Common loads and reads it by field; D2Game reads the same values by row index (nValues).

#include "D2Check.h"

struct D2MonLvlTxt
{
    union
    {
        struct
        {
            unsigned int dwAC[2][3]; // 0x00
            unsigned int dwTH[2][3]; // 0x18
            unsigned int dwHP[2][3]; // 0x30
            unsigned int dwDM[2][3]; // 0x48
            unsigned int dwXP[2][3]; // 0x60
        };
        int nValues[10][3]; // 0x00
    };
};

D2_CHECK_SIZE(D2MonLvlTxt, 0x78);
