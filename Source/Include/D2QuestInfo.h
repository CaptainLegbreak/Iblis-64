#pragma once
// The quest control of a game (D2GameStrc::pQuestControl): the quest list, the flags, the timer list and the
// seed the quests roll with.

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest; // 0x00
    int bExecuting; // 0x04
    int bPickedSet; // 0x08
    D2BitBufferStrc* pQuestFlags; // 0x0C
    D2QuestTimerStrc* pTimer; // 0x10
    unsigned int dwTick; // 0x14
    D2SeedStrc pSeed; // 0x18
    unsigned char nEvent; // 0x20 (the event of the last packet 0x89)
    unsigned char pad0x21[3]; // 0x21
};
