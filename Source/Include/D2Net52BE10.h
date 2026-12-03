#pragma once
// The net buffer record 0x0052BE10 reads: its payload starts at 0xD0.

struct D2Net52BE10Strc
{
    char unused0x00[0xD0];
    char aData[4];
};
