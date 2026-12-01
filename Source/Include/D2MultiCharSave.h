#pragma once
// D2Multi: two views of a .d2s character save: its 0x14F-byte header (the part D2Launch keeps in gtCharSaveHeader and
// checksums) and the whole 0x2000-byte file (old flags at 0x18, flags at 0x24).

#include "D2Check.h"

struct D2CharSaveHeaderStrc
{
    unsigned int dwMagic; // 0x00
    unsigned int dwVersion; // 0x04
    unsigned int dwSize; // 0x08
    unsigned int dwChecksum; // 0x0C
    char unused0x10[0x04]; // 0x10
    char szName[0x10]; // 0x14
    unsigned int dwFlags; // 0x24
    unsigned char nClass; // 0x28
    unsigned char unused0x29[0x03]; // 0x29
    long nCreateTime; // 0x2C
    long nSaveTime; // 0x30
    char unused0x34[0x11B]; // 0x34
};

struct D2CharSaveFileStrc
{
    unsigned int dwMagic; // 0x00
    unsigned int dwVersion; // 0x04
    unsigned int dwSize; // 0x08
    unsigned int dwChecksum; // 0x0C
    char unused0x10[0x08]; // 0x10
    unsigned int dwOldFlags; // 0x18
    char unused0x1C[0x08]; // 0x1C
    unsigned int dwFlags; // 0x24
    char unused0x28[0x1FD8]; // 0x28
};
