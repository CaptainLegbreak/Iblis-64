#pragma once
// The memory report's record: one heap's SMemFindNextHeap result, kept on a Storm list (TSList<TALLOCREC>).

#include "stpl.h"

#include "SMemDetails.h"

struct TALLOCREC : TSLinkedNode<TALLOCREC>
{
    SMEMHEAPDETAILS tInfo;                                  // 0x08

    static void operator delete(void* pMemory)
    {
        if (pMemory)
            SMemFree(pMemory, "delete", -1, 0);
    }
};
