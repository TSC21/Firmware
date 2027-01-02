"""Run the host PTY in a real terminal. The launcher's stdout carries the live session only."""
import json
import os
from pathlib import Path
import re
import signal
import subprocess
import time
import tty


def terminal_output(folder):
    fd = os.dup(1)
    if not os.isatty(fd) or os.get_terminal_size(fd) != (54, 14):
        raise RuntimeError('Expected a 54 by 14 terminal')
    tty.setraw(fd)
    with open(Path(folder) / 'capture.log', 'ab', buffering=0) as log:
        os.dup2(log.fileno(), 1)
        os.dup2(log.fileno(), 2)
    return fd


def geometry(display):
    info = subprocess.check_output(['xwininfo', '-display', display, '-id', os.environ['WINDOWID']], text=True)
    def number(name):
        return int(re.search(name + r':\s+(-?\d+)', info).group(1))
    return number('Width'), number('Height'), number('Absolute upper-left X'), number('Absolute upper-left Y')


class Capture:
    def __init__(self, folder, name, display, geometry, fps, crf):
        self.folder, self.name = Path(folder), name
        w, h, x, y = geometry
        self.width, self.height = w, h
        self.log = self.folder / (name + '-capture.log')
        self.started = time.time()
        with open(self.log, 'wb') as log:
            self.proc = subprocess.Popen([
                'ffmpeg', '-hide_banner', '-nostdin', '-nostats', '-y', '-copyts',
                '-f', 'x11grab', '-draw_mouse', '0', '-framerate', str(fps),
                '-video_size', f'{w}x{h}', '-i', f'{display}+{x},{y}',
                '-vf', 'showinfo,setpts=PTS-STARTPTS', '-fps_mode', 'passthrough',
                '-c:v', 'libx264', '-threads', '1', '-preset', 'ultrafast', '-crf', str(crf),
                '-pix_fmt', 'yuv444p', str(self.folder / (name + '.mkv'))
            ], stdout=subprocess.DEVNULL, stderr=log)

    def finish(self):
        self.proc.send_signal(signal.SIGINT)
        code = self.proc.wait(timeout=30)
        if code not in (0, 255):
            raise RuntimeError(f'{self.name} capture exited {code}')
        # The X11 source timestamps frames with the Unix clock. Retain the time
        # of the first frame, not an estimate of when ffmpeg started grabbing.
        info = self.log.read_text(errors='replace')
        scale = re.search(r'config in time_base:\s*(\d+)/(\d+)', info)
        frame = re.search(r'\bn:\s*0\s+pts:\s*(\d+)', info)
        if not frame or not scale:
            raise RuntimeError('Missing X11 frame timestamps')
        origin = int(frame[1]) * int(scale[1]) / int(scale[2])
        if not self.started - 0.1 <= origin < self.started + 2:
            raise RuntimeError(f'Unexpected capture origin {origin} for {self.name}')
        return origin


def save_terminal(recording):
    data = {'video': 'terminal.mkv', 'video_starts': recording.finish(),
            'width': recording.width, 'height': recording.height, 'columns': 54,
            'rows': 14, 'padding': 12, 'titlebar': False, 'application': 'xterm'}
    (recording.folder / 'terminal.json').write_text(json.dumps(data, indent=2) + '\n')
