#include "Fog.h"
#include "D2GameTypes.h"

struct D2ImagehlpModule64Strc;
struct D2ImagehlpSymbol64Strc;
struct D2ImagehlpLine64Strc;
struct D2MiniDumpExceptionInfoStrc;
struct D2MiniDumpUserStreamInfoStrc;
typedef int (__stdcall* FindFileInPathCallbackFn)(int nUnused1, int nUnused2);
typedef int (__stdcall* SymGetModuleInfo64Fn)(void* hProcess, unsigned __int64 qwAddr, D2ImagehlpModule64Strc* pModuleInfo);
typedef int (__stdcall* SymGetSymFromAddr64Fn)(void* hProcess, unsigned __int64 qwAddr, unsigned __int64* pqwDisplacement, D2ImagehlpSymbol64Strc* pSymbol);
typedef int (__stdcall* SymGetLineFromAddr64Fn)(void* hProcess, unsigned __int64 qwAddr, unsigned long* pdwDisplacement, D2ImagehlpLine64Strc* pLine);
typedef int (__stdcall* EnumerateLoadedModules64Fn)(void* hProcess, void* pfnCallback, void* pContext);
typedef int (__stdcall* SymSetSearchPathFn)(void* hProcess, const char* szSearchPath);
typedef int (__stdcall* SymFindFileInPathFn)(void* hProcess, const char* szSearchPath, const char* szFileName,
    void* pId, unsigned int nTwo, unsigned int nThree, unsigned int nFlags, char* szFoundFile,
    FindFileInPathCallbackFn pfnCallback, void* pContext);
typedef unsigned __int64 (__stdcall* SymLoadModule64Fn)(void* hProcess, void* hFile, const char* szImageName,
    const char* szModuleName, unsigned __int64 qwBaseOfDll, unsigned long dwSizeOfDll);
typedef int (__stdcall* SymUnloadModule64Fn)(void* hProcess, unsigned __int64 qwBaseOfDll);
typedef int (__stdcall* StackWalk64Fn)(unsigned long dwMachineType, void* hProcess, void* hThread, void* pStackFrame,
    void* pContextRecord, void* pfnReadMemory, void* pfnFunctionTableAccess, void* pfnGetModuleBase,
    void* pfnTranslateAddress);
typedef int (__stdcall* D2MiniDumpWriteDumpFn)(void* hProcess, unsigned long dwProcessId, void* hFile, int nDumpType, D2MiniDumpExceptionInfoStrc* pExceptionParam, D2MiniDumpUserStreamInfoStrc* pUserStreamParam, void* pCallbackParam);


extern "C" __int64 __cdecl _time64(__int64* pTime);                                                        // 0x0068568B

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(D2CriticalSectionStrc* pLock);         // 0x006CC214

extern D2CriticalSectionStrc gtSymbolLock;                                                         // 0x0098A6F0

extern "C" __declspec(dllimport) void* __stdcall LoadLibraryW(const wchar_t* szFileName); // 0x006CC294

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject); // 0x006CC134

void* gpfnSymGetOptions; // 0x0098A6AC

void* gpfnSymInitialize; // 0x0098A6A8

void* gpfnSymSetOptions; // 0x0098A6B4

extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess(); // 0x006CC13C

extern "C" __declspec(dllimport) unsigned long __stdcall GetProcessId(void* hProcess); // 0x006CC2A0

extern "C" int __cdecl strncpy_s(char* szDest, unsigned int nDestSize, const char* szSource, unsigned int nCount); // 0x006859D2

extern void* ghProcess; // 0x0074C6F0

void* ghDbgHelp; // 0x0098A680

typedef unsigned long (__stdcall* SymGetOptionsFn)();

typedef unsigned long (__stdcall* SymSetOptionsFn)(unsigned long dwOptions);

typedef int (__stdcall* SymInitializeFn)(void* hProcess, const char* szUserSearchPath, int bInvadeProcess);

EnumerateLoadedModules64Fn gpfnEnumerateLoadedModules64; // 0x0098A6A4

StackWalk64Fn gpfnStackWalk64; // 0x0098A6A0

void* gpfnSymFunctionTableAccess64; // 0x0098A698

SymGetLineFromAddr64Fn gpfnSymGetLineFromAddr64; // 0x0098A6E8

void* gpfnSymGetModuleBase64; // 0x0098A69C

SymGetModuleInfo64Fn gpfnSymGetModuleInfo64; // 0x0098A684

SymGetSymFromAddr64Fn gpfnSymGetSymFromAddr64; // 0x0098A68C

void* gpfnSymEnumerateModules64; // 0x0098A688

SymSetSearchPathFn gpfnSymSetSearchPath; // 0x0098A690

SymFindFileInPathFn gpfnSymFindFileInPath; // 0x0098A6EC

SymLoadModule64Fn gpfnSymLoadModule64; // 0x0098A6DC

SymUnloadModule64Fn gpfnSymUnloadModule64; // 0x0098A694

D2MiniDumpWriteDumpFn gpfnMiniDumpWriteDump; // 0x0098A6E0

bool gbSymInitialized; // 0x0098A6B0

char gszSymSearchPath[32768]; // 0x0098A708

