#pragma once
// npc.txt: one record per vendor (the price multipliers, the quest flags that change them and the most the
// vendor pays per difficulty).

struct D2NpcTxt
{
    int dwNpc; // 0x00
    int dwSellMult; // 0x04
    int dwBuyMult; // 0x08
    int dwRepMult; // 0x0C
    int dwQuestFlag[3]; // 0x10
    int dwQuestSellMult[3]; // 0x1C
    int dwQuestBuyMult[3]; // 0x28
    int dwQuestRepMult[3]; // 0x34
    int nMaxBuy[3]; // 0x40
};
