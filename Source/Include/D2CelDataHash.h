#pragma once
// D2CMP: CelDataHash.cpp's name hash: 0x200 buckets of entries keyed by a name hash, each holding the
// name, the caller's value and the bucket's links.

#include "D2Check.h"

struct D2PoolSystemStrc;
struct D2LRUNodeStrc;

struct D2CelDataHashEntryStrc
{
    unsigned int nKey; // 0x00
    char szName[0x20]; // 0x04
    D2LRUNodeStrc* pNode; // 0x24: the LRU block holding what the name stands for
    D2CelDataHashEntryStrc* pPrev; // 0x28
    D2CelDataHashEntryStrc* pNext; // 0x2C
};

struct D2CelDataHashStrc
{
    int nCheck[0x200]; // 0x0000
    D2CelDataHashEntryStrc* pBuckets[0x200]; // 0x0800

    void sub_0060B130_Destroy(); // 0x0060B130
};

void __fastcall CelDataHashFreeEntry(D2CelDataHashStrc* pHash, D2CelDataHashEntryStrc* pEntry, D2PoolSystemStrc* pMemPool); // 0x0060AEB0
void __fastcall CelDataHashInit(D2CelDataHashStrc* pHash); // 0x0060AEE0
void __fastcall CelDataHashFreeAll(D2PoolSystemStrc* pMemPool, D2CelDataHashStrc* pHash); // 0x0060AF00
D2CelDataHashEntryStrc* __fastcall CelDataHashFind(D2CelDataHashStrc* pHash, const char* szName); // 0x0060AF90
D2CelDataHashEntryStrc* __fastcall CelDataHashAdd(D2PoolSystemStrc* pMemPool, D2CelDataHashStrc* pHash, D2LRUNodeStrc* pNode, const char* szName); // 0x0060B010
void __fastcall CelDataHashRemove(D2PoolSystemStrc* pMemPool, D2CelDataHashStrc* pHash, D2CelDataHashEntryStrc* pEntry); // 0x0060B0B0
