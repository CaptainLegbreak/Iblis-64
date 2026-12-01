#pragma once
// One corpse record of a character save (PLRSAVE_ and PLRSAVE2_ readers and writers).

struct D2CorpseSaveStrc
{
    unsigned int nUnk; // 0x00
    int nX; // 0x04
    int nY; // 0x08
};
