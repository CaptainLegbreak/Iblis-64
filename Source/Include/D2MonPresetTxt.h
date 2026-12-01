#pragma once
// monpreset.txt: one record per preset of an act (the Place column's kind, and the row it names in the table
// of that kind).

struct D2MonPresetTxt
{
    unsigned char nAct; // 0x00
    unsigned char nType; // 0x01
    unsigned short wPlace; // 0x02
};
