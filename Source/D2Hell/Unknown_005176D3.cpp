#include "D2HellStormList.h"

// 0x005176D3
void __thiscall D2StormListStrc::sub_005176D3_Destroy()
{
    sub_0051763C_UnlinkAll();
    tTerminator.sub_005174E2_Unlink();
}

// 0x005176E4
D2ListStrc::D2ListStrc() {
    linkOffset = 0;
    head.next = ~(unsigned int)&head;
}
