#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2Structs.h"
#include "D2Path.h"
#include "D2Drlg.h"
#include "D2LevelTxt.h"
#include "D2DrlgMaps.h"
#include "D2Win32Types.h"
#include "FogApi.h"
#include "D2ClientView.h"
#include "D2CMPApi.h"
#include "D2CommonApi.h"
#include "D2CommonApi3.h"
#include "D2CommonApi2.h"
#include "D2GfxApi.h"

void __stdcall DUNGEON_GetRoomClientRect(D2ActiveRoomStrc* pRoom, Rectangle* pRect); // 0x00619C40

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

struct D2StaticPathStrc;

struct D2WallRoomArgStrc
{
    D2ViewStrc* pCtx;
    tagRECT tRect;
    D2ActiveRoomStrc* pRoom;
    int nValue;
};

extern "C" const char gszEmptyAssertText; // 0x006CC837



extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern "C" __declspec(dllimport) int __stdcall SetRect(tagRECT* lprc, int xLeft, int yTop, int xRight, int yBottom); // 0x006CC498

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize); // 0x00681EF0





static tagRECT s_tWallRect; // 0x007C8A14

static int s_nPlayerX; // 0x007C8A08

static int s_nCollision; // 0x007C8A0C

static int s_nPlayerY; // 0x007C8A10


extern "C" __declspec(dllimport) unsigned int __stdcall GetTickCount(); // 0x006CC260

extern int gVar_0072A968_Mode; // 0x0072A968

extern const unsigned int gdwBitMasks[]; // 0x006CE268



extern D2DrlgTileDataStrc* __stdcall DUNGEON_GetWallTilesFromRoom(D2ActiveRoomStrc*,unsigned int*); // 0x006196A0

extern D2DrlgTileDataStrc* __stdcall DUNGEON_GetRoofTilesFromRoom(D2ActiveRoomStrc*,unsigned int*); // 0x006196E0

static void __stdcall WALL2_AddWall(D2ViewGridStrc* context,D2ViewCellStrc* cell,D2ActiveRoomStrc* room,D2DrlgTileDataStrc* tile); // 0x004DD180

// 0x004DCE60
static void WALL2_ResizeWallCells(D2ViewStrc* pCtx)
{
    const int nWidth = (pCtx->tViewRect.right - pCtx->tViewRect.left) / 160 + 11;
    const int nHeight = (pCtx->tViewRect.bottom - pCtx->tViewRect.top) / 80 + 12;
    const int nSize = nHeight + nWidth - 1;
    const int nCount = nSize * nSize;
    if (!pCtx->tGrid.pCells || nCount != pCtx->tGrid.nCellCount)
    {
        if (pCtx->tGrid.pCells)
            FOG_Free(pCtx->tGrid.pCells, ".\\GAME\\Wall2.cpp", 0x3A, 0);
        pCtx->tGrid.pCells = (D2ViewCellStrc*)FOG_Alloc(nCount * sizeof(D2ViewCellStrc), ".\\GAME\\Wall2.cpp", 0x3D, 0);
        pCtx->tGrid.nCellCount = nCount;
    }
    pCtx->tGrid.nSize = nSize;
    pCtx->tGrid.nWidth = nWidth;
    pCtx->tGrid.nHeight = nHeight;
}

static inline unsigned int GetUnitXPosition_Inline(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == UNIT_OBJECT || (pUnit->dwUnitType > 3 && pUnit->dwUnitType <= 5))
        return pUnit->pStaticPath->nXPos;
    return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
}

static inline unsigned int GetUnitYPosition_Inline(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == UNIT_OBJECT || (pUnit->dwUnitType > 3 && pUnit->dwUnitType <= 5))
        return pUnit->pStaticPath->nYPos;
    return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
}

struct D2WallPointStrc;

struct D2ClearPairStrc;

struct D2GridRectStrc;

struct D2WallPointStrc
{
    int nX;
    int nY;
};

struct D2ClearPairStrc
{
    char pad0x00[0x14];
    int nFirst;
    int nSecond;

    D2ClearPairStrc();
};

struct D2GridCellStrc
{
    unsigned char nIntensity;
    unsigned char nRed;
    unsigned char nGreen;
    unsigned char nBlue;
    int nX;
    int nY;
};

extern void* gpGlobal_007A0634; // 0x007A0634

unsigned char __stdcall ENVIRONMENT_GetIntensityFromAct(void* pAct); // 0x0061C0E0

void __stdcall ENVIRONMENT_GetLightColorFromAct(void* pAct, unsigned char* pR, unsigned char* pG, unsigned char* pB); // 0x0061C0B0

// 0x004DDB70
void __fastcall WALL2_PrepareWallCells(D2ViewStrc* pCtx, int nValue)
{
    WALL2_ResizeWallCells(pCtx);
    D2WallRoomArgStrc tArg;
    tArg.pCtx = pCtx;
    tArg.nValue = nValue;
    if (D2GFX_CheckPerspective())
        SetRect(&tArg.tRect, pCtx->nPosX - 0x30, pCtx->nPosY - 0x30, pCtx->tViewRect.right - pCtx->tViewRect.left + pCtx->nPosX + 0x30, pCtx->tViewRect.bottom - pCtx->tViewRect.top + pCtx->nPosY);
    else
        SetRect(&tArg.tRect, pCtx->nPosX, pCtx->nPosY, pCtx->tViewRect.right - pCtx->tViewRect.left + pCtx->nPosX, pCtx->tViewRect.bottom - pCtx->tViewRect.top + pCtx->nPosY);
    s_tWallRect = tArg.tRect;
    pCtx->tGrid.nNodeCount = 0;
    pCtx->tGrid.dwFlags = 0;
    D2_ASSERT(pCtx->tGrid.pCells, 0x33C);
    memset(pCtx->tGrid.pCells, 0, pCtx->tGrid.nCellCount * sizeof(D2ViewCellStrc));
    D2WallPointStrc tOrigin;
    DUNGEON_ClientTileDrawPositionToGameCoords(pCtx->nPosX, pCtx->nPosY, &tOrigin.nX, &tOrigin.nY);
    tOrigin.nX -= 3;
    tOrigin.nY -= pCtx->tGrid.nWidth;
    pCtx->tGrid.nOriginX = tOrigin.nX;
    pCtx->tGrid.nOriginY = tOrigin.nY;
    D2ViewCellStrc* pCell = pCtx->tGrid.pCells;
    for (unsigned int nRow = 0; nRow < pCtx->tGrid.nSize; ++nRow)
    {
        for (unsigned int nColumn = 0; nColumn < pCtx->tGrid.nSize; ++nColumn)
        {
            pCell->nX = tOrigin.nX + nColumn;
            pCell->nY = tOrigin.nY + nRow;
            ++pCell;
        }
    }
    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    D2_ASSERT(pPlayer, 0x351);
    tArg.pRoom = CUNIT_GetPlayerRoom();
    s_nPlayerX = GetUnitXPosition_Inline(pPlayer) / 5;
    s_nPlayerY = GetUnitYPosition_Inline(pPlayer) / 5;
    s_nCollision = DUNGEON_GetCoordListIndex(UNITS_GetRoom(pPlayer), GetUnitXPosition_Inline(pPlayer), GetUnitYPosition_Inline(pPlayer));
    DUNGEON_CallRoomCallback(tArg.pRoom, WALL2_VisitRoom, &tArg);
}

