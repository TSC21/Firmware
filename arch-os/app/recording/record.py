#!/usr/bin/env python3
"""record.py APP WALLPAPER OUTPUT_FOLDER: a person with a mouse uses the app in the window of the Android emulator. DISPLAY is a virtual screen, the emulator runs on it already"""
import os, re, signal, subprocess, sys, time

app_file, wallpaper_file, out = sys.argv[1:4]
os.makedirs(out, exist_ok=True)
SCREEN = os.environ.get('SCREEN', '900x1720')
start_time = time.time()
POINT_1, POINT_2 = (235, 950), (625, 1020)  # on the display of the phone: where the mouse sends the quadrotor


def say(text): print(f'[{time.time() - start_time:6.1f}] {text}', flush=True)


def run(*command, timeout=60):
    result = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=timeout)
    return result.stdout.strip()


def adb(command, timeout=60): return run('adb', 'shell', command, timeout=timeout)


def picture(name): run('ffmpeg', '-y', '-loglevel', 'error', '-f', 'x11grab', '-video_size', SCREEN, '-i', os.environ['DISPLAY'], '-frames:v', '1', f'{out}/{name}.png')


def bounds():
    """Middle of everything with a text on the phone, in its pixels"""
    for attempt in range(5):
        tree = adb('rm -f /sdcard/ui.xml; uiautomator dump /sdcard/ui.xml > /dev/null; cat /sdcard/ui.xml')
        found = {}
        for node in re.findall(r'<node [^>]*>', tree):
            text, box = re.search(r' text="([^"]*)"', node), re.search(r'bounds="\[(\d+),(\d+)\]\[(\d+),(\d+)\]"', node)
            description = re.search(r'content-desc="([^"]*)"', node)
            label = (text and text[1]) or (description and description[1])
            if label and box: found[label] = ((int(box[1]) + int(box[3])) // 2, (int(box[2]) + int(box[4])) // 2)
        if found: return found
        time.sleep(1)
    return {}


class Phone:
    """The window of the emulator: from the pixels of the phone to those of the screen"""

    def __init__(self, display_x, display_y, frame_width):
        tree = run('xwininfo', '-root', '-tree')
        open(f'{out}/windows.txt', 'w').write(tree)
        windows = [tuple(map(int, m)) for m in re.findall(r'"Android Emulator[^\n]*?(\d+)x(\d+)\+-?\d+\+-?\d+\s+\+(-?\d+)\+(-?\d+)', tree)]
        say(f'windows of the emulator: {windows}')
        self.width, self.height, self.x, self.y = max(windows, key=lambda w: w[0] * w[1])
        self.scale = self.width / frame_width
        self.display_x, self.display_y = display_x, display_y
        self.pointer = (self.x + self.width * 0.5, self.y + self.height * 0.72)
        run('xdotool', 'mousemove', *map(str, map(round, self.pointer)))

    def on_screen(self, x, y): return self.x + (self.display_x + x) * self.scale, self.y + (self.display_y + y) * self.scale

    def move(self, x, y, seconds=0.7):
        to, steps, command = self.on_screen(x, y), max(2, int(seconds / 0.016)), []
        for i in range(1, steps + 1):
            k = i / steps
            k = k * k * (3 - 2 * k)
            command += ['mousemove', str(round(self.pointer[0] + (to[0] - self.pointer[0]) * k)), str(round(self.pointer[1] + (to[1] - self.pointer[1]) * k)), 'sleep', '0.016']
        run('xdotool', *command)
        self.pointer = to

    def tap(self, x, y, seconds=0.7):
        self.move(x, y, seconds)
        time.sleep(0.12)
        run('xdotool', 'mousedown', '1', 'sleep', '0.09', 'mouseup', '1')


def log(): return run('adb', 'logcat', '-d', '-s', 'flight')


def wait_for(text, seconds=40, count=1):
    end = time.time() + seconds
    while time.time() < end:
        if len(re.findall(r'flight *: .*' + re.escape(text), log())) >= count: return True
        time.sleep(0.1)
    say(f'NOT SEEN: {text}')
    return False


# The emulator tells once that it runs in a virtual machine
for dialog in run('xdotool', 'search', '--name', 'Nested Virtualization').split():
    run('xdotool', 'windowactivate', '--sync', dialog, 'key', 'Return', 'sleep', '0.5')
say(f"dialogs left: {run('xdotool', 'search', '--name', 'Nested Virtualization')!r}")

# The phone: no network, a quiet status bar, taps that one can see, a calm picture on the home screen
for command in ('settings put system show_touches 1', 'settings put system screen_off_timeout 1800000', 'cmd connectivity airplane-mode enable', 'settings put global sysui_demo_allowed 1',
                'am broadcast -a com.android.systemui.demo -e command enter', 'am broadcast -a com.android.systemui.demo -e command clock -e hhmm 1200',
                'am broadcast -a com.android.systemui.demo -e command battery -e level 100 -e plugged false', 'am broadcast -a com.android.systemui.demo -e command notifications -e visible false',
                'cmd overlay enable-exclusive --category com.android.internal.systemui.navbar.gestural'):
    adb(command)
say(run('adb', 'install', wallpaper_file, timeout=120))
say(adb('am start -W -n org.px4.sitl.wallpaper/.Wallpaper'))
say(run('adb', 'install', '--install-reason', '4', app_file, timeout=120))
time.sleep(3)

# Rehearsal: where are the icon and the buttons?
adb('input keyevent HOME')
time.sleep(2)
home = bounds()
say(f'home screen: {home}')
picture('home')
run('adb', 'logcat', '-c')
adb('am start -W -n org.px4.sitl.flight/.MainActivity')
wait_for('Ready for takeoff')
time.sleep(1)
app = {name: (int(x), int(y)) for name, x, y in re.findall(r'button (.+) at (\d+) (\d+)', log())}
say(f'buttons: {app}')
picture('app')
adb('input keyevent BACK')  # ends the flight. The process stays, so the app opens faster the next time
time.sleep(2)
adb('input keyevent HOME')
time.sleep(2)

phone = Phone(*map(int, os.environ.get('FRAME', '33 37 791').split()))
say(f'window {phone.width} x {phone.height} at {phone.x}, {phone.y}, scale {phone.scale:.3f}')
picture('before')
run('adb', 'logcat', '-c')
grab = subprocess.Popen(['ffmpeg', '-y', '-loglevel', 'warning', '-f', 'x11grab', '-draw_mouse', '1', '-framerate', '30', '-video_size', SCREEN, '-i', os.environ['DISPLAY'],
                         '-c:v', 'libx264', '-preset', 'ultrafast', '-crf', '10', '-pix_fmt', 'yuv444p', f'{out}/raw.mkv'], stdin=subprocess.PIPE)
time.sleep(1.5)
say('recording')
phone.tap(*home['PX4 SITL'])
if not wait_for('Ready for takeoff', 15): adb('am start -n org.px4.sitl.flight/.MainActivity')
time.sleep(1.6)
phone.tap(*app['Take off'])
wait_for('Hold')
phone.tap(*POINT_1)
time.sleep(3.2)
picture('flying')
phone.tap(*POINT_2)
time.sleep(3.4)
phone.tap(*app['Land'])
wait_for('Ready for takeoff', count=2)
time.sleep(1.2)
grab.send_signal(signal.SIGINT)
grab.wait(30)
say('recorded')
open(f'{out}/log.txt', 'w').write(run('adb', 'logcat', '-d', '-v', 'time', '-s', 'flight', 'AndroidRuntime', 'DEBUG'))
