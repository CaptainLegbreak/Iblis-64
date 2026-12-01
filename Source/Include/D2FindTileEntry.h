#pragma once
// D2CMP: a tile library's find table (FindTiles.cpp): 128 buckets of entries keyed by a tile's three indices, each
// entry with its list of the tiles that carry those keys.

#include "D2Check.h"

struct D2FindTileNodeStrc
{
    D2TileLibraryEntryStrc* pTile;
    D2FindTileNodeStrc* pNext;
};

struct D2FindTileEntryStrc
{
    int nKey2;
    int nKey3;
    int nKey1;
    D2FindTileNodeStrc* pTileList;
    D2FindTileEntryStrc* pNext;
};

struct D2TileLibraryHashStrc
{
    D2FindTileEntryStrc* pNodes[128]; // 0x00
};

D2_CHECK_SIZE(D2TileLibraryHashStrc, 0x200);
