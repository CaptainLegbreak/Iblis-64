# The Linux build

The 64-bit build, built natively for Linux (x86-64 first, then ARM): the Linux part of M7, and what Iblis Engine's
Crossroads needs to host realms and their games on a Linux machine (its C12). Same source, same patch layer; the
replay cases against stock 1.14d stay the judge, and saves and packets keep their bytes on every platform.

## How

- **Compiler:** Clang for Linux with Microsoft's extensions (`-fms-extensions -fms-compatibility -fdeclspec`,
  `-fshort-wchar`, as Windows' 2-byte `wchar_t`). The game's 2005 code compiles there nearly as it does with MSVC.
- **`long` (patch 0060-long-widths):** Windows keeps `long` 32 bits wide on x64; Linux makes it 64 (LP64). Every
  `long` type in the game source is a macro, `D2_LONG` / `D2_ULONG` (`tools/x64_long.py`), whose default is the
  token it replaced, so the Windows builds compile the same code; the Linux build defines them as `int` and
  `unsigned int`. `long long` and `long double` are unchanged.
- **Windows calls:** every module declares the Win32 functions it calls itself (no `windows.h`). The Linux build
  gives them a library of its own on POSIX and SDL: the calls the SDL platform layer still leaves (time, files,
  threads, locks, sockets, a few window messages), each written to behave as the game relies on.
- **What stays Windows-only:** the renderers other than SDL's, DirectSound, Warden, the crash dialog's dbghelp.

## Steps

| Step | What | Check |
|---|---|---|
| L1 | `long` widths (0060) and the compile check (`tools/linux_compile.sh`) | The Windows builds unchanged (all replay cases identical); on Linux the size checks of saves, packets and Win32 records hold |
| L2 | Every module compiles for Linux | `tools/linux_compile.sh` with no errors |
| L3 | The Win32 library for Linux; the program links | A Linux `Game` links with no unresolved symbol |
| L4 | The replay cases run natively on Linux | All replay cases identical against stock 1.14d's outputs |
| L5 | The game server headless on Linux (`-server`, no video or sound) | Iblis Engine's realm games hosted on Linux, Windows clients playing |
| L6 | The client on Linux (SDL video, audio, input) | A Linux client plays with Windows clients, TCP/IP and on a realm; saves identical across platforms |

## State

L1 (0060): 3,189 types in 250 files; every save, packet and Win32-record size check holds on Linux.

L2 (0061-linux-compile, `engine/platform/linux/`): every one of the 512 game source files compiles for Linux
(`tools/linux_compile.sh`). Each change is the Linux build's alone (`#ifdef __linux__`); the Windows builds
compile the same code.

- **No C library headers in game files.** As on Windows, a game file sees only its own declarations (its own
  `FILE`, `va_list`, `SOCKET` ...). `engine/platform/linux/msvc_compat.h`, forced in after `runtime2005.h`, adds
  only `<typeinfo>` (for `typeid`), the SEH keywords and the Winsock renames; `engine/platform/linux/include/intrin.h`
  stands in for MSVC's (Clang has the intrinsics built in under `-fms-extensions`).
- **Structured exceptions:** a `__try` block runs once (`__leave` leaves it), an `__except` handler never runs, a
  `__finally` block always does.
- **Winsock:** the names it shares with POSIX (`select`, `send`, `recv`, `socket`, ...) become `IblisWin_*`, given
  by the Linux build's Win32 library on the C library's sockets (L3): Winsock's `fd_set` and `SOCKET` aren't
  POSIX's.
- **Variadic arguments:** the game walks them by address (`typedef char* va_list`, `(va_list)(&szFormat + 1)`), which
  Windows x64 allows and System V doesn't (they come in registers). Every such typedef, `va_start`, `va_arg` and
  hand-made `va_list` uses the compiler's own on Linux. The renderers' `OutputString` keeps its `char*` parameter,
  which carries the `va_list` state's pointer.
- **Layout:** Itanium (Linux) reuses a non-POD base's tail padding for the derived class's members; MSVC doesn't.
  Storm's hash node (`TSHashObject`) fills its tail on Linux, so `SGAMEDATA` matches `D2GameStrc` (0x3898) as on
  Windows. Other bases with tail padding are to be audited (L4).
- **Linkage and definitions MSVC accepts:** a variable redeclared with another language linkage keeps its first;
  a `static` definition before the initialised `extern` one is one variable; constant offsets through
  `__builtin_offsetof`; a string literal passed as `void*`; Clang's own `_alloca`.
- **`Runtime/`** (the engine's own code over the C library) compiles in GNU mode, without `-fms-compatibility`,
  which glibc's headers need (Clang defines no `__GNUC__` under it).
- **The 2005 runtime:** `runtime2005.cpp` takes the renames back before its C library headers and uses 2005's
  32-bit `LONG_MAX`/`ULONG_MAX`. The UCRT's legacy printf options (2005's rounding, three-digit exponents) have no
  glibc equivalent: whether any replay case prints a float the Linux build formats differently is L4's question.

For L3, beyond linking: the C library functions the game calls with `long` (32-bit) arguments (`fseek`, ...) and
every wide-string function (Windows' `wchar_t` is 2 bytes, as `-fshort-wchar` makes the game's; glibc's are 4)
need the Win32 library's versions, renamed as Winsock's are.
