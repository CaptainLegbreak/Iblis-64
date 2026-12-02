#pragma once
// monequip.txt: one record per monster and level (up to three items a monster is given, each with its body
// location and quality modifier).

struct D2MonEquipTxt
{
    short nMonster; // 0x00
    short wLevel; // 0x02
    unsigned char nOnInit; // 0x04
    char unused0x05[3]; // 0x05
    unsigned int dwItem[3]; // 0x08
    char nLoc[3]; // 0x14
    char nMod[3]; // 0x17
    char unused0x1A[2]; // 0x1A
};
