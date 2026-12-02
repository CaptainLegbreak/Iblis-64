/* The engine runner's side of the crt case: the addresses of the functions crt_list.h names, in the engine's own
   runtime (VS 2022: the static UCRT and vcruntime), as the game's code compiled by VS 2022 reaches them. In C, so
   each name is the one runtime function and not a C++ overload. */
#include <ctype.h>
#include <math.h>
#include <search.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "crt_list.h"

/* The helpers the compiler calls for x87 intrinsics, float-to-integer conversion and 64-bit arithmetic. */
void __cdecl _CIsqrt(void);
void __cdecl _CIpow(void);
void __cdecl _CIsin(void);
void __cdecl _CIcos(void);
void __cdecl _CIlog(void);
void __cdecl _CIlog10(void);
void __cdecl _ftol2(void);
void __cdecl _ftol2_sse(void);
void __cdecl _alldiv(void);
void __cdecl _allmul(void);
void __cdecl _allrem(void);
void __cdecl _aulldiv(void);
void __cdecl _alldvrm(void);
void __cdecl _aulldvrm(void);
void __cdecl _allshr(void);
void __cdecl _aullshr(void);

#define REPLAY_CRT_ADDRESS(field, va, sym) (void*)&sym,
void* const gReplayEngineCrt[] = {REPLAY_CRT(REPLAY_CRT_ADDRESS) 0};

