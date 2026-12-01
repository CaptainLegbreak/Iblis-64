#pragma once
// arena.txt: the score for each arena event. D2Common loads the record by its fields; D2Game's scoring reads
// the same seven scores by index.

#include "D2Check.h"

struct D2ArenaTxt
{
    union
    {
        struct
        {
            int dwSuicide; // 0x00
            int dwPlayerKill; // 0x04
            int dwPlayerKillPercent; // 0x08
            int dwMonsterKill; // 0x0C
            int dwPlayerDeath; // 0x10
            int dwPlayerDeathPercent; // 0x14
            int dwMonsterDeath; // 0x18
        };
        int dwScores[7]; // 0x00
    };
};

D2_CHECK_SIZE(D2ArenaTxt, 0x1C);