// 0x004DCF10
extern "C" void __fastcall WALL2_ResetViewCells(D2ViewStrc* pObj) {
    pObj->tGrid.nSize = 0;
    pObj->tGrid.nNodeCount = 0;
    pObj->tGrid.dwFlags = 0;
    pObj->tGrid.pCells = 0;
}

// 0x004DCF30
void __fastcall WALL2_FreeViewCells(D2ViewStrc* pView)
{
    if (pView->tGrid.pCells)
    {
        FOG_Free(pView->tGrid.pCells, ".\\GAME\\Wall2.cpp", 0x55, 0);
    }

    pView->tGrid.pCells = 0;
    pView->tGrid.nSize = 0;
    pView->tGrid.nNodeCount = 0;
    pView->tGrid.dwFlags = 0;
}

// 0x004DCF70
static int __cdecl WALL2_Inside(D2ViewGridStrc* context,int y,int x)
{
    x-=context->nOriginX;
    y-=context->nOriginY;
    if(x<0) return 0;
    if(y<0) return 0;
    int size=context->nSize;
    if(x>=size) return 0;
    return y<size;
}

static inline int sub_004DCF70_Inside_inl(D2ViewGridStrc* context,int y,int x)
{
    x-=context->nOriginX;
    y-=context->nOriginY;
    if(x<0) return 0;
    if(y<0) return 0;
    int size=context->nSize;
    if(x>=size) return 0;
    if(y>=size) return 0;
    return 1;
}

static inline unsigned int UNIT_GetFlagC4_20(D2UnitStrc* unit)
{
    if(!unit) return 0;
    return (unit->dwFlags>>20)&1;
}

static inline unsigned int UNIT_GetFlagC8_7(D2UnitStrc* unit)
{
    if(!unit) return 0;
    return (unit->dwFlagEx>>7)&1;
}

// 0x004DCFA0
static void __cdecl WALL2_AddUnit(D2ViewCellStrc* cell,D2ViewGridStrc* context,D2UnitStrc* unit)
{
    unsigned int index=context->nNodeCount++;
    if(index>=3000) return;
    D2ViewNodeStrc* node=&context->aNodes[index];
    node->nType=0;
    node->pObject=unit;
    node->pNext=0;
    int x;
    int type=unit->dwUnitType;
    if(type==2 || (type>3 && type<=5)) x=unit->pStaticPath->nXPos;
    else { D2DynamicPathStrc* path=unit->pDynamicPath; x=path ? PATH_GetXPosition(path) : 0; }
    node->nX=8*x;
    int y;
    type=unit->dwUnitType;
    if(type==2 || (type>3 && type<=5)) y=unit->pStaticPath->nYPos;
    else { D2DynamicPathStrc* path=unit->pDynamicPath; y=path ? PATH_GetYPosition(path) : 0; }
    node->nY=8*y;
    D2ViewNodeStrc* last=cell->pUnitList;
    if(!last) { cell->pUnitList=node; return; }
    while(last->pNext) last=last->pNext;
    last->pNext=node;
}

// 0x004DD060
static int __stdcall WALL2_Occludes(D2ActiveRoomStrc* room,D2DrlgTileDataStrc* tile)
{
    if(gVar_0072A968_Mode)
    {
        D2RoomCoordListStrc* frame=tile->pCoordList;
        if(!frame) return 0;
        if(frame->nIndex==s_nCollision) return 0;
        if(s_nPlayerX<frame->pBox[0].left) return 1;
        return s_nPlayerY<frame->pBox[0].top;
    }
    D2DrlgCoordsStrc coordinates;
    DUNGEON_GetRoomCoordinates(room, &coordinates);
    int x=coordinates.nSubtileX+5*tile->nPosX;
    int y=coordinates.nSubtileY+5*tile->nPosY;
    int viewX=5*s_nPlayerX;
    int viewY=5*s_nPlayerY;
    if(viewX<x && viewX>x-20)
    {
        switch(tile->nTileType)
        {
        case 1: case 4: case 5: case 7: case 8: case 10: case 12: return 1;
        }
    }
    if(viewY<y && viewY>y-20)
    {
        switch(tile->nTileType)
        {
        case 2: case 3: case 6: case 7: case 9: case 11: case 12: return 1;
        }
    }
    return 0;
}

