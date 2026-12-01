#include "D2LevelTxt.h"
#include "D2DataTbls.h"
#include "FogApi.h"
#include "D2LanguageNames.h"

#define WP_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }
#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

struct D2WaypointDataStrc;
struct D2WaypointBitStrc;
struct D2LevelsTxt;
struct D2DataTablesStrc;

struct D2WaypointDataStrc
{
    unsigned short nFlags[8];
};

struct D2WaypointBitStrc
{
    unsigned short nIndex;
    unsigned short nMask;
};

extern D2DataTablesStrc* sgptDataTables; // 0x00744304
extern "C" int gnWaypointBits; // 0x00746424
extern "C" D2WaypointBitStrc gaWaypointBits[]; // 0x00746428
void* __fastcall FOG_AllocPool(void* pMemPool, int nSize, const char* szFile, int nLine, int n0); // 0x0040B430
int __fastcall FOG_FreePool(D2PoolSystemStrc* pMemPool, void* pFree, const char* szFile, int nLine, int n0); // 0x0040B480
#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize);
extern "C" const char gszEmptyAssertText; // 0x006CC837
extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09
D2LevelsTxt* __stdcall DATATBLS_GetLevelsTxtRecord(int nLevelId); // 0x0061DB70

static inline void WAYPOINTS_ValidateWaypointData(D2WaypointDataStrc* pData)
{
    if (pData->nFlags[0] != 0x102)
    {
        WP_ASSERT(pData->nFlags[0] == 0 || pData->nFlags[0] == 0x101, 275);
        pData->nFlags[0] = 0x102;
    }
}

static inline void WAYPOINTS_SetWaypointBit(D2WaypointDataStrc* pData, unsigned short nField)
{
    pData->nFlags[gaWaypointBits[nField].nIndex] |= gaWaypointBits[nField].nMask;
}

// 0x00660D90
int __stdcall WAYPOINTS_GetLevelIdFromWaypointNo(unsigned short nWaypointNo, int* pLevelId)
{
    *pLevelId = 0;

    if (nWaypointNo < 255)
    {
        for (int i = 1; i < sgptDataTables->nLevelsTxtRecordCount; ++i)
        {
            if (DATATBLS_GetLevelsTxtRecord(i)->nWaypoint == nWaypointNo)
            {
                *pLevelId = i;
                return 1;
            }
        }
    }

    return 0;
}

// 0x00660E00
int __stdcall WAYPOINTS_GetWaypointNoFromLevelId(int nLevelId, unsigned short* pWaypointNo)
{
    *pWaypointNo = 255;

    if (nLevelId < sgptDataTables->nLevelsTxtRecordCount)
    {
        D2LevelsTxt* pLevelsTxtRecord = DATATBLS_GetLevelsTxtRecord(nLevelId);
        if (pLevelsTxtRecord)
        {
            *pWaypointNo = pLevelsTxtRecord->nWaypoint;
            if (*pWaypointNo != 255)
            {
                return 1;
            }
        }
    }

    return 0;
}

// 0x00660E50
int __stdcall WAYPOINTS_IsActivated(D2WaypointDataStrc* pData, unsigned short wField)
{
    WP_ASSERT(pData, 221);
    WP_ASSERT(gnWaypointBits == 112, 222);
    WP_ASSERT(wField < 112, 225);

    return pData->nFlags[gaWaypointBits[wField].nIndex] & gaWaypointBits[wField].nMask;
}

// 0x00660EC0
void __stdcall WAYPOINTS_ActivateWaypoint(D2WaypointDataStrc* pData, unsigned short wField)
{
    WP_ASSERT(pData, 237);
    WP_ASSERT(gnWaypointBits == 112, 238);
    WP_ASSERT(wField < 112, 241);

    WAYPOINTS_SetWaypointBit(pData, wField);
}

// 0x00660F30
D2WaypointDataStrc* __stdcall WAYPOINTS_AllocWaypointData(void* pMemPool)
{
    D2WaypointDataStrc* pData = (D2WaypointDataStrc*)FOG_AllocPool(pMemPool, sizeof(D2WaypointDataStrc), ".\\WayPoint\\Waypoint.cpp", 252, 0);
    memset(pData, 0, sizeof(D2WaypointDataStrc));
    pData->nFlags[0] = 0x102;
    WAYPOINTS_SetWaypointBit(pData, 0);
    return pData;
}

extern "C" int gnWaypointBits = 0x70; // 0x00746424

