// The Linux engine runner's crash report (docs/LINUX.md, L4): the faulting address and the return addresses on
// stderr, for the program's symbols (llvm-symbolizer, or nm), so the function a differing case stops in can be named.
#include <execinfo.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>
#include <unistd.h>

static void ReplayCrash(int nSignal, siginfo_t* pInfo, void* pContext)
{
    const ucontext_t* p = (const ucontext_t*)pContext;
    fprintf(stderr, "replay crash signal %d at %016llX (address %p)\n", nSignal,
            (unsigned long long)p->uc_mcontext.gregs[REG_RIP], pInfo->si_addr);
    void* a[32];
    const int n = backtrace(a, 32);
    for (int i = 0; i < n; ++i)
        fprintf(stderr, "replay frame %d return %016llX\n", i, (unsigned long long)a[i]);
    fflush(stderr);
    _exit(128 + nSignal);
}

void ReplayInstallCrashReport()
{
    struct sigaction t;
    memset(&t, 0, sizeof(t));
    t.sa_sigaction = ReplayCrash;
    t.sa_flags = SA_SIGINFO;
    sigaction(SIGSEGV, &t, 0);
    sigaction(SIGBUS, &t, 0);
    sigaction(SIGFPE, &t, 0);
    sigaction(SIGILL, &t, 0);
}
