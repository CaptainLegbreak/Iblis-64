#pragma once
// What SMemFindNextHeap and SMemFindNextBlock fill in. The caller sets size before the first call.

struct SMEMHEAPDETAILS
{
    unsigned int size;
    unsigned int hHeap;
    char szName[0x104];
    int nLine;
    unsigned int dwUnk110;
    unsigned int dwSizeA;
    unsigned int dwSizeB;
    unsigned int dwUnk11C;
    unsigned int nBlocks;
    unsigned int dwSizeC;
};

struct SMEMBLOCKDETAILS
{
    unsigned int size;
    void* pMemory;
    int bAllocated;
    int bValid;
    unsigned int nDataSize;
    unsigned int nHeaderSize;
    unsigned int unk_18;
};