// @ref 0x004DD180
// 0x004DD180
static void __stdcall WALL2_AddWall(D2ViewGridStrc* context,D2ViewCellStrc* cell,D2ActiveRoomStrc* room,D2DrlgTileDataStrc* tile)
{
    if(tile->nTileType!=0 && tile->nTileType!=13 && !(tile->dwFlags&4)) cell->dwFlags|=4;
    unsigned int index=context->nNodeCount++;
    if(index>=3000) return;
    unsigned int expiry=GetTickCount()+500;
    D2ViewNodeStrc* node=&context->aNodes[index];
    node->nType=1;
    node->pObject=tile;
    node->pNext=0;
    if(!(tile->dwFlags&4))
    {
        int occludes=WALL2_Occludes(room,tile);
        unsigned int flags=tile->dwPopFlags;
        if(occludes)
        {
            if(!(flags&1))
            {
                unsigned char alpha=tile->nRed;
                tile->nGreen=255;
                tile->nBlue=128;
                if(alpha==255) tile->nPopTick=expiry;
                else tile->nPopTick=expiry+(int(alpha)-255)*500/127;
                tile->dwPopFlags=flags|3;
            }
        }
        else if(flags&1)
        {
            unsigned char alpha=tile->nRed;
            tile->nGreen=128;
            tile->nBlue=255;
            if(alpha==128) tile->nPopTick=expiry;
            else tile->nPopTick=expiry+(128-int(alpha))*500/127;
            tile->dwPopFlags=(flags&~1)|2;
        }
    }
    {
        D2DrlgCoordsStrc coordinates;
        DUNGEON_GetRoomCoordinates(room, &coordinates);
        node->nX=8*(coordinates.nSubtileX+5*tile->nPosX);
        node->nY=8*(coordinates.nSubtileY+5*tile->nPosY);
    }
    D2ViewNodeStrc* last=cell->pWallList;
    if(!last) { cell->pWallList=node; return; }
    D2ViewNodeStrc* previous=0;
    int order=(node->pTileData->dwFlags>>14)&7;
    D2ViewNodeStrc* next=last->pNext;
    if(next) do
    {
        if(order<int((last->pTileData->dwFlags>>14)&7))
        {
            node->pNext=last;
            if(previous) previous->pNext=node;
            else cell->pWallList=node;
            break;
        }
        previous=last;
        last=previous->pNext;
        next=last->pNext;
    } while(next);
    if(!last->pNext) last->pNext=node;
}

// @ref 0x004DD350
static __forceinline void sub_004DD460_InsertSorted(D2ViewNodeStrc** list,D2ViewNodeStrc* node)
{
    D2ViewNodeStrc* last=*list;
    if(!last) { *list=node; return; }
    D2ViewNodeStrc* previous=0;
    int order=(node->pTileData->dwFlags>>14)&7;
    D2ViewNodeStrc* next=last->pNext;
    if(next) do
    {
        if(order<int((last->pTileData->dwFlags>>14)&7))
        {
            node->pNext=last;
            if(previous) previous->pNext=node;
            else *list=node;
            break;
        }
        previous=last;
        last=previous->pNext;
        next=last->pNext;
    } while(next);
    if(!last->pNext) last->pNext=node;
}

// 0x004DD350
static void __stdcall WALL2_AddUpper(D2ViewCellStrc* cell,D2ActiveRoomStrc* room,D2ViewGridStrc* context,D2DrlgTileDataStrc* tile)
{
    if(tile->nTileType!=0 && tile->nTileType!=13 && !(tile->dwFlags&4)) cell->dwFlags|=4;
    unsigned int index=context->nNodeCount++;
    if(index>=3000) return;
    D2ViewNodeStrc* node=&context->aNodes[index];
    node->nType=1;
    node->pObject=tile;
    node->pNext=0;
    {
        D2DrlgCoordsStrc coordinates;
        DUNGEON_GetRoomCoordinates(room, &coordinates);
        node->nX=8*(coordinates.nSubtileX+5*tile->nPosX);
        node->nY=8*(coordinates.nSubtileY+5*tile->nPosY);
    }
    context->dwFlags|=gdwBitMasks[0];
    sub_004DD460_InsertSorted(&cell->pUpperList,node);
}

// @ref 0x004DD460
// 0x004DD460
static void __stdcall WALL2_AddRoof(D2ViewCellStrc* cell,D2ActiveRoomStrc* room,D2ViewGridStrc* context,D2DrlgTileDataStrc* tile)
{
    unsigned int index=context->nNodeCount++;
    if(index>=3000) return;
    D2ViewNodeStrc* node=&context->aNodes[index];
    node->nType=1;
    node->pObject=tile;
    node->pNext=0;
    {
        D2DrlgCoordsStrc coordinates;
        DUNGEON_GetRoomCoordinates(room, &coordinates);
        node->nX=8*(coordinates.nSubtileX+5*tile->nPosX);
        node->nY=8*(coordinates.nSubtileY+5*tile->nPosY);
    }
    context->dwFlags|=gdwBitMasks[1];
    sub_004DD460_InsertSorted(&cell->pRoofList,node);
}

// @ref 0x004DD550
// 0x004DD550
static void __stdcall WALL2_AddFloor(D2ViewCellStrc* cell, D2ActiveRoomStrc* room, D2ViewGridStrc* context, D2DrlgTileDataStrc* tile)
{
    unsigned int index = context->nNodeCount++;
    if (index >= 3000)
    {
        return;
    }
    D2ViewNodeStrc* node = &context->aNodes[index];
    node->nType = 1;
    node->pObject = tile;
    node->pNext = 0;
    {
        D2DrlgCoordsStrc coordinates;
        DUNGEON_GetRoomCoordinates(room, &coordinates);
        node->nX = 8 * (coordinates.nSubtileX + 5 * tile->nPosX);
        node->nY = 8 * (coordinates.nSubtileY + 5 * tile->nPosY);
    }
    context->dwFlags |= gdwBitMasks[3];
    D2ViewNodeStrc* last = cell->pFloorList;
    if (!last)
    {
        cell->pFloorList = node;
        return;
    }
    while (last->pNext)
    {
        last = last->pNext;
    }
    last->pNext = node;
}

// @ref 0x004DD600
// 0x004DD600
static void __stdcall WALL2_AddSpecial(D2ViewCellStrc* cell,D2ViewGridStrc* context,D2UnitStrc* unit)
{
    unsigned int index=context->nNodeCount++;
    if(index>=3000) return;
    D2ViewNodeStrc* node=&context->aNodes[index];
    node->nType=0;
    node->pObject=unit;
    node->pNext=0;
    int x;
    int type=unit->dwUnitType;
    if(type==2 || (type>3 && type<=5)) x=unit->pStaticPath->nXPos;
    else { D2DynamicPathStrc* path=unit->pDynamicPath; x=path ? PATH_GetXPosition(path) : 0; }
    node->nX=8*x;
    int y;
    type=unit->dwUnitType;
    if(type==2 || (type>3 && type<=5)) y=unit->pStaticPath->nYPos;
    else { D2DynamicPathStrc* path=unit->pDynamicPath; y=path ? PATH_GetYPosition(path) : 0; }
    node->nY=8*y;
    context->dwFlags|=gdwBitMasks[3];
    D2ViewNodeStrc* last=cell->pFloorList;
    if(!last) { cell->pFloorList=node; return; }
    while(last)
    {
        if(!last->pNext) break;
        last=last->pNext;
    }
    last->pNext=node;
}

