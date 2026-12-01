#pragma once
// lvltypes.txt: one record per level type (the tile files of the type, its act and the expansion flag).

struct D2LvlTypesTxt
{
    char szFile[32][60]; // 0x000
    unsigned char nAct; // 0x780 (three bytes of alignment follow)
    unsigned int dwExpansion; // 0x784
};
