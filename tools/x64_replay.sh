#!/bin/bash
# Runs the replay cases on stock 1.14d (replay_oracle.exe, from the 32-bit build: tools/oracle, built by x86/build.cmake)
# and on a runner of this repo's code, under Wine, and compares each pair (docs/X64_REPLAY.md).
#
#     tools/x64_replay.sh ORACLE_EXE GAMEDIR OUTDIR [CASE...]
#
# RUNNER is the runner to check: the x64 build's build/replay_engine.exe by default, or the 32-bit port's (e.g.
# RUNNER=build32/replay_engine.exe, which also runs the x86-only crt and eax cases: pass them by name).
# GAMEDIR holds the user's own 1.14d Game.exe and MPQs (d2data, d2exp, d2sfx, Patch_D2); nothing from it is committed.
set -u
ROOT=$(cd "$(dirname "$0")/.." && pwd)
ORACLE=$1; RUNNER=$(cd "$(dirname "${RUNNER:-$ROOT/build/replay_engine.exe}")" && pwd)/$(basename "${RUNNER:-$ROOT/build/replay_engine.exe}"); GAMEDIR=$(cd "$2" && pwd); OUT=$3; shift 3
CASES=${*:-rng bitbuf startup sfile tables drlg sysinfo drops save movement combat skills roundtrip video state}
mkdir -p "$OUT"; cd "$OUT"
w() { echo "Z:${1//\//\\}"; }
MPQS=""
for m in d2data.mpq d2exp.mpq d2sfx.mpq Patch_D2.mpq; do MPQS="$MPQS --mpq $(w "$GAMEDIR/$m")"; done
export WINEDEBUG=-all
export WINEPATH="$(w "$GAMEDIR")"   # the 32-bit runner loads the game's own binkw32, smackw32 and ijl11
fail=0
for c in $CASES; do
  timeout 1800 wine "$ORACLE" --game "$(w "$GAMEDIR/Game.exe")" --case $c $MPQS > o_$c.txt 2> o_$c.err
  timeout 1800 wine "$RUNNER" --case $c $MPQS > e_$c.txt 2> e_$c.err
  r=$(python3 "$ROOT/tools/replay/compare.py" o_$c.txt e_$c.txt | tail -1)
  printf "%-10s %s\n" $c "$r"
  case "$r" in identical*) ;; *) fail=1 ;; esac
done
exit $fail
