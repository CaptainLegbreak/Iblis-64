// The Linux build's <string.h> for game files (docs/LINUX.md, "No C library headers in game files"): Microsoft's
// declarations, its own names (_stricmp ...) included, so they agree with the game's own and runtime2005.h's
// renames (strncmp, _strnicmp). The functions are the C library's, or the Linux Win32 library's
// (engine/platform/linux/win32/crt.cpp).
#pragma once
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif
void* __cdecl memcpy(void* pOut, const void* pIn, size_t nSize);
void* __cdecl memmove(void* pOut, const void* pIn, size_t nSize);
void* __cdecl memset(void* pOut, int nValue, size_t nSize);
int __cdecl memcmp(const void* pFirst, const void* pLast, size_t nSize);
void* __cdecl memchr(const void* pIn, int nValue, size_t nSize);
size_t __cdecl strlen(const char* szIn);
char* __cdecl strcpy(char* szOut, const char* szIn);
char* __cdecl strncpy(char* szOut, const char* szIn, size_t nCount);
char* __cdecl strcat(char* szOut, const char* szIn);
char* __cdecl strncat(char* szOut, const char* szIn, size_t nCount);
int __cdecl strcmp(const char* szFirst, const char* szLast);
int __cdecl strncmp(const char* szFirst, const char* szLast, size_t nCount);
char* __cdecl strchr(const char* szIn, int nChar);
char* __cdecl strrchr(const char* szIn, int nChar);
char* __cdecl strstr(const char* szIn, const char* szFind);
size_t __cdecl strspn(const char* szIn, const char* szSet);
size_t __cdecl strcspn(const char* szIn, const char* szSet);
char* __cdecl strpbrk(const char* szIn, const char* szSet);
char* __cdecl strtok(char* szIn, const char* szSet);
int __cdecl _stricmp(const char* szFirst, const char* szLast);
int __cdecl _strnicmp(const char* szFirst, const char* szLast, size_t nCount);
char* __cdecl _strlwr(char* szIn);
#ifdef __cplusplus
}
#endif
