#pragma once
// D2Hell: Storm's intrusive list and the zeroed link/list pair (Unknown_00517623.cpp, Unknown_005176D3.cpp).

#include "D2StormLink.h"

extern "C" void* __cdecl memset(void*, int, unsigned int);

struct D2StormListStrc
{
    int nLinkOffset;
    D2StormLinkStrc tTerminator;
    void __thiscall sub_0051763C_UnlinkAll(); // 0x0051763C
    void __thiscall sub_00517658_Destroy();
    void __thiscall sub_005176D3_Destroy();
};

struct D2LinkStrc {
    D2LinkStrc* previous;
    unsigned int next;
    inline D2LinkStrc() {
        memset(this, 0, sizeof(*this));
        previous = this;
    }
};

struct D2ListStrc {
    unsigned int linkOffset;
    D2LinkStrc head;
    D2ListStrc();
};