// 0x004DD6E0
static void __stdcall WALL2_AddOverlay(D2ViewCellStrc* cell,D2ViewGridStrc* context,D2UnitStrc* unit)
{
    unsigned int index=context->nNodeCount++;
    if(index>=3000) return;
    D2ViewNodeStrc* node=&context->aNodes[index];
    node->nType=2;
    node->pObject=unit;
    node->pNext=0;
    int x;
    int type=unit->dwUnitType;
    if(type==2 || (type>3 && type<=5)) x=unit->pStaticPath->nXPos;
    else { D2DynamicPathStrc* path=unit->pDynamicPath; x=path ? PATH_GetXPosition(path) : 0; }
    node->nX=8*x;
    int y;
    type=unit->dwUnitType;
    if(type==2 || (type>3 && type<=5)) y=unit->pStaticPath->nYPos;
    else { D2DynamicPathStrc* path=unit->pDynamicPath; y=path ? PATH_GetYPosition(path) : 0; }
    node->nY=8*y;
    context->dwFlags|=gdwBitMasks[3];
    D2ViewNodeStrc* last=cell->pFloorList;
    if(!last) { cell->pFloorList=node; return; }
    while(last->pNext) last=last->pNext;
    last->pNext=node;
}

// 0x004DD7C0
inline int __stdcall WALL2_VisitRoom(D2ActiveRoomStrc* room,D2WallRoomArgStrc* pArg)
{
    D2ViewGridStrc* context=&pArg->pCtx->tGrid;
    Rectangle rectangle;
    DUNGEON_GetRoomClientRect(room, &rectangle);
    if(rectangle.left>pArg->tRect.right) return 1;
    if(rectangle.top>pArg->tRect.bottom+400) return 1;
    if(rectangle.right<pArg->tRect.left-200) return 1;
    if(rectangle.bottom<pArg->tRect.top) return 1;
    unsigned int i;
    unsigned int count;
    D2DrlgTileDataStrc* tiles=DUNGEON_GetWallTilesFromRoom(room,&count);
    for(i=0;i<count;++i)
    {
        D2DrlgTileDataStrc* tile=&tiles[i];
        D2TileLibraryEntryStrc* record=tile->pTile;
        int height=TileGetTotalHeight(record);
        int y,x;
        DUNGEON_ClientTileDrawPositionToGameCoords(tile->nWidth,tile->nHeight,&x,&y);
        --y;
        if(tile->nWidth>pArg->tRect.right) continue;
        if(tile->nWidth+160<pArg->tRect.left) continue;
        int pixelY=tile->nHeight-record->nRoofHeight;
        if(pixelY+height>pArg->tRect.bottom) continue;
        if(pixelY-height<pArg->tRect.top) continue;
        if(!WALL2_Inside(context,y,x)) continue;
        x-=context->nOriginX;
        y-=context->nOriginY;
        D2ViewCellStrc* cell=&context->pCells[x+context->nSize*y];
        cell->dwFlags=0;
        if(!(tile->dwFlags&0x1C000)) WALL2_AddFloor(cell,room,context,tile);
        else
        {
            switch(tile->nTileType)
            {
            case 15: WALL2_AddRoof(cell,room,context,tile); break; // 0x004DD460
            case 16: case 17: case 18: case 19: WALL2_AddUpper(cell,room,context,tile); break; // 0x004DD350
            default: WALL2_AddWall(context,cell,room,tile); break; // 0x004DD180
            }
        }
    }
    tiles=DUNGEON_GetRoofTilesFromRoom(room,&count);
    for(i=0;i<count;++i)
    {
        D2DrlgTileDataStrc* tile=&tiles[i];
        int height=TileGetTotalHeight(tile->pTile);
        int y,x;
        DUNGEON_ClientTileDrawPositionToGameCoords(tile->nWidth,tile->nHeight,&x,&y);
        --y;
        if(tile->nWidth>pArg->tRect.right) continue;
        if(tile->nWidth+160<pArg->tRect.left) continue;
        if(tile->nHeight+height>pArg->tRect.bottom) continue;
        if(tile->nHeight-height<pArg->tRect.top) continue;
        if(!WALL2_Inside(context,y,x)) continue;
        x-=context->nOriginX;
        y-=context->nOriginY;
        D2ViewCellStrc* cell=&context->pCells[x+context->nSize*y];
        WALL2_AddFloor(cell,room,context,tile);
    }
    if(pArg->nValue) return 1;
    for(D2UnitStrc* unit=DUNGEON_GetFirstUnitInRoom(room);unit;unit=unit->ptRoomNext)
    {
        int x=UNITS_GetClientCoordX(unit);
        int y=UNITS_GetClientCoordY(unit);
        DUNGEON_ClientTileDrawPositionToGameCoords(x,y,&x,&y);
        if(!sub_004DCF70_Inside_inl(context,y,x)) continue;
        x-=context->nOriginX;
        y-=context->nOriginY;
        D2_ASSERT(x>=0 && x<context->nSize,768);
        D2_ASSERT(y>=0 && y<context->nSize,769);
        D2ViewCellStrc* cell=&context->pCells[x+context->nSize*y];
        if(CUNIT_IsUnitDead(unit)) WALL2_AddSpecial(cell,context,unit);
        else if(UNIT_GetFlagC4_20(unit)) WALL2_AddSpecial(cell,context,unit);
        else
        {
            WALL2_AddUnit(cell,context,unit);
            if(UNIT_GetFlagC8_7(unit)) WALL2_AddOverlay(cell,context,unit);
        }
    }
    return 1;
}

// 0x004DDDD0
D2ClearPairStrc::D2ClearPairStrc()
{
    nFirst = 0;
    nSecond = 0;
}

// 0x004DDDE0
void __cdecl sub_004DDDE0_Nop()
{
}

// 0x004DDE40
static inline int WALL2_IsPointInRect(D2GridRectStrc* pRect, int nX, int nY)
{
    D2_ASSERT(pRect, 0x76);
    if (nX < pRect->nLeft || nX >= pRect->nRight || nY < pRect->nTop || nY >= pRect->nBottom)
    {
        return 0;
    }
    return 1;
}

