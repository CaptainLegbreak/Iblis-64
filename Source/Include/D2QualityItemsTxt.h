#pragma once
// qualityitems.txt: one record per superior-item bonus (the item kinds it applies to, up to two properties and
// the name strings).

struct D2QualityItemsTxt
{
    unsigned char nArmor; // 0x00
    unsigned char nWeapon; // 0x01
    unsigned char nShield; // 0x02
    unsigned char nScepter; // 0x03
    unsigned char nWand; // 0x04
    unsigned char nStaff; // 0x05
    unsigned char nBow; // 0x06
    unsigned char nBoots; // 0x07
    unsigned char nGloves; // 0x08
    unsigned char nBelt; // 0x09
    unsigned char nNumMods; // 0x0A
    unsigned char pad0x0B; // 0x0B
    int nMod1Code; // 0x0C
    int nMod1Param; // 0x10
    int nMod1Min; // 0x14
    int nMod1Max; // 0x18
    int nMod2Code; // 0x1C
    int nMod2Param; // 0x20
    int nMod2Min; // 0x24
    int nMod2Max; // 0x28
    char szEffect1[32]; // 0x2C
    char szEffect2[32]; // 0x4C
    unsigned short wEffect1TblId; // 0x6C
    unsigned short wEffect2TblId; // 0x6E
};
