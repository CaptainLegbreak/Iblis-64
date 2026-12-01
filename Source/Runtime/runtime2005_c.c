/* Engine-only: runtime2005.cpp's printf options for the C translation units (zlib and the other C files keep
   their own copy of the UCRT's options), set before main through the runtime's initializer table. */
#include <stdio.h>

static int __cdecl SetLegacyPrintf(void)
{
    _CRT_INTERNAL_LOCAL_PRINTF_OPTIONS |=
        _CRT_INTERNAL_PRINTF_LEGACY_MSVCRT_COMPATIBILITY | _CRT_INTERNAL_PRINTF_LEGACY_THREE_DIGIT_EXPONENTS;
    _CRT_INTERNAL_LOCAL_PRINTF_OPTIONS &= ~_CRT_INTERNAL_PRINTF_STANDARD_ROUNDING;
    return 0;
}

#pragma section(".CRT$XIU", long, read)
__declspec(allocate(".CRT$XIU")) static int(__cdecl* const gpfnSetLegacyPrintf)(void) = SetLegacyPrintf;
