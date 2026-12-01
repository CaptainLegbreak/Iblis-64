#pragma once
// D2CMP cel files (CelCmp*.cpp): one cel and the file that holds them.

#include "D2CmpTypes.h"

struct D2CelFileStrc
{
    int dwVersion;                                          // 0x00
    unsigned int dwFlags;                                   // 0x04
    int nFormat;                                            // 0x08
    int nTermination;                                       // 0x0C
    union
    {
        int nDirections;                                    // 0x10
        unsigned int nDirectionCount;
    };
    union
    {
        int nCelsPerDirection;                              // 0x14
        unsigned int nFrames;
    };
    D2CelStrc* pCels[1];                                    // 0x18
};
