#!/bin/bash
# Compiles the 64-bit tree's game source for Linux, file by file, with Clang and Microsoft's extensions; reports
# each module's count and writes the errors to OUT/MODULE.err (docs/LINUX.md). Compile only: nothing is linked.
#
#     tools/linux_compile.sh [MODULE...]          (default: every module; OUT is /tmp/linux_compile, or $OUT)
#
# Run tools/x64_apply.py first. Needs clang++ (18 or later).
set -u
ROOT=$(cd "$(dirname "$0")/.." && pwd)
T=${TREE:-$ROOT/x64/tree/Source}
OUT=${OUT:-/tmp/linux_compile}
mkdir -p "$OUT"
[ -f "$T/Main/Main.cpp" ] || { echo "x64/tree is missing: run python3 tools/x64_apply.py first"; exit 2; }
MODULES=${*:-$(cd "$T" && ls -d */ | tr -d / | grep -v -E '^Include$')}
FLAGS=(-c -o /dev/null -target x86_64-linux-gnu -fms-extensions -fdeclspec
       -fshort-wchar -w -ferror-limit=50
       "-DD2_SIZE_T=unsigned long" "-DD2_INTPTR=long long" "-DD2_UINTPTR=unsigned long long" "-DD2_LONGPTR=long long"
       "-DD2_ULONGPTR=unsigned long long" -DD2_MEM_LAYOUT_CHECK_FAIL=1 -DD2_LONG=int "-DD2_ULONG=unsigned int"
       -D_WIN64 -D_M_X64 -D_M_AMD64)
total_bad=0
for m in $MODULES; do
  ok=0; bad=0; : > "$OUT/$m.err"
  while IFS= read -r f; do
    case "$f" in *.c|*.C) LANG_FLAGS=(-x c -std=gnu11);; *) LANG_FLAGS=(-x c++ -std=gnu++14 -Wno-c++11-narrowing);; esac
    MSC=(-fms-compatibility); COMPAT=(-include "$ROOT/engine/platform/linux/msvc_compat.h")
    FORCE=(-include "$T/Runtime/runtime2005.h")
    # Runtime/ and Storm/pklib/ are the engine's own modern code over the C library, whose headers need GNU mode
    # (no -fms-compatibility); pklib doesn't take the 2005 runtime's renames either
    case "$f" in */Runtime/*) MSC=(); COMPAT=();; */Storm/pklib/*) MSC=(); COMPAT=(); FORCE=();; esac
    if clang "${LANG_FLAGS[@]}" "${FLAGS[@]}" "${MSC[@]}" -I"$(dirname "$f")" -I"$T/$m" -I"$T/Include" "${FORCE[@]}" \
         -I"$ROOT/engine/platform/linux/include" "${COMPAT[@]}" "$f" \
         2>>"$OUT/$m.err"; then ok=$((ok+1)); else bad=$((bad+1)); fi
  done < <(find "$T/$m" \( -iname '*.cpp' -o -iname '*.c' \) | sort)
  echo "$m: $ok compile, $bad fail ($(grep -c 'error:' "$OUT/$m.err") errors)"
  total_bad=$((total_bad+bad))
done
[ "$total_bad" -eq 0 ]
