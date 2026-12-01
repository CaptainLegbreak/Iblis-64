struct D2StormLinkStrc;
struct D2LinkStrc;
struct D2ListStrc;

struct D2StormLinkStrc {
    void __thiscall sub_005174E2_Unlink(); // 0x005174E2
    void __thiscall sub_00517623_ForwardUnlink();
};


#ifndef D2_SIZE_T
#define D2_SIZE_T unsigned int
#endif
extern "C" void* __cdecl memset(void*, int, D2_SIZE_T);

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


struct D2StormListStrc
{
    int nLinkOffset;
    D2StormLinkStrc tTerminator;
    void __thiscall sub_0051763C_UnlinkAll(); // 0x0051763C
    void __thiscall sub_00517658_Destroy();
};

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
