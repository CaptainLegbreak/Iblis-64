// The x64 link's shims (engine-only, docs/X64_LINK.md): import slots the game source names that no x64 library
// provides.
//
// The game declares these __declspec(dllimport), so its calls go through a pointer named __imp_<name>. Each slot
// here points at a function of this file.

#include <intrin.h>

// Kernel32's Interlocked functions: 1.14d imports them; on x64 they are compiler intrinsics, not imports.
extern "C" long __cdecl iblis_InterlockedIncrement(long volatile* p) { return _InterlockedIncrement(p); }
extern "C" long __cdecl iblis_InterlockedDecrement(long volatile* p) { return _InterlockedDecrement(p); }
extern "C" long __cdecl iblis_InterlockedExchange(long volatile* p, long v) { return _InterlockedExchange(p, v); }
extern "C" long __cdecl iblis_InterlockedCompareExchange(long volatile* p, long v, long c)
{
    return _InterlockedCompareExchange(p, v, c);
}
extern "C" void* __imp_InterlockedIncrement = (void*)&iblis_InterlockedIncrement;
extern "C" void* __imp_InterlockedDecrement = (void*)&iblis_InterlockedDecrement;
extern "C" void* __imp_InterlockedExchange = (void*)&iblis_InterlockedExchange;
extern "C" void* __imp_InterlockedCompareExchange = (void*)&iblis_InterlockedCompareExchange;

// Smacker ships as a 32-bit DLL only (Bink and the Intel JPEG Library are x64/video). Until it is replaced
// (docs/X64_VIDEO.md), opening a Smacker file fails (SmackOpen gives 0); the rest are never reached once opening has
// failed, and return 0. x64's caller cleans up the stack, so one function of no arguments stands in for any of them.
extern "C" __int64 __cdecl iblis_video_unavailable() { return 0; }
#define IBLIS_VIDEO(name) extern "C" void* __imp_##name = (void*)&iblis_video_unavailable;
IBLIS_VIDEO(SmackOpen) IBLIS_VIDEO(SmackClose) IBLIS_VIDEO(SmackDoFrame) IBLIS_VIDEO(SmackNextFrame)
IBLIS_VIDEO(SmackToBuffer) IBLIS_VIDEO(SmackWait)
