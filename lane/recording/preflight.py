"""Check the real shell, native display path and PNG contents before building PX4."""
import base64
import json
from pathlib import Path
import subprocess
import sys
import time

from PIL import Image, ImageChops

out = Path('preflight').resolve()
(out / 'terminal').mkdir(parents=True)
with subprocess.Popen([sys.argv[1], str(out)], stdin=subprocess.PIPE) as process:
    try:
        for _ in range(200):
            if (out / 'terminal-ready').exists():
                break
            if process.poll() is not None:
                raise RuntimeError('SwiftTerm exited')
            time.sleep(.1)
        else:
            raise TimeoutError('No shell prompt')
        time.sleep(.3)
        process.stdin.write(b'stty size\r')
        process.stdin.flush()
        time.sleep(1.5)
        process.stdin.close()
        if process.wait(timeout=15):
            raise RuntimeError('SwiftTerm failed')
    finally:
        if process.poll() is None:
            process.kill()

data = json.loads((out / 'terminal.json').read_text())
raw = b''.join(base64.b64decode(b) for _, b in json.loads((out / 'shell.json').read_text()))
assert b'14 54' in raw, raw
a, b = (Image.open(out / data['frames'][i][1]).convert('RGB') for i in (0, -1))
assert b.size == (data['width'], data['height'])
print('AppKit', b.size, 'native title bar', data['bar_pixels'], 'pixels')
diff = ImageChops.difference(a, b)
assert diff.convert('L').point(lambda n: 255 if n > 48 else 0).histogram()[255] > 500, 'empty captured view'