// 0x004DDEC0
static inline void WALL2_FillCells(D2GridCellStrc* pCells)
{
    for (int j = 0; j < 8; ++j)
    {
        for (int i = 0; i < 8; ++i)
        {
            pCells->nIntensity = 0xFF;
            pCells->nRed = 0xFF;
            pCells->nBlue = 0xFF;
            pCells->nGreen = 0xFF;
            ++pCells;
        }
    }
}

// 0x004DDEF0
static void __stdcall WALL2_BuildLargeGrid(int nX, int nY, int bFlat, D2GridCellStrc* pCells)
{
    if (bFlat)
    {
        const unsigned char nB0 = ENVIRONMENT_GetIntensityFromAct(gpGlobal_007A0634);
        unsigned char nB1, nB2, nB3;
        ENVIRONMENT_GetLightColorFromAct(gpGlobal_007A0634, &nB1, &nB2, &nB3);
        for (int j = 0; j < 8; ++j)
        {
            for (int i = 0; i < 8; ++i)
            {
                pCells->nRed = nB1;
                pCells->nIntensity = nB0;
                pCells->nBlue = nB3;
                pCells->nGreen = nB2;
                ++pCells;
            }
        }
        return;
    }

    for (int j = 0; j < 8; ++j)
    {
        for (int i = 0; i < 8; ++i)
        {
            SCMD_ReadGridCell(8 * (nX + i - 1), 8 * (nY + j - 1), &pCells->nIntensity, &pCells->nRed, &pCells->nGreen, &pCells->nBlue);
            ++pCells;
        }
    }
}

struct D2TileStrc;

struct D2GridOwnerStrc;

struct D2GridUnitStrc;

struct D2GridLightStrc;

struct D2GridCoordStrc;

union D2SeedStrc;

struct D2DrlgCoordsStrc;

struct D2FloorViewArgStrc;

struct D2FloorTileViewStrc;

#include "D2ClientGridLight.h"



void __stdcall WALL2_FillGridLight(D2GridCellStrc* pCells, int nX, int nY, int nSubX, int nSubY, int nZ, int nMode, int bCorners); // 0x004DE070

void __stdcall WALL2_FillCellLights(D2GridCellStrc* pCells, int nSubX, int nSubY, int nZ, int nMode, int bCorners); // 0x004DE260

int __fastcall SEED_RollInRange(int nSeed, int nZero, int nMax); // 0x00472280

static void __stdcall WALL2_BuildSmallFlatGrid(D2GridCoordStrc tX, int nY, int bCorners, D2GridCellStrc* pCells, int nMode); // 0x004DDFD0

static void __stdcall WALL2_BuildSmallGrid(int nSubX, int nSubY, int nZ, int bCorners, D2GridCellStrc* pCells, int nMode); // 0x004DE190

struct D2FloorViewArgStrc
{
    char unk0x00[0x24];
    int nX;
    int nY;
};

struct D2FloorTileViewStrc
{
    int nMode;
    int bPerspective;
    int bTickFlag;
    int bMudFlag;
    int nPhase;
    unsigned int dwTickA;
    unsigned int dwTickB;
    D2SeedStrc* pSeed;
    int nBorder;
    D2FloorViewArgStrc* pArg;
    int bEdges;
    int nMinX;
    int nMaxX;
    int nMinY;
    int nMaxY;
    int nOffsetX;
    int nOffsetY;
    void __thiscall sub_004DE410_DrawFloorTile(D2TileStrc* pTile, int nArg, int nScreenX, int nScreenY, int nX, int nY); // 0x004DE410
    void __thiscall DrawTileAt(int nX, int nY); // 0x004DE630
    void __thiscall DrawTileTriple(int nX, int nY, int nStepX, int nStepY); // 0x004DE6C0
    void __thiscall UpdateView(void* pArgument); // 0x004DE730
};




float __cdecl GFX_GetWeatherPhaseLevel(); // 0x00473C80

D2DrlgTileDataStrc* __stdcall DUNGEON_GetFloorTilesFromRoom(D2ActiveRoomStrc* pRoom, int* pFloorCount); // 0x00619660

void __stdcall DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc* ptRoom, D2ActiveRoomStrc*** pppRoomList, int* pNumRooms); // 0x00619790

// 0x004DDFD0
static void __stdcall WALL2_BuildSmallFlatGrid(D2GridCoordStrc tX, int nY, int bCorners, D2GridCellStrc* pCells, int nMode)
{
    switch (nMode)
    {
    case 1:
        tX.n -= gnScreenWidth / 4;
        break;
    case 2:
        tX.n += gnScreenWidth / 4;
        break;
    }

    for (int j = 0; j < 6; ++j)
    {
        for (int i = 0; i < 6; ++i)
        {
            if (!bCorners || (i == 0 && j == 0) || (i == 5 && j == 0) || (i == 5 && j == 5) || (i == 0 && j == 5))
            {
                pCells->nIntensity = 0xFF;
                pCells->nX = 16 * (i - j) + tX.n;
                pCells->nY = nY + 8 * (i + j);
                pCells->nRed = 0xFF;
                pCells->nBlue = 0xFF;
                pCells->nGreen = 0xFF;
            }
            ++pCells;
        }
    }
}

// 0x004DE070
void __stdcall WALL2_FillGridLight(D2GridCellStrc* pCells, int nX, int nY, int nSubX, int nSubY, int bFlat, int nMode, int bCorners)
{
    const unsigned char nB0 = ENVIRONMENT_GetIntensityFromAct(gpGlobal_007A0634);
    D2GridCellStrc* pCell = pCells;
    switch (nMode)
    {
    case 1:
        nX += -(gnScreenWidth / 4);
        break;
    case 2:
        nX += gnScreenWidth / 4;
        break;
    }

    unsigned char nB1, nB2, nB3;
    ENVIRONMENT_GetLightColorFromAct(gpGlobal_007A0634, &nB1, &nB2, &nB3);

    for (int j = 0; j < 6; ++j)
    {
        for (int i = 0; i < 6; ++i, ++pCell)
        {
            if (!bCorners || (i == 0 && j == 0) || (i == 5 && j == 0) || (i == 5 && j == 5) || (i == 0 && j == 5))
            {
                pCell->nX = ((i - j) << 4) + nX;
                pCell->nY = nY + ((i + j) << 3);
                if (bFlat)
                {
                    pCell->nIntensity = nB0;
                    pCell->nRed = nB1;
                    pCell->nBlue = nB3;
                    pCell->nGreen = nB2;
                }
                else
                    SCMD_ReadGridCell((nSubX + i) << 3, 8 * (nSubY + j), &pCell->nIntensity, &pCell->nRed, &pCell->nGreen, &pCell->nBlue);
            }
        }
    }
}


