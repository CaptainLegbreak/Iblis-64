#pragma once
// Client: a text box (gpTextBox, gpMainTextBox): its split lines and line count, the scroll position and speed, size,
// state and the timing of the scroll.

#include "D2Check.h"

struct D2SplittedTextStrc;

#pragma pack(push, 2)
struct D2TextBoxStrc
{
    D2SplittedTextStrc* pFirst; // 0x00
    int nLines; // 0x04
    unsigned int nPos; // 0x08
    int nSpeed; // 0x0C
    unsigned short nWidth; // 0x10
    unsigned short nHeight; // 0x12
    unsigned short f_14; // 0x14
    int nState; // 0x16
    unsigned int dwLastTime; // 0x1A
    unsigned int dwStartTime; // 0x1E
    unsigned int dwStep; // 0x22
    unsigned int dwAccum; // 0x26
    unsigned short wFrames; // 0x2A
};
#pragma pack(pop)

struct D2TextBoxPosStrc
{
    char unused0x00[0x04];
    int nRows;
    char unused0x08[0x08];
    unsigned short wWidth;
};

struct D2TextFieldA4Strc
{
    char unused0x00[0xA4];
    int nFieldA4;
};

struct D2TextPointStrc
{
    int nX;
    int nY;
};

#pragma pack(push, 2)
struct D2TextStateStrc
{
    char unused0x00[0x16];
    int nState;
};
#pragma pack(pop)

struct D2TextWidthStrc
{
    char unused0x00[0x0C];
    int nWidth;
    char unused0x10[0x04];
    unsigned short wWidth;
};

struct D2ScrollPosStrc
{
    int nX;
    int nY;
};
