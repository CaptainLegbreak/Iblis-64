// The list of the C runtime functions the crt case tests (see crt_points.h): name, 1.14d address, and the
// engine runtime's name for it. Plain C, so engine_crt.c can take the engine runtime's addresses without C++'s
// overloads of strchr, sqrt and the like getting in the way.
#pragma once

#define REPLAY_CRT(X)                                                                                        \
    /* strings and memory */                                                                                 \
    X(strcmp, 0x006957F0, strcmp)                                                                            \
    X(strncmp, 0x00682591, strncmp)                                                                          \
    X(stricmp, 0x006841E9, _stricmp)                                                                         \
    X(strnicmp, 0x00686040, _strnicmp)                                                                       \
    X(strlen, 0x00693860, strlen)                                                                            \
    X(memcmp, 0x006A1629, memcmp)                                                                            \
    X(memset, 0x00681EF0, memset)                                                                            \
    X(memcpy, 0x006829C0, memcpy)                                                                            \
    X(memmove, 0x00683840, memmove)                                                                          \
    X(strncpy, 0x00687330, strncpy)                                                                          \
    X(strncat, 0x00687490, strncat)                                                                          \
    X(strchr, 0x00687740, strchr)                                                                            \
    X(strrchr, 0x00682990, strrchr)                                                                          \
    X(strstr, 0x00686900, strstr)                                                                            \
    X(strpbrk, 0x00686990, strpbrk)                                                                          \
    X(strcspn, 0x00688990, strcspn)                                                                          \
    X(strtok, 0x0068264F, strtok)                                                                            \
    X(strlwr, 0x006864E1, _strlwr)                                                                           \
    X(strupr, 0x006862A2, _strupr)                                                                           \
    X(strrev, 0x00687860, _strrev)                                                                           \
    X(tolower, 0x0068523E, tolower)                                                                          \
    X(toupper, 0x00685385, toupper)                                                                          \
    X(isspace, 0x00687006, isspace)                                                                          \
    X(isdigit, 0x00686F0F, isdigit)                                                                          \
    X(isalpha, 0x00686DA5, isalpha)                                                                          \
    X(isalnum, 0x006870FB, isalnum)                                                                          \
    /* numbers to and from text */                                                                           \
    X(sprintf, 0x006823FD, sprintf)                                                                          \
    X(snprintf, 0x006831DB, _snprintf)                                                                       \
    X(vsprintf, 0x00682DA1, vsprintf)                                                                        \
    X(vsnprintf, 0x00682F22, _vsnprintf)                                                                     \
    X(sscanf, 0x00684BD5, sscanf)                                                                            \
    X(atoi, 0x00681EBB, atoi)                                                                                \
    X(strtol, 0x0068676E, strtol)                                                                            \
    X(strtoul, 0x006867B2, strtoul)                                                                          \
    X(itoa, 0x00687605, _itoa)                                                                               \
    X(ultoa, 0x00687652, _ultoa)                                                                             \
    X(i64toa, 0x006876D7, _i64toa)                                                                           \
    X(ui64toa, 0x00687708, _ui64toa)                                                                         \
    /* sorting, searching, random numbers */                                                                 \
    X(qsort, 0x00685B50, qsort)                                                                              \
    X(bsearch, 0x006881B1, bsearch)                                                                          \
    X(srand, 0x00687454, srand)                                                                              \
    X(rand, 0x00687461, rand)                                                                                \
    /* floating point: the cdecl functions and the x87 intrinsic forms the compiler calls */                 \
    X(floor, 0x00683080, floor)                                                                              \
    X(sqrt, 0x006879D4, sqrt)                                                                                \
    X(pow, 0x00687BD0, pow)                                                                                  \
    X(sin, 0x00688550, sin)                                                                                  \
    X(cos, 0x00688680, cos)                                                                                  \
    X(log, 0x00687A80, log)                                                                                  \
    X(log10, 0x00687E60, log10)                                                                              \
    X(CIsqrt, 0x006879C0, _CIsqrt)                                                                           \
    X(CIpow, 0x00687C10, _CIpow)                                                                             \
    X(CIsin, 0x00688590, _CIsin)                                                                             \
    X(CIcos, 0x006886C0, _CIcos)                                                                             \
    X(CIlog, 0x00687AC0, _CIlog)                                                                             \
    X(CIlog10, 0x00687EA0, _CIlog10)                                                                         \
    X(ftol2, 0x00683006, _ftol2)                                                                             \
    X(ftol2_sse, 0x00682FD0, _ftol2_sse)                                                                     \
    /* 64-bit integer arithmetic the compiler calls */                                                       \
    X(alldiv, 0x00684240, _alldiv)                                                                           \
    X(allmul, 0x00684C60, _allmul)                                                                           \
    X(allrem, 0x00686C70, _allrem)                                                                           \
    X(aulldiv, 0x00686C00, _aulldiv)                                                                         \
    X(alldvrm, 0x006853B0, _alldvrm)                                                                         \
    X(aulldvrm, 0x00686B60, _aulldvrm)                                                                       \
    X(allshr, 0x00686D30, _allshr)                                                                           \
    X(aullshr, 0x00686B40, _aullshr)
