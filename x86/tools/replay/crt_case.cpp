// The crt case (docs/RUNTIME.md): every C runtime function the game's code calls, run on the inputs the game passes
// and on sweeps around them, once through the stock Game.exe's own 2005 libcmt (the oracle) and once through the
// engine's VS 2022 runtime (the engine runner). Results are printed exactly: integers in hex, doubles as their bits,
// strings and buffers byte for byte.
#include "crt_points.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

namespace
{
const replay::Crt& C = replay::gCrt;

typedef int(__cdecl* PCmp)(const char*, const char*);
typedef int(__cdecl* PNCmp)(const char*, const char*, size_t);
typedef size_t(__cdecl* PLen)(const char*);
typedef int(__cdecl* PMemCmp)(const void*, const void*, size_t);
typedef void*(__cdecl* PMemSet)(void*, int, size_t);
typedef void*(__cdecl* PMemCpy)(void*, const void*, size_t);
typedef char*(__cdecl* PNCpy)(char*, const char*, size_t);
typedef char*(__cdecl* PChr)(const char*, int);
typedef char*(__cdecl* PStr)(const char*, const char*);
typedef size_t(__cdecl* PSpn)(const char*, const char*);
typedef char*(__cdecl* PTok)(char*, const char*);
typedef char*(__cdecl* PInPlace)(char*);
typedef int(__cdecl* PCtype)(int);
typedef int(__cdecl* PSprintf)(char*, const char*, ...);
typedef int(__cdecl* PSnprintf)(char*, size_t, const char*, ...);
typedef int(__cdecl* PVsprintf)(char*, const char*, va_list);
typedef int(__cdecl* PVsnprintf)(char*, size_t, const char*, va_list);
typedef int(__cdecl* PSscanf)(const char*, const char*, ...);
typedef int(__cdecl* PAtoi)(const char*);
typedef long(__cdecl* PStrtol)(const char*, char**, int);
typedef unsigned long(__cdecl* PStrtoul)(const char*, char**, int);
typedef char*(__cdecl* PItoa)(int, char*, int);
typedef char*(__cdecl* PUltoa)(unsigned long, char*, int);
typedef char*(__cdecl* PI64toa)(__int64, char*, int);
typedef char*(__cdecl* PUi64toa)(unsigned __int64, char*, int);
typedef void(__cdecl* PQsort)(void*, size_t, size_t, int(__cdecl*)(const void*, const void*));
typedef void*(__cdecl* PBsearch)(const void*, const void*, size_t, size_t, int(__cdecl*)(const void*, const void*));
typedef void(__cdecl* PSrand)(unsigned int);
typedef int(__cdecl* PRand)();
typedef double(__cdecl* PD1)(double);
typedef double(__cdecl* PD2)(double, double);
typedef __int64(__stdcall* P64)(__int64, __int64);

unsigned long long Bits(double d)
{
    unsigned long long u;
    memcpy(&u, &d, sizeof(u));
    return u;
}

double FromBits(unsigned long long u)
{
    double d;
    memcpy(&d, &u, sizeof(d));
    return d;
}

unsigned short ControlWord()
{
    unsigned short cw;
    __asm fnstcw cw
    return cw;
}

unsigned short StatusWord()
{
    unsigned short sw;
    __asm fnstsw sw
    return sw;
}

// The x87 intrinsic forms: argument(s) on the x87 stack, the result in st(0).
double CallCI1(void* fn, double x)
{
    double r;
    __asm {
        fld x
        call fn
        fstp r
    }
    return r;
}

double CallCI2(void* fn, double x, double y)
{
    double r;
    __asm {
        fld x
        fld y
        call fn
        fstp r
    }
    return r;
}

// __ftol2 and __ftol2_sse: the value in st(0) (popped), the result in edx:eax (__ftol2_sse sets eax only; edx is
// cleared first so the high half reads 0 where the helper leaves it alone).
unsigned long long CallFtol(void* fn, double x)
{
    unsigned int lo, hi;
    __asm {
        fld x
        xor edx, edx
        call fn
        mov lo, eax
        mov hi, edx
    }
    return (unsigned long long)hi << 32 | lo;
}

// __alldvrm and __aulldvrm: the quotient in edx:eax, the remainder in ebx:ecx.
void CallDvrm(void* fn, __int64 a, __int64 b, __int64* q, __int64* r)
{
    unsigned int ql, qh, rl, rh;
    unsigned int aLo = (unsigned int)a, aHi = (unsigned int)(a >> 32), bLo = (unsigned int)b, bHi = (unsigned int)(b >> 32);
    __asm {
        push ebx
        push bHi
        push bLo
        push aHi
        push aLo
        call fn
        mov ql, eax
        mov qh, edx
        mov rl, ecx
        mov rh, ebx
        pop ebx
    }
    *q = (__int64)((unsigned long long)qh << 32 | ql);
    *r = (__int64)((unsigned long long)rh << 32 | rl);
}

// __allshr and __aullshr: the value in edx:eax, the count in cl.
unsigned long long CallShift(void* fn, unsigned long long v, int n)
{
    unsigned int lo = (unsigned int)v, hi = (unsigned int)(v >> 32);
    __asm {
        mov eax, lo
        mov edx, hi
        mov ecx, n
        call fn
        mov lo, eax
        mov hi, edx
    }
    return (unsigned long long)hi << 32 | lo;
}

unsigned int gX = 0x9E3779B9;                       // the case's own generator, for sweep inputs
unsigned int Next()
{
    gX ^= gX << 13;
    gX ^= gX >> 17;
    gX ^= gX << 5;
    return gX;
}

void PrintBuf(const char* szWhat, const unsigned char* p, int n)
{
    printf("%s", szWhat);
    for (int i = 0; i < n; ++i)
        printf(" %02X", p[i]);
    printf("\n");
}

// The fp environment the runtime starts the game with: precision and rounding decide every x87 result.
void Environment()
{
    printf("crt env fpu cw %04X sw %04X\n", ControlWord(), StatusWord() & 0x3F);
}

const char* const kStrings[] = {"", "a", "A", "abc", "ABC", "abd", "ab", "abcd", "Abc", "aBc", "z", "Z", "[", "_", "`",
                                "\x7F", "\x80", "\xFF", "\xE9t\xE9", "\xC9T\xC9", "hello world", "Hello World",
                                "hello", "hellO", "a b", "a\tb", "123", "0123", "-12", "+7", "0x1F", "data\\global",
                                "Data\\Global\\Excel", "DATA\\GLOBAL\\EXCEL", "item", "items", "Item", "itEm"};
const int kNumStrings = sizeof(kStrings) / sizeof(kStrings[0]);

void Strings()
{
    for (int i = 0; i < kNumStrings; ++i)
        for (int j = 0; j < kNumStrings; ++j)
        {
            const char* a = kStrings[i];
            const char* b = kStrings[j];
            printf("crt cmp %d %d strcmp %d stricmp %d", i, j, ((PCmp)C.strcmp)(a, b), ((PCmp)C.stricmp)(a, b));
            for (size_t n = 0; n <= 4; ++n)
                printf(" n%u %d %d", (unsigned)n, ((PNCmp)C.strncmp)(a, b, n), ((PNCmp)C.strnicmp)(a, b, n));
            const size_t la = strlen(a) + 1, lb = strlen(b) + 1;
            printf(" memcmp %d\n", ((PMemCmp)C.memcmp)(a, b, la < lb ? la : lb));
        }
    for (int i = 0; i < kNumStrings; ++i)
    {
        const char* s = kStrings[i];
        printf("crt str %d strlen %u", i, (unsigned)((PLen)C.strlen)(s));
        const int kChars[] = {0, 'a', 'b', 'l', 'o', ' ', '\\', 0xFF, -1, 0x1FF, 'A'};
        for (int k = 0; k < (int)(sizeof(kChars) / sizeof(kChars[0])); ++k)
        {
            const char* p = ((PChr)C.strchr)(s, kChars[k]);
            const char* q = ((PChr)C.strrchr)(s, kChars[k]);
            printf(" c%d %d %d", kChars[k], p ? (int)(p - s) : -1, q ? (int)(q - s) : -1);
        }
        for (int j = 0; j < kNumStrings; ++j)
        {
            const char* p = ((PStr)C.strstr)(s, kStrings[j]);
            const char* q = ((PStr)C.strpbrk)(s, kStrings[j]);
            printf(" s%d %d %d %u", j, p ? (int)(p - s) : -1, q ? (int)(q - s) : -1,
                   (unsigned)((PSpn)C.strcspn)(s, kStrings[j]));
        }
        char buf[64];
        strcpy(buf, s);
        ((PInPlace)C.strlwr)(buf);
        printf(" lwr %s", buf);
        strcpy(buf, s);
        ((PInPlace)C.strupr)(buf);
        printf(" upr %s", buf);
        strcpy(buf, s);
        ((PInPlace)C.strrev)(buf);
        printf(" rev %s\n", buf);
    }
    for (int i = 0; i < kNumStrings; ++i)
        for (size_t n = 0; n <= 12; n += 3)
        {
            unsigned char buf[24];
            memset(buf, 0xCC, sizeof(buf));
            ((PNCpy)C.strncpy)((char*)buf, kStrings[i], n);
            PrintBuf("crt strncpy", buf, 16);
            memset(buf, 0xCC, sizeof(buf));
            strcpy((char*)buf, "ab");
            ((PNCpy)C.strncat)((char*)buf, kStrings[i], n);
            PrintBuf("crt strncat", buf, 20);
        }
    const char* const kTok[] = {"a,b,,c", ",,x,y,", "one two\tthree", "", ",,,", "k=v;k2=v2", "  lead"};
    for (int i = 0; i < (int)(sizeof(kTok) / sizeof(kTok[0])); ++i)
    {
        char buf[64];
        strcpy(buf, kTok[i]);
        printf("crt strtok %d", i);
        for (char* t = ((PTok)C.strtok)(buf, ", \t;="); t; t = ((PTok)C.strtok)(0, ", \t;="))
            printf(" [%s]@%d", t, (int)(t - buf));
        printf("\n");
    }
    for (int c = -200; c < 400; ++c)
        printf("crt case %d %d %d\n", c, ((PCtype)C.tolower)(c), ((PCtype)C.toupper)(c));
    for (int c = -1; c < 256; ++c)
        printf("crt ctype %d %X %X %X %X\n", c, ((PCtype)C.isspace)(c), ((PCtype)C.isdigit)(c), ((PCtype)C.isalpha)(c),
               ((PCtype)C.isalnum)(c));
}

// memcpy and memmove on separate and overlapping buffers, both directions, every small offset and size.
void Memory()
{
    unsigned char buf[96];
    for (int n = 0; n <= 40; ++n)
        for (int d = -9; d <= 9; ++d)
            for (int fn = 0; fn < 2; ++fn)
            {
                for (int i = 0; i < 96; ++i)
                    buf[i] = (unsigned char)i;
                ((PMemCpy)(fn ? C.memmove : C.memcpy))(buf + 24 + d, buf + 24, n);
                char sz[48];
                sprintf(sz, "crt %s n %d d %d", fn ? "memmove" : "memcpy", n, d);
                PrintBuf(sz, buf + 12, 64);
            }
    for (int n = 0; n <= 40; ++n)
        for (int o = 0; o < 4; ++o)
        {
            memset(buf, 0xCC, sizeof(buf));
            ((PMemSet)C.memset)(buf + o, 0x5A ^ n, n);
            PrintBuf("crt memset", buf, 48);
        }
}

void Format()
{
    char buf[1024];                                 // %f of 1e300 is 300-odd characters
    const int kInts[] = {0, 1, -1, 7, 42, 100, 255, -128, 1000, 65535, 0x7FFFFFFF, (int)0x80000000, -2147483647, 123456789};
    const char* const kFormats[] = {"%d", "%i", "%u", "%x", "%X", "%o", "%c", "%5d", "%-5d|", "%05d", "%+d", "% d", "%02d",
                                    "%08X", "%#x", "%.3d", "%ld", "%lu", "%hd", "%hu", "%hhd", "%3.2d", "%*d"};
    for (int f = 0; f < (int)(sizeof(kFormats) / sizeof(kFormats[0])); ++f)
        for (int i = 0; i < (int)(sizeof(kInts) / sizeof(kInts[0])); ++i)
        {
            memset(buf, 0xCC, sizeof(buf));
            int r;
            if (!strcmp(kFormats[f], "%*d"))
                r = ((PSprintf)C.sprintf)(buf, kFormats[f], 6, kInts[i]);
            else
                r = ((PSprintf)C.sprintf)(buf, kFormats[f], kInts[i]);
            printf("crt sprintf %s %d -> %d [%s]\n", kFormats[f], kInts[i], r, buf);
        }
    const char* const kStr[] = {"", "x", "hello", "Data\\Global\\Excel\\Items.txt"};
    const char* const kSFormats[] = {"%s", "%10s|", "%-10s|", "%.3s", "%s%s", "%c%c"};
    for (int f = 0; f < (int)(sizeof(kSFormats) / sizeof(kSFormats[0])); ++f)
        for (int i = 0; i < 4; ++i)
        {
            int r;
            if (f == 5)
                r = ((PSprintf)C.sprintf)(buf, kSFormats[f], 'a' + i, 'Z');
            else
                r = ((PSprintf)C.sprintf)(buf, kSFormats[f], kStr[i], kStr[3 - i]);
            printf("crt sprintf %s %d -> %d [%s]\n", kSFormats[f], i, r, buf);
        }
    // The float formats the game uses (cache statistics: %.2f, %3.2f) and the rest, on the case's values.
    const double kD[] = {0.0, -0.0, 0.5, 1.0, 1.005, 1.015, 2.5, 3.14159265358979, 99.995, 100.0, 1e-5, 123456.789,
                         1e15, 1e16, 1e17, 1e22, 1e300, 5e-324, 0.1, 0.3, 2.675, 1.45, -1.5, 1.0 / 3.0, 4.35, 0.125};
    const char* const kDFormats[] = {"%.2f", "%3.2f", "%f", "%g", "%e", "%.0f", "%.10f", "%.17g", "%G", "%E", "%10.4f"};
    for (int f = 0; f < (int)(sizeof(kDFormats) / sizeof(kDFormats[0])); ++f)
        for (int i = 0; i < (int)(sizeof(kD) / sizeof(kD[0])); ++i)
        {
            const int r = ((PSprintf)C.sprintf)(buf, kDFormats[f], kD[i]);
            printf("crt sprintf %s %016llX -> %d [%s]\n", kDFormats[f], Bits(kD[i]), r, buf);
        }
    for (int i = 0; i < 2000; ++i)
    {
        const double d = (double)(int)Next() / (double)(1 + (Next() & 0xFFFF));
        ((PSprintf)C.sprintf)(buf, "%.2f %g %f", d, d, d);
        printf("crt sprintf sweep %016llX [%s]\n", Bits(d), buf);
    }
    // Truncation: _snprintf and _vsnprintf at and around the length.
    for (size_t n = 0; n <= 8; ++n)
    {
        memset(buf, 0xCC, 16);
        const int r = ((PSnprintf)C.snprintf)(buf, n, "%s-%d", "abc", 42);
        printf("crt snprintf %u -> %d", (unsigned)n, r);
        PrintBuf("", (unsigned char*)buf, 12);
    }
}

int VsprintfThrough(void* fn, char* buf, const char* fmt, ...)
{
    va_list va;
    va_start(va, fmt);
    const int r = ((PVsprintf)fn)(buf, fmt, va);
    va_end(va);
    return r;
}

int VsnprintfThrough(void* fn, char* buf, size_t n, const char* fmt, ...)
{
    va_list va;
    va_start(va, fmt);
    const int r = ((PVsnprintf)fn)(buf, n, fmt, va);
    va_end(va);
    return r;
}

void FormatV()
{
    char buf[128];
    int r = VsprintfThrough(C.vsprintf, buf, "%s:%d:%08X:%c", "file.cpp", 1234, 0xBEEF, 'q');
    printf("crt vsprintf -> %d [%s]\n", r, buf);
    for (size_t n = 0; n <= 10; ++n)
    {
        memset(buf, 0xCC, 16);
        r = VsnprintfThrough(C.vsnprintf, buf, n, "%s %u", "log", 77u);
        printf("crt vsnprintf %u -> %d", (unsigned)n, r);
        PrintBuf("", (unsigned char*)buf, 12);
    }
}

void Parse()
{
    const char* const kIn[] = {"0", "1", "-1", "+1", " 42", "\t-17x", "2147483647", "2147483648", "-2147483648",
                               "-2147483649", "4294967295", "4294967296", "99999999999", "0x1F", "0X1f", "017", "08",
                               "", " ", "-", "+", "abc", "12abc", "1e3", "3.7", "-0", "  +0x", "0xFFFFFFFF", "-0x10",
                               "z", "Z", "zz", "1z", "\n\v\f\r 9"};
    for (int i = 0; i < (int)(sizeof(kIn) / sizeof(kIn[0])); ++i)
    {
        printf("crt parse %d atoi %d", i, ((PAtoi)C.atoi)(kIn[i]));
        const int kBases[] = {0, 10, 16, 8, 2, 36};
        for (int b = 0; b < 6; ++b)
        {
            char* e1 = 0;
            char* e2 = 0;
            const long l = ((PStrtol)C.strtol)(kIn[i], &e1, kBases[b]);
            const unsigned long u = ((PStrtoul)C.strtoul)(kIn[i], &e2, kBases[b]);
            printf(" b%d %ld@%d %lu@%d", kBases[b], l, (int)(e1 - kIn[i]), u, (int)(e2 - kIn[i]));
        }
        int a = -7, b = -7;
        unsigned int x = 7;
        char s[32] = "-";
        const int n1 = ((PSscanf)C.sscanf)(kIn[i], "%d", &a);
        const int n2 = ((PSscanf)C.sscanf)(kIn[i], "%x", &x);
        const int n3 = ((PSscanf)C.sscanf)(kIn[i], "%d%s", &b, s);
        printf(" sscanf %d %d %d %X %d %d [%s]\n", n1, a, n2, x, n3, b, s);
    }
    const char* const kScan[] = {"127.0.0.1:6112", "10 20 30", "v=1.10", "1,2", "LOG 5 x"};
    for (int i = 0; i < 5; ++i)
    {
        int a = -1, b = -1, c = -1, d = -1, e = -1;
        const int n = ((PSscanf)C.sscanf)(kScan[i], "%d.%d.%d.%d:%d", &a, &b, &c, &d, &e);
        printf("crt sscanf ip %d -> %d %d %d %d %d %d\n", i, n, a, b, c, d, e);
    }
    char buf[80];
    const int kV[] = {0, 1, -1, 10, -10, 255, 0x7FFFFFFF, (int)0x80000000, 123456789, -987654321};
    const int kB[] = {10, 16, 2, 8, 36};
    for (int i = 0; i < 10; ++i)
        for (int b = 0; b < 5; ++b)
        {
            printf("crt itoa %d %d [%s]", kV[i], kB[b], ((PItoa)C.itoa)(kV[i], buf, kB[b]));
            printf(" [%s]", ((PUltoa)C.ultoa)((unsigned long)kV[i], buf, kB[b]));
            printf(" [%s]", ((PI64toa)C.i64toa)((__int64)kV[i] * 1000003, buf, kB[b]));
            printf(" [%s]\n", ((PUi64toa)C.ui64toa)((unsigned __int64)(unsigned)kV[i] << 20, buf, kB[b]));
        }
}

// qsort: the order of equal keys is the algorithm's own, so arrays with many ties, element sizes the game sorts
// (4, 8 and record-sized), and the comparators' shapes the game uses (priority with ties).
struct Elem12
{
    int nKey;
    int nIndex;
    int nPad;
};

int __cdecl CompareInt(const void* a, const void* b)
{
    const int x = *(const int*)a, y = *(const int*)b;
    return x < y ? -1 : x != y;
}

int __cdecl CompareElem(const void* a, const void* b)
{
    const Elem12* x = (const Elem12*)a;
    const Elem12* y = (const Elem12*)b;
    if (x->nKey < y->nKey)
        return -1;
    return x->nKey != y->nKey;
}

int __cdecl CompareEvery(const void*, const void*)
{
    return 0;
}

void Sorting()
{
    const int kSizes[] = {0, 1, 2, 3, 7, 8, 9, 16, 17, 31, 64, 100, 257, 1000};
    const int kRanges[] = {1, 2, 3, 10, 1000000};
    for (int s = 0; s < (int)(sizeof(kSizes) / sizeof(kSizes[0])); ++s)
        for (int k = 0; k < 5; ++k)
            for (int pattern = 0; pattern < 4; ++pattern)
            {
                static Elem12 a[1000];
                const int n = kSizes[s];
                for (int i = 0; i < n; ++i)
                {
                    const int r = (int)(Next() % kRanges[k]);
                    a[i].nKey = pattern == 0 ? r : pattern == 1 ? i / 3 : pattern == 2 ? (n - i) / 2 : (i & 1) * r;
                    a[i].nIndex = i;
                    a[i].nPad = 0;
                }
                ((PQsort)C.qsort)(a, n, sizeof(Elem12), CompareElem);
                printf("crt qsort n %d range %d pattern %d:", n, kRanges[k], pattern);
                for (int i = 0; i < n; ++i)
                    printf(" %d", a[i].nIndex);
                printf("\n");
            }
    for (int n = 0; n <= 40; n += 5)
    {
        Elem12 a[40];
        for (int i = 0; i < n; ++i)
            a[i].nKey = 0, a[i].nIndex = i, a[i].nPad = 0;
        ((PQsort)C.qsort)(a, n, sizeof(Elem12), CompareEvery);
        printf("crt qsort all-equal %d:", n);
        for (int i = 0; i < n; ++i)
            printf(" %d", a[i].nIndex);
        printf("\n");
    }
    int v[300];
    for (int i = 0; i < 300; ++i)
        v[i] = (int)(Next() % 50) * 2;
    ((PQsort)C.qsort)(v, 300, sizeof(int), CompareInt);
    for (int key = -1; key <= 101; ++key)
    {
        const int* p = (const int*)((PBsearch)C.bsearch)(&key, v, 300, sizeof(int), CompareInt);
        printf("crt bsearch %d %d\n", key, p ? (int)(p - v) : -1);
    }
}

void Random()
{
    const unsigned int kSeeds[] = {0, 1, 2, 42, 0x7FFFFFFF, 0xFFFFFFFF, 1234567, 0x12345678};
    for (int s = 0; s < 8; ++s)
    {
        ((PSrand)C.srand)(kSeeds[s]);
        printf("crt rand %08X:", kSeeds[s]);
        for (int i = 0; i < 64; ++i)
            printf(" %d", ((PRand)C.rand)());
        printf("\n");
    }
}

// The doubles every float function is run on: specials, the game's own inputs and sweeps.
void FloatInputs(void (*pfn)(double))
{
    const unsigned long long kSpecial[] = {0x0000000000000000ull, 0x8000000000000000ull, 0x7FF0000000000000ull,
                                           0xFFF0000000000000ull, 0x7FF8000000000000ull, 0xFFF8000000000000ull,
                                           0x0000000000000001ull, 0x000FFFFFFFFFFFFFull, 0x0010000000000000ull,
                                           0x7FEFFFFFFFFFFFFFull, 0x3FF0000000000000ull, 0xBFF0000000000000ull};
    for (int i = 0; i < (int)(sizeof(kSpecial) / sizeof(kSpecial[0])); ++i)
        pfn(FromBits(kSpecial[i]));
    for (int i = -40; i <= 40; ++i)
        pfn(i * 0.25);
    for (int i = 0; i <= 2048; ++i)                        // angles, as Env.cpp's day cycle passes them
        pfn(i * (6.283185307179586 / 2048.0));
    for (int i = 0; i < 4000; ++i)
    {
        const int e = (int)(Next() % 80) - 40;
        double d = (double)Next() / 4294967296.0 + (Next() & 1 ? 0.0 : (double)(Next() & 0xFFF));
        for (int k = 0; k < (e < 0 ? -e : e); ++k)
            d = e < 0 ? d * 0.5 : d * 2.0;
        pfn(Next() & 1 ? -d : d);
    }
    for (int i = 0; i < 400; ++i)
        pfn(FromBits(((unsigned long long)Next() << 32) | Next()));
}

void PrintD1(const char* szName, void* pfnC, void* pfnCI, double x)
{
    const double r = ((PD1)pfnC)(x);
    printf("crt %s %016llX %016llX", szName, Bits(x), Bits(r));
    if (pfnCI)
        printf(" ci %016llX", Bits(CallCI1(pfnCI, x)));
    printf(" cw %04X\n", ControlWord());
}

void OneSqrt(double x) { PrintD1("sqrt", C.sqrt, C.CIsqrt, x); }
void OneSin(double x) { PrintD1("sin", C.sin, C.CIsin, x); }
void OneCos(double x) { PrintD1("cos", C.cos, C.CIcos, x); }
void OneLog(double x) { PrintD1("log", C.log, C.CIlog, x); }
void OneLog10(double x) { PrintD1("log10", C.log10, C.CIlog10, x); }
void OneFloor(double x) { PrintD1("floor", C.floor, 0, x); }

void OneFtol(double x)
{
    printf("crt ftol %016llX %016llX sse %08X\n", Bits(x), CallFtol(C.ftol2, x),
           (unsigned int)CallFtol(C.ftol2_sse, x));
}

void Floats()
{
    FloatInputs(OneSqrt);
    FloatInputs(OneSin);
    FloatInputs(OneCos);
    FloatInputs(OneLog);
    FloatInputs(OneLog10);
    FloatInputs(OneFloor);
    FloatInputs(OneFtol);
    const double kEdges[] = {2147483647.0, 2147483647.5, 2147483648.0, -2147483648.0, -2147483648.5, -2147483649.0,
                             4294967295.0, 4294967296.0, 9.2233720368547758e18, -9.2233720368547758e18, 1e19,
                             0.49999999999999994, 0.5, 1.5, 2.5, -0.5, -1.5, -2.5, 3e9, -3e9, 1e10};
    for (int i = 0; i < (int)(sizeof(kEdges) / sizeof(kEdges[0])); ++i)
        OneFtol(kEdges[i]);
    // pow: Fog's gamma tables (EXCEL_BuildGammaTable: pow(i / last, 100.0 / gamma) for i up to last) and sweeps.
    const int kEntries[] = {2, 16, 32, 256, 1024};
    for (int g = 1; g <= 400; g += (g < 20 ? 1 : 13))
        for (int e = 0; e < 5; ++e)
        {
            const double last = kEntries[e] - 1.0;
            const double power = 100.0 / g;
            for (double i = 0.0; i <= last; i += 1.0)
            {
                const double x = i / last;
                printf("crt pow %016llX %016llX %016llX ci %016llX\n", Bits(x), Bits(power), Bits(((PD2)C.pow)(x, power)),
                       Bits(CallCI2(C.CIpow, x, power)));
            }
        }
    for (int i = 0; i < 4000; ++i)
    {
        const double x = (double)(Next() % 100000) / (double)(1 + Next() % 1000) * (Next() % 7 == 0 ? -1.0 : 1.0);
        const double y = ((double)(int)Next() / 2147483648.0) * (double)(1 + Next() % 64);
        printf("crt pow %016llX %016llX %016llX ci %016llX\n", Bits(x), Bits(y), Bits(((PD2)C.pow)(x, y)),
               Bits(CallCI2(C.CIpow, x, y)));
    }
    const double kPowSpecial[] = {0.0, -0.0, 1.0, -1.0, 2.0, 0.5, 10.0, -2.0, 1e308, 1e-308};
    for (int i = 0; i < 10; ++i)
        for (int j = 0; j < 10; ++j)
            printf("crt pow %016llX %016llX %016llX ci %016llX\n", Bits(kPowSpecial[i]), Bits(kPowSpecial[j] * 3.5),
                   Bits(((PD2)C.pow)(kPowSpecial[i], kPowSpecial[j] * 3.5)),
                   Bits(CallCI2(C.CIpow, kPowSpecial[i], kPowSpecial[j] * 3.5)));
}

void Integers()
{
    const long long kV[] = {0, 1, -1, 2, -2, 3, 7, 10, 100, 0x7FFFFFFF, -0x7FFFFFFFLL - 1, 0xFFFFFFFFLL, 0x100000000LL,
                            0x7FFFFFFFFFFFFFFFLL, -0x7FFFFFFFFFFFFFFFLL - 1, 1000000007LL, -999999999999LL};
    const int n = sizeof(kV) / sizeof(kV[0]);
    for (int i = 0; i < n + 300; ++i)
        for (int j = 0; j < n + 300; j += (i < n ? 1 : 37))
        {
            const long long a = i < n ? kV[i] : (long long)(((unsigned long long)Next() << 32) | Next()) >> (Next() % 63);
            const long long b = j < n ? kV[j] : (long long)(((unsigned long long)Next() << 32) | Next()) >> (Next() % 63);
            if (b == 0 || (b == -1 && a == -0x7FFFFFFFFFFFFFFFLL - 1))
            {
                printf("crt int64 %016llX %016llX mul %016llX\n", a, b, ((P64)C.allmul)(a, b));
                continue;
            }
            __int64 q1, r1, q2, r2;
            CallDvrm(C.alldvrm, a, b, &q1, &r1);
            CallDvrm(C.aulldvrm, a, b, &q2, &r2);
            printf("crt int64 %016llX %016llX mul %016llX div %016llX rem %016llX udiv %016llX dvrm %016llX %016llX "
                   "udvrm %016llX %016llX\n",
                   a, b, ((P64)C.allmul)(a, b), ((P64)C.alldiv)(a, b), ((P64)C.allrem)(a, b), ((P64)C.aulldiv)(a, b), q1,
                   r1, q2, r2);
        }
    for (int i = 0; i < n; ++i)
        for (int s = 0; s < 70; s += 3)
            printf("crt shift %016llX %d %016llX %016llX\n", kV[i], s, CallShift(C.allshr, kV[i], s),
                   CallShift(C.aullshr, kV[i], s));
}
}

void CaseCrt()
{
    setvbuf(stdout, 0, _IONBF, 0);                  // so a run that stops shows the line it stopped at
    Environment();
    Strings();
    Memory();
    Format();
    FormatV();
    Parse();
    Sorting();
    Random();
    Floats();
    Integers();
    Environment();
}
