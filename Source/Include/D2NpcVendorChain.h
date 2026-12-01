#pragma once
// A vendor's per-player entry (D2NpcRecordStrc::pVendorChain): the player's GUID, whether the player's last
// trade with the vendor was a gamble, and the next entry. Three bytes of alignment follow bGamble.

struct D2NpcVendorChainStrc
{
    int dwGUID; // 0x00
    unsigned char bGamble; // 0x04
    D2NpcVendorChainStrc* pNext; // 0x08
};
