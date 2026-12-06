# The 32-bit 1:1 port: Source/ as Iblis Codex has it (no x64/patches), linked as one x86 program in 1.14d's
# layout. CMakeLists.txt includes this file when the build is 32-bit:
#
#   cmake -G "Visual Studio 17 2022" -A Win32 -S . -B build32
#   cmake --build build32 --config Release
#
# Needs Visual Studio 2022 (v143) for 32-bit x86, and nothing else. State of the port: docs/PORT_COMPILE.md
# (compiling), docs/PORT_LINK.md (linking), docs/PORT_RUN.md (running); the replay harness: docs/REPLAY.md.

option(IBLIS_TESTS "Build the tests" OFF)
option(IBLIS_REPLAY "Build the 32-bit port's replay runner, replay_engine (docs/REPLAY.md)" OFF)

# The static runtime, as the original links it.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
# Each game source file carries its original optimiser options (x86/cmake/Sources.cmake); CMake's per-configuration
# defaults would override them.
foreach(_lang C CXX)
  foreach(_cfg RELEASE RELWITHDEBINFO MINSIZEREL)
    set(CMAKE_${_lang}_FLAGS_${_cfg} "")
  endforeach()
endforeach()

# What the game's 2005 code needs from a current compiler: every switch that makes v143 treat the code the way
# Visual C++ 2005 did, in one place.
set(IBLIS_MSVC2005_COMPAT
  /arch:IA32               # x87 floating point, as the original (no SSE2 code generation)
  /permissive              # 2005's lookup and conversion rules
  /Zc:threadSafeInit-      # function-local statics initialised without the thread-safe guard 2005 didn't have
  /Zc:sizedDealloc-        # no sized operator delete, which 2005 didn't have
  /Zc:wchar_t              # wchar_t a type of its own, as in 2005's default
  /Zc:forScope             # for-loop variables scoped to the loop (2005's default)
)

# Options every game source file shares, besides its own.
# runtime2005.h renames the game's calls to the C runtime functions whose 2005 results the engine reproduces
# (docs/RUNTIME.md).
set(IBLIS_COMMON_OPTIONS ${IBLIS_MSVC2005_COMPAT} /Gw /Z7 /W1 /bigobj "/FI${CMAKE_SOURCE_DIR}/Source/Runtime/runtime2005.h")
set(IBLIS_COMMON_DEFINITIONS _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_DEPRECATE)

include(x86/cmake/Sources.cmake)

# Engine-only code in the original module folders: not from the original build.
list(APPEND IBLIS_Storm_SOURCES
  Source/Storm/pklib/explode.cpp
  Source/Storm/pklib/implode.cpp
  Source/Storm/pklib/tables.cpp
  Source/Storm/pklib/codex_names.cpp
)
set_source_files_properties(Source/Storm/pklib/explode.cpp Source/Storm/pklib/implode.cpp
  Source/Storm/pklib/tables.cpp Source/Storm/pklib/codex_names.cpp PROPERTIES COMPILE_OPTIONS "/O2;/GS-")

# Python runs x86/tools/comdat_any.py before each library is archived (see below); without it the link reports the
# copies Codex keeps for call sites as duplicate definitions.
find_package(Python3 COMPONENTS Interpreter)
if(NOT Python3_Interpreter_FOUND)
  message(WARNING "Python 3 not found: identical function copies won't be folded (duplicate definitions at link)")
endif()

