#pragma once

int __stdcall D2QSSOCKET_SendPacket(struct D2ThreadRecord006BC5A0Strc* pConnection, const unsigned char* pBuffer, int nSize); // 0x006BC8A0
void __stdcall CHATDLG_SetMcpResult(int nValue); // 0x00449BF0
void __stdcall CHATDLG_SetCharCreateReceived(int nValue); // 0x00449C20
struct D2LaunchAddressStrc
{
    int nData0;
    int nData1;
    int nData2;
    int nData3;
};
#include "D2LaunchThreadRecord.h"

void __stdcall CHATDLG_SetCharLogonReceived(int nValue); // 0x00449C40
void __stdcall CHATDLG_SetMcpCreateQueued(int nValue); // 0x00449E50
int __fastcall GAME_DispatchMcpPacket(const char* pPacket, unsigned int nSize); // 0x0044B190
