#include "D2Common.h"
#include "D2CommonInternal.h"
#include "D2Structs.h"
#include "D2Path.h"
#include "D2Drlg.h"
#include "D2ItemsWorld.h"
#include "D2Txt.h"
#include "FogApi.h"
#include "D2ClientApi.h"
#include "D2LanguageNames.h"
#include "FogApi2.h"

#define UF_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

struct D2PoolSystemStrc;
struct D2UnitFindArgStrc;

struct D2FieldStrc;

struct D2UnitFindDataStrc;

struct D2StaticPathStrc;

struct D2MissilesTxt;

struct D2UnitStrc;

struct D2ActiveRoomStrc;

struct D2DrlgCoordsStrc;

struct UnitFindArgStrc;

typedef int(__fastcall* UNITFINDTEST)(D2UnitStrc* pUnit, D2UnitFindArgStrc* pUnitFindArg);



extern "C" __declspec(dllimport) int __stdcall IsBadCodePtr(void* pfn); // 0x006CC34C

void* __fastcall FOG_AllocPool(D2PoolSystemStrc* pMemPool, int nSize, const char* szFile, int nLine, int n0); // 0x0040B430


extern "C" const char gszEmptyAssertText; // 0x006CC837



extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize); // 0x00681EF0

int __fastcall FOG_FreePool(D2PoolSystemStrc* pMemPool, void* pFree, const char* szFile, int nLine, int n0); // 0x0040B480

typedef int (__fastcall* UnitFilter)(D2UnitStrc*,D2UnitFindArgStrc*);

struct D2UnitFindArgStrc
{
    unsigned int nFlags; // 0x00
    int unk0x04; // 0x04
    D2UnitStrc* pUnit; // 0x08
    int nX; // 0x0C
    int nY; // 0x10
    int nSize; // 0x14
    int nMaxArrayEntries; // 0x18
    int nIndex; // 0x1C
    D2FieldStrc* pField; // 0x20
    UnitFilter pfnUnitTest; // 0x24
};

extern const unsigned int gdwBitMasks[]; // 0x006CE268



int __fastcall sub_00451F30_TestUnitFlag(D2UnitStrc*,int); // 0x00451F30



struct UnitFindArgStrc
{
    unsigned char unk0x00[0x20];
    int nX;
    int nY;
    int nRange;
};

inline int UnitGetType(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : UNIT_INVALID; }

inline int UnitGetClassId(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwClassId : -1; }

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

int __stdcall DRLG_GetDistanceToXY(D2UnitStrc* pUnit, int nX, int nY);

static int UNITFINDS_IsAreaNearRoomEdge(D2ActiveRoomStrc* pRoom, int nX, int nY, int nSize);
D2UnitStrc* __stdcall UNITFINDS_GetNearestTestedUnit(D2UnitStrc* pUnit, int nX, int nY, int nSize, int (__fastcall* pfnUnitTest)(D2UnitStrc*, D2UnitStrc*));

static void UNITFINDS_GrowUnitsArray(D2UnitFindDataStrc* pUnitFindData);

int __stdcall UNITFINDS_TestUnit(D2UnitStrc* pUnit, D2UnitFindArgStrc* pUnitFindArg);                       // 0x0065AA40

typedef int (__fastcall* UNITFINDS_UnitTestFn)(D2UnitStrc* pUnit, D2UnitFindArgStrc* pUnitFindArg);

// 0x0065A590
int __stdcall UNITFINDS_AreUnitsInNeighboredRooms(D2UnitStrc* pDestUnit, D2UnitStrc* pSrcUnit)
{
    UF_ASSERT(pDestUnit, 24);
    UF_ASSERT(pSrcUnit, 25);

    D2ActiveRoomStrc* pSrcRoom = UNITS_GetRoom(pSrcUnit);
    if (pSrcRoom)
    {
        D2ActiveRoomStrc* pDestRoom = UNITS_GetRoom(pDestUnit);
        if (pDestRoom)
        {
            D2ActiveRoomStrc** ppRoomList;
            int nNumRooms;
            DUNGEON_GetAdjacentRoomsListFromRoom(pSrcRoom, &ppRoomList, &nNumRooms);

            for (int i = 0; i < nNumRooms; ++i)
            {
                if (ppRoomList[i] == pDestRoom)
                {
                    return 1;
                }
            }
        }
    }

    return 0;
}

