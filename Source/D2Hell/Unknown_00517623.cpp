#include "D2HellStormList.h"

// 0x00517623
void D2StormLinkStrc::sub_00517623_ForwardUnlink()
{
    sub_005174E2_Unlink();
}

// 0x00517628
D2ListStrc::D2ListStrc() {
    linkOffset = 0;
    head.next = ~(unsigned int)&head;
}

// 0x00517658
void __thiscall D2StormListStrc::sub_00517658_Destroy()
{
    sub_0051763C_UnlinkAll();
    tTerminator.sub_005174E2_Unlink();
}
