#pragma once
// The vendor control of a game (D2GameStrc::pNpcControl): the per-vendor records, the seed their stock is
// rolled with and how many vendors there are.

struct D2NpcControlStrc
{
    int nArraySize; // 0x00
    D2NpcRecordStrc* pFirstRecord; // 0x04
    D2SeedStrc pSeed; // 0x08
    int nNpcCount; // 0x10
};
