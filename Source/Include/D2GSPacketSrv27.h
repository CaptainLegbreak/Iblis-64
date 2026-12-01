#pragma once
// Server packet 0x27 (D2GAME_PACKETS_SendPacket0x27): a unit's overhead message list, as
// TEXT_CreateMessageListFromTextHeader fills it.

struct D2GSPacketSrv27
{
    unsigned char nHeader; // 0x00
    unsigned char nUnitType; // 0x01
    D2PackedGuidStrc dwUnitGUID; // 0x02
    D2MessageListStrc tMessageList; // 0x06
};
