#!/bin/bash
# Builds the Linux program (docs/LINUX.md): the game source compiled for Linux with Clang, the Linux build's Win32
# library, and the link with the Windows link's lists carried over (tools/linux_link.py).
#
#     tools/linux_build.sh [OUT]          (default build-linux; the program is OUT/Game)
#
# Run tools/x64_apply.py first. Needs clang (18 or later), lld and the LLVM binary tools (llvm-nm, llvm-objcopy,
# llvm-undname, llvm-cxxfilt), and Python 3. Set JOBS for the number of compilers run at once.
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
OUT=$(mkdir -p "${1:-$ROOT/build-linux}" && cd "${1:-$ROOT/build-linux}" && pwd)
T=$ROOT/x64/tree/Source
LINUX=$ROOT/engine/platform/linux
JOBS=${JOBS:-$(nproc)}
[ -f "$T/Main/Main.cpp" ] || { echo "x64/tree is missing: run python3 tools/x64_apply.py first"; exit 2; }
OBJ=$OUT/obj
rm -rf "$OBJ" "$OUT/lists"
mkdir -p "$OBJ"

# The game's files: cmake/Sources.cmake's, the 2005 runtime, Storm's PKWARE routines (as CMakeLists.txt adds them)
{
  grep -o '${IBLIS_TREE}/Source/[^ )]*' "$ROOT/cmake/Sources.cmake" | sed "s#\${IBLIS_TREE}#$ROOT/x64/tree#"
  echo "$T/Runtime/runtime2005.cpp"
  ls "$T"/Storm/pklib/*.cpp
} | sort -u > "$OUT/sources.txt"

# The 2005 code's needs: Microsoft's extensions, 2-byte wchar_t, the patch layer's widths (long 32 bits), the
# aliasing and overflow MSVC allows.
COMMON=(-c -O1 -fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks -fPIC -target x86_64-linux-gnu
        -fms-extensions -fdeclspec -fshort-wchar -w
        "-DD2_SIZE_T=unsigned long" "-DD2_INTPTR=long long" "-DD2_UINTPTR=unsigned long long"
        "-DD2_LONGPTR=long long" "-DD2_ULONGPTR=unsigned long long" -DD2_MEM_LAYOUT_CHECK_FAIL=1
        -DD2_LONG=int "-DD2_ULONG=unsigned int" -D_WIN64 -D_M_X64 -D_M_AMD64)
export ROOT T LINUX OBJ
export COMMON_FLAGS="${COMMON[*]@Q}"
compile_one() {
  f=$1
  eval "COMMON=($COMMON_FLAGS)"
  rel=${f#$T/}; m=${rel%%/*}; o=$OBJ/${rel//\//__}.o
  case "$f" in *.c) L=(-x c -std=gnu11);; *) L=(-x c++ -std=gnu++14 -Wno-c++11-narrowing);; esac
  MSC=(-fms-compatibility); FORCE=(-include "$T/Runtime/runtime2005.h"); COMPAT=(-include "$LINUX/msvc_compat.h")
  # Runtime/ and Storm/pklib/ are the engine's own modern code over the C library, whose headers need GNU mode;
  # pklib doesn't take the 2005 runtime's renames either
  case "$rel" in Runtime/*) MSC=(); COMPAT=();; Storm/pklib/*) MSC=(); COMPAT=(); FORCE=();; esac
  clang "${L[@]}" "${COMMON[@]}" "${MSC[@]}" -o "$o" -I"$(dirname "$f")" -I"$T/$m" -I"$T/Include" -I"$T/.." \
    "${FORCE[@]}" -I"$LINUX/include" "${COMPAT[@]}" "$f"
}
export -f compile_one
echo "compiling $(wc -l < "$OUT/sources.txt") game files ($JOBS at once)"
xargs -P "$JOBS" -n 1 bash -c 'compile_one "$0"' < "$OUT/sources.txt"
# x64/link/link_aliases.cpp's definitions (the runtime literals, iblis_unreachable_emit) and the Linux link's own
compile_one "$ROOT/x64/link/link_aliases.cpp"; mv "$OBJ/"*link_aliases.cpp.o "$OBJ/x64link__link_aliases.cpp.o" 2>/dev/null || true
cp "$LINUX/link_shims.cpp" "$T/Include/__linux_link_shims.cpp"
compile_one "$T/Include/__linux_link_shims.cpp"; rm -f "$T/Include/__linux_link_shims.cpp"
rm -f "$OBJ"/__* 2>/dev/null || true

# The Win32 library and the engine's platform code: modern C++ over the C library
for f in "$LINUX"/win32/*.cpp "$ROOT/engine/platform/Settings.cpp"; do
  clang++ -std=c++17 -c -O1 -fPIC -fshort-wchar -I"$LINUX/include" -o "$OBJ/w_$(basename "${f%.cpp}").o" "$f"
done

# The lists, the copies only return types told apart, the C library thunks, the link
mkdir -p "$OUT/lists"
python3 "$ROOT/tools/linux_link.py" "$OBJ" "$OUT/lists"
sh "$OUT/lists/objcopy.sh"
python3 "$ROOT/tools/linux_link.py" --fold "$OBJ" "$OUT/lists"
sh "$OUT/lists/objcopy_fold.sh"
clang -c -o "$OBJ/zz_thunks.o" "$OUT/lists/thunks.s"
clang++ -fuse-ld=lld -o "$OUT/Game" "$OBJ"/*.o $(sed 's/^/-Wl,/' "$OUT/lists/link.args") -lpthread
echo "linked $OUT/Game ($(grep -c '^unreachable' "$OUT/lists/report.txt" || true) names bound to iblis_unreachable_linux: $OUT/lists/report.txt)"