static inline int UNITS_GetUnitTypeOrInvalid_Inline(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 6;
    }
    return pUnit->dwUnitType;
}

static inline int UNITS_GetClassIdOrInvalid_Inline(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return -1;
    }
    return pUnit->dwClassId;
}

// 0x0065A620
D2UnitStrc* __stdcall UNITFINDS_FindUnitInNeighboredRooms(D2ActiveRoomStrc* hRoom, int nUnitType, int nClassId)
{
    D2_ASSERT(hRoom, 0x31);
    D2ActiveRoomStrc** ppRoomList;
    int nNumRooms;
    DUNGEON_GetAdjacentRoomsListFromRoom(hRoom, &ppRoomList, &nNumRooms);
    for (int i = 0; i < nNumRooms; ++i)
    {
        D2UnitStrc* pUnit = ppRoomList[i]->pUnitFirst;
        while (pUnit)
        {
            if (UNITS_GetUnitTypeOrInvalid_Inline(pUnit) == nUnitType && UNITS_GetClassIdOrInvalid_Inline(pUnit) == nClassId)
            {
                return pUnit;
            }
            pUnit = pUnit->ptRoomNext;
        }
    }
    return 0;
}

// 0x0065A6B0
static int UNITFINDS_IsAreaNearRoomEdge(D2ActiveRoomStrc* pRoom, int nX, int nY, int nSize)
{
    D2DrlgCoordsStrc pCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &pCoords);

    if (nX - nSize <= pCoords.nSubtileX || nY - nSize <= pCoords.nSubtileY
        || nSize + nX >= pCoords.nSubtileX + pCoords.nSubtileWidth || nSize + nY >= pCoords.nSubtileY + pCoords.nSubtileHeight)
    {
        return 1;
    }

    return 0;
}

// 0x0065A710
static int __stdcall UNITFINDS_IsInRoomRange(D2ActiveRoomStrc* pRoom, int nX, int nY, int nRange)
{
    D2DrlgCoordsStrc tCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &tCoords);

    if (nX + nRange >= tCoords.nSubtileX)
    {
        if (nY + nRange >= tCoords.nSubtileY || nY - nRange <= tCoords.nSubtileY + tCoords.nSubtileHeight)
            return 1;
    }
    else if (nX - nRange <= tCoords.nSubtileX + tCoords.nSubtileWidth)
    {
        if (nY + nRange >= tCoords.nSubtileY || nY - nRange <= tCoords.nSubtileY + tCoords.nSubtileHeight)
            return 1;
    }
    return 0;
}

// 0x0065A790
int __stdcall UNITFINDS_GetTestedUnitsFromRoom(D2ActiveRoomStrc* pRoom, D2UnitStrc** ppUnits, UNITFINDTEST pfnUnitTest, D2UnitFindArgStrc* pUnitFindArg)
{
    int nUnitIndex = 0;
    D2UnitStrc* pUnit = pRoom->pUnitFirst;

    D2_ASSERT(!IsBadCodePtr((int (__stdcall*)())pfnUnitTest), 114);

    for (; pUnit; pUnit = pUnit->ptRoomNext)
    {
        if (pfnUnitTest(pUnit, pUnitFindArg))
        {
            ppUnits[nUnitIndex] = pUnit;
            ++nUnitIndex;

            D2_ASSERT(nUnitIndex < 15, 120);
        }
    }

    return nUnitIndex;
}
// 0x0065A800
D2UnitStrc* __stdcall UNITFINDS_GetNearestTestedUnit(D2UnitStrc* pUnit, int nX, int nY, int nSize, int (__fastcall* pfnUnitTest)(D2UnitStrc*, D2UnitStrc*))
{
    D2ActiveRoomStrc** ppRoomList;
    int nNumRooms;

    D2ActiveRoomStrc* hRoom = UNITS_GetRoom(pUnit);
    D2_ASSERT(hRoom, 144);

    DUNGEON_GetAdjacentRoomsListFromRoom(hRoom, &ppRoomList, &nNumRooms);

    D2UnitStrc* pResult = 0;
    int nSmallestDistance = 65535;
    if (!nSize)
    {
        nSize = 65536;
    }

    D2_ASSERT(!IsBadCodePtr((void*)pfnUnitTest), 159);

    for (int i = 0; i < nNumRooms; ++i)
    {
        if (UNITFINDS_IsInRoomRange(ppRoomList[i], nX, nY, nSize))
        {
            for (D2UnitStrc* j = ppRoomList[i]->pUnitFirst; j; j = j->ptRoomNext)
            {
                const int nDistance = DRLG_GetDistanceToXY(j, nX, nY);
                if (nDistance < nSize && nDistance < nSmallestDistance && pfnUnitTest(j, pUnit))
                {
                    pResult = j;
                    nSmallestDistance = nDistance;
                }
            }
        }
    }

    return pResult;
}

