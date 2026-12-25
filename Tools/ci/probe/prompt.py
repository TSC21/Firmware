"""How does px4.exe end while it shows its prompt? prompt.py PX4.EXE ETC ROUNDS, on Windows, needs pywinpty.

Seven ways, in a pseudo console and with pipes. One RESULT line for each start."""
import ctypes
import os
import pathlib
import re
import subprocess
import sys
import tempfile
import threading
import time

from winpty import PtyProcess

px4, etc, rounds = pathlib.Path(sys.argv[1]).resolve(), pathlib.Path(sys.argv[2]).resolve(), int(sys.argv[3])
client = px4.with_name('px4-shutdown.exe')
if not client.exists():
    os.link(px4, client)
env = dict({k: v for k, v in os.environ.items() if not k.startswith('PX4_')}, PX4_SIM_MODEL='sihsim_quadx')
ctypes.windll.kernel32.SetConsoleCtrlHandler(None, False)  # the runner starts programs with Ctrl+C ignored
LIMIT = 15


class Console:
    def __init__(self, arguments, folder):
        self.pty = PtyProcess.spawn(subprocess.list2cmdline([str(px4), *arguments, str(etc)]), cwd=folder, env=env, dimensions=(50, 120))
        self.pid, self.output = self.pty.pid, b''
        threading.Thread(target=self.read, daemon=True).start()

    def read(self):
        try:
            while True:
                self.output = (self.output + self.pty.read(65536).encode())[-300000:]
        except (EOFError, OSError):
            pass

    def type(self, text):
        self.pty.write(text)

    def status(self):
        return None if self.pty.isalive() else self.pty.exitstatus


class Pipe:
    def __init__(self, arguments, folder, first=None):
        self.process = subprocess.Popen([str(px4), *arguments, str(etc)], cwd=folder, env=env, stdin=subprocess.PIPE,
                                        stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        self.pid, self.output = self.process.pid, b''
        threading.Thread(target=self.read, daemon=True).start()
        if first is not None:
            self.process.stdin.write(first)
            self.process.stdin.close()

    def read(self):
        while data := self.process.stdout.read1(65536):
            self.output = (self.output + data)[-300000:]

    def type(self, text):
        self.process.stdin.write(text.encode())
        self.process.stdin.flush()

    def status(self):
        return self.process.poll()


def wait(condition, seconds):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        if condition():
            return True
        time.sleep(0.02)
    return False


def second_window(_):
    result = subprocess.run([str(client)], env=env, stdin=subprocess.DEVNULL, capture_output=True, timeout=LIMIT)
    return f'client returned {result.returncode}'


WAYS = {
    'console: shutdown typed': (lambda f: Console([], f), lambda p: p.type('shutdown\r')),
    'console: px4-shutdown from a second window': (lambda f: Console([], f), second_window),
    'console: Ctrl+C': (lambda f: Console([], f), lambda p: p.type('\x03')),
    'open pipe: shutdown typed': (lambda f: Pipe([], f), lambda p: p.type('shutdown\r\n')),
    'open pipe: px4-shutdown from a second window': (lambda f: Pipe([], f), second_window),
    'pipe that has ended: echo shutdown | px4': (lambda f: Pipe([], f, b'shutdown\r\n'), None),
    'px4 -d: px4-shutdown from a second window': (lambda f: Pipe(['-d'], f), second_window),
}
for i in range(rounds):
    for name, (start, stop) in WAYS.items():
        p = start(tempfile.mkdtemp(prefix='px4-'))
        plain = lambda: re.sub(rb'\x1b\[[0-9;?]*[A-Za-z]', b'', p.output)
        note = ''
        if stop:
            if not wait(lambda: b'Startup script returned successfully' in plain() or b'home set' in plain() or p.status() is not None, 40):
                note = 'NO START, '
            time.sleep(2)
            began = time.monotonic()
            try:
                note += (stop(p) or '') + ', '
            except subprocess.TimeoutExpired:
                note += f'client runs longer than {LIMIT} s, '
        else:
            began = time.monotonic()
        limit = LIMIT if stop else 40
        if wait(lambda: p.status() is not None, limit):
            print(f'RESULT {name}: ended with {p.status()} after {time.monotonic() - began:.1f} s, {note}', flush=True)
            continue
        said = b'Exiting NOW' in plain()
        if stop:
            p.type('\r\n' if isinstance(p, Pipe) else '\r')
        after_key = wait(lambda: p.status() is not None, 10) if stop else False
        print(f'RESULT {name}: HANGS after {limit} s, {note}said "Exiting NOW": {said}, ends after the next key: {after_key}', flush=True)
        print('   last output:', plain()[-200:], flush=True)
        subprocess.run(['taskkill', '/F', '/PID', str(p.pid)], capture_output=True)
