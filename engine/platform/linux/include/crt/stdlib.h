// The Linux build's <stdlib.h> for game files (docs/LINUX.md, "No C library headers in game files"): Microsoft's
// declarations in the game's types (long is 32 bits: D2_LONG), so they agree with the game's own declarations and
// with runtime2005.h's and msvc_compat.h's renames, where glibc's would not. The functions are the C library's, or
// the Linux Win32 library's where Microsoft's differ (engine/platform/linux/win32/crt.cpp).
#pragma once
#include <stddef.h>

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#define RAND_MAX 0x7fff
#define _MAX_PATH 260

#ifdef __cplusplus
extern "C" {
#endif
typedef struct { int quot, rem; } div_t;
typedef struct { D2_LONG quot, rem; } ldiv_t;

void* __cdecl malloc(size_t nSize);
void* __cdecl calloc(size_t nCount, size_t nSize);
void* __cdecl realloc(void* pMemory, size_t nSize);
void __cdecl free(void* pMemory);
int __cdecl atoi(const char* szIn);
double __cdecl atof(const char* szIn);
D2_LONG __cdecl strtol(const char* szIn, char** pEnd, int nBase);
D2_ULONG __cdecl strtoul(const char* szIn, char** pEnd, int nBase);
double __cdecl strtod(const char* szIn, char** pEnd);
void __cdecl qsort(void* pBase, size_t nCount, size_t nSize, int(__cdecl* pCompare)(const void*, const void*));
void* __cdecl bsearch(const void* pKey, const void* pBase, size_t nCount, size_t nSize,
                      int(__cdecl* pCompare)(const void*, const void*));
int __cdecl abs(int nValue);
int __cdecl rand(void);
void __cdecl srand(unsigned int nSeed);
ldiv_t __cdecl ldiv(D2_LONG nNumerator, D2_LONG nDenominator);
void __cdecl exit(int nCode);
void __cdecl abort(void);
char* __cdecl getenv(const char* szName);
char* __cdecl _itoa(int nValue, char* szOut, int nRadix);
#ifdef __cplusplus
}
#endif
