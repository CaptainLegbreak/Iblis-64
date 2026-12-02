// Tests for Source/Runtime/runtime2005.cpp: the expected values are what the stock 1.14d Game.exe's own 2005 libcmt
// returned for the same calls in the crt replay case (tools/replay/crt_case.cpp, docs/RUNTIME.md). The test needs no
// game files; the replay case is the full check against the player's Game.exe.
#include "../Source/Runtime/runtime2005.h"

#include <stdio.h>
#include <string.h>

namespace
{
int gnFailed;

void Check(bool bOk, const char* szWhat, long long nGot, long long nWant)
{
    if (!bOk)
    {
        printf("FAIL %s: got %lld, want %lld\n", szWhat, nGot, nWant);
        ++gnFailed;
    }
}

void CheckInt(const char* szWhat, long long nGot, long long nWant)
{
    Check(nGot == nWant, szWhat, nGot, nWant);
}

void TestCompare()
{
    // strncmp: the difference of the first differing bytes, unsigned.
    CheckInt("strncmp(\"\", \"a\", 1)", strncmp("", "a", 1), -97);
    CheckInt("strncmp(\"a\", \"A\", 1)", strncmp("a", "A", 1), 32);
    CheckInt("strncmp(\"a\", \"\\xFF\", 1)", strncmp("a", "\xFF", 1), -158);
    CheckInt("strncmp(\"abc\", \"abd\", 2)", strncmp("abc", "abd", 2), 0);
    CheckInt("strncmp(\"abc\", \"abcd\", 4)", strncmp("abc", "abcd", 4), -100);
    CheckInt("strncmp(x, y, 0)", strncmp("x", "y", 0), 0);
    // _strnicmp: -1, 0 or 1 of the lower-cased bytes.
    CheckInt("_strnicmp(\"\", \"a\", 1)", _strnicmp("", "a", 1), -1);
    CheckInt("_strnicmp(\"a\", \"A\", 1)", _strnicmp("a", "A", 1), 0);
    CheckInt("_strnicmp(\"a\", \"[\", 1)", _strnicmp("a", "[", 1), 1);
    CheckInt("_strnicmp(\"ABC\", \"abd\", 3)", _strnicmp("ABC", "abd", 3), -1);
    CheckInt("_strnicmp(\"Data\\\\Global\", \"DATA\\\\GLOBAL\\\\EXCEL\", 11)",
             _strnicmp("Data\\Global", "DATA\\GLOBAL\\EXCEL", 11), 0);
}

struct Parse
{
    const char* szIn;
    int nBase;
    long nLong;
    int nLongEnd;
    unsigned long nULong;
    int nULongEnd;
};

// From the oracle's "crt parse" lines.
const Parse kParse[] = {
    {"-1", 10, -1, 2, 4294967295ul, 2},
    {"\t-17x", 16, -23, 4, 4294967273ul, 4},
    {"\t-17x", 36, -1581, 5, 4294965715ul, 5},
    {"2147483648", 10, 2147483647, 10, 2147483648ul, 10},
    {"-2147483648", 16, -2147483647L - 1, 11, 1ul, 11},
    {"-2147483649", 36, -2147483647L - 1, 11, 1ul, 11},
    {"-2147483649", 10, -2147483647L - 1, 11, 2147483647ul, 11},
    {"4294967296", 0, 2147483647, 10, 4294967295ul, 10},
    {" 42", 2, 0, 0, 0ul, 0},
    {"0x1F", 0, 31, 4, 31ul, 4},
    {"0x1F", 16, 31, 4, 31ul, 4},
    {"017", 0, 15, 3, 15ul, 3},
};

void TestParse()
{
    for (const Parse& p : kParse)
    {
        char szWhat[64];
        char* pEnd = 0;
        const long nLong = strtol(p.szIn, &pEnd, p.nBase);
        sprintf(szWhat, "strtol(\"%s\", %d)", p.szIn, p.nBase);
        CheckInt(szWhat, nLong, p.nLong);
        CheckInt(szWhat, pEnd - p.szIn, p.nLongEnd);
        const unsigned long nULong = strtoul(p.szIn, &pEnd, p.nBase);
        sprintf(szWhat, "strtoul(\"%s\", %d)", p.szIn, p.nBase);
        CheckInt(szWhat, nULong, p.nULong);
        CheckInt(szWhat, pEnd - p.szIn, p.nULongEnd);
    }
}

void TestFormat()
{
    // printf's floating-point formats with the legacy options: 2005's rounding and three-digit exponents.
    struct
    {
        const char* szFormat;
        double d;
        const char* szWant;
    } const kFormat[] = {{"%.2f", 0.125, "0.13"}, {"%.0f", 0.5, "1"}, {"%.0f", 2.5, "3"},  {"%g", 1e-5, "1e-005"},
                         {"%e", 1.0, "1.000000e+000"}, {"%g", 1e22, "1e+022"}, {"%.2f", 99.995, "100.00"}};
    for (const auto& f : kFormat)
    {
        char buf[64];
        sprintf(buf, f.szFormat, f.d);
        if (strcmp(buf, f.szWant))
        {
            printf("FAIL sprintf(\"%s\", %.17g): got [%s], want [%s]\n", f.szFormat, f.d, buf, f.szWant);
            ++gnFailed;
        }
    }
}
}

int main()
{
    TestCompare();
    TestParse();
    TestFormat();
    printf(gnFailed ? "runtime2005_test: %d failed\n" : "runtime2005_test: all passed\n", gnFailed);
    return gnFailed != 0;
}
