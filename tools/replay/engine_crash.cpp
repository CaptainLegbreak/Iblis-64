// The x64 engine runner's crash report: the faulting address and the frame chain on stderr, for the runner's map
// (replay_engine.map), so the function a differing case stops in can be named. (x64 version of Iblis-Engine's.)
#include <windows.h>
#include <stdio.h>

static LONG CALLBACK ReplayCrash(EXCEPTION_POINTERS* p)
{
    const DWORD code = p->ExceptionRecord->ExceptionCode;
    if (code < 0xC0000000u)
        return EXCEPTION_CONTINUE_SEARCH;
    CONTEXT ctx = *p->ContextRecord;
    fprintf(stderr, "replay crash %08lX at %016llX\n", code, (unsigned long long)ctx.Rip);
    for (int i = 0; i < 24 && ctx.Rip; ++i)
    {
        DWORD64 base = 0;
        RUNTIME_FUNCTION* pFn = RtlLookupFunctionEntry(ctx.Rip, &base, 0);
        if (!pFn)
        {
            ctx.Rip = *(DWORD64*)ctx.Rsp;
            ctx.Rsp += 8;
        }
        else
        {
            void* pHandlerData = 0;
            DWORD64 frame = 0;
            RtlVirtualUnwind(UNW_FLAG_NHANDLER, base, ctx.Rip, pFn, &ctx, &pHandlerData, &frame, 0);
        }
        fprintf(stderr, "replay frame %d return %016llX\n", i, (unsigned long long)ctx.Rip);
    }
    fflush(stderr);
    return EXCEPTION_CONTINUE_SEARCH;
}

void ReplayInstallCrashReport()
{
    AddVectoredExceptionHandler(1, ReplayCrash);
}
