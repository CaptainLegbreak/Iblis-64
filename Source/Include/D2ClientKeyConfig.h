#pragma once
// Client: the key configuration file (.key) the client saves and loads (tag, version, size, then the
// key table), the button record of the key configuration screen, and the entry of its command list.

#include "D2Check.h"

struct D2KeyConfigFileStrc
{
    unsigned short wTag; // 0x00
    unsigned short wVersion; // 0x02
    unsigned short wSize; // 0x04
    unsigned char aBody[0x474]; // 0x06
};

#pragma pack(push, 2)
struct D2KeyConfigButtonStrc
{
    unsigned short nStringId; // 0x00
    void (__cdecl* pfnClick)(); // 0x02
    int nColor; // 0x06
    int nLeft; // 0x0A
    int nRight; // 0x0E
    int nTop; // 0x12
    int nBottom; // 0x16
};
#pragma pack(pop)

#pragma pack(push, 2)
struct D2ClientListEntryStrc
{
    int nId;
    unsigned short nString;
    unsigned char unused0x06[4];
};
#pragma pack(pop)
