#!/usr/bin/env python3
"""record.py APP WALLPAPER OUTPUT_FOLDER: a person with a mouse uses the app in the window of the Android emulator. DISPLAY is a virtual screen, the emulator runs on it already"""
import os, re, signal, sqlite3, subprocess, sys, time

app_file, wallpaper_file, out = sys.argv[1:4]
os.makedirs(out, exist_ok=True)
SCREEN = os.environ['SCREEN']
start_time = time.time()
POINT_1, POINT_2 = (152, 742), (456, 828)  # on the display of the phone: where the mouse sends the quadrotor


def say(text): print(f'[{time.time() - start_time:6.1f}] {text}', flush=True)


def run(*command, timeout=60):
    result = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=timeout)
    return result.stdout.strip()


def adb(command, timeout=60): return run('adb', 'shell', command, timeout=timeout)


def picture(name): run('ffmpeg', '-y', '-loglevel', 'error', '-f', 'x11grab', '-video_size', SCREEN, '-i', os.environ['DISPLAY'], '-frames:v', '1', f'{out}/{name}.png')


def arrange_home_screen():
    """The second page of the home screen gets the icon of the app and nothing else, the first one has a bar to search. The launcher keeps this in a database"""
    folder, app = '/data/data/com.android.launcher3/databases', 'org.px4.sitl.flight/.MainActivity'
    run('adb', 'root')
    time.sleep(3)
    run('adb', 'wait-for-device')
    adb('am force-stop com.android.launcher3')
    names = [n for n in adb(f'ls {folder}').split() if n.startswith('launcher') and n.endswith('.db')]
    say(f'databases of the launcher: {names}')
    for name in names:
        for part in ('', '-wal', '-shm'): run('adb', 'pull', f'{folder}/{name}{part}', f'{out}/{name}{part}')
        base = sqlite3.connect(f'{out}/{name}')
        base.execute('delete from favorites where container = -100')
        base.execute("delete from favorites where title like 'WebView%'")  # at the bottom stay telephone, messages and camera, in the middle
        for title, cell in (('Phone', 1), ('Messaging', 2), ('Camera', 3)): base.execute('update favorites set screen = ?, cellX = ? where title = ?', (cell, cell, title))
        columns = [c[1] for c in base.execute('pragma table_info(favorites)')]
        icon = {'_id': 900, 'title': 'PX4 SITL', 'container': -100, 'screen': 1, 'cellX': 1, 'cellY': 1, 'spanX': 1, 'spanY': 1, 'itemType': 0, 'profileId': 0, 'appWidgetId': -1,
                'intent': f'#Intent;action=android.intent.action.MAIN;category=android.intent.category.LAUNCHER;launchFlags=0x10200000;component={app};end'}
        icon = {k: v for k, v in icon.items() if k in columns}
        base.execute(f"insert into favorites ({','.join(icon)}) values ({','.join('?' * len(icon))})", list(icon.values()))
        base.commit()
        base.execute('pragma wal_checkpoint(truncate)')
        say([tuple(r) for r in base.execute('select title, container, screen, cellX, cellY, itemType from favorites')])
        base.close()
        run('adb', 'push', f'{out}/{name}', f'{folder}/{name}')
        adb(f'rm -f {folder}/{name}-wal {folder}/{name}-shm; chown $(stat -c %u:%g {folder}) {folder}/{name}; chmod 660 {folder}/{name}; restorecon {folder}/{name}')
    adb('am force-stop com.android.launcher3')
    adb('input keyevent HOME')
    time.sleep(3)


def go_home():
    adb('input keyevent HOME')
    time.sleep(1.5)
    adb('input swipe 480 600 60 600 150')
    time.sleep(1.5)