# One static library per original module folder, and the program from Source/Main. Bare-name headers resolve in
# the file's own module folder first, then in Source/Include.
foreach(_module IN LISTS IBLIS_MODULES)
  if(_module STREQUAL "Main")
    continue()
  endif()
  add_library(${_module} STATIC ${IBLIS_${_module}_SOURCES})
  target_compile_options(${_module} PRIVATE ${IBLIS_COMMON_OPTIONS})
  target_compile_definitions(${_module} PRIVATE ${IBLIS_COMMON_DEFINITIONS})
  target_include_directories(${_module} PRIVATE Source/${_module} Source/Include .)
  list(APPEND IBLIS_LIBRARIES ${_module})
  # Identical copies of a function kept in several files (Codex's call-site copies) become one: their COMDATs are
  # marked select-any before the library is archived (x86/tools/comdat_any.py, list in x86/cmake/comdat_any.txt)
  if(Python3_Interpreter_FOUND)
    add_custom_command(TARGET ${_module} PRE_LINK
      COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/x86/tools/comdat_any.py ${CMAKE_SOURCE_DIR}/x86/cmake/comdat_any.txt
              ${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles/${_module}.dir
      VERBATIM)
  endif()
endforeach()

# Engine-only: the C runtime functions whose VS 2022 results differ from the 2005 libcmt 1.14d carries, written to
# give the 2005 results (docs/RUNTIME.md). Objects of the program itself, so they come before the runtime libraries.
set(IBLIS_RUNTIME2005_SOURCES Source/Runtime/runtime2005.cpp Source/Runtime/runtime2005_c.c)
set_source_files_properties(${IBLIS_RUNTIME2005_SOURCES} PROPERTIES COMPILE_OPTIONS "/O2;/GS-")

add_executable(Game WIN32 ${IBLIS_Main_SOURCES} Source/Main/link_aliases.cpp Source/Main/res/Game.rc
  ${IBLIS_RUNTIME2005_SOURCES})
target_compile_options(Game PRIVATE ${IBLIS_COMMON_OPTIONS})
target_compile_definitions(Game PRIVATE ${IBLIS_COMMON_DEFINITIONS})
target_include_directories(Game PRIVATE Source/Main Source/Include .)
target_link_libraries(Game PRIVATE ${IBLIS_LIBRARIES})
if(Python3_Interpreter_FOUND)
  add_custom_command(TARGET Game PRE_LINK
    COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/x86/tools/comdat_any.py ${CMAKE_SOURCE_DIR}/x86/cmake/comdat_any.txt
            ${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles/Game.dir
    VERBATIM)
endif()
# Every object of every module goes into the program, as in the original link (a static library would otherwise
# leave out objects nothing names, with their static constructors).
foreach(_lib IN LISTS IBLIS_LIBRARIES)
  target_link_options(Game PRIVATE "/WHOLEARCHIVE:${_lib}.lib")
endforeach()

# Import libraries for the video and JPEG DLLs that ship with the game (Bink, Smacker, Intel JPEG Library), built
# from stubs that only name their exports, into their own folder so they never sit next to Game.exe.
foreach(_dll binkw32 smackw32 ijl11)
  set(_stub x86/cmake/imports/${_dll}.cpp)
  if(EXISTS "${CMAKE_SOURCE_DIR}/x86/cmake/imports/${_dll}.def")
    list(APPEND _stub x86/cmake/imports/${_dll}.def)
  endif()
  add_library(${_dll}_import SHARED ${_stub})
  set_target_properties(${_dll}_import PROPERTIES OUTPUT_NAME ${_dll}
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/import-stubs"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/import-stubs")
  target_link_libraries(Game PRIVATE ${_dll}_import)
endforeach()

# Loaded where 1.14d loads: a fixed base at 0x00400000, no relocations, no ASLR, no DEP opt-in, as stock Game.exe
# (DllCharacteristics 0). Tools made for 1.14d (D2DX's glide3x, among others) read the game at its fixed
# addresses; under ASLR Windows placed the engine elsewhere and they faulted at start-up.
# /OPT:NOREF,NOICF: every global stays, and none folds into another, so 1.14d's data order holds (x86/cmake/link_layout.txt)
target_link_options(Game PRIVATE /SAFESEH:NO /LARGEADDRESSAWARE /MANIFEST:NO /BASE:0x400000 /FIXED /DYNAMICBASE:NO /NXCOMPAT:NO /OPT:NOREF /OPT:NOICF)
target_link_libraries(Game PRIVATE kernel32 user32 gdi32 advapi32 shell32 ole32 oleaut32 comctl32 comdlg32
  winmm wsock32 ws2_32 wintrust version imm32 ddraw dsound dxguid psapi crypt32 legacy_stdio_definitions)

if(IBLIS_TESTS)
  add_executable(pklib_test tests/pklib_test.cpp Source/Storm/pklib/explode.cpp Source/Storm/pklib/implode.cpp
    Source/Storm/pklib/tables.cpp)
  target_compile_options(pklib_test PRIVATE /EHsc)

  # The 2005-exact runtime functions (docs/RUNTIME.md), against the stock runtime's own results.
  add_executable(runtime2005_test tests/runtime2005_test.cpp ${IBLIS_RUNTIME2005_SOURCES})
  target_compile_options(runtime2005_test PRIVATE ${IBLIS_COMMON_OPTIONS})
  target_compile_definitions(runtime2005_test PRIVATE ${IBLIS_COMMON_DEFINITIONS})
endif()

# The replay oracle (tools/oracle, shared with the 64-bit build's replays, docs/X64_REPLAY.md): it maps the player's
# stock 1.14d Game.exe at 0x00400000, so it keeps that address free. Always built: it is small and needs nothing else.
add_executable(replay_oracle tools/oracle/oracle.cpp tools/oracle/oracle_image.cpp tools/oracle/cases.cpp
  tools/oracle/crt_case.cpp)
target_link_libraries(replay_oracle PRIVATE bcrypt)
target_link_options(replay_oracle PRIVATE /DYNAMICBASE:NO /BASE:0x20000000)

if(IBLIS_REPLAY)
  # The engine runner calls the engine's own code: every module, linked as the program links them (with the link
  # aliases, the same comdat lists and every object of every module), the game's Main sources included.
  add_executable(replay_engine x86/tools/replay/engine.cpp x86/tools/replay/engine_crash.cpp tools/oracle/cases.cpp
    tools/oracle/crt_case.cpp
    x86/tools/replay/engine_crt.c ${IBLIS_RUNTIME2005_SOURCES} ${IBLIS_Main_SOURCES} Source/Main/link_aliases.cpp)
  target_include_directories(replay_engine PRIVATE Source/Main Source/Include tools/oracle .)
  target_compile_options(replay_engine PRIVATE ${IBLIS_COMMON_OPTIONS})
  target_compile_definitions(replay_engine PRIVATE ${IBLIS_COMMON_DEFINITIONS})
  target_link_libraries(replay_engine PRIVATE ${IBLIS_LIBRARIES})
  foreach(_lib IN LISTS IBLIS_LIBRARIES)
    target_link_options(replay_engine PRIVATE "/WHOLEARCHIVE:${_lib}.lib")
  endforeach()
  foreach(_dll binkw32 smackw32 ijl11)
    target_link_libraries(replay_engine PRIVATE ${_dll}_import)
  endforeach()
  if(Python3_Interpreter_FOUND)
    add_custom_command(TARGET replay_engine PRE_LINK
      COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/x86/tools/comdat_any.py ${CMAKE_SOURCE_DIR}/x86/cmake/comdat_any.txt
              ${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles/replay_engine.dir
      VERBATIM)
  endif()
  target_link_options(replay_engine PRIVATE /SAFESEH:NO /LARGEADDRESSAWARE /MANIFEST:NO /OPT:NOREF /OPT:NOICF /MAP)   # the map: where a differing case stops
  target_link_libraries(replay_engine PRIVATE kernel32 user32 gdi32 advapi32 shell32 ole32 oleaut32 comctl32
    comdlg32 winmm wsock32 ws2_32 wintrust version imm32 ddraw dsound dxguid psapi crypt32 legacy_stdio_definitions)
endif()
