// The Linux build's <intrin.h> (docs/LINUX.md): what the game source takes from MSVC's <intrin.h>. Clang gives
// those intrinsics itself under -fms-extensions (Interlocked, BitScan, rotate, __cpuid, __rdtsc, _mm_pause,
// _ReturnAddress, __debugbreak), so this header only has to exist: <x86intrin.h> would bring the C library's
// headers, which the game files don't see.
#pragma once