extern "C" D2WaypointBitStrc gaWaypointBits[112] = { // 0x00746428
    { 0x1, 0x1 },
    { 0x1, 0x2 },
    { 0x1, 0x4 },
    { 0x1, 0x8 },
    { 0x1, 0x10 },
    { 0x1, 0x20 },
    { 0x1, 0x40 },
    { 0x1, 0x80 },
    { 0x1, 0x100 },
    { 0x1, 0x200 },
    { 0x1, 0x400 },
    { 0x1, 0x800 },
    { 0x1, 0x1000 },
    { 0x1, 0x2000 },
    { 0x1, 0x4000 },
    { 0x1, 0x8000 },
    { 0x2, 0x1 },
    { 0x2, 0x2 },
    { 0x2, 0x4 },
    { 0x2, 0x8 },
    { 0x2, 0x10 },
    { 0x2, 0x20 },
    { 0x2, 0x40 },
    { 0x2, 0x80 },
    { 0x2, 0x100 },
    { 0x2, 0x200 },
    { 0x2, 0x400 },
    { 0x2, 0x800 },
    { 0x2, 0x1000 },
    { 0x2, 0x2000 },
    { 0x2, 0x4000 },
    { 0x2, 0x8000 },
    { 0x3, 0x1 },
    { 0x3, 0x2 },
    { 0x3, 0x4 },
    { 0x3, 0x8 },
    { 0x3, 0x10 },
    { 0x3, 0x20 },
    { 0x3, 0x40 },
    { 0x3, 0x80 },
    { 0x3, 0x100 },
    { 0x3, 0x200 },
    { 0x3, 0x400 },
    { 0x3, 0x800 },
    { 0x3, 0x1000 },
    { 0x3, 0x2000 },
    { 0x3, 0x4000 },
    { 0x3, 0x8000 },
    { 0x4, 0x1 },
    { 0x4, 0x2 },
    { 0x4, 0x4 },
    { 0x4, 0x8 },
    { 0x4, 0x10 },
    { 0x4, 0x20 },
    { 0x4, 0x40 },
    { 0x4, 0x80 },
    { 0x4, 0x100 },
    { 0x4, 0x200 },
    { 0x4, 0x400 },
    { 0x4, 0x800 },
    { 0x4, 0x1000 },
    { 0x4, 0x2000 },
    { 0x4, 0x4000 },
    { 0x4, 0x8000 },
    { 0x5, 0x1 },
    { 0x5, 0x2 },
    { 0x5, 0x4 },
    { 0x5, 0x8 },
    { 0x5, 0x10 },
    { 0x5, 0x20 },
    { 0x5, 0x40 },
    { 0x5, 0x80 },
    { 0x5, 0x100 },
    { 0x5, 0x200 },
    { 0x5, 0x400 },
    { 0x5, 0x800 },
    { 0x5, 0x1000 },
    { 0x5, 0x2000 },
    { 0x5, 0x4000 },
    { 0x5, 0x8000 },
    { 0x6, 0x1 },
    { 0x6, 0x2 },
    { 0x6, 0x4 },
    { 0x6, 0x8 },
    { 0x6, 0x10 },
    { 0x6, 0x20 },
    { 0x6, 0x40 },
    { 0x6, 0x80 },
    { 0x6, 0x100 },
    { 0x6, 0x200 },
    { 0x6, 0x400 },
    { 0x6, 0x800 },
    { 0x6, 0x1000 },
    { 0x6, 0x2000 },
    { 0x6, 0x4000 },
    { 0x6, 0x8000 },
    { 0x7, 0x1 },
    { 0x7, 0x2 },
    { 0x7, 0x4 },
    { 0x7, 0x8 },
    { 0x7, 0x10 },
    { 0x7, 0x20 },
    { 0x7, 0x40 },
    { 0x7, 0x80 },
    { 0x7, 0x100 },
    { 0x7, 0x200 },
    { 0x7, 0x400 },
    { 0x7, 0x800 },
    { 0x7, 0x1000 },
    { 0x7, 0x2000 },
    { 0x7, 0x4000 },
    { 0x7, 0x8000 }
};

// 0x00660F80
int __fastcall WAYPOINTS_ValidateWaypointHeader(D2WaypointDataStrc* pData)
{
    if (pData->nFlags[0] != 0x102)
    {
        D2_ASSERT(pData->nFlags[0] == 0 || pData->nFlags[0] == 0x101, 0x113);
        pData->nFlags[0] = 0x102;
        return 0;
    }
    return 1;
}

// 0x00660FD0
void __stdcall WAYPOINTS_FreeWaypointData(D2PoolSystemStrc* pMemPool, D2WaypointDataStrc* pData)
{
    WAYPOINTS_ValidateWaypointData(pData);
    FOG_FreePool(pMemPool, pData, ".\\WayPoint\\Waypoint.cpp", 289, 0);
}

// 0x00661030
void __stdcall WAYPOINTS_CopyAndValidateWaypointData(D2WaypointDataStrc* pDestination, D2WaypointDataStrc* pSource)
{
    *pDestination = *pSource;

    if (pDestination->nFlags[0] != 0x102)
    {
        WP_ASSERT(pDestination->nFlags[0] == 0 || pDestination->nFlags[0] == 0x101, 275);
        pDestination->nFlags[0] = 0x102;
        memset(pDestination, 0, sizeof(D2WaypointDataStrc));
    }

    WAYPOINTS_SetWaypointBit(pDestination, 0);
}

// 0x006610B0
void __stdcall WAYPOINTS_ValidateAndCopyWaypointData(D2WaypointDataStrc* pSource, D2WaypointDataStrc* pDestination)
{
    WAYPOINTS_ValidateWaypointData(pSource);
    *pDestination = *pSource;
}
