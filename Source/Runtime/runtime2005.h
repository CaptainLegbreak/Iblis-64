// Engine-only, forced into every game source file (/FI, CMakeLists.txt): the C runtime functions whose VS 2022
// results differ from the 2005 libcmt 1.14d carries go to the engine's 2005-exact versions (runtime2005.cpp,
// docs/RUNTIME.md). A rename rather than a second definition, so the runtime libraries keep their own for their
// own use; the game's declarations and calls are renamed alike.
#pragma once

// No headers here: a game file that defines offsetof or the like itself must not see the runtime's first. The
// counts are unsigned int, which is size_t on 32-bit Windows.

#define strncmp Iblis2005_strncmp
#define _strnicmp Iblis2005_strnicmp
#define strtol Iblis2005_strtol
#define strtoul Iblis2005_strtoul

#ifdef __cplusplus
extern "C" {
#endif
int __cdecl Iblis2005_strncmp(const char* szFirst, const char* szLast, unsigned int nCount);
int __cdecl Iblis2005_strnicmp(const char* szFirst, const char* szLast, unsigned int nCount);
long __cdecl Iblis2005_strtol(const char* szIn, char** pEnd, int nBase);
unsigned long __cdecl Iblis2005_strtoul(const char* szIn, char** pEnd, int nBase);
#ifdef __cplusplus
}
#endif
