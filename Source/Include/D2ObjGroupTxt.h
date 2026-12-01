#pragma once
// objgroup.txt: one record per object group (the objects a level's ObjGrp columns name, with the density and
// chance of each, and the shrine and well flags).

struct D2ObjGroupTxt
{
    unsigned int dwId[8]; // 0x00
    unsigned char nDensity[8]; // 0x20
    unsigned char nProbability[8]; // 0x28
    unsigned char nShrines; // 0x30
    unsigned char nWells; // 0x31
    unsigned short pad0x32; // 0x32
};
