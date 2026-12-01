#pragma once
// Storm's growable array of 0x408-byte news items (D2BNClient BNNews.cpp, BnSend.cpp; D2CMP.h, Fog.h; D2Common Ignorelist.cpp).

#include "D2Storm408Elem.h"

struct D2StormArray408Strc
{
    unsigned int m_alloc;
    unsigned int m_count;
    D2Storm408ElemStrc* m_data;
    unsigned int m_chunk;
    D2Storm408ElemStrc* BNNEWS_At(unsigned int nIndex); // 0x0051D2A0
    unsigned int CalcChunkSize(unsigned int nCount);                                           // 0x0051D2F0
    void ReallocData(unsigned int nCount);                                                     // 0x0051D5D0
    void BNNEWS_Reserve(unsigned int nCount, int bRound); // 0x0051D6D0
    void BNNEWS_Grow(unsigned int nCount); // 0x0051D7F0
    D2StormArray408Strc* sub_0051D2C0_InitBase();
    void sub_0051D570_FreeData();
    void sub_0051D670_FreeData();
    D2StormArray408Strc* sub_0051D690_Init();
    D2StormArray408Strc* sub_006100A0_Init();
    void sub_0051D6A0_Clear();
    D2StormArray408Strc* sub_0051D720_Init();
    void sub_0051D730_FreeData();
    D2Storm408ElemStrc* sub_0051D7A0_New();
    void ReserveInline(unsigned int nCount, int bRound);
    ~D2StormArray408Strc();
    static void operator delete(void* pMemory);
    void BNNEWS_SetCount(unsigned int nCount); // 0x0051D810
};
