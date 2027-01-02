"""Check the recorded device and the live terminal independently of xterm's exit code."""
import base64
import hashlib
import json
import math
from pathlib import Path
import re
import subprocess
import sys

out = Path(sys.argv[1])
read = lambda name: json.loads((out / name).read_text())
take, term, shell = read('take.json'), read('terminal.json'), read('shell.json')

def require(ok, reason):
    if not ok:
        raise RuntimeError(reason)

def inspect(meta):
    raw = subprocess.check_output(['ffprobe', '-v', 'error', '-select_streams', 'v:0',
        '-show_entries', 'stream=width,height,codec_name:format=duration,start_time', '-of', 'json',
        str(out / meta['video'])], text=True)
    stats = json.loads(raw)
    stream = stats['streams'][0]
    length = float(stats['format']['duration'])
    require(abs(float(stats['format']['start_time'])) < 0.1, 'recording did not start at zero')
    require(meta['video_starts'] <= take['first'] - 0.8, 'missing session opening')
    require(meta['video_starts'] + length >= take['landed'] + 1.6, 'missing landing')
    return {'width': stream['width'], 'height': stream['height'], 'duration': length,
            'start': meta['video_starts'], 'codec': stream['codec_name']}

require(take['first'] < take['landed'] and take['video'] == 'phone.mkv', 'invalid metadata')
require(term['application'] == 'xterm' and term['video'] == 'terminal.mkv', 'wrong terminal')
phone, terminal = inspect(take), inspect(term)
require(abs(phone['width']/phone['height'] - 1174/540) < 0.025, 'phone aspect ratio')
require((terminal['width'], terminal['height']) == (term['width'], term['height']), 'terminal geometry')
require((term['columns'],term['rows']) == (54, 14), 'terminal grid')
times = [row[0] for row in shell]
require(times and times == sorted(times) and all(map(math.isfinite, times)), 'invalid PTY timing')
output = b''.join(base64.b64decode(buf, validate=True) for _, buf in shell).decode()
require(output.count('ActionResult.SUCCESS') == 5 and 'Traceback' not in output, 'MAVSDK actions')
commands = ['action.arm()', 'action.takeoff()', 'action.goto_location(47.39780, 8.54561, 490, 10)',
            'action.goto_location(47.397742, 8.545594, 490, 0)', 'action.land()']
positions = [output.index(cmd) for cmd in commands]
require(positions == sorted(positions), 'MAVSDK command order')
states = re.findall(r'flight\s*:\s+[.0-9]+ s: (.*)', (out / 'log.txt').read_text())
require(re.search(r'Ready for takeoff.*Takeoff.*Hold.*Land\b.*Landed', ' '.join(states)), 'Android mode sequence')
files = ['phone.mkv', 'terminal.mkv', 'take.json', 'terminal.json', 'shell.json', 'log.txt']
receipt = {'phone':phone,'terminal':terminal,'states':states,'actions':commands,'successes':5,
           'sha256':{p:hashlib.sha256((out/p).read_bytes()).hexdigest() for p in files}}
(out/'checked.json').write_text(json.dumps(receipt,indent=2)+'\n')
print(json.dumps(receipt,indent=2))
