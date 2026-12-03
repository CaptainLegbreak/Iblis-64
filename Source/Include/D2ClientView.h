#pragma once
// The client's map view (VIEW_CreateView): the view and clip rectangles, the scroll position, the lerp tables and
// the cell grid the wall, floor and light passes fill.

#include "D2Check.h"
#include "D2Win32Base.h"

struct D2UnitStrc;
struct D2DrlgTileDataStrc;

struct D2ViewNodeStrc
{
    int nType; // 0x00
    int nX; // 0x04
    int nY; // 0x08
    union // 0x0C
    {
        void* pObject;
        D2UnitStrc* pUnit;
        D2DrlgTileDataStrc* pTileData;
    };
    D2ViewNodeStrc* pNext; // 0x10
};

// One cell of the view's grid: the lists of nodes the wall pass files into it (Wall2.cpp's WALL2_Add* callbacks).
struct D2ViewCellStrc
{
    unsigned int dwFlags; // 0x00
    int unused0x04; // 0x04
    int nX; // 0x08
    int nY; // 0x0C
    D2ViewNodeStrc* pFloorList; // 0x10 floor tiles, corpses and overlays
    D2ViewNodeStrc* pWallList; // 0x14
    D2ViewNodeStrc* pUnitList; // 0x18
    D2ViewNodeStrc* pRoofList; // 0x1C
    D2ViewNodeStrc* pUpperList; // 0x20 upper walls
};

// The part of the view the wall pass fills (WALL2_VisitRoom's callbacks take it): the node pool and the cell grid.
struct D2ViewGridStrc
{
    unsigned int dwFlags; // 0x00
    D2ViewNodeStrc aNodes[3000]; // 0x04
    unsigned int nNodeCount; // 0xEA64
    int nOriginX; // 0xEA68
    int nOriginY; // 0xEA6C
    D2ViewCellStrc* pCells; // 0xEA70
    int nCellCount; // 0xEA74
    int nSize; // 0xEA78
    int nWidth; // 0xEA7C
    int nHeight; // 0xEA80
};

struct D2ViewStrc
{
    unsigned int dwFlags; // 0x00
    tagRECT tViewRect; // 0x04
    tagRECT tClipRect; // 0x14
    int nPosX; // 0x24
    int nPosY; // 0x28
    void* pLerpRows; // 0x2C
    void* pLerpTable16; // 0x30
    void* pLerpTable32; // 0x34
    D2ViewGridStrc tGrid; // 0x38

    void __thiscall SKILLS_DrawCellNodes(); // 0x004DF510
};

D2_CHECK_SIZE(D2ViewCellStrc, 0x24);
D2_CHECK_SIZE(D2ViewGridStrc, 0xEA84);
D2_CHECK_SIZE(D2ViewStrc, 0xEABC);