// 0x0065A900
static void UNITFINDS_GrowUnitsArray(D2UnitFindDataStrc* pUnitFindData)
{
    D2_ASSERT(pUnitFindData, 192);

    const int nMax = pUnitFindData->nMaxArrayEntries + 15;
    D2UnitStrc** pArray = (D2UnitStrc**)FOG_ReallocPool(pUnitFindData->pMemPool, pUnitFindData->pUnitsArray, sizeof(D2UnitStrc*) * nMax, ".\\UNITS\\UnitFinds.cpp", 197, 0);
    pUnitFindData->nMaxArrayEntries = nMax;
    pUnitFindData->pUnitsArray = pArray;
}

// 0x0065A950
void __stdcall UNITFINDS_InitializeUnitFindData(D2PoolSystemStrc* pMemPool, D2UnitFindDataStrc* pUnitFindData, D2ActiveRoomStrc* pRoom, int nX, int nY, int nSize, UNITFINDTEST pfnUnitTest, D2UnitFindArgStrc* pUnitFindArg)
{
    D2_ASSERT(pUnitFindData, 226);

    pUnitFindData->pUnitsArray = (D2UnitStrc**)FOG_AllocPool(pMemPool, sizeof(D2UnitStrc*) * 15, ".\\UNITS\\UnitFinds.cpp", 228, 0);
    D2_ASSERT(pUnitFindData->pUnitsArray, 229);
    memset(pUnitFindData->pUnitsArray, 0, sizeof(D2UnitStrc*) * 15);

    pUnitFindData->pRoom = pRoom;
    pUnitFindData->nX = nX;
    pUnitFindData->nY = nY;
    pUnitFindData->pMemPool = pMemPool;
    pUnitFindData->nMaxArrayEntries = 15;
    pUnitFindData->nIndex = 0;
    pUnitFindData->nFlags = 0;
    pUnitFindData->nSize = nSize;
    pUnitFindData->pfnUnitTest = pfnUnitTest;
    pUnitFindData->pUnitFindArg = pUnitFindArg;
}

// 0x0065AA00
void __stdcall UNITFINDS_FreeUnitFindData(D2UnitFindDataStrc* pUnitFindData)
{
    if (pUnitFindData && pUnitFindData->pUnitsArray)
    {
        FOG_FreePool(pUnitFindData->pMemPool, pUnitFindData->pUnitsArray, ".\\UNITS\\UnitFinds.cpp", 255, 0);
        pUnitFindData->pUnitsArray = 0;
    }
}

static inline int GetX(D2UnitStrc* unit) {
 switch(unit->dwUnitType) {case UNIT_OBJECT:case UNIT_ITEM:case UNIT_TILE:return unit->pStaticPath->nXPos;default:return unit->pDynamicPath ? PATH_GetXPosition(unit->pDynamicPath):0;}
}

static inline int GetY(D2UnitStrc* unit) {
 switch(unit->dwUnitType) {case UNIT_OBJECT:case UNIT_ITEM:case UNIT_TILE:return unit->pStaticPath->nYPos;default:return unit->pDynamicPath ? PATH_GetYPosition(unit->pDynamicPath):0;}
}

