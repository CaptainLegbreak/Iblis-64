// Engine-only: the C runtime functions whose VS 2022 results differ from the Visual C++ 2005 libcmt that the stock
// 1.14d Game.exe carries, rewritten to give the 2005 results bit for bit (docs/RUNTIME.md). Every game source file is
// compiled with runtime2005.h forced in (/FI), which renames its calls to these; the runtime's own copies stay for
// the runtime's own use.
//
// What the crt replay case found (tools/replay/crt_case.cpp, against the player's stock Game.exe):
//   - strncmp: VS 2022 returns -1/0/1; 2005 returns the difference of the first differing bytes (unsigned).
//     Storm's SStrCmp passes that value on.
//   - _strnicmp: 2005 returns -1/0/1 of the lower-cased bytes, where VS 2022 returns their difference.
//   - strtol and strtoul: on overflow of a negative number, 2005 negates the clamped value (strtoul("-0x80000000"
//     ... past ULONG_MAX) gives 1, VS 2022 gives ULONG_MAX).
//   - printf's floating-point formats: VS 2022 rounds exactly and writes two-digit exponents; the UCRT's legacy
//     options (set below, at startup) restore 2005's rounding and three-digit exponents.
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "runtime2005.h"

extern "C" int __cdecl Iblis2005_strncmp(const char* szFirst, const char* szLast, size_t nCount)
{
    if (!nCount)
        return 0;
    const unsigned char* a = (const unsigned char*)szFirst;
    const unsigned char* b = (const unsigned char*)szLast;
    while (--nCount && *a && *a == *b)
    {
        ++a;
        ++b;
    }
    return (int)*a - (int)*b;
}

// 2005's _strnicmp in the "C" locale (the game never changes it): both bytes lower-cased by ASCII rules, the
// result -1, 0 or 1.
extern "C" int __cdecl Iblis2005_strnicmp(const char* szFirst, const char* szLast, size_t nCount)
{
    if (!nCount)
        return 0;
    const unsigned char* a = (const unsigned char*)szFirst;
    const unsigned char* b = (const unsigned char*)szLast;
    int f, l;
    do
    {
        f = *a++;
        if (f >= 'A' && f <= 'Z')
            f += 'a' - 'A';
        l = *b++;
        if (l >= 'A' && l <= 'Z')
            l += 'a' - 'A';
    } while (--nCount && f && f == l);
    return f == l ? 0 : f < l ? -1 : 1;
}

namespace
{
const int kNeg = 0x02, kOverflow = 0x04, kReadDigit = 0x08, kUnsigned = 0x01;

// 2005's strtoxl, the body of strtol and strtoul.
unsigned long StrToXl(const char* szIn, char** pEnd, int nBase, int nFlags)
{
    const unsigned char* p = (const unsigned char*)szIn;
    if (pEnd)
        *pEnd = (char*)szIn;
    unsigned char c = *p++;
    while (isspace(c))
        c = *p++;
    if (c == '-')
    {
        nFlags |= kNeg;
        c = *p++;
    }
    else if (c == '+')
        c = *p++;
    if (nBase < 0 || nBase == 1 || nBase > 36)
        return 0;                                   // *pEnd stays at the start
    if (nBase == 0)
    {
        if (c != '0')
            nBase = 10;
        else if (*p == 'x' || *p == 'X')
            nBase = 16;
        else
            nBase = 8;
    }
    if (nBase == 16 && c == '0' && (*p == 'x' || *p == 'X'))
    {
        ++p;
        c = *p++;
    }
    const unsigned long nMaxVal = ULONG_MAX / nBase;
    unsigned long nNumber = 0;
    for (;;)
    {
        unsigned int nDigit;
        if (isdigit(c))
            nDigit = c - '0';
        else if (isalpha(c))
            nDigit = toupper(c) - 'A' + 10;
        else
            break;
        if (nDigit >= (unsigned int)nBase)
            break;
        nFlags |= kReadDigit;
        if (nNumber < nMaxVal || (nNumber == nMaxVal && nDigit <= ULONG_MAX % nBase))
            nNumber = nNumber * nBase + nDigit;
        else
            nFlags |= kOverflow;
        c = *p++;
    }
    --p;
    if (!(nFlags & kReadDigit))
    {
        if (pEnd)
            p = (const unsigned char*)szIn;
        nNumber = 0;
    }
    else if ((nFlags & kOverflow) ||
             (!(nFlags & kUnsigned) && (((nFlags & kNeg) && nNumber > (unsigned long)LONG_MAX + 1) ||
                                        (!(nFlags & kNeg) && nNumber > (unsigned long)LONG_MAX))))
    {
        errno = ERANGE;
        if (nFlags & kUnsigned)
            nNumber = ULONG_MAX;
        else if (nFlags & kNeg)
            nNumber = (unsigned long)LONG_MAX + 1;
        else
            nNumber = LONG_MAX;
    }
    if (pEnd)
        *pEnd = (char*)p;
    if (nFlags & kNeg)
        nNumber = (unsigned long)(-(long)nNumber);
    return nNumber;
}

// The UCRT's printf options for the C++ translation units: 2005's rounding of %f/%e/%g and its three-digit
// exponents (runtime2005_c.c does the same for the C ones).
struct LegacyPrintf
{
    LegacyPrintf()
    {
        _CRT_INTERNAL_LOCAL_PRINTF_OPTIONS |=
            _CRT_INTERNAL_PRINTF_LEGACY_MSVCRT_COMPATIBILITY | _CRT_INTERNAL_PRINTF_LEGACY_THREE_DIGIT_EXPONENTS;
        _CRT_INTERNAL_LOCAL_PRINTF_OPTIONS &= ~_CRT_INTERNAL_PRINTF_STANDARD_ROUNDING;
    }
};
LegacyPrintf gLegacyPrintf;
}

extern "C" long __cdecl Iblis2005_strtol(const char* szIn, char** pEnd, int nBase)
{
    return (long)StrToXl(szIn, pEnd, nBase, 0);
}

extern "C" unsigned long __cdecl Iblis2005_strtoul(const char* szIn, char** pEnd, int nBase)
{
    return StrToXl(szIn, pEnd, nBase, kUnsigned);
}
