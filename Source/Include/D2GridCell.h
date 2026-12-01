#pragma once
// A character-select grid cell: its flag and four byte values.

struct D2GridCellStrc
{
    int nFlag;
    unsigned char nValue[4];
};