// 0x004DE190
static void __stdcall WALL2_BuildSmallGrid(int nSubX, int nSubY, int nZ, int bCorners, D2GridCellStrc* pCells, int nMode)
{
    int nShift = 0;
    switch (nMode)
    {
    case 1:
        nShift = -(gnScreenWidth / 4);
        break;
    case 2:
        nShift = gnScreenWidth / 4;
        break;
    }

    for (int j = 0; j < 6; ++j)
    {
        const int nY = nSubY + j;
        for (int i = 0; i < 6; ++i, ++pCells)
        {
            if (!bCorners || (i == 0 && j == 0) || (i == 5 && j == 0) || (i == 5 && j == 5) || (i == 0 && j == 5))
            {
                SCALE_AdjustPerspectivePosition((nSubX + i) << 16, nY << 16, nZ, &pCells->nX, &pCells->nY);
                pCells->nX += nShift;
                pCells->nIntensity = 0xFF;
                pCells->nRed = 0xFF;
                pCells->nBlue = 0xFF;
                pCells->nGreen = 0xFF;
            }
        }
    }
}


static inline int CLIENTS_GetUnitX_FloorView(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nXPos;
    }
    return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
}

static inline int CLIENTS_GetUnitY_FloorView(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos;
    }
    return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
}

// 0x004DE260
void __stdcall WALL2_FillCellLights(D2GridCellStrc* pCells, int nSubX, int nSubY, int nZ, int nMode, int bCorners)
{
    const unsigned char nB0 = ENVIRONMENT_GetIntensityFromAct(gpGlobal_007A0634);
    D2GridCellStrc* pCell = pCells;

    int nOffset = 0;
    switch (nMode)
    {
    case 1:
        nOffset = -(gnScreenWidth / 4);
        break;

    case 2:
        nOffset = gnScreenWidth / 4;
        break;
    }

    unsigned char nB1, nB2, nB3;
    ENVIRONMENT_GetLightColorFromAct(gpGlobal_007A0634, &nB1, &nB2, &nB3);

    int i;
    int j;

    if (nZ)
    {
        for (j = 0; j < 6; ++j)
        {
            const int nY = j + nSubY;
            for (i = 0; i < 6; ++i)
            {
                if (!bCorners || (i == 0 && j == 0) || (i == 5 && j == 0) || (i == 5 && j == 5) || (i == 0 && j == 5))
                {
                    SCALE_AdjustPerspectivePosition((i + nSubX) << 16, nY << 16, nZ, &pCell->nX, &pCell->nY);
                    pCell->nX += nOffset;
                    pCell->nIntensity = nB0;
                    pCell->nRed = nB1;
                    pCell->nBlue = nB3;
                    pCell->nGreen = nB2;
                }

                ++pCell;
            }
        }
    }
    else
    {
        for (j = 0; j < 6; ++j)
        {
            const int nY = j + nSubY;
            for (i = 0; i < 6; ++i)
            {
                if (!bCorners || (i == 0 && j == 0) || (i == 5 && j == 0) || (i == 5 && j == 5) || (i == 0 && j == 5))
                {
                    const int nX = i + nSubX;
                    SCALE_AdjustPerspectivePosition(nX << 16, nY << 16, 0, &pCell->nX, &pCell->nY);
                    pCell->nX += nOffset;
                    SCMD_ReadGridCell(nX << 3, nY << 3, &pCell->nIntensity, &pCell->nRed, &pCell->nGreen, &pCell->nBlue);
                }

                ++pCell;
            }
        }
    }
}

// 0x004DE410
void __thiscall D2GridLightStrc::ApplyUnitLight(D2GridUnitStrc* pUnit, int nArg, int nX, int nY, int nSubX, int nSubY)
{
    if (pUnit->dwFlags & 0x408)
    {
        return;
    }

    D2GridRectStrc* pRect = &pOwner->tRect;
    if (!WALL2_IsPointInRect(pRect, nX, nY))
    {
        return;
    }

    D2GridInfoStrc* pInfo = pUnit->pInfo;
    if (pInfo->nBusy)
    {
        return;
    }

    D2GridCellStrc tLarge[8 * 8];
    D2GridCellStrc tSmall[6 * 6];
    if (DLIGHTMAP_GetRenderMode() < 4)
    {
        if (pInfo->wFlags & 0x100)
        {
            WALL2_FillCells(tLarge);
        }
        else
        {
            WALL2_BuildLargeGrid(nSubX, nSubY, 0, tLarge);
        }
        D2GFX_FloorTileDraw(pUnit->pInfo, tLarge, nX, nY, nSubX, nSubY, 0xFF, nMode, nArg);
    }
    else
    {
        if (bSmall)
        {
            if (pInfo->wFlags & 0x100)
            {
                WALL2_BuildSmallGrid(nSubX, nSubY, 0, bCorners, tSmall, nMode);
            }
            else
            {
                WALL2_FillCellLights(tSmall, nSubX, nSubY, 0, nMode, bCorners);
            }
        }
        else
        {
            if (pInfo->wFlags & 0x100)
            {
                D2GridCoordStrc tX;
                tX.n = nX;
                WALL2_BuildSmallFlatGrid(tX, nY, bCorners, tSmall, nMode);
            }
            else
            {
                WALL2_FillGridLight(tSmall, nX, nY, nSubX, nSubY, 0, nMode, bCorners);
            }
        }
        D2GFX_FloorTileDraw(pUnit->pInfo, tSmall, nX, nY, nSubX, nSubY, 0xFF, nMode, nArg);
    }

    if (pInfo->wFlags & 2)
    {
        const int nRoll = SEED_RollInRange(f_1C, 0, 1000);
        const int nFixX = nSubX << 16;
        const int nFixY = nSubY << 16;
        if (bEffectA && nRoll < nLimitA)
        {
            GFX_CreateSplash(nX, nY, nFixX, nFixY);
        }
        if (bEffectB && nRoll < 100)
        {
            GFX_CreateBubble(nX, nY, nFixX, nFixY);
        }
    }

    ExtendBounds(pUnit, nSubX, nSubY);
}