// 0x0065AA40
int __stdcall UNITFINDS_TestUnit(D2UnitStrc* unit,D2UnitFindArgStrc* args)
{
 if(!args) return 0;
 if((args->nFlags&64) && args->nIndex>=args->nMaxArrayEntries) return 0;
 int x=GetX(unit);int y=GetY(unit);
 int dx=x-args->nX;int dy=y-args->nY;
 if(dx*dx+dy*dy>args->nSize*args->nSize) return 0;
 switch(unit->dwUnitType) {
  case UNIT_PLAYER: {
   if(!(args->nFlags&1))return 0;
   int mode=unit->dwAnimMode;
   if(args->nFlags&4096) {if(mode!=17)return 0;} else if(mode==17 || mode==0)return 0;
   if(unit==args->pUnit)return 0;
   } break;
  case UNIT_MONSTER: {
   if(!(args->nFlags&2))return 0;
   int mode=unit->dwAnimMode;
   if(args->nFlags&4096) {if(mode!=12)return 0;} else if(mode==12 || mode==0)return 0;
   if((args->nFlags&4) && !MONSTERS_IsUndead(unit))return 0;
   } break;
  case UNIT_OBJECT:if(!(args->nFlags&16))return 0;break;
  case UNIT_MISSILE: {
   if(!(args->nFlags&8))return 0;
   D2MissilesTxt* record=VIEW_GetMissilesTxtRecord(unit->dwClassId);
   if(!record || (record->nMissileFlags[0]&gdwBitMasks[1]))return 0;
   break;
  }
  case UNIT_ITEM:if(!(args->nFlags&32))return 0;break;
  default:return 0;
 }
 unsigned int flags=args->nFlags;
 if((flags&128) && !sub_00451F30_TestUnitFlag(unit,4))return 0;
 if((flags&1024) && !sub_00451F30_TestUnitFlag(unit,8))return 0;
 if((flags&256) && DUNGEON_IsRoomInTown(UNITS_GetRoom(unit)))return 0;
 if(args->nFlags&512) {
  D2ActiveRoomStrc* room=UNITS_GetRoom(unit);
  if(room) {
   while(DATATBLS_StepFieldPath(args->pField,&x,&y)) {
    if(COLLISION_CheckMask(room,x,y,4)==4)return 0;
   }
  }
 }
 if((args->nFlags&2048) && args->pfnUnitTest(unit,args))return 0;
 ++args->nIndex;
 return 1;
}


// 0x0065AC70
int __stdcall UNITFINDS_FindAllMatchingUnitsInNeighboredRooms(D2UnitFindDataStrc* pUnitFindData)
{
    D2_ASSERT(pUnitFindData, 266);

    if (!pUnitFindData->pRoom)
    {
        pUnitFindData->nIndex = 0;
        return 0;
    }

    D2ActiveRoomStrc** ppRoomList;
    unsigned int nNumRooms;
    if (!UNITFINDS_IsAreaNearRoomEdge(pUnitFindData->pRoom, pUnitFindData->nX, pUnitFindData->nY, pUnitFindData->nSize))
    {
        ppRoomList = &pUnitFindData->pRoom;
        nNumRooms = 1;
    }
    else
    {
        DUNGEON_GetAdjacentRoomsListFromRoom(pUnitFindData->pRoom, &ppRoomList, (int*)&nNumRooms);
    }

    int nCount = 0;
    for (unsigned int i = 0; i < nNumRooms; ++i)
    {
        if ((pUnitFindData->nFlags & 0x2000) && DUNGEON_IsRoomInTown(ppRoomList[i]))
            continue;

        if (!UNITFINDS_IsInRoomRange(ppRoomList[i], pUnitFindData->nX, pUnitFindData->nY, pUnitFindData->nSize))
            continue;

        D2UnitStrc* pUnit = ppRoomList[i]->pUnitFirst;
        while (pUnit)
        {
            D2UnitStrc* pNext = pUnit->ptRoomNext;
            int bMatch;
            if (pUnitFindData->pfnUnitTest)
            {
                D2_ASSERT(!IsBadCodePtr(pUnitFindData->pfnUnitTest), 318);
                bMatch = ((UNITFINDS_UnitTestFn)pUnitFindData->pfnUnitTest)(pUnit, pUnitFindData->pUnitFindArg);
            }
            else
            {
                bMatch = UNITFINDS_TestUnit(pUnit, pUnitFindData->pUnitFindArg);
            }

            if (bMatch)
            {
                pUnitFindData->pUnitsArray[nCount] = pUnit;
                ++nCount;
                if (nCount == pUnitFindData->nMaxArrayEntries)
                    UNITFINDS_GrowUnitsArray(pUnitFindData);
            }
            pUnit = pNext;
        }
    }

    pUnitFindData->nIndex = nCount;
    return nCount;
}

