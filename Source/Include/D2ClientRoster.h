#pragma once
// Client: one player's party flags in the roster list (PLAYERLIST_AllocRosterInfoList).

#include "D2Check.h"

struct D2RosterInfoStrc
{
    int dwUnitId; // 0x00
    union
    {
        unsigned int dwPartyFlags; // 0x04
        struct
        {
            unsigned short wPartyFlags; // 0x04
            unsigned short wPartyFlagsHigh; // 0x06
        };
    };
    D2RosterInfoStrc* pNext; // 0x08
};
D2_CHECK_SIZE(D2RosterInfoStrc, 0x0C);