D2TileStrc* __stdcall DUNGEON_GetTileDataFromAct(void* pAct); // 0x00619720

// 0x004DE630
void __thiscall D2FloorTileViewStrc::DrawTileAt(int nX, int nY)
{
    int nScreenX = nX;
    int nScreenY = nY + 5;
    DUNGEON_GameSubtileToClientCoords(&nScreenX, &nScreenY);
    nScreenY += 0x28;
    D2_ASSERT(gpGlobal_007A0634, 0xDF);
    nScreenX += nOffsetX;
    nScreenY += nOffsetY;
    D2TileStrc* pTile = DUNGEON_GetTileDataFromAct(gpGlobal_007A0634);
    if (pTile)
    {
        sub_004DE410_DrawFloorTile(pTile, 1, nScreenX, nScreenY, nX, nY);
    }
}

// 0x004DE6C0
void __thiscall D2FloorTileViewStrc::DrawTileTriple(int nX, int nY, int nStepX, int nStepY)
{
    const int nBaseX = nX / 5 * 5;
    const int nBaseY = nY / 5 * 5;
    DrawTileAt(nBaseX, nBaseY);
    DrawTileAt(nBaseX + nStepX, nBaseY + nStepY);
    DrawTileAt(nBaseX + 2 * nStepX, nBaseY + 2 * nStepY);
}

// 0x004DE730
void __thiscall D2FloorTileViewStrc::UpdateView(void* pArgument)
{
    D2ActiveRoomStrc** ppRooms;
    int nRooms;
    int nTiles;

    nMode = D2GFX_CheckLowQuality();
    bPerspective = D2GFX_CheckPerspective();
    const unsigned int dwTick = GAME_GetTickCounter2();
    bTickFlag = 0;
    bMudFlag = 0;
    nPhase = (int)(GFX_GetWeatherPhaseLevel() * 1000.0);
    const int nBorderType = UI_GetPanelSlideMode();
    nBorder = nBorderType;
    pArg = (D2FloorViewArgStrc*)pArgument;

    D2ActiveRoomStrc* pRoom = CUNIT_GetPlayerRoom();
    bEdges = pRoom && DATATBLS_GetLevelsTxtRecord(DUNGEON_GetLevelIdFromRoom(pRoom))->nDrawEdges && !nBorderType && D2GFX_GetResolutionMode() == 2;

    nMinX = 0x7FFFFFFF;
    nMaxX = 0x80000000;
    nMinY = 0x7FFFFFFF;
    nMaxY = 0x80000000;
    nOffsetX = 0x50 - pArg->nX;
    nOffsetY = -0x50 - pArg->nY;

    if (dwTick > dwTickA + 3)
    {
        dwTickA = dwTick;
        if (nPhase)
            bTickFlag = 1;
    }

    if (GFX_IsMudLevel() && dwTick > dwTickB + 0x19)
    {
        dwTickB = dwTick;
        bMudFlag = 1;
    }

    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    D2_ASSERT(pPlayer, 0x11E);
    pSeed = &pPlayer->pSeed;

    pRoom = CUNIT_GetPlayerRoom();
    if (!pRoom)
        return;

    DUNGEON_GetAdjacentRoomsListFromRoom(pRoom, &ppRooms, &nRooms);
    D2LevelsTxt* pLevelsTxt = DATATBLS_GetLevelsTxtRecord(DUNGEON_GetLevelIdFromRoom(pRoom));
    D2_ASSERT(pLevelsTxt, 0x130);
    const int bNoFilter = pLevelsTxt->dwFloorFilter == 0;

    const int& nViewX = nOffsetX;
    for (int i = 0; i < nRooms; ++i)
    {
        D2DrlgCoordsStrc tCoords;
        DUNGEON_GetRoomCoordinates(ppRooms[i], &tCoords);
        for (unsigned int nLayer = 1; nLayer < 3; ++nLayer)
        {
            const int bArg = !bNoFilter && nLayer == 1;
            D2DrlgTileDataStrc* pTile = DUNGEON_GetFloorTilesFromRoom(ppRooms[i], &nTiles);
            while (nTiles)
            {
                if (((pTile->dwFlags >> 0xE) & 7) == nLayer)
                {
                    sub_004DE410_DrawFloorTile((D2TileStrc*)pTile, bArg, nViewX + pTile->nWidth,
                        pTile->nHeight + nOffsetY, tCoords.nSubtileX + 5 * pTile->nPosX, tCoords.nSubtileY + 5 * pTile->nPosY);
                }
                --nTiles;
                ++pTile;
            }
        }
    }

    if (!bEdges)
        return;

    const int nRangeA = bPerspective ? 0x21 : 0x1E;
    const int nRangeB = bPerspective ? 0x17 : 0x19;
    D2UnitStrc* pUnit = CUNIT_GetPlayerUnit2();
    if (!pUnit)
        return;

    const int nX = CLIENTS_GetUnitX_FloorView(pUnit);
    const int nY = CLIENTS_GetUnitY_FloorView(pUnit);
    if (nX - nMinX < nRangeA)
        DrawTileTriple(nMinX - 5, nY, 0, -5);
    if (nMaxX - nX < nRangeB)
        DrawTileTriple(nMaxX + 5, nY, 0, 5);
    if (nY - nMinY < nRangeA)
        DrawTileTriple(nX, nMinY - 5, -5, 0);
    if (nMaxY - nY < nRangeB)
        DrawTileTriple(nX, nMaxY + 5, 5, 0);
}

static D2FloorTileViewStrc gObj_007C8A28; // 0x007C8A28

unsigned char gnRoomColorBlue; // 0x007C8A6C

unsigned char gnRoomColorGreen; // 0x007C8A6D

unsigned char gnRoomColorIntensity; // 0x007C8A6E

unsigned char gnRoomColorRed; // 0x007C8A6F

void __stdcall D2GFX_FloorTileDraw(D2TileLibraryEntryStrc* pInfo, D2GridCellStrc* pCells, int nX, int nY, int nSubX, int nSubY, int nAlpha, int nMode, int nArg); // 0x004F68E0

