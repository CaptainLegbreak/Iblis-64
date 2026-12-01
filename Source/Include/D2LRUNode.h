#pragma once
// D2CMP's LRU cache node (LRUCache.cpp hands one out per loaded block).

#include "D2Check.h"

struct D2LRUNodeStrc
{
    void* pData; // 0x00
    unsigned int nSize; // 0x04
    void* pOwner; // 0x08: what the block was allocated for; the cache's release callback gets the node while this is set
    D2LRUNodeStrc* pNext; // 0x0C
    D2LRUNodeStrc* pPrev; // 0x10
};

D2_CHECK_SIZE(D2LRUNodeStrc, 0x14);
