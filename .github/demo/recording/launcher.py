"""Check the installed PX4 app icon and launch it on the fresh test emulator."""
import json
from pathlib import Path
import re
import struct
import subprocess
import sys
import time
import xml.etree.ElementTree as XML

out = Path(sys.argv[1])
package = 'org.px4.sitl.flight'
label = 'PX4 SITL'


def shell(*args):
    return subprocess.check_output(['adb', 'shell', *map(str, args)], text=True, timeout=20).strip()


def screen():
    png = subprocess.check_output(['adb', 'exec-out', 'screencap', '-p'], timeout=15)
    if not png.startswith(b'\x89PNG\r\n\x1a\n'):
        raise RuntimeError('No PNG screenshot')
    return png, struct.unpack('>II', png[16:24])


def find_icon():
    # Save only the selected app coordinates. The launcher tree is transient.
    shell('uiautomator', 'dump', '/data/local/tmp/app-drawer.xml')
    tree = XML.fromstring(shell('cat', '/data/local/tmp/app-drawer.xml'))
    for node in tree.iter('node'):
        if node.get('text') == label or node.get('content-desc') == label:
            bounds = list(map(int, re.findall(r'\d+', node.get('bounds', ''))))
            if len(bounds) == 4 and node.get('clickable') == 'true':
                return bounds
    return None


def launched():
    windows = shell('dumpsys', 'window')
    if any('mCurrentFocus' in line and package in line for line in windows.splitlines()):
        return True
    activities = shell('dumpsys', 'activity', 'activities')
    return any('ResumedActivity' in line and package in line for line in activities.splitlines())


if not shell('pm', 'path', package).startswith('package:'):
    raise RuntimeError('Application missing')
activity = shell('cmd', 'package', 'resolve-activity', '--brief',
                 '-a', 'android.intent.action.MAIN', '-c', 'android.intent.category.LAUNCHER', '-p', package)
if package not in activity or 'MainActivity' not in activity:
    raise RuntimeError('No launcher activity')

shell('am', 'force-stop', package)
shell('input', 'keyevent', 'KEYCODE_HOME')
time.sleep(2)
bounds = None
for attempt in range(3):
    _, (w,h) = screen()
    shell('input', 'swipe', w//2, h*4//5, w//2, h//6, 420)
    time.sleep(1.5)
    try:
        bounds = find_icon()
    except (subprocess.SubprocessError, XML.ParseError):
        continue
    if bounds:
        break
if bounds:
    image, _ = screen()
    (out / 'launcher.png').write_bytes(image)
    x1, y1, x2, y2 = bounds
    shell('input', 'tap', (x1+x2)//2, (y1+y2)//2)
    time.sleep(4)

via_icon = bool(bounds) and launched()
if not via_icon:
    # Some emulator system images have no searchable app drawer.
    shell('am', 'start', '-W', '-a', 'android.settings.APPLICATION_DETAILS_SETTINGS', '-d', 'package:' + package)
    time.sleep(2)
    (out / 'app-info.png').write_bytes(screen()[0])
    shell('am', 'start', '-W', '-a', 'android.intent.action.MAIN', '-c', 'android.intent.category.LAUNCHER', '-p', package)
    time.sleep(3)

ready = False
for _ in range(20):
    if launched():
        pid = shell('pidof', '-s', package)
        if pid.isdecimal() and 'Ready for takeoff' in shell('logcat', '-d', '--pid=' + pid, '-s', 'flight'):
            ready = True
            break
    time.sleep(1)

focused = launched()
(out / 'launched.png').write_bytes(screen()[0])
report = {'package': package, 'label':label, 'activity':activity.splitlines()[-1],
          'drawer_bounds':bounds, 'opened_by_tap':via_icon, 'focused':focused, 'ready':ready}
(out / 'launcher.json').write_text(json.dumps(report,indent=2) + '\n')
print(report)
if not focused:
    raise RuntimeError('Launcher did not bring the simulator to the foreground')
