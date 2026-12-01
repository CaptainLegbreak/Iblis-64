#pragma once

#include "D2Check.h"

// A record of the token tables (composit, armtype, plrtype, monmode, objtype, objmode): a name and its code.
// Only monmode.txt fills the sixteen direction counts.
struct D2TokRecord
{
    char szName[32]; // 0x00
    unsigned int dwToken; // 0x20
    unsigned char nDTDir; // 0x24
    unsigned char nNUDir; // 0x25
    unsigned char nWLDir; // 0x26
    unsigned char nGHDir; // 0x27
    unsigned char nA1Dir; // 0x28
    unsigned char nA2Dir; // 0x29
    unsigned char nBLDir; // 0x2A
    unsigned char nSCDir; // 0x2B
    unsigned char nS1Dir; // 0x2C
    unsigned char nS2Dir; // 0x2D
    unsigned char nS3Dir; // 0x2E
    unsigned char nS4Dir; // 0x2F
    unsigned char nDDDir; // 0x30
    unsigned char nKBDir; // 0x31
    unsigned char nSQDir; // 0x32
    unsigned char nRNDir; // 0x33
};

D2_CHECK_SIZE(D2TokRecord, 0x34);
