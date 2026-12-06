// The engine runner's crash report (kept apart from the game headers, which windows.h conflicts with).
#include <windows.h>
#include <stdio.h>

// A crash in a case: the faulting address and the frame chain's return addresses on stderr, for the runner's map
// (replay_engine.map), so the function a differing case stops in can be named.
static LONG CALLBACK ReplayCrash(EXCEPTION_POINTERS* p)
{
    const DWORD code = p->ExceptionRecord->ExceptionCode;
    if (code < 0xC0000000u)
        return EXCEPTION_CONTINUE_SEARCH;
    fprintf(stderr, "replay crash %08lX at %08lX\n", code, (unsigned long)p->ContextRecord->Eip);
    const DWORD* ebp = (const DWORD*)p->ContextRecord->Ebp;
    for (int i = 0; i < 24 && ebp && !IsBadReadPtr(ebp, 8); ++i, ebp = (const DWORD*)ebp[0])
        fprintf(stderr, "replay frame %d return %08lX\n", i, (unsigned long)ebp[1]);
    fflush(stderr);
    return EXCEPTION_CONTINUE_SEARCH;
}

void ReplayInstallCrashReport()
{
    AddVectoredExceptionHandler(1, ReplayCrash);
}
