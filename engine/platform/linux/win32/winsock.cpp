// The Linux build's Win32 library (docs/LINUX.md, L3): Winsock on the C library's sockets. The game's Winsock
// names are IblisWin_* on Linux (engine/platform/linux/msvc_compat.h), so these never meet the C library's.
// Winsock's records keep Windows x64's layouts: fd_set is a count and an array of pointer-wide sockets, timeval two
// 32-bit longs, hostent two shorts; its option levels, names and error codes are Windows'.
#include "win32_internal.h"

#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <strings.h>
#include <mutex>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

namespace
{
struct WinFdSet
{
    unsigned int fd_count;
    unsigned long long fd_array[64];
};

struct WinTimeval
{
    int tv_sec;
    int tv_usec;
};

struct WinHostent
{
    char* h_name;
    char** h_aliases;
    short h_addrtype;
    short h_length;
    char** h_addr_list;
};

thread_local int tnWsaError = 0;

int WsaFromErrno(int n)
{
    switch (n)
    {
    case EWOULDBLOCK: return 10035;     // WSAEWOULDBLOCK
    case EINPROGRESS: return 10036;     // WSAEINPROGRESS (connect: Windows answers WSAEWOULDBLOCK)
    case EALREADY: return 10037;
    case ENOTSOCK: return 10038;
    case EDESTADDRREQ: return 10039;
    case EMSGSIZE: return 10040;
    case EPROTOTYPE: return 10041;
    case ENOPROTOOPT: return 10042;
    case EPROTONOSUPPORT: return 10043;
    case EOPNOTSUPP: return 10045;
    case EAFNOSUPPORT: return 10047;
    case EADDRINUSE: return 10048;
    case EADDRNOTAVAIL: return 10049;
    case ENETDOWN: return 10050;
    case ENETUNREACH: return 10051;
    case ENETRESET: return 10052;
    case ECONNABORTED: return 10053;
    case ECONNRESET: case EPIPE: return 10054;
    case ENOBUFS: return 10055;
    case EISCONN: return 10056;
    case ENOTCONN: return 10057;
    case ESHUTDOWN: return 10058;
    case ETIMEDOUT: return 10060;
    case ECONNREFUSED: return 10061;
    case EHOSTUNREACH: return 10065;
    case EINTR: return 10004;
    case EBADF: return 10009;
    case EACCES: return 10013;
    case EFAULT: return 10014;
    case EINVAL: return 10022;
    case EMFILE: return 10024;
    default: return 10022;
    }
}

int Fail()
{
    tnWsaError = WsaFromErrno(errno);
    return -1;
}

void ToFdSet(const WinFdSet* p, fd_set* q, int& nMax)
{
    FD_ZERO(q);
    if (!p)
        return;
    for (unsigned i = 0; i < p->fd_count && i < 64; ++i)
    {
        const int n = (int)p->fd_array[i];
        if (n >= 0 && n < FD_SETSIZE)
        {
            FD_SET(n, q);
            if (n > nMax)
                nMax = n;
        }
    }
}

void FromFdSet(WinFdSet* p, const fd_set* q)
{
    if (!p)
        return;
    unsigned k = 0;
    for (unsigned i = 0; i < p->fd_count && i < 64; ++i)
    {
        const int n = (int)p->fd_array[i];
        if (n >= 0 && n < FD_SETSIZE && FD_ISSET(n, q))
            p->fd_array[k++] = p->fd_array[i];
    }
    p->fd_count = k;
}

// Windows' option levels and names, to Linux's. Returns false for an option Linux hasn't.
bool MapOption(int nLevel, int nName, int& nLinuxLevel, int& nLinuxName)
{
    if (nLevel == 0xFFFF)   // SOL_SOCKET
    {
        nLinuxLevel = SOL_SOCKET;
        switch (nName)
        {
        case 0x0004: nLinuxName = SO_REUSEADDR; return true;
        case 0x0008: nLinuxName = SO_KEEPALIVE; return true;
        case 0x0020: nLinuxName = SO_BROADCAST; return true;
        case 0x0080: nLinuxName = SO_LINGER; return true;
        case 0x1001: nLinuxName = SO_SNDBUF; return true;
        case 0x1002: nLinuxName = SO_RCVBUF; return true;
        case 0x1005: nLinuxName = SO_SNDTIMEO; return true;
        case 0x1006: nLinuxName = SO_RCVTIMEO; return true;
        case 0x1007: nLinuxName = SO_ERROR; return true;
        case 0x1008: nLinuxName = SO_TYPE; return true;
        default: return false;
        }
    }
    if (nLevel == IPPROTO_TCP && nName == 1)
    {
        nLinuxLevel = IPPROTO_TCP;
        nLinuxName = TCP_NODELAY;
        return true;
    }
    nLinuxLevel = nLevel;
    nLinuxName = nName;
    return nLevel == IPPROTO_IP;
}
}

