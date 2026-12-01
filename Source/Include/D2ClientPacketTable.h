#pragma once
// Client: the server-packet table at 0x7114D0, one entry per command byte below 0xAF: the handler, the packet's
// size (-1 when it varies) and the handler the unit packet buffers replay a queued packet through.

#include "D2Check.h"

struct D2UnitStrc;

typedef void (__fastcall* D2PacketHandlerFn)(unsigned char* pPacket);
typedef void (__fastcall* D2UnitPacketHandlerFn)(D2UnitStrc* pUnit, unsigned char* pPacket);

struct D2PacketTableEntryStrc
{
    D2PacketHandlerFn pfnHandler; // 0x00
    int nSize; // 0x04
    D2UnitPacketHandlerFn pfnUnitHandler; // 0x08
};
D2_CHECK_SIZE(D2PacketTableEntryStrc, 0x0C);

extern D2PacketTableEntryStrc gaPacketTable[]; // 0x007114D0
