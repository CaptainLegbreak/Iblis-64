#pragma once

#include "D2Check.h"

// A sprite file as D2CMP keeps it: its flags (1: the header was read), the DC6/DCC header fields, the offsets of
// each direction's data and the file's name.
struct D2CmpSpriteFileStrc
{
    union
    {
        unsigned int dwFlags; // 0x00
        unsigned char nFlags; // 0x00: 1 the header was read, 2 a tile header
    };
    unsigned int dwVersion; // 0x04
    unsigned int dwCompression; // 0x08
    unsigned int dwFormat; // 0x0C
    unsigned int dwReserved; // 0x10
    unsigned int nDirections; // 0x14
    unsigned int nFramesPerDirection; // 0x18
    unsigned int aOffsets[33]; // 0x1C
    char szName[32]; // 0xA0
};

D2_CHECK_SIZE(D2CmpSpriteFileStrc, 0xC0);
