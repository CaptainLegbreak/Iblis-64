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
| L3 | The Win32 library for Linux; the program links (`tools/linux_build.sh`) | A Linux `Game` links with no unresolved symbol |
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

L3 (`tools/linux_build.sh`, `tools/linux_link.py`, `engine/platform/linux/win32/`): **the Linux program links**
(`build-linux/Game`, 6.7 MB) and starts: under a desktop-less session it gets as far as D2Hell's fault dialog (its
window can't open until L6). Building takes about a minute on two cores.

- **The link lists** (`tools/linux_link.py`): the Windows link's lists (x64/link: comdat_any.txt, link_aliases.cpp,
  link_retarget.txt, link_layout.txt's per-file statics, and the game source's own `/alternatename` pragmas, which
  Clang ignores on Linux) carried over to the ELF objects. A Microsoft name finds its Itanium name by the demangled
  forms, normalised (calling conventions, `struct`/`class`, `__ptr64` and spaces dropped; integers by width, so
  MSVC's `long` matches Linux's `int`; a variable by its name). Then, as `llvm-objcopy` commands and linker
  arguments: identical copies made weak (select-any), a piece's copy dropped (weak), made local or exported
  (renamed from its internal `_ZL` name and made global), and aliases bound (`--defsym`; a jump in `thunks.s`
  where the target is the C library's, as Microsoft's runtime names for `exit` or `memset` are). Without the lists:
  290 names defined twice, 1,444 unresolved. With them: none.
- **What the Windows link never met:**
  - A function `static` in its definition but not in its first declaration: Clang keeps the first's (external)
    linkage, MSVC the definition's. Such a copy is made local (`linux_link.py`).
  - Copies Microsoft's names tell apart by return type, which Itanium names leave out: all but the first made
    weak (`--fold`).
  - An `inline` function defined in one file and called from another: MSVC emits it where it is defined, Clang
    only where it is used. `msvc_compat.h` makes every `inline` function `used`.
  - The statics another piece refers to by name (comdat_any.txt's export lines): Clang drops a static it sees no
    use of, so 0061 marks the 51 of them `used`.
  - Names Microsoft's compiler and runtime give the Windows link (type_info's vtable, the vector constructor
    iterator, Unicode's default constructor closure, `_strnicmp`): `win32/helpers.cpp`.
  - In-class definitions the game declares out of line elsewhere (`CCritSect`, the game-node view's destructor,
    D2CMP's list views' `UnlinkAll`, two names of D2Win functions): `engine/platform/linux/link_shims.cpp`,
    compiled as a game file.
  - Left over, bound to `iblis_unreachable_linux` (stops the game with a message) and listed in
    `lists/report.txt`: eight names of the crash report's text formatting (`crashy::Report`'s destructor, seven
    format strings Fog's stack-frame printers name), whose references are in code the Linux build only emits.
- **The Win32 library** (`engine/platform/linux/win32/`): every Windows function the game imports, with Windows'
  contract as far as the game relies on it, at Windows x64's record layouts (`include/windows.h`).
  - `kernel32.cpp`: handles; files with Windows paths (`Z:\` is the Linux root, as Wine shows it; lookups ignore
    case where the exact name isn't there); finding files; file mappings; time (a 10 MHz performance counter);
    critical sections (a recursive mutex in Windows x64's 40 bytes), interlocked operations, events, threads
    (suspended starts); memory; modules (none load); system and locale queries (Windows 10, US English, code
    page 1252); code page 1252 and UTF-8 conversions; INI files.
  - `winsock.cpp`: the `IblisWin_*` sockets, with Windows' fd_set, timeval, hostent, option levels and names, and
    error codes.
  - `crt.cpp`: Microsoft's runtime names (`_snprintf`, `_stricmp`, `_itoa`, `strncpy_s`, `_beginthreadex`,
    `_localtime64_s` ...) and the C library functions the game uses with Microsoft's meanings, renamed in
    `msvc_compat.h`: printf and scanf formats (`l` 32 bits, `I64`, 2-byte `%S`, three-digit exponents), `fopen`
    with Windows paths, Microsoft's `rand` (one seed per thread), `fseek` and `ldiv` with 32-bit longs,
    `wcsrchr` on 2-byte characters.
  - `user32.cpp`: the program's `main` (Windows' command line from the arguments, then `WinMain`); windows,
    drawing, input, DirectDraw, DirectSound, Bink, Smacker, the IME and the engine's SDL presentation answer as a
    machine without them would (L6); the registry is empty; the shell's folders are the user's home and XDG data
    folder.

For L4, beyond the replay runner itself: where the C library's results may differ from Microsoft's 2005 runtime
for the same call. `qsort` orders equal elements its own way; the math functions (`sin`, `cos`, `pow`, `log`,
`sqrt`) may differ in the last bit; printf rounds halfway cases exactly where 2005 didn't. The replay cases say which
matter. And the audit of other base classes with tail padding (see L2's layout note).