// 0x004DEA70
void __fastcall DFLOOR_UpdateFloorView(D2ViewStrc* pView)
{
    const unsigned int nTick = GetTickCount();
    const int nDetail = DLIGHTMAP_GetRenderMode();
    const int bPerspective = D2GFX_CheckPerspective();
    const int nCorners = D2GFX_CheckLowQuality();
    const int nOffX = 0x50 - pView->nPosX;
    const int nOffY = -0x50 - pView->nPosY;
    const unsigned int nCount = pView->tGrid.nSize * pView->tGrid.nSize;
    const int nMode = UI_GetPanelSlideMode();
    D2GridCellStrc tLarge[8 * 8];
    D2GridCellStrc tSmall[6 * 6];

    for (unsigned int nLayer = 1; nLayer <= 4; ++nLayer)
    {
        const unsigned int nMask = nLayer << 14;
        D2ViewCellStrc* pCell = pView->tGrid.pCells;
        unsigned int nLeft = nCount;
        while (nLeft--)
        {
            for (D2ViewNodeStrc* pNode = pCell->pRoofList; pNode; pNode = pNode->pNext)
            {
                D2DrlgTileDataStrc* pObj = pNode->pTileData;
                const unsigned int dwFlags = pObj->dwFlags;
                if ((dwFlags & nMask) != nMask)
                {
                    continue;
                }

                const unsigned int dwLightFlags = pObj->dwPopFlags;
                if (dwLightFlags & 2)
                {
                    if (!(nDetail < 4))
                    {
                        if (nTick >= pObj->nPopTick)
                        {
                            const unsigned char nAlphaTo = pObj->nBlue;
                            pObj->nRed = nAlphaTo;
                            pObj->dwPopFlags = dwLightFlags & ~2u;
                        }
                        else
                        {
                            pObj->nRed = pObj->nGreen + (pObj->nBlue - pObj->nGreen) * (int)(nTick - pObj->nPopTick + 500) / 500;
                        }
                    }
                    else
                    {
                        const unsigned char nAlphaTo = pObj->nBlue;
                        pObj->dwPopFlags = dwLightFlags & ~2u;
                        pObj->nRed = nAlphaTo;
                    }

                    if (pObj->nRed == 0)
                    {
                        pObj->dwFlags = dwFlags | 0x400;
                    }
                    else
                    {
                        pObj->dwFlags = dwFlags & ~0x400u;
                    }
                }

                if (pObj->dwFlags & 0x408)
                {
                    continue;
                }

                D2TileLibraryEntryStrc* pInfo = pObj->pTile;
                const int nX = pObj->nWidth + nOffX;
                const int nY = pObj->nHeight - pInfo->nRoofHeight + nOffY;
                tagRECT* ptRect = &pView->tClipRect;
                D2_ASSERT(ptRect, 0x76);
                if (nX < ptRect->left || nX >= ptRect->right || nY < ptRect->top || nY >= ptRect->bottom)
                {
                    continue;
                }

                const int nSubX = pNode->nX >> 3;
                const int nSubY = pNode->nY >> 3;
                if (DLIGHTMAP_GetRenderMode() < 4)
                {
                    WALL2_BuildLargeGrid(nSubX, nSubY, pInfo->nRoofHeight, tLarge);
                    D2GFX_FloorTileDraw(pObj->pTile, tLarge, nX, nY, nSubX, nSubY, pObj->nRed, nMode, 0);
                }
                else
                {
                    if (bPerspective)
                    {
                        WALL2_FillCellLights(tSmall, nSubX, nSubY, pInfo->nRoofHeight, nMode, nCorners);
                    }
                    else
                    {
                        WALL2_FillGridLight(tSmall, nX, nY, nSubX, nSubY, pInfo->nRoofHeight, nMode, nCorners);
                    }
                    D2GFX_FloorTileDraw(pObj->pTile, tSmall, nX, nY, nSubX, nSubY, pObj->nRed, nMode, 0);
                }
                pObj->dwFlags |= 0x20000;
            }
            ++pCell;
        }
    }
}

// 0x004DED10
void __fastcall WALL2_UpdateView(void* pArg)
{
    gObj_007C8A28.UpdateView(pArg);
}

// 0x004DED20
void __cdecl WALL2_UpdateRoomColor()
{
    ENVIRONMENT_GetLightColorFromAct(gpGlobal_007A0634, &gnRoomColorRed, &gnRoomColorGreen, &gnRoomColorBlue);
    gnRoomColorIntensity = ENVIRONMENT_GetIntensityFromAct(gpGlobal_007A0634);

    D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
    if (!pPlayer)
    {
        return;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
    {
        return;
    }

    unsigned char nIntensity;
    unsigned char nRed;
    unsigned char nGreen;
    unsigned char nBlue;
    DUNGEON_GetRGB_IntensityFromRoom(pRoom, &nIntensity, &nRed, &nGreen, &nBlue);
    if (nRed || nGreen || nBlue)
    {
        gnRoomColorIntensity = nIntensity;
        gnRoomColorRed = nRed;
        gnRoomColorGreen = nGreen;
        gnRoomColorBlue = nBlue;
    }
}

#pragma pack(push, 1)
struct d2data_0072A96C_t
{
    const void* p0;
    const void* p1;
    const void* p2;
    const void* p3;
    const void* p4;
    const void* p5;
    const void* p6;
    const void* p7;
    const void* p8;
    const void* p9;
    const void* p10;
    const void* p11;
    const void* p12;
    const void* p13;
    const void* p14;
};
#pragma pack(pop)

extern "C" struct d2data_0072A96C_t gData_0072A96C; // 0x0072A96C

extern s32 gVar_0072A968_Mode = 1; // 0x0072A968

extern "C" struct d2data_0072A96C_t gData_0072A96C = {
    (const void*)"English",
    (const void*)"Spanish",
    (const void*)"German",
    (const void*)"French",
    (const void*)"Portuguese",
    (const void*)"Italian",
    (const void*)"Japanese",
    (const void*)"Korean",
    (const void*)"Simplified Chinese",
    (const void*)"Traditional Chinese",
    (const void*)"Polish",
    (const void*)"Russian",
    (const void*)"English with Korean Chat",
    (const void*)"Unknown",
    (const void*)"14"
}; // 0x0072A96C
