// The Linux build's Win32 library (docs/LINUX.md, L3): shared pieces.
#pragma once
#include <windows.h>
#include <pthread.h>
#include <string>

namespace iblis_win32
{
// Handles: every kernel object the library makes is one of these, behind the HANDLE the game holds.
enum class Kind { File, Event, Thread, Find, Mapping, Process, Module };

struct Object
{
    Kind eKind;
    explicit Object(Kind e) : eKind(e) {}
    virtual ~Object() {}
};

HANDLE NewHandle(Object* pObject);
Object* GetObject(HANDLE h, Kind eKind);
bool IsPseudo(HANDLE h);
void SetError(DWORD nError);
DWORD ErrorFromErrno(int nErrno);

// Paths: the game's are Windows paths. A Linux path /a/b is Z:\a\b (as Wine shows it); a relative path keeps its
// backslashes until here. Lookups ignore case, as Windows' do, when the exact name isn't there.
std::string ToUnix(const char* szWindows);
std::string ToWindows(const std::string& sUnix);

// Text: Windows' 2-byte WCHAR strings and code page 1252 / UTF-8.
std::string Narrow(const WCHAR* wsz);
std::u16string Widen(const char* sz);

// Times
void UnixToFileTime(long long nSeconds, long nNanoseconds, FILETIME* pTime);
}
