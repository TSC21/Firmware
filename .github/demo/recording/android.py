#!/usr/bin/env python3
"""android.py APK FOLDER: the app in the window of the Android emulator on a virtual screen (DISPLAY), flown from a shell on this computer"""
import json, os, re, sys, time
from terminal import Capture, geometry, save_terminal, terminal_output
from session import Shell, fly, run
apk, out = sys.argv[1], os.path.abspath(sys.argv[2]); os.makedirs(out, exist_ok=True); began = time.time(); APP = 'org.px4.sitl.flight'; URL = 'udpout://127.0.0.1:14580'
terminal_fd = terminal_output(out)
terminal_display = os.environ['DISPLAY']
terminal_rect = geometry(terminal_display)
os.environ['DISPLAY'] = os.environ['PHONE_DISPLAY']
def say(text): print(f'[{time.time() - began:6.1f}] {text}', flush=True)
def adb(command): return run('adb', 'shell', command)
def log(): return run('adb', 'logcat', '-d', '-s', 'flight')
def wait_for(text, seconds=40):
    end = time.time() + seconds
    while not re.search(r'flight *: .*s: ' + text, log()):
        if time.time() > end: raise TimeoutError(f'the app has not said {text}')
        time.sleep(0.05)
def start():
    adb(f'am force-stop {APP}'); run('adb', 'logcat', '-c'); say(adb(f'am start -W -n {APP}/.MainActivity').splitlines()[-1]); wait_for('Ready for takeoff')
for command in ('settings put secure immersive_mode_confirmations confirmed', 'settings put system screen_off_timeout 1800000', 'settings put global heads_up_notifications_enabled 0'): adb(command)
say(run('adb', 'install', '-g', apk)); say(run('adb', 'emu', 'redir', 'add', 'udp:14580:14580'))
run('xdotool', 'mousemove', '1200', '750')  # beside the phone
start(); shell = Shell(out, URL); fly(shell, wait_for); shell.close(); say('rehearsed'); say('\n'.join(l.split('flight')[-1] for l in log().splitlines()))
tree = run('xwininfo', '-root', '-tree'); open(f'{out}/windows.txt', 'w').write(tree)
windows = [tuple(map(int, m)) for m in re.findall(r'"Android Emulator[^\n]*?(\d+)x(\d+)\+-?\d+\+-?\d+\s+\+(-?\d+)\+(-?\d+)', tree)]; say(f'windows {windows}'); w, h, x, y = max(windows, key=lambda v: v[0] * v[1])
run('ffmpeg', '-y', '-loglevel', 'error', '-f', 'x11grab', '-video_size', os.environ['SCREEN'], '-i', os.environ['DISPLAY'], '-frames:v', '1', f'{out}/screen.png')
start()
time.sleep(3)
shell = Shell(out, URL, display_fd=terminal_fd)
time.sleep(0.5)
terminal = Capture(out, 'terminal', terminal_display, terminal_rect, 12, 2)
phone = Capture(out, 'phone', os.environ['DISPLAY'], (w, h, x, y), 25, 8)
try:
    time.sleep(2.0)
    first = time.time()
    say('recording')
    fly(shell, wait_for)
    landed = time.time()
    say(f'landed after {landed - first:.1f} s')
    time.sleep(3.0)
finally:
    shell.close(f'{out}/shell.json')
    open(f'{out}/log.txt', 'w').write(log())
    video = phone.finish()
    save_terminal(terminal)
json.dump({'title': 'Android emulator', 'video': 'phone.mkv', 'video_starts': video, 'turn': 0, 'first': first, 'landed': landed}, open(f'{out}/take.json', 'w'))
say(open(f'{out}/log.txt').read())
