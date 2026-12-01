#pragma once
// D2CMP tiles: the transparent colour of a tile's 24-bit art and its 25 sub-tile flag bytes, as the tile compiler
// and the tile library entry hold them.

struct D2CmpColorStrc
{
    unsigned char nRed; // 0x00
    unsigned char nGreen; // 0x01
    unsigned char nBlue; // 0x02
    unsigned char nPad; // 0x03
};

struct D2CmpTileInfoStrc
{
    unsigned char data[25]; // 0x00
};
