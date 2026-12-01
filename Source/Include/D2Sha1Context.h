#pragma once
// The SHA-1 context SRP's hashing and BnClient's key code share: chaining state, bit count, pending block.

struct D2SrpSha1ContextStrc
{
    unsigned int aState[5]; // 0x00
    unsigned int aCount[2]; // 0x14
    unsigned char aBuffer[64]; // 0x1C
};
