#include "Storm.h"
#include "D2ClientApi.h"
#include "D2ClientDecls.h"


extern "C" char gData_006F28F8[]; // 0x006F28F8

extern "C" const void* gData_0070886C[2] = { gData_006F28F8, 0 }; // 0x0070886C

// 0x006CAC10
void __cdecl sub_006CAC10_InitializeHorizontalPosition()
{
    gnTextLeft = (gnScreenWidth - 325) / 2;
}
