// The Linux build's Winsock for the engine's own modern code (docs/LINUX.md): Winsock's names over the C library's
// sockets, for engine/platform files that include <winsock2.h> (the game's files declare Winsock themselves and
// go to the Win32 library's IblisWin_ functions, engine/platform/linux/win32/winsock.cpp). The differences that
// matter are taken care of here: select's first argument (Winsock ignores it; here it is worked out from the
// sets), and send never raises SIGPIPE on a closed connection (Winsock just fails the call).
#pragma once
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <errno.h>
#include <windows.h>

typedef int SOCKET;
// u_long, u_short and u_char are the C library's (<sys/types.h>); ioctlsocket takes the C library's u_long
#define INVALID_SOCKET (-1)
#define SOCKET_ERROR (-1)
#define WSAEWOULDBLOCK EWOULDBLOCK
#define WSAEINPROGRESS EINPROGRESS
#define WSAECONNRESET ECONNRESET
#define WSAECONNREFUSED ECONNREFUSED
#define WSAETIMEDOUT ETIMEDOUT
#define WSAEADDRINUSE EADDRINUSE
#define SD_RECEIVE SHUT_RD
#define SD_SEND SHUT_WR
#define SD_BOTH SHUT_RDWR
#ifndef MAKEWORD
#define MAKEWORD(a, b) ((WORD)(((BYTE)(a)) | ((WORD)((BYTE)(b))) << 8))
#endif

typedef struct WSAData
{
    WORD wVersion, wHighVersion;
    unsigned short iMaxSockets, iMaxUdpDg;
    char* lpVendorInfo;
    char szDescription[257];
    char szSystemStatus[129];
} WSADATA;

#ifdef __cplusplus
extern "C" {
#endif
int WSAStartup(WORD nVersion, void* pData);   // the Win32 library's: nothing to start on Linux
#ifdef __cplusplus
}
#endif
static inline int WSACleanup(void) { return 0; }
static inline int WSAGetLastError(void) { return errno; }
static inline int closesocket(SOCKET s) { return close(s); }
static inline int ioctlsocket(SOCKET s, long nCommand, u_long* pValue)
{
    int nValue = (int)*pValue;
    const int r = ioctl(s, (unsigned long)nCommand, &nValue);
    *pValue = (u_long)nValue;
    return r;
}
static inline int iblis_winsock_select(int, fd_set* pRead, fd_set* pWrite, fd_set* pExcept, struct timeval* pTimeout)
{
    int nHighest = -1;
    for (int s = 0; s < FD_SETSIZE; ++s)
        if ((pRead && FD_ISSET(s, pRead)) || (pWrite && FD_ISSET(s, pWrite)) || (pExcept && FD_ISSET(s, pExcept)))
            nHighest = s;
    return select(nHighest + 1, pRead, pWrite, pExcept, pTimeout);
}
static inline ssize_t iblis_winsock_send(SOCKET s, const void* pData, size_t nLength, int nFlags)
{
    return send(s, pData, nLength, nFlags | MSG_NOSIGNAL);
}
#define select iblis_winsock_select
#define send iblis_winsock_send
