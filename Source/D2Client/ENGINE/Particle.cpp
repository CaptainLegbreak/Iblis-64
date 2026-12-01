#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2DataTbls.h"
#include "D2CelContext.h"
#include "D2TxtTables.h"
#include "D2ClientGfx.h"
#include "FogApi.h"
#include "D2CommonApi2.h"
#include "D2CommonApi.h"

extern "C" const char gszEmptyAssertText;                                                                   // 0x006CC837


extern "C" __declspec(noreturn) void __cdecl exit(int nCode);                                               // 0x00681E09

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", FOG_GetReturnAddress(), line); exit(-1); }

#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void* pDst, int nValue, D2_SIZE_T nSize);                                // 0x00681EF0

D2TokRecord* __stdcall DATATBLS_GetMonModeTxtRecord(unsigned int nIndex, int bGetMode);                     // 0x0065B500


// 0x004DA000
void __stdcall PARTICLE_ResetGfxMotion(D2UnitStrc* pUnit)
{
    D2GfxMotionStrc* pMotion = GFX_GetGfxMotion(pUnit);
    if (!pMotion)
    {
        pMotion = (D2GfxMotionStrc*)FOG_Alloc(sizeof(D2GfxMotionStrc), ".\\ENGINE\\Particle.cpp", 72, 0);
        D2_ASSERT(pMotion, 74);
    }
    memset(pMotion, 0, sizeof(D2GfxMotionStrc));
    GFX_SetGfxMotionFlag(pUnit, pMotion);
}

// 0x004DA070
D2GfxMotionStrc* __fastcall PARTICLE_GetGfxMotion(D2UnitStrc* pUnit)
{
    return GFX_GetGfxMotion(pUnit);
}

// 0x004DA080
void __stdcall PARTICLE_FreeGfxMotion(D2UnitStrc* pUnit)
{
    D2GfxMotionStrc* pMotion = GFX_GetGfxMotion(pUnit);
    if (pMotion)
    {
        FOG_Free(pMotion, ".\\ENGINE\\Particle.cpp", 100, 0);
        GFX_SetGfxMotionFlag(pUnit, 0);
    }
}

// 0x004DA0B0
extern "C" int __stdcall PARTICLE_GetGfxOffsetX(D2UnitStrc* pUnit)
{
    D2GfxMotionStrc* pMotion = GFX_GetGfxMotion(pUnit);
    if (pMotion)
    {
        return pMotion->nClientX;
    }
    return 0;
}

// 0x004DA0D0
int __stdcall PARTICLE_GetGfxClientY(D2UnitStrc* pUnit)
{
    D2GfxMotionStrc* pMotion = GFX_GetGfxMotion(pUnit);
    if (pMotion)
    {
        return pMotion->nClientY;
    }
    return 0;
}

// 0x004DA0F0
int __stdcall PARTICLE_GetGfxClientZ(D2UnitStrc* pUnit)
{
    D2GfxMotionStrc* pMotion = GFX_GetGfxMotion(pUnit);
    if (pMotion)
    {
        return pMotion->nClientZ;
    }
    return 0;
}
