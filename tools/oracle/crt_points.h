// The C runtime functions the game's code calls (docs/RUNTIME.md), for the crt case: their addresses in the
// stock 1.14d Game.exe, which carries its own Visual C++ 2005 libcmt, and the name the engine's runtime (VS 2022,
// the static UCRT and vcruntime) gives the same function. Facts about 1.14d (Iblis Codex's link map, copied once),
// not bytes of it.
//
// Every entry is bound as a plain address: the case calls each one through a thunk that follows the function's own
// convention (cdecl, the x87 register conventions of the __CI* and __ftol2* helpers, the stack conventions of the
// 64-bit arithmetic helpers).
#pragma once

#include "crt_list.h"

namespace replay
{
struct Crt
{
#define REPLAY_CRT_MEMBER(field, va, sym) void* field;
    REPLAY_CRT(REPLAY_CRT_MEMBER)
#undef REPLAY_CRT_MEMBER
};

// Filled by Bind in each runner.
extern Crt gCrt;
}
