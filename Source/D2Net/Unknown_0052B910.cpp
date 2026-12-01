extern "C" int __stdcall WSAGetLastError(void);    // 0x006B0168

// 0x0052B910
int __cdecl NET_GetLastError()
{
    return WSAGetLastError();
}
