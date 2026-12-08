#!/bin/bash
# Runs the replay cases on the Linux build's runner (docs/LINUX.md, L4) and compares each with stock 1.14d's output.
#
#     tools/linux_replay.sh RUNNER GAMEDIR STOCK OUTDIR [CASE...]
#
# RUNNER is build-linux/replay_engine (tools/linux_build.sh). GAMEDIR holds the player's 1.14d MPQs (d2data, d2exp,
# d2sfx, Patch_D2); the runner starts there, as the game finds d2exp.mpq beside it when the registry has no install
# path (the Linux build's registry is empty). STOCK holds stock 1.14d's outputs, o_CASE.txt, as tools/x64_replay.sh
# writes them with the 32-bit oracle under Wine (the oracle runs the player's own Game.exe, a Windows program).
# Each case writes e_CASE.txt in OUTDIR; tools/replay/compare.py names the first differing line. Exits 1 if any
# case differs.
set -u
ROOT=$(cd "$(dirname "$0")/.." && pwd)
RUNNER=$(cd "$(dirname "$1")" && pwd)/$(basename "$1"); GAMEDIR=$(cd "$2" && pwd); STOCK=$(cd "$3" && pwd)
mkdir -p "$4"; OUT=$(cd "$4" && pwd); shift 4
CASES=${*:-rng bitbuf startup sfile tables drlg sysinfo drops save movement combat skills roundtrip video state}
w() { echo "Z:${1//\//\\}"; }
MPQS=""
for m in d2data.mpq d2exp.mpq d2sfx.mpq Patch_D2.mpq; do MPQS="$MPQS --mpq $(w "$GAMEDIR/$m")"; done
fail=0
cd "$GAMEDIR"
for c in $CASES; do
  timeout 1800 "$RUNNER" --case $c $MPQS > "$OUT/e_$c.txt" 2> "$OUT/e_$c.err"
  r=$(python3 "$ROOT/tools/replay/compare.py" "$STOCK/o_$c.txt" "$OUT/e_$c.txt" | tail -1)
  printf "%-10s %s\n" $c "$r"
  case "$r" in identical*) ;; *) fail=1 ;; esac
done
exit $fail
