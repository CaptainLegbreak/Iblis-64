#pragma once
// D2Win: an entry of the window's command table (message type, message id and the handler WREGISTER registers for it).

struct SMSGHANDLER_PARAMS;

struct D2WinCommandRegisterStrc
{
    int nType; // 0x00
    int nId; // 0x04
    int (__stdcall* pCallback)(SMSGHANDLER_PARAMS* pMsg); // 0x08
};
