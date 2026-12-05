# The replay oracle: a small 32-bit program that maps the player's own stock 1.14d Game.exe and runs the replay cases
# on it, so the 64-bit build's outputs have stock 1.14d's to be compared with (docs/X64_REPLAY.md). It is the only
# 32-bit program here; CMakeLists.txt includes this file when the build is 32-bit:
#
#   cmake -G "Visual Studio 17 2022" -A Win32 -S . -B build32
#   cmake --build build32 --config Release --target replay_oracle
#
# It calls stock 1.14d's code at its fixed addresses and takes only struct layouts from Source/Include.

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# The oracle maps stock Game.exe at 0x00400000, so it keeps that address free.
add_executable(replay_oracle tools/oracle/oracle.cpp tools/oracle/oracle_image.cpp tools/oracle/cases.cpp
  tools/oracle/crt_case.cpp)
target_link_libraries(replay_oracle PRIVATE bcrypt)
target_link_options(replay_oracle PRIVATE /DYNAMICBASE:NO /BASE:0x20000000)

# The 32-bit tests: PKWARE compression, and the 2005-exact runtime functions (docs/RUNTIME.md) against the stock
# 32-bit runtime's own results.
option(IBLIS_TESTS "Build the tests" OFF)
if(IBLIS_TESTS)
  add_executable(pklib_test tests/pklib_test.cpp Source/Storm/pklib/explode.cpp Source/Storm/pklib/implode.cpp
    Source/Storm/pklib/tables.cpp)
  target_compile_options(pklib_test PRIVATE /EHsc)

  set(IBLIS_RUNTIME2005_SOURCES Source/Runtime/runtime2005.cpp Source/Runtime/runtime2005_c.c)
  set_source_files_properties(${IBLIS_RUNTIME2005_SOURCES} PROPERTIES COMPILE_OPTIONS "/O2;/GS-")
  add_executable(runtime2005_test tests/runtime2005_test.cpp ${IBLIS_RUNTIME2005_SOURCES})
  target_compile_options(runtime2005_test PRIVATE /arch:IA32 /permissive /Zc:threadSafeInit- /Zc:sizedDealloc-
    /Zc:wchar_t /Zc:forScope /Gw /Z7 /W1 /bigobj "/FI${CMAKE_SOURCE_DIR}/Source/Runtime/runtime2005.h")
  target_compile_definitions(runtime2005_test PRIVATE _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_DEPRECATE)
endif()
