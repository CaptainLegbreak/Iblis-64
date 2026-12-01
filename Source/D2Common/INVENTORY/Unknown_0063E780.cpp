// The direction lookups that follow Inventory.cpp in the image: a file of their own, with its own copy of the
// language-names table at 0x00745584 ahead of these tables in .data.

// The object's first datum, ahead of the language names: the entry count of Inventory.cpp's
// gaComponentItemTypeMap (283 records of 8 bytes end here). Nothing reads it.
int gData_00745580 = 283; // 0x00745580

#include "D2LanguageNames.h"

extern const signed char gaDirectionDeltaX[32]; // 0x006EA998

extern const signed char gaDirectionDeltaY[32]; // 0x006EA978

unsigned char gabDirection64To16[64] = { // 0x007455C0
    0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4,
    4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 7, 7, 7, 7, 8, 8,
    8, 8, 9, 9, 9, 9, 10, 10, 10, 10, 11, 11, 11, 11, 12, 12,
    12, 12, 13, 13, 13, 13, 14, 14, 14, 14, 15, 15, 15, 15, 0, 0
};

unsigned char gabDirection64To8[64] = { // 0x00745600
    0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2,
    2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4,
    4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6,
    6, 6, 6, 6, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0
};

unsigned char gabDirection8To64[8] = { 4, 12, 20, 28, 36, 44, 52, 60 }; // 0x00745640

// 0x0063E780
unsigned char __stdcall INVENTORY_GetSixteenWayDirection(unsigned char nIndex)
{
    return gabDirection64To16[nIndex];
}

// 0x0063E7A0
unsigned char __stdcall INVENTORY_GetEightWayDirection(unsigned char nIndex)
{
    return gabDirection64To8[nIndex];
}

// 0x0063E7C0
unsigned char __stdcall INVENTORY_EightWayToDirection(unsigned char nIndex)
{
    return gabDirection8To64[nIndex];
}

// 0x0063E7E0
void __stdcall INVENTORY_GetDirectionDelta(unsigned char nDirection, int* pX, int* pY)
{
    *pX = gaDirectionDeltaX[nDirection];
    *pY = gaDirectionDeltaY[nDirection];
}
