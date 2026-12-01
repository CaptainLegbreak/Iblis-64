#pragma once
// The intro-flags section of a character save (PLRSAVE_ and PLRSAVE2_ readers and writers).

struct D2PlrIntroSaveStrc
{
    unsigned short nHeader; // 0x00
    unsigned short nLength; // 0x02
    unsigned char nQuestIntroFlags[3][8]; // 0x04, one row per difficulty
    unsigned char nNpcIntroFlags[3][8]; // 0x1C
};
