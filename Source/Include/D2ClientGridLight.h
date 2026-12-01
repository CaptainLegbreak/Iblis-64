#pragma once
// Client: the light grid a room's lights are built in (Wall2.cpp fills it, GfxUtil.cpp's ExtendBounds widens its
// bounds as units are lit).

struct D2GridOwnerStrc;
struct D2GridUnitStrc;

struct D2GridLightStrc
{
    int bCorners;
    int bSmall;
    int bEffectA;
    int bEffectB;
    int nLimitA;
    char pad0x14[0x8];
    int f_1C;
    int nMode;
    D2GridOwnerStrc* pOwner;
    int bActive;
    int nMinX;
    int nMaxX;
    int nMinY;
    int nMaxY;

    void __thiscall ApplyUnitLight(D2GridUnitStrc* pUnit, int nArg, int nX, int nY, int nSubX, int nSubY); // 0x004DE410
    void __thiscall ExtendBounds(D2GridUnitStrc* pUnit, int nSubX, int nSubY);     // 0x004DDE80
};
