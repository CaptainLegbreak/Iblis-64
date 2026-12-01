#pragma once
// Client: what CUNIT_AddClientMonster takes to create a monster: its id, class, position, the monster-type flags and
// owner the server sends, and the mode.

#include "D2Check.h"

struct D2UnitSpawnExtraStrc
{
    int nMonTypeFlags; // 0x00
    int nOwnerGUID; // 0x04
};

struct D2UnitSpawnStrc
{
    unsigned int nUnitId; // 0x00
    int nClassId; // 0x04
    int nX; // 0x08
    int nY; // 0x0C
    D2UnitSpawnExtraStrc tExtra; // 0x10
    int nMode; // 0x18
};
D2_CHECK_SIZE(D2UnitSpawnStrc, 0x1C);