extern "C" {

int WSAStartup(WORD nVersion, void* pData)
{
    // WSADATA on x64: wVersion, wHighVersion, iMaxSockets, iMaxUdpDg, lpVendorInfo, szDescription[257],
    // szSystemStatus[129]. The game reads only the version.
    if (pData)
    {
        memset(pData, 0, 408);
        ((WORD*)pData)[0] = nVersion;
        ((WORD*)pData)[1] = 0x0202;
    }
    return 0;
}

int WSACleanup(void) { return 0; }
int WSAGetLastError(void) { return tnWsaError; }
void WSASetLastError(int n) { tnWsaError = n; }

unsigned long long IblisWin_socket(int nFamily, int nType, int nProtocol)
{
    const int n = socket(nFamily, nType | SOCK_CLOEXEC, nProtocol);
    if (n < 0)
    {
        Fail();
        return ~0ULL;   // INVALID_SOCKET
    }
    return (unsigned long long)n;
}

int closesocket(unsigned long long s) { return close((int)s) == 0 ? 0 : Fail(); }

int IblisWin_connect(unsigned long long s, const sockaddr* pAddress, int nLength)
{
    if (connect((int)s, pAddress, (socklen_t)nLength) == 0)
        return 0;
    if (errno == EINPROGRESS)   // a non-blocking connect: Windows says WSAEWOULDBLOCK
    {
        tnWsaError = 10035;
        return -1;
    }
    return Fail();
}

int IblisWin_bind(unsigned long long s, const sockaddr* pAddress, int nLength)
{
    return bind((int)s, pAddress, (socklen_t)nLength) == 0 ? 0 : Fail();
}

int IblisWin_listen(unsigned long long s, int nBacklog) { return listen((int)s, nBacklog) == 0 ? 0 : Fail(); }

unsigned long long IblisWin_accept(unsigned long long s, sockaddr* pAddress, int* pLength)
{
    socklen_t n = pLength ? (socklen_t)*pLength : 0;
    const int r = accept4((int)s, pAddress, pAddress ? &n : nullptr, SOCK_CLOEXEC);
    if (r < 0)
    {
        Fail();
        return ~0ULL;
    }
    if (pLength)
        *pLength = (int)n;
    return (unsigned long long)r;
}

int IblisWin_send(unsigned long long s, const char* pData, int nLength, int nFlags)
{
    const ssize_t n = send((int)s, pData, (size_t)nLength, (nFlags & 1 ? MSG_OOB : 0) | MSG_NOSIGNAL);
    return n < 0 ? Fail() : (int)n;
}

int IblisWin_recv(unsigned long long s, char* pData, int nLength, int nFlags)
{
    const ssize_t n = recv((int)s, pData, (size_t)nLength, (nFlags & 2) ? MSG_PEEK : 0);
    return n < 0 ? Fail() : (int)n;
}

int IblisWin_sendto(unsigned long long s, const char* pData, int nLength, int, const sockaddr* pTo, int nToLength)
{
    const ssize_t n = sendto((int)s, pData, (size_t)nLength, MSG_NOSIGNAL, pTo, (socklen_t)nToLength);
    return n < 0 ? Fail() : (int)n;
}

int IblisWin_recvfrom(unsigned long long s, char* pData, int nLength, int, sockaddr* pFrom, int* pFromLength)
{
    socklen_t n = pFromLength ? (socklen_t)*pFromLength : 0;
    const ssize_t r = recvfrom((int)s, pData, (size_t)nLength, 0, pFrom, pFrom ? &n : nullptr);
    if (r < 0)
        return Fail();
    if (pFromLength)
        *pFromLength = (int)n;
    return (int)r;
}

int IblisWin_shutdown(unsigned long long s, int nHow) { return shutdown((int)s, nHow) == 0 ? 0 : Fail(); }

int IblisWin_select(int, WinFdSet* pRead, WinFdSet* pWrite, WinFdSet* pExcept, const WinTimeval* pTimeout)
{
    fd_set r, w, e;
    int nMax = -1;
    ToFdSet(pRead, &r, nMax);
    ToFdSet(pWrite, &w, nMax);
    ToFdSet(pExcept, &e, nMax);
    struct timeval t;
    if (pTimeout)
    {
        t.tv_sec = pTimeout->tv_sec;
        t.tv_usec = pTimeout->tv_usec;
    }
    if (nMax < 0 && pTimeout)   // Windows refuses an empty select; the game doesn't rely on it
    {
        Sleep((DWORD)(t.tv_sec * 1000 + t.tv_usec / 1000));
        return 0;
    }
    const int n = select(nMax + 1, pRead ? &r : nullptr, pWrite ? &w : nullptr, pExcept ? &e : nullptr, pTimeout ? &t : nullptr);
    if (n < 0)
        return Fail();
    FromFdSet(pRead, &r);
    FromFdSet(pWrite, &w);
    FromFdSet(pExcept, &e);
    return n;
}

int __WSAFDIsSet(unsigned long long s, WinFdSet* p)
{
    for (unsigned i = 0; i < p->fd_count && i < 64; ++i)
        if (p->fd_array[i] == s)
            return 1;
    return 0;
}

int ioctlsocket(unsigned long long s, int nCommand, unsigned int* pArg)
{
    switch ((unsigned int)nCommand)
    {
    case 0x8004667Eu:   // FIONBIO
    {
        const int nFlags = fcntl((int)s, F_GETFL, 0);
        return fcntl((int)s, F_SETFL, *pArg ? (nFlags | O_NONBLOCK) : (nFlags & ~O_NONBLOCK)) == 0 ? 0 : Fail();
    }
    case 0x4004667Fu:   // FIONREAD
    {
        int n = 0;
        if (ioctl((int)s, FIONREAD, &n) != 0)
            return Fail();
        *pArg = (unsigned int)n;
        return 0;
    }
    default:
        tnWsaError = 10045;
        return -1;
    }
}

int IblisWin_setsockopt(unsigned long long s, int nLevel, int nName, const char* pValue, int nLength)
{
    int nL, nN;
    if (!MapOption(nLevel, nName, nL, nN))
        return 0;   // an option Linux hasn't: Windows' default stands
    if (nN == SO_LINGER && nL == SOL_SOCKET && nLength >= 4)
    {
        // Windows' linger is two u_shorts, Linux's two ints
        struct linger t;
        t.l_onoff = ((const unsigned short*)pValue)[0];
        t.l_linger = ((const unsigned short*)pValue)[1];
        return setsockopt((int)s, nL, nN, &t, sizeof(t)) == 0 ? 0 : Fail();
    }
    if ((nN == SO_RCVTIMEO || nN == SO_SNDTIMEO) && nL == SOL_SOCKET && nLength >= 4)
    {
        // Windows: a DWORD of milliseconds
        const DWORD nMs = *(const DWORD*)pValue;
        struct timeval t = {(time_t)(nMs / 1000), (suseconds_t)(nMs % 1000) * 1000};
        return setsockopt((int)s, nL, nN, &t, sizeof(t)) == 0 ? 0 : Fail();
    }
    return setsockopt((int)s, nL, nN, pValue, (socklen_t)nLength) == 0 ? 0 : Fail();
}

int IblisWin_getsockopt(unsigned long long s, int nLevel, int nName, char* pValue, int* pLength)
{
    int nL, nN;
    if (!MapOption(nLevel, nName, nL, nN))
    {
        tnWsaError = 10042;
        return -1;
    }
    socklen_t n = (socklen_t)*pLength;
    if (getsockopt((int)s, nL, nN, pValue, &n) != 0)
        return Fail();
    if (nN == SO_ERROR && n >= 4)
        *(int*)pValue = *(int*)pValue ? WsaFromErrno(*(int*)pValue) : 0;
    *pLength = (int)n;
    return 0;
}

int IblisWin_getsockname(unsigned long long s, sockaddr* p, int* pLength)
{
    socklen_t n = (socklen_t)*pLength;
    if (getsockname((int)s, p, &n) != 0)
        return Fail();
    *pLength = (int)n;
    return 0;
}

int IblisWin_getpeername(unsigned long long s, sockaddr* p, int* pLength)
{
    socklen_t n = (socklen_t)*pLength;
    if (getpeername((int)s, p, &n) != 0)
        return Fail();
    *pLength = (int)n;
    return 0;
}

unsigned short IblisWin_htons(unsigned short n) { return htons(n); }
unsigned short IblisWin_ntohs(unsigned short n) { return ntohs(n); }
unsigned int IblisWin_htonl(unsigned int n) { return htonl(n); }
unsigned int IblisWin_ntohl(unsigned int n) { return ntohl(n); }

unsigned int IblisWin_inet_addr(const char* sz)
{
    struct in_addr t;
    if (!sz || inet_aton(sz, &t) == 0)
        return 0xFFFFFFFFu;   // INADDR_NONE
    return t.s_addr;
}

char* IblisWin_inet_ntoa(unsigned int nAddress)
{
    static thread_local char a[16];
    const unsigned char* p = (const unsigned char*)&nAddress;
    snprintf(a, sizeof(a), "%u.%u.%u.%u", p[0], p[1], p[2], p[3]);
    return a;
}

int IblisWin_gethostname(char* szName, int nLength)
{
    return gethostname(szName, (size_t)nLength) == 0 ? 0 : Fail();
}

WinHostent* IblisWin_gethostbyname(const char* szName)
{
    // Windows keeps one hostent per thread; so does this, in Windows x64's layout.
    static thread_local WinHostent tHost;
    static thread_local char aName[256];
    static thread_local char aAddresses[16][4];
    static thread_local char* apAddresses[17];
    static thread_local char* apAliases[1];
    int n = 0;
    // This computer's own name: its network addresses, as Windows gives them (Linux resolves the name to a loopback
    // address, which the game's TCP/IP screen takes for none: "Cannot detect a valid TCP/IP address")
    char szHost[256] = {};
    ifaddrs* pInterfaces = nullptr;
    if (szName && gethostname(szHost, sizeof(szHost) - 1) == 0 && strcasecmp(szName, szHost) == 0 && getifaddrs(&pInterfaces) == 0)
    {
        for (ifaddrs* p = pInterfaces; p && n < 16; p = p->ifa_next)
        {
            if (!p->ifa_addr || p->ifa_addr->sa_family != AF_INET || (p->ifa_flags & IFF_LOOPBACK) || !(p->ifa_flags & IFF_UP))
                continue;
            memcpy(aAddresses[n], &((sockaddr_in*)p->ifa_addr)->sin_addr, 4);
            apAddresses[n] = aAddresses[n];
            ++n;
        }
        freeifaddrs(pInterfaces);
    }
    if (!n)
    {
        addrinfo tHints = {};
        tHints.ai_family = AF_INET;
        addrinfo* pList = nullptr;
        if (!szName || getaddrinfo(szName, nullptr, &tHints, &pList) != 0 || !pList)
        {
            tnWsaError = 11001;   // WSAHOST_NOT_FOUND
            return nullptr;
        }
        for (addrinfo* p = pList; p && n < 16; p = p->ai_next)
        {
            if (p->ai_family != AF_INET)
                continue;
            memcpy(aAddresses[n], &((sockaddr_in*)p->ai_addr)->sin_addr, 4);
            apAddresses[n] = aAddresses[n];
            ++n;
        }
        freeaddrinfo(pList);
    }
    snprintf(aName, sizeof(aName), "%s", szName);
    apAddresses[n] = nullptr;
    apAliases[0] = nullptr;
    tHost.h_name = aName;
    tHost.h_aliases = apAliases;
    tHost.h_addrtype = AF_INET;
    tHost.h_length = 4;
    tHost.h_addr_list = apAddresses;
    return n ? &tHost : nullptr;
}

int IblisWin_getaddrinfo(const char* szNode, const char* szService, const void*, void** ppResult)
{
    // The game asks getaddrinfo only through the Battle.net client's gateway lookup; Crossroads names servers by
    // address. Windows' addrinfo differs from Linux's in field order, so none is made here.
    (void)szNode; (void)szService;
    *ppResult = nullptr;
    return 11001;
}

void IblisWin_freeaddrinfo(void*) {}

} // extern "C"
