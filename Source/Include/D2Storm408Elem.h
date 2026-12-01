#pragma once
// Storm's 0x408-byte array element, a news item (D2CMP.h, Fog.h, D2BNClient, D2Common Ignorelist.cpp).

struct D2Storm408ElemStrc
{
    unsigned int nFlags;
    unsigned int nStamp;
    char szText[0x400];
};
