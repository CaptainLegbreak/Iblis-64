#pragma once
// The quest section of a character save (PLRSAVE_ReadLegacyQuests, PLRSAVE2_WriteQuestSection).

#pragma pack(push, 1)

struct D2QuestSaveSectionStrc
{
    unsigned int dwHeaderMagic; // 0x00
    unsigned int dwVersion; // 0x04
    unsigned short nSize; // 0x08
    unsigned char pQuestRecord[3][96]; // 0x0A, one record per difficulty
};

#pragma pack(pop)
