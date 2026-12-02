#!/bin/bash
# Run the x64 Game.exe under Wine in a virtual X display, windowed (-w, GDI), and take a screenshot.
#   tools/x64_run.sh GAMEDIR SECONDS [game args...]
# GAMEDIR holds the user's own 1.14d MPQs (d2data, d2exp, d2sfx, d2char, d2music, d2speech, d2video, d2xtalk,
# d2xvideo, d2xmusic, Patch_D2) or links to them; nothing from it is ever committed. build/Game.exe is copied
# into it as Game64.exe. The log goes to /tmp/x64run.log (WINEDEBUG=+seh lists every exception) and the
# screenshot to /tmp/x64run.png.
set -e
GAMEDIR=$1; SECS=${2:-60}; shift 2 || true
ROOT=$(cd "$(dirname "$0")/.." && pwd)
pgrep -f "Xvfb :77" >/dev/null || (Xvfb :77 -screen 0 1024x768x24 >/dev/null 2>&1 &)
sleep 1
cp "$ROOT/build/Game.exe" "$GAMEDIR/Game64.exe"
cd "$GAMEDIR"
DISPLAY=:77 WINEDEBUG=-all,+seh timeout "$SECS" wine Game64.exe -w "$@" > /tmp/x64run.log 2>&1 &
sleep $(( SECS > 5 ? SECS - 5 : 1 ))
DISPLAY=:77 import -window root /tmp/x64run.png 2>/dev/null || true
sleep 6
grep "dispatch_exception code" /tmp/x64run.log | sed 's/.*code=//' | sort | uniq -c || true
