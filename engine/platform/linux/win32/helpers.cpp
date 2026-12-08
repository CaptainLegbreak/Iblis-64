// The Linux build's Win32 library (docs/LINUX.md, L3): what Microsoft's compiler and runtime give the Windows link
// by name, which the link lists bind the game's references to (tools/linux_link.py).
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <strings.h>

extern "C" {

// type_info's vtable: the game's RTTI records point at it (gData_006F28F8); nothing calls through it.
const void* iblis_type_info_vftable[4] = {nullptr, nullptr, nullptr, nullptr};

// Microsoft's vector constructor iterator (??_H): COUNT objects of SIZE bytes, each built by CTOR.
void iblis_vector_constructor(void* p, size_t nSize, size_t nCount, void* (*pfCtor)(void*))
{
    for (size_t i = 0; i < nCount; ++i)
        pfCtor((char*)p + i * nSize);
}

// A name the Windows link never needed (its only references are in inline functions MSVC didn't emit, which the
// Linux build emits wherever they are defined): reaching it stops the game with a message.
void iblis_unreachable_linux(void)
{
    fprintf(stderr, "Iblis: a function the Windows build never reaches was called (tools/linux_link.py's report)\n");
    abort();
}

// Microsoft's runtime's _strnicmp, for the names bound to it (the game's own calls go to runtime2005's)
int _strnicmp(const char* a, const char* b, size_t n) { return strncasecmp(a, b, n); }

} // extern "C"

extern "C" {
// Unicode's default constructor closure (??_FUnicode): Unicode(0), its one 2-byte character cleared.
void iblis_unicode_default_closure(unsigned short* p) { *p = 0; }
}
