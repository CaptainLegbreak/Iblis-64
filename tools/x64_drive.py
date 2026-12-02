#!/usr/bin/env python3
"""Runs the x64 Game.exe windowed under Wine in Xvfb :77 and plays input to it (XTEST), for docs/X64_RUN.md.

    python3 tools/x64_drive.py GAMEDIR STEP...

GAMEDIR holds the user's own MPQs (nothing from it is committed); build/Game.exe is copied in as Game64.exe. Steps:
wait:SECONDS  click:X,Y  key:KEYSYM  type:TEXT  shot:NAME (screenshot to /tmp/drive_NAME.png). The Wine log
(WINEDEBUG, default -all,+seh; set WD to change it) goes to /tmp/drive.log; the faults it lists are counted at the end.
Needs python-xlib and ImageMagick's import.
"""
import os, subprocess, sys, time, shutil
from Xlib import X, XK, display
from Xlib.ext import xtest
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GAMEDIR = sys.argv[1]
shutil.copy(os.path.join(ROOT, 'build', 'Game.exe'), os.path.join(GAMEDIR, 'Game64.exe'))
if not subprocess.run(['pgrep', '-f', 'Xvfb :77'], capture_output=True).stdout:
    subprocess.Popen(['Xvfb', ':77', '-screen', '0', '1024x768x24'], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    time.sleep(1)
env = dict(os.environ, DISPLAY=':77', WINEDEBUG=os.environ.get('WD','-all,+seh'))
log = open('/tmp/drive.log', 'w')
p = subprocess.Popen(['wine', 'Game64.exe', '-w'], cwd=GAMEDIR, env=env, stdout=log, stderr=subprocess.STDOUT)
d = display.Display(':77')
def key(name):
    c = d.keysym_to_keycode(XK.string_to_keysym(name))
    xtest.fake_input(d, X.KeyPress, c); d.sync(); time.sleep(0.08)
    xtest.fake_input(d, X.KeyRelease, c); d.sync(); time.sleep(0.08)
for s in sys.argv[2:]:
    op, _, arg = s.partition(':')
    if op == 'wait': time.sleep(float(arg))
    elif op == 'click':
        x, y = map(int, arg.split(','))
        xtest.fake_input(d, X.MotionNotify, x=x, y=y); d.sync(); time.sleep(0.3)
        xtest.fake_input(d, X.ButtonPress, 1); d.sync(); time.sleep(0.12)
        xtest.fake_input(d, X.ButtonRelease, 1); d.sync(); time.sleep(0.3)
    elif op == 'key': key(arg)
    elif op == 'type':
        for ch in arg: key(ch)
    elif op == 'shot':
        subprocess.run(['import', '-window', 'root', '/tmp/drive_%s.png' % arg], env=env)
    alive = p.poll() is None
    if not alive:
        print('game exited during', s); break
subprocess.run(['pkill', '-f', 'Game64.exe'])
time.sleep(2)
log.close()
faults = [l.split('code=')[1].strip() for l in open('/tmp/drive.log', errors='replace') if 'dispatch_exception code' in l or 'handle_syscall_fault code' in l]
import collections
for k, v in collections.Counter(faults).items(): print(v, k)
