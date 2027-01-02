"""Observe an iOS Simulator UI test. Only UIKit buttons in the installed app can issue PX4 commands."""
import csv
import hashlib
import json
import os
from pathlib import Path
import plistlib
import re
import signal
import subprocess
import sys
import time

APP = 'org.px4.sitl.flight'
DEVICE, FLIGHT, DIRECTORY = sys.argv[1:]
OUT = Path(DIRECTORY).resolve()


def simctl(*args):
    return subprocess.check_output(['xcrun', 'simctl', *args], text=True, timeout=120).strip()


def wait_for(predicate, seconds, reason):
    deadline = time.monotonic() + seconds
    while not predicate():
        if time.monotonic() > deadline or tests.poll() is not None:
            raise RuntimeError(reason)
        time.sleep(.025)


def validate():
    log = (OUT / 'log.txt').read_text()
    assert 'good shaders: 1' in log
    assert re.search(r's: Takeoff.*s: Hold.*s: Land\b.*s: Landed', log, re.S), log
    events = re.findall(r'(?m)^([0-9.]+) (down|request) (\w+)$', log)
    assert [(kind, name) for _, kind, name in events] == [
        (kind, name) for name in ['takeoff', 'out', 'back', 'land'] for kind in ['down', 'request']
    ], events
    with (OUT / 'commands.csv').open() as f:
        trace = list(csv.DictReader(f))
    assert not any(row['event'] in ('failsafe', 'timeout') for row in trace)
    sent = [row for row in trace if row['event'] == 'send']
    answers = [row for row in trace if row['event'] == 'ack' and row['result'] != '5']
    completed = [row for row in trace if row['event'] == 'complete']
    codes = ['22', '400', '192', '192', '21']
    assert [row['command'] for row in sent] == codes
    assert [row['command'] for row in answers] == codes and all(row['result'] == '0' for row in answers)
    assert [row['action'] for row in completed] == ['0', '1', '2', '3']
    assert any(r['nav'] == '18' and r['armed'] == '1' for r in trace)
    assert float(completed[0]['height_m']) > 1.4
    assert float(completed[1]['north_m']) > 4.5 and abs(float(completed[2]['north_m'])) < 1.0
    assert completed[-1]['grounded'] == completed[-1]['landed'] == '1' and completed[-1]['armed'] == '0'
    assert all(float(s['wall_s']) <= float(a['wall_s']) for s, a in zip(sent, answers))
    for press, send in zip(events[::2], [sent[0], sent[2], sent[3], sent[4]]):
        assert float(press[0]) < float(send['wall_s'])
    assert float(events[0][0]) > timing['video_starts'] + 1.
    assert (OUT / 'phone.mov').stat().st_size > 0
    timing['first'] = float(events[0][0])
    (OUT / 'take.json').write_text(json.dumps(timing, indent=2))


if os.environ.get('GITHUB_ACTIONS') != 'true':
    raise RuntimeError('Only run this in a fresh hosted simulator job')

OUT.mkdir(parents=True, exist_ok=False)
simctl('install', DEVICE, FLIGHT)
docs = Path(simctl('get_app_container', DEVICE, APP, 'data')) / 'Documents'
log = docs / 'log.txt'
if log.exists():
    raise RuntimeError('Expected a fresh simulator application container')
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

tests = video = None
timing = {'title': 'iPhone simulator', 'video': 'phone.mov', 'turn': 270}
try:
    with (OUT / 'xctest.log').open('wb') as stream:
        tests = subprocess.Popen([
            'xcodebuild', '-project', 'lane/Touch.xcodeproj', '-scheme', 'Touch',
            '-destination', f'platform=iOS Simulator,id={DEVICE}', '-derivedDataPath', 'ui-build',
            '-parallel-testing-enabled', 'NO', '-maximum-concurrent-test-simulator-destinations', '1',
            'test-without-building'
        ], stdout=stream, stderr=subprocess.STDOUT)

    wait_for(lambda: log.exists(), 180, 'XCUITest launch')
    recording = OUT / 'recording.log'
    with recording.open('wb') as stream:
        video = subprocess.Popen(['xcrun', 'simctl', 'io', DEVICE, 'recordVideo', '--codec=h264',
                                  '--mask=black', '--force', str(OUT / 'phone.mov')], stderr=stream)
    wait_for(lambda: 'Recording started' in recording.read_text(errors='replace'), 30, 'simulator recorder')
    timing['video_starts'] = time.time()
    epoch_offset = timing['video_starts'] - time.monotonic()
    wait_for(lambda: 's: Landed' in log.read_text(), 150, 'confirmed landing')
    timing['landed'] = float(re.search(r'(?m)^([0-9.]+) [0-9.]+ s: Landed$', log.read_text())[1])
    time.sleep(2.5)
    if abs(time.time() - time.monotonic() - epoch_offset) > .05:
        raise RuntimeError('Host clock moved during recording')
    video.send_signal(signal.SIGINT)
    if video.wait(timeout=60) not in (0, 130, -signal.SIGINT):
        raise RuntimeError('Simulator recording failed')
    if tests.wait(timeout=90):
        raise RuntimeError('XCUITest failed')
finally:
    if video is not None and video.poll() is None:
        video.send_signal(signal.SIGINT)
        try:
            video.wait(timeout=20)
        except subprocess.TimeoutExpired:
            video.kill()
            video.wait()
    if tests is not None and tests.poll() is None:
        tests.terminate()
        tests.wait(timeout=30)
    for name in ('log.txt', 'commands.csv'):
        path = docs / name
        if path.exists():
            (OUT / name).write_bytes(path.read_bytes())
    (OUT / 'timing.json').write_text(json.dumps(timing, indent=2))
    for name in ('xctest.log', 'log.txt', 'commands.csv'):
        path = OUT / name
        if path.exists():
            print(path.read_text(errors='replace')[-3500:])
    simctl('uninstall', DEVICE, APP)

validate()
