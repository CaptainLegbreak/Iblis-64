#pragma once
// Server packet 0x91 (D2GAME_PACKETS_SendPacket0x91): up to twelve NPCs with something new to say (monstats ids, 0xFFFF unused).

struct D2GSPacketSrv91
{
    unsigned char nHeader; // 0x00
    unsigned char nAct; // 0x01
    unsigned short pNPCFlags[12]; // 0x02
};
