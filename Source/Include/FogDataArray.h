#pragma once
// Fog: a data array, a named block of fixed-size records handed out by handle (DATAARRAYS_* in Fog's
// DataArrays.cpp). D2Client's weather keeps its particles, splashes and bubbles in three of them.

struct D2DataArrayStrc
{
    char szName[0x100];             // 0x000
    int nCount;                     // 0x100
    int nStride;                    // 0x104
    int bInitialized;               // 0x108
    int nFirstFree;                 // 0x10C
    int nLastUsed;                  // 0x110
    int nUsed;                      // 0x114
    unsigned short nSequence;       // 0x118
    unsigned short unk_11A;         // 0x11A
    unsigned char* pEntries;        // 0x11C
};
