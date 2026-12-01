#pragma once
// D2MCPClient's exports that the other modules call; included only by the units that use it.

struct D2LaunchThreadRecordStrc;

int __fastcall WINMAIN_SendMcpStartup(D2LaunchThreadRecordStrc* pRecord); // 0x0044A1D0
int __cdecl VIEW_SendMcpCharListRequest(); // 0x0044AAB0
int __fastcall WINMAIN_DispatchConnectPacket(const unsigned char* pPacket, unsigned int nSize, void* pArg); // 0x0044B1C0
