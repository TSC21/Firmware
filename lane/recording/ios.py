"""Record one iPhone simulator and its controlling SwiftTerm window on a hosted Mac."""
import base64
import hashlib
import json
import os
from pathlib import Path
import plistlib
import random
import re
import signal
import subprocess
import sys
import time

from session import Keys, fly

APP = 'org.px4.sitl.flight'
HERE = Path(__file__).resolve().parent
DEVICE, FLIGHT, SESSION, DIRECTORY = sys.argv[1:]
OUT = Path(DIRECTORY).resolve()
OUT.mkdir(parents=True, exist_ok=False)
(OUT / 'terminal').mkdir()


def simctl(*args):
    return subprocess.check_output(['xcrun', 'simctl', *args], text=True, timeout=120).strip()


def until(predicate, seconds, task):
    end = time.monotonic() + seconds
    while not predicate():
        if time.monotonic() > end:
            raise TimeoutError(task)
        time.sleep(.01)


class Terminal(Keys):
    def __init__(self):
        self.connected = OUT / 'connected'
        self.random = random.Random(1)
        self.process = subprocess.Popen([str(Path(SESSION).resolve()), str(OUT)], cwd=HERE,
                                        stdin=subprocess.PIPE, bufsize=0)
        self.terminal = self.process.stdin.fileno()

    def ready(self):
        if self.process.poll() is not None:
            raise RuntimeError('The native terminal has exited')
        return (OUT / 'terminal-ready').exists()

    def finish(self):
        self.process.stdin.close()
        if self.process.wait(timeout=20):
            raise RuntimeError('SwiftTerm or its shell failed')


def validate():
    terminal = json.loads((OUT / 'terminal.json').read_text())
    frames = terminal['frames']
    times = [t for t, _ in frames]
    assert all((OUT / filename).stat().st_size > 0 for _, filename in frames)
    assert terminal['columns'] == 54 and terminal['rows'] == 14
    assert terminal['video_starts'] == times[0] < timing['first'] - .8
    assert times[-1] > timing['landed'] + 1.6
    assert all(b > a for a, b in zip(times, times[1:]))
    assert (OUT / 'phone.mov').stat().st_size > 0
    shell = json.loads((OUT / 'shell.json').read_text())
    assert all(a[0] <= b[0] for a, b in zip(shell, shell[1:]))
    assert shell[-1][0] < timing['landed'] + 1.6
    raw = b''.join(base64.b64decode(data) for _, data in shell)
    assert b'Connected to PX4 over UDP' in raw
    assert raw.count(b'<ActionResult.SUCCESS: 1>') == 5, raw
    assert b'action.land()' in raw and raw.rstrip().endswith(b'>>>'), raw
    assert 'good shaders: 1' in log.read_text()
    assert re.search(r's: Takeoff.*s: Hold.*s: Land\b.*s: Landed', log.read_text(), re.S)
    print(len(frames), 'terminal frames, longest interval', round(max(b-a for a,b in zip(times,times[1:])), 3))
    print(raw.decode(errors='replace'))


def wait_for(text, seconds=60):
    until(lambda: log.exists() and re.search('s: ' + text, log.read_text()), seconds, text)


if os.environ.get('GITHUB_ACTIONS') != 'true':
    raise RuntimeError('Only run this in a fresh hosted simulator job')

simctl('install', DEVICE, FLIGHT)
log = Path(simctl('get_app_container', DEVICE, APP, 'data')) / 'Documents' / 'log.txt'
if log.exists():
    raise RuntimeError('Expected a fresh simulator application container')
# Inspect only our app on the new simulator, before it starts.
installed = Path(simctl('get_app_container', DEVICE, APP, 'app'))
with (installed / 'Info.plist').open('rb') as file:
    icon = plistlib.load(file)['CFBundleIcons']['CFBundlePrimaryIcon']
assert icon['CFBundleIconName'] == 'AppIcon'
assets = [f for f in installed.iterdir() if f.name == 'Assets.car' or f.match('AppIcon*.png')]
assert assets
hashes = {}
for asset in assets:
    payload = asset.read_bytes()
    assert payload and payload == (Path(FLIGHT) / asset.name).read_bytes()
    hashes[asset.name] = hashlib.sha256(payload).hexdigest()
    if asset.suffix == '.png':
        (OUT / asset.name).write_bytes(payload)
(OUT / 'installed-icon.json').write_text(json.dumps({'icon': icon, 'sha256': hashes}, indent=2))
time.sleep(2)
simctl('io', DEVICE, 'screenshot', '--mask=black', str(OUT / 'springboard.png'))
shell = video = None
timing = {'title': 'iPhone simulator', 'video': 'phone.mov', 'turn': 270}
try:
    print(simctl('launch', DEVICE, APP), flush=True)
    wait_for('Ready for takeoff', 120)
    time.sleep(3)
    simctl('io', DEVICE, 'screenshot', '--mask=black', str(OUT / 'screen.png'))
    shell = Terminal()
    until(shell.ready, 20, 'native terminal startup')
    recording = OUT / 'recording.log'
    with recording.open('wb') as stream:
        video = subprocess.Popen(['xcrun', 'simctl', 'io', DEVICE, 'recordVideo', '--codec=h264',
                                  '--mask=black', '--force', str(OUT / 'phone.mov')], stderr=stream)
    until(lambda: 'Recording started' in recording.read_text(errors='replace'), 30, 'simulator recorder')
    timing['video_starts'] = time.time()
    epoch_offset = timing['video_starts'] - time.monotonic()
    time.sleep(2)
    timing['first'] = time.time()
    fly(shell, wait_for)
    timing['landed'] = time.time()
    time.sleep(3)
    if abs(time.time() - time.monotonic() - epoch_offset) > .05:
        raise RuntimeError('Host clock moved during recording')
    video.send_signal(signal.SIGINT)
    if video.wait(timeout=60) not in (0, 130, -signal.SIGINT):
        raise RuntimeError('Simulator recording failed')
    shell.finish()
    (OUT / 'take.json').write_text(json.dumps(timing, indent=2))
    validate()
finally:
    if video is not None and video.poll() is None:
        video.kill()
        video.wait()
    if shell is not None and shell.process.poll() is None:
        shell.process.terminate()
        shell.process.wait(timeout=10)
    if log.exists():
        text = log.read_text()
        (OUT / 'log.txt').write_text(text)
        print(text)
    simctl('uninstall', DEVICE, APP)
