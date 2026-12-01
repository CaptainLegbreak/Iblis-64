#pragma once
// D2CMP: a tile library entry, the record a floor or wall tile is drawn from.

#include "D2Check.h"
#include "D2CmpTileColor.h"

struct D2GlideTileStrc;
struct D2LRUNodeStrc;

struct D2TileLibraryEntryStrc
{
    int nLightDirection; // 0x00
    unsigned short nRoofHeight; // 0x04
    unsigned short nFlags; // 0x06
    int nHeight; // 0x08
    int nWidth; // 0x0C
    int nHeightToBottom; // 0x10
    int nOrientation; // 0x14
    int nIndex; // 0x18
    int nSubIndex; // 0x1C
    int nRarity; // 0x20
    union
    {
        int transparentColorRGB24; // 0x24
        D2CmpColorStrc tColor; // 0x24
    };
    D2CmpTileInfoStrc tInfo; // 0x28
    unsigned char pad0x41; // 0x41
    short nCacheIndex; // 0x42
    unsigned short unused0x44; // 0x44
    unsigned char nTileFlags; // 0x46: the tile compiler's flags (8: 24-bit sub-tiles, 0x10: a sub-tile was packed)
    unsigned char pad0x47; // 0x47
    int nFileOffset; // 0x48
    unsigned int nSize; // 0x4C
    int nBlocks; // 0x50
    D2GlideTileStrc* pBlocks; // 0x54
    const char* szFilePath; // 0x58
    D2LRUNodeStrc* pNode; // 0x5C
};

D2_CHECK_SIZE(D2TileLibraryEntryStrc, 0x60);
