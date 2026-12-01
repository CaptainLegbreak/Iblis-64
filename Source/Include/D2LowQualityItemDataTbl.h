#pragma once
// lowqualityitems.txt: the record (an inferior item's name and its string id), and the table's record count and
// records.

struct D2LowQualityItemsTxt
{
    char szName[32]; // 0x00
    unsigned short wTblId; // 0x20
};

struct D2LowQualityItemDataTbl
{
    int nLowQualityItemsTxtRecordCount; // 0x00
    D2LowQualityItemsTxt* pLowQualityItemsTxt; // 0x04
};