static inline size_t StrLCopy(char* szDest, const char* szSource, size_t nSize)
{
    const char* p = szSource;
    if (nSize)
    {
        size_t n = nSize - 1;
        if (n)
        {
            do
            {
                const char c = *p;
                *szDest = c;
                szDest++;
                p++;
                if (!c)
                {
                    break;
                }
            } while (--n);
        }
        if (!n)
        {
            *szDest = 0;
        }
        else
        {
            return p - szSource - 1;
        }
    }
    while (*p++)
    {
    }
    return p - szSource - 1;
}

// 0x00401010
__int64 __cdecl ERRORMANAGER_GetTime64()
{
    return _time64(0);
}

// 0x00401020
static inline bool ERRORMANAGER_SetLogDirectory(const char* szPath)
{
    return StrLCopy(gszLogDirectory, szPath, 0x400) < 0x400 ? true : false;
}

bool sub_M123_Emit_00401020(const char* szPath)
{
    return ERRORMANAGER_SetLogDirectory(szPath);
}

// 0x00401A60
void __cdecl ERRORMANAGER_UnlockSymbols()
{
    LeaveCriticalSection(&gtSymbolLock);
}

// 0x00401B00
bool __cdecl ERRORMANAGER_LoadDbgHelp()
{
    if (ghDbgHelp)
    {
        return true;
    }
    void* hModule = LoadLibraryW(L"DbgHelp.dll");
    if (!hModule)
    {
        return false;
    }
    if (!(gpfnEnumerateLoadedModules64 = (EnumerateLoadedModules64Fn)GetProcAddress(hModule, "EnumerateLoadedModules64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnStackWalk64 = (StackWalk64Fn)GetProcAddress(hModule, "StackWalk64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymFunctionTableAccess64 = GetProcAddress(hModule, "SymFunctionTableAccess64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymGetLineFromAddr64 = (SymGetLineFromAddr64Fn)GetProcAddress(hModule, "SymGetLineFromAddr64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymGetModuleBase64 = GetProcAddress(hModule, "SymGetModuleBase64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymGetModuleInfo64 = (SymGetModuleInfo64Fn)GetProcAddress(hModule, "SymGetModuleInfo64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymGetOptions = GetProcAddress(hModule, "SymGetOptions")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymGetSymFromAddr64 = (SymGetSymFromAddr64Fn)GetProcAddress(hModule, "SymGetSymFromAddr64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymInitialize = GetProcAddress(hModule, "SymInitialize")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymCleanup = GetProcAddress(hModule, "SymCleanup")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymSetOptions = GetProcAddress(hModule, "SymSetOptions")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymEnumerateModules64 = GetProcAddress(hModule, "SymEnumerateModules64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymSetSearchPath = (SymSetSearchPathFn)GetProcAddress(hModule, "SymSetSearchPath")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymFindFileInPath = (SymFindFileInPathFn)GetProcAddress(hModule, "SymFindFileInPath")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymLoadModule64 = (SymLoadModule64Fn)GetProcAddress(hModule, "SymLoadModule64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymUnloadModule64 = (SymUnloadModule64Fn)GetProcAddress(hModule, "SymUnloadModule64")))
    {
        CloseHandle(hModule);
        return false;
    }
    gpfnMiniDumpWriteDump = (D2MiniDumpWriteDumpFn)GetProcAddress(hModule, gszMiniDumpWriteDump);
    ghDbgHelp = hModule;
    return true;
}

// 0x00401C80
void __cdecl ERRORMANAGER_FreeDbgHelp()
{
    if (gbSymInitialized)
    {
        if (ghDbgHelp)
        {
            FreeLibrary(ghDbgHelp);
            ghDbgHelp = 0;
        }
    }
}

// 0x00401CB0
bool __cdecl ERRORMANAGER_InitSymbols()
{
    char szPath[0x8000];

    if (gbSymInitialized)
    {
        return true;
    }

    if (!ghDbgHelp)
    {
        return false;
    }

    if (!gpfnSymSetOptions)
    {
        return false;
    }

    if (!gpfnSymInitialize)
    {
        return false;
    }

    ((SymSetOptionsFn)gpfnSymSetOptions)(((SymGetOptionsFn)gpfnSymGetOptions)() | 0x214);

    if (!gszSymSearchPath[0])
    {
        GetModuleFileNameA(0, szPath, sizeof(szPath));
        szPath[sizeof(szPath) - 1] = 0;
        char* pSlash = strrchr(szPath, 0x5C);
        if (pSlash)
        {
            *pSlash = 0;
        }
    }
    else
    {
        strncpy_s(szPath, sizeof(szPath), gszSymSearchPath, (unsigned int)-1);
    }

    if (ghProcess == (void*)-1)
    {
        ghProcess = GetCurrentProcess();
    }

    if (!((SymInitializeFn)gpfnSymInitialize)(ghProcess, szPath, GetProcessId(ghProcess) != 0))
    {
        return false;
    }

    gbSymInitialized = true;
    return true;
}

// 0x00401DD0
void __cdecl ERRORMANAGER_CleanupSymbols()
{
    if (gbSymInitialized)
    {
        ((SymCleanupFn)gpfnSymCleanup)(ghProcess);
        gbSymInitialized = false;
    }
}

extern "C" const char gszMiniDumpWriteDump[24] = "MiniDumpWriteDump\0\0\0L\x01"; // 0x006FFB94

extern void* ghProcess = (void*)0xFFFFFFFF; // 0x0074C6F0
