#pragma once
// D2Glide: one sub-tile of a floor or wall tile, as the tile library entry and the floor cache hold it.

#include "D2Check.h"

struct D2GlideTileStrc
{
    short nPosX; // 0x00
    short nPosY; // 0x02
    short nCacheIndex; // 0x04
    unsigned char nGridX; // 0x06
    unsigned char nGridY; // 0x07
    unsigned short nFormat; // 0x08
    unsigned short nLength; // 0x0A
    int unused0x0C; // 0x0C
    unsigned char* pData; // 0x10
};

D2_CHECK_SIZE(D2GlideTileStrc, 0x14);
