#pragma once
// properties.txt: one record per item property (up to seven stat assignments, each with its set flag, value,
// function and stat).

struct D2PropertiesTxt
{
    unsigned short wProp; // 0x00
    unsigned char nSet[7]; // 0x02
    char unused0x09; // 0x09
    unsigned short wVal[7]; // 0x0A
    unsigned char nFunc[7]; // 0x18
    char unused0x1F; // 0x1F
    unsigned short wStat[7]; // 0x20
};
