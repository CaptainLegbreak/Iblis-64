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

// Bink, Smacker and the Intel JPEG Library ship as 32-bit DLLs only. Until PLAN step 5 replaces them (docs/PLAN.md),
// opening a movie fails (BinkOpen and SmackOpen give 0) and a screenshot's JPEG encoder reports an error. The rest
// are never reached once opening has failed, and return 0. x64's caller cleans up the stack, so one function of no
// arguments stands in for any of them.
extern "C" __int64 __cdecl iblis_video_unavailable() { return 0; }
extern "C" __int64 __cdecl iblis_jpeg_unavailable() { return -1; }  // not IJL_OK (0)
#define IBLIS_VIDEO(name) extern "C" void* __imp_##name = (void*)&iblis_video_unavailable;
IBLIS_VIDEO(BinkOpen) IBLIS_VIDEO(BinkClose) IBLIS_VIDEO(BinkCopyToBuffer) IBLIS_VIDEO(BinkDDSurfaceType)
IBLIS_VIDEO(BinkDoFrame) IBLIS_VIDEO(BinkNextFrame) IBLIS_VIDEO(BinkOpenDirectSound) IBLIS_VIDEO(BinkSetSoundSystem)
IBLIS_VIDEO(BinkWait)
IBLIS_VIDEO(SmackOpen) IBLIS_VIDEO(SmackClose) IBLIS_VIDEO(SmackDoFrame) IBLIS_VIDEO(SmackNextFrame)
IBLIS_VIDEO(SmackToBuffer) IBLIS_VIDEO(SmackWait)
extern "C" void* __imp_ijlInit = (void*)&iblis_jpeg_unavailable;
extern "C" void* __imp_ijlWrite = (void*)&iblis_jpeg_unavailable;
extern "C" void* __imp_ijlFree = (void*)&iblis_jpeg_unavailable;
