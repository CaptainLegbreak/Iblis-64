#!/usr/bin/env python3
"""Runs two games side by side under Wine, each windowed on its own virtual display, and plays input to them from
a command FIFO: for the cross-build tests of PLAN step 7 (docs/X64_CROSS.md).

    python3 tools/x64_pair.py A_DIR A_EXE B_DIR B_EXE &        (game A on Xvfb :77, game B on :78)
    echo "A click:512,391" > /tmp/pair.fifo                     (one command per line; acknowledged in /tmp/pair.log)

Game B runs in its own Wine prefix (WINEPREFIX_B, default ~/.wine2), since 1.14d allows one copy per Wine
session ("Only one copy of Diablo II may run at a time"); game A uses the default prefix (or WINEPREFIX_A).
Extra command-line arguments for a game: ARGS_A / ARGS_B (e.g. "-log"). DBG_A=1 / DBG_B=1 runs that game under
winedbg, reading debugger commands from /tmp/pair_dbg_A.fifo (1.14d refuses a debugger attaching later).
Commands: "A|B click:X,Y", "A|B key:KEYSYM", "A|B type:TEXT", "A|B wait:SECONDS", "shot:NAME" (both screens to
/tmp/pair_A_NAME.png and /tmp/pair_B_NAME.png), "quit". Each game's Wine log goes to /tmp/pair_A.log and
/tmp/pair_B.log. A_DIR and B_DIR hold the user's own Game.exe and MPQs; nothing from them is committed.
"""
import os, subprocess, sys, time
from Xlib import X, XK, display
from Xlib.ext import xtest

FIFO, LOG = '/tmp/pair.fifo', '/tmp/pair.log'
games = {'A': (sys.argv[1], sys.argv[2], ':77'), 'B': (sys.argv[3], sys.argv[4], ':78')}
procs, disp = {}, {}
for name, (gdir, exe, dpy) in games.items():
    if not subprocess.run(['pgrep', '-f', 'Xvfb %s' % dpy], capture_output=True).stdout:
        subprocess.Popen(['Xvfb', dpy, '-screen', '0', '1024x768x24'], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        time.sleep(1)
    env = dict(os.environ, DISPLAY=dpy, WINEDEBUG=os.environ.get('WD', '-all,+seh'))
    prefix = os.environ.get('WINEPREFIX_' + name, os.path.expanduser('~/.wine2') if name == 'B' else '')
    if prefix:
        env['WINEPREFIX'] = prefix
    args = ['wine', exe, '-w'] + os.environ.get('ARGS_' + name, '').split()
    stdin = None
    if os.environ.get('DBG_' + name):   # under winedbg, its commands from /tmp/pair_dbg_NAME.fifo
        dbgfifo = '/tmp/pair_dbg_%s.fifo' % name
        if os.path.exists(dbgfifo):
            os.remove(dbgfifo)
        os.mkfifo(dbgfifo)
        args = ['winedbg', 'Z:' + os.path.join(os.path.abspath(gdir), exe).replace('/', '\\'), '-w'] + os.environ.get('ARGS_' + name, '').split()
        stdin = os.open(dbgfifo, os.O_RDWR)
    procs[name] = subprocess.Popen(args, cwd=gdir, env=env, stdin=stdin,
                                   stdout=open('/tmp/pair_%s.log' % name, 'w'), stderr=subprocess.STDOUT)
    if stdin is not None:
        os.write(stdin, b'cont\n')
    disp[name] = display.Display(dpy)
    time.sleep(3)
if os.path.exists(FIFO):
    os.remove(FIFO)
os.mkfifo(FIFO)
log = open(LOG, 'a', buffering=1)


def key(d, name):
    c = d.keysym_to_keycode(XK.string_to_keysym(name))
    xtest.fake_input(d, X.KeyPress, c); d.sync(); time.sleep(0.08)
    xtest.fake_input(d, X.KeyRelease, c); d.sync(); time.sleep(0.08)


running = True
while running:
    with open(FIFO) as f:
        for line in f:
            line = line.strip()
            if not line:
                continue
            if line == 'quit':
                running = False
                break
            if line.startswith('shot:'):
                for name, (_, _, dpy) in games.items():
                    subprocess.run(['import', '-display', dpy, '-window', 'root', '/tmp/pair_%s_%s.png' % (name, line[5:])])
                log.write('ok %s\n' % line)
                continue
            who, cmd = line.split(' ', 1)
            d = disp[who]
            op, _, arg = cmd.partition(':')
            if op == 'click':
                x, y = map(int, arg.split(','))
                xtest.fake_input(d, X.MotionNotify, x=x, y=y); d.sync(); time.sleep(0.3)
                xtest.fake_input(d, X.ButtonPress, 1); d.sync(); time.sleep(0.12)
                xtest.fake_input(d, X.ButtonRelease, 1); d.sync(); time.sleep(0.3)
            elif op == 'key':
                key(d, arg)
            elif op == 'type':
                for ch in arg:
                    key(d, {'.': 'period', ' ': 'space'}.get(ch, ch))
            elif op == 'wait':
                time.sleep(float(arg))
            alive = {n: p.poll() is None for n, p in procs.items()}
            log.write('ok %s alive %s\n' % (line, alive))
for p in procs.values():
    p.terminate()
subprocess.run(['pkill', '-f', 'Game64.exe'])
subprocess.run(['pkill', '-f', r'Game\.exe'])