def bounds():
    """Middle of everything with a text on the phone, in its pixels"""
    tree = adb('rm -f /sdcard/ui.xml; uiautomator dump /sdcard/ui.xml > /dev/null; cat /sdcard/ui.xml')
    found = {}
    for node in re.findall(r'<node [^>]*>', tree):
        text, box = re.search(r' (?:text|content-desc)="([^"]+)"', node), re.search(r'bounds="\[(\d+),(\d+)\]\[(\d+),(\d+)\]"', node)
        if text and box: found[text[1]] = ((int(box[1]) + int(box[3])) // 2, (int(box[2]) + int(box[4])) // 2)
    return found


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
        self.console = True
        self.rest()

    def rest(self):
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
        """The pointer of the mouse goes there, and the emulator's console touches the display. Clicks of a virtual mouse sometimes do not arrive"""
        self.move(x, y, seconds)
        time.sleep(0.12)
        if not self.console: return adb(f'input tap {x} {y}')
        for pressed, seconds in (('1', 0.2), ('0', 0.05)):
            run('adb', 'emu', 'event', 'mouse', str(x), str(y), '0', pressed)
            time.sleep(seconds)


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

# The phone: no network, taps that one can see, a calm picture on the home screen
for command in ('settings put system show_touches 1', 'settings put system screen_off_timeout 1800000', 'cmd connectivity airplane-mode enable', 'settings put global sysui_demo_allowed 1',
                'cmd overlay enable-exclusive --category com.android.internal.systemui.navbar.gestural'):
    adb(command)
say(run('adb', 'install', wallpaper_file, timeout=120))
say(adb('am start -W -n org.px4.sitl.wallpaper/.Wallpaper'))
say(run('adb', 'install', app_file, timeout=120))
arrange_home_screen()
adb('cmd statusbar collapse')
for command in ('enter', 'clock -e hhmm 1200', 'battery -e level 100 -e plugged false', 'notifications -e visible false', 'network -e airplane show', 'status -e volume hide'):
    say(adb(f'am broadcast -a com.android.systemui.demo -e command {command}').splitlines()[-1])  # a quiet status bar
go_home()

# Rehearsal: where are the icon and the buttons, and how fast is the drawing?
home = bounds()
home['PX4 SITL'] = (home['PX4 SITL'][0] + 4, home['PX4 SITL'][1] - 18)  # on the picture, not on the name
say(f'home screen: {home}')
picture('home')


def rehearse(app, seconds):
    """Opens the app as a finger does, and asks it where its buttons are"""
    say(f"{os.path.basename(app)}: {run('adb', 'install', '-r', app, timeout=120)}")
    run('adb', 'logcat', '-c')
    go_home()
    phone.tap(*home['PX4 SITL'])
    if not wait_for('Ready for takeoff', 20):
        say('the console does not touch the display, Android does it')
        phone.console = False
        phone.tap(*home['PX4 SITL'])
        wait_for('Ready for takeoff')
    time.sleep(seconds)
    say('\n'.join(l.split('flight')[-1] for l in log().splitlines() if 'pictures' in l or 'Ready' in l))
    places = {name: (int(x), int(y)) for name, x, y in re.findall(r'button (.+) at (\d+) (\d+)', log())}
    picture('app_' + os.path.basename(app))
    adb('input keyevent BACK')  # ends the flight. The process stays, so the app opens faster the next time
    time.sleep(2)
    return places


phone = Phone(*map(int, os.environ['FRAME'].split()))
say(f'window {phone.width} x {phone.height} at {phone.x}, {phone.y}, scale {phone.scale:.3f}')
app = rehearse(app_file, 6)
app = {'Take off': (app['Take off'][0] + 66, app['Take off'][1] + 2), 'Land': (app['Land'][0] + 52, app['Land'][1] + 2)}  # beside the words
say(f'buttons: {app}')
say(run('sh', '-c', 'grep -m1 "model name" /proc/cpuinfo; top -b -n 1 | head -9'))
go_home()
phone.rest()
picture('before')
run('adb', 'logcat', '-c')
corner = (phone.x - 14, phone.y - 14)  # a little more than the phone and the tools beside it
grab = subprocess.Popen(['ffmpeg', '-y', '-loglevel', 'warning', '-f', 'x11grab', '-draw_mouse', '1', '-framerate', '25', '-video_size', f'{(phone.width + 96) // 2 * 2}x{(phone.height + 28) // 2 * 2}',
                         '-i', f"{os.environ['DISPLAY']}+{corner[0]},{corner[1]}",
                         '-c:v', 'libx264', '-preset', 'ultrafast', '-crf', '10', '-pix_fmt', 'yuv444p', f'{out}/raw.mkv'], stdin=subprocess.PIPE)
time.sleep(1.5)
say('recording')
phone.tap(*home['PX4 SITL'])
if not wait_for('Ready for takeoff', 15): adb('am start -n org.px4.sitl.flight/.MainActivity')
time.sleep(1.3)
phone.tap(*app['Take off'])
wait_for('Hold')
phone.tap(*POINT_1)
time.sleep(2.9)
phone.tap(*POINT_2)
time.sleep(3.1)
phone.tap(*app['Land'])
wait_for('Ready for takeoff', count=2)
time.sleep(2)
grab.send_signal(signal.SIGINT)
grab.wait(30)
say('recorded')
open(f'{out}/log.txt', 'w').write(run('adb', 'logcat', '-d', '-v', 'time', '-s', 'flight', 'AndroidRuntime', 'DEBUG'))
