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

L1: 0060 rewrites 3,189 types in 250 files. With it, `tools/linux_compile.sh` compiles 458 of 489 files (31 fail); every
save, packet and Win32-record size check now holds on Linux (without it, the `FILETIME`, `sockaddr`, `timeval`,
thread, process and service records were all wrong). What is left for L2, by kind:

- `typeid` without `<typeinfo>` (48), `register` (14), narrowing in `case` labels (16), `intrin.h` (10);
- `__try` (4, Fog's crash handling and Storm), a few `extern "C"` / C++ linkage mismatches and duplicate
  definitions that MSVC accepts, zlib's C-style enum assignments in C++ (5), `_alloca`;
- `SGAMEDATA`'s size check (the Storm template's layout under Clang).
