#pragma once
// Win32: a 64-bit integer as its two 32-bit halves or one value (LARGE_INTEGER), as QueryPerformanceCounter fills it.

union D2LargeIntegerStrc
{
    struct
    {
        unsigned long LowPart; // 0x00
        long HighPart; // 0x04
    };
    __int64 QuadPart; // 0x00
};
