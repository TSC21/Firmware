"""A shell on the computer in which somebody types, and the flight that is typed. Every byte of the shell is kept with its time, twin.py draws it"""
import base64, fcntl, json, os, pty, random, struct, subprocess, termios, threading, time

HERE = os.path.dirname(os.path.abspath(__file__))
COLUMNS, ROWS = 54, 14


class Shell:
    def __init__(self, folder, url, display_fd=None):
        self.display_fd = display_fd
        self.connected = os.path.join(os.path.abspath(folder), 'connected')
        if os.path.exists(self.connected): os.remove(self.connected)
        environment = {**os.environ, 'PS1': '$ ', 'TERM': 'xterm', 'HISTFILE': '/dev/null', 'PYTHONSTARTUP': '', 'BASH_SILENCE_DEPRECATION_WARNING': '1', 'PYTHON_BASIC_REPL': '1', 'PYTHON_COLORS': '0', 'CONNECTED': self.connected, 'URL': url}
        self.bytes, self.random = [], random.Random(1)
        self.process, self.terminal = pty.fork()
        if self.process == 0:
            os.chdir(HERE)
            os.execvpe('bash', ['bash', '--norc', '--noprofile'], environment)
        fcntl.ioctl(self.terminal, termios.TIOCSWINSZ, struct.pack('HHHH', ROWS, COLUMNS, 0, 0))
        self.reader = threading.Thread(target=self._read, daemon=True)
        self.reader.start()
        time.sleep(0.5)

    def _read(self):
        while True:
            try: data = os.read(self.terminal, 4096)
            except OSError: return
            if not data: return
            self.bytes.append((time.time(), base64.b64encode(data).decode()))
            if self.display_fd is not None:
                # The live terminal receives exactly the byte stream retained for the timing record.
                while data:
                    data = data[os.write(self.display_fd, data):]

    def type(self, text, wait=0.):
        """A line, as fast as somebody types who knows it"""
        now = time.time()
        for character in text:
            os.write(self.terminal, character.encode())
            now += self.random.uniform(0.018, 0.048)
            time.sleep(max(now - time.time(), 0))  # a Mac sleeps longer than it should, and then the next ones come at once
        time.sleep(0.2)
        os.write(self.terminal, b'\r')
        time.sleep(wait)

    def wait_until_connected(self, seconds=30):
        end = time.time() + seconds
        while not os.path.exists(self.connected):
            if time.time() > end: raise TimeoutError('MAVSDK has not found PX4')
            time.sleep(0.02)

    def close(self, path=None):
        if path: json.dump(self.bytes, open(path, 'w'))
        for stop in (lambda: os.killpg(os.tcgetpgrp(self.terminal), 9), lambda: os.kill(self.process, 9), lambda: os.waitpid(self.process, 0)):
            try: stop()
            except OSError: pass
        self.reader.join(5)  # on macOS close() waits for whoever reads
        if not self.reader.is_alive(): os.close(self.terminal)


def fly(shell, wait_for):
    """wait_for(text): until the app shows it. The points are 6 m north and 1 m east of the start, then the start"""
    shell.type('python3 -i connect.py')
    shell.wait_until_connected()
    time.sleep(0.6)
    shell.type('action.arm()', 0.7)
    shell.type('action.takeoff()')
    wait_for(r'Takeoff[\s\S]*s: Hold')  # an armed vehicle on the ground is in Hold too
    shell.type('action.goto_location(47.39780, 8.54561, 490, 10)', 2.4)
    shell.type('action.goto_location(47.397742, 8.545594, 490, 0)', 4.2)
    shell.type('action.land()')
    wait_for('Landed')


def run(*command, timeout=120): return subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=timeout, errors='replace').stdout.strip()
