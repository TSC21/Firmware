#!/usr/bin/env python3
"""The pxh prompt of px4 in a real terminal: a pseudo terminal on Linux (also for px4.exe under Wine), a pseudo
console on Windows (needs "pip install pywinpty"). pyte ("pip install pyte") turns the output into what a person sees.

usage: console_tests.py --px4 BUILD/bin/px4[.exe] --etc BUILD/etc [--wrapper wine] [--only a,b]
"""
import argparse, os, pathlib, re, select, signal, subprocess, sys, tempfile, threading, time

import pyte

WINDOWS = os.name == "nt"
p = argparse.ArgumentParser()
p.add_argument("--px4", required=True); p.add_argument("--etc", required=True); p.add_argument("--wrapper", default="")
p.add_argument("--only", default=""); p.add_argument("--tmp", default=None)
A = p.parse_args()
PX4 = pathlib.Path(A.px4).resolve(); ETC = pathlib.Path(A.etc).resolve(); W = A.wrapper.split(); EXE = PX4.suffix
ENV = dict({k: v for k, v in os.environ.items() if not k.startswith("PX4_")}, PX4_SIM_MODEL="sihsim_quadx", TERM="xterm-256color")
failed = []


if WINDOWS:
    import ctypes
    ctypes.windll.kernel32.SetConsoleCtrlHandler(None, False)  # a CI runner starts its programs with Ctrl+C ignored, and children inherit that


def check(name, ok, detail=""):
    print(f"  {'PASS' if ok else 'FAIL'} {name}  {detail}", flush=True)
    if not ok:
        failed.append(name)
    return ok


class Terminal:
    def __init__(self, command, cwd):
        self.screen = pyte.HistoryScreen(120, 50, history=5000); self.stream = pyte.ByteStream(self.screen); self.raw = b""; self.lock = threading.Lock()
        if WINDOWS:
            from winpty import PtyProcess
            self.pty = PtyProcess.spawn(subprocess.list2cmdline(command), cwd=str(cwd), env=ENV, dimensions=(50, 120))
        else:
            import pty, termios
            self.master, self.slave = pty.openpty(); termios.tcsetwinsize(self.slave, (50, 120)); self.before = termios.tcgetattr(self.slave)
            self.process = subprocess.Popen(command, cwd=cwd, env=ENV, stdin=self.slave, stdout=self.slave, stderr=self.slave, preexec_fn=self.own_terminal)
        self.gone = False; self.reader = threading.Thread(target=self.read, daemon=True); self.reader.start()

    def own_terminal(self):
        import fcntl, termios
        os.setsid(); fcntl.ioctl(0, termios.TIOCSCTTY, 0)

    def read(self):
        while not self.gone:
            try:
                if not WINDOWS and not select.select([self.master], [], [], 0.1)[0]:
                    continue  # a read() that waits would keep the terminal open
                data = self.pty.read(65536).encode() if WINDOWS else os.read(self.master, 65536)
            except (OSError, EOFError, ValueError):
                return
            with self.lock:
                self.raw += data; self.stream.feed(data)

    def type(self, text):
        self.pty.write(text) if WINDOWS else os.write(self.master, text.encode())

    def text(self):
        with self.lock:
            lines = ["".join(line[x].data for x in range(self.screen.columns)) for line in self.screen.history.top] + list(self.screen.display)
        return "\n".join(line.rstrip() for line in lines)

    def line(self):
        with self.lock:
            return self.screen.display[self.screen.cursor.y].rstrip()

    def wait_for(self, text, seconds=30, after=0):
        end = time.monotonic() + seconds
        while time.monotonic() < end:
            if text in self.text()[after:]:
                return True
            time.sleep(0.05)
        return False

    def status(self, seconds):
        end = time.monotonic() + seconds
        while time.monotonic() < end:
            if (not self.pty.isalive()) if WINDOWS else (self.process.poll() is not None):
                return self.pty.exitstatus if WINDOWS else self.process.returncode
            time.sleep(0.05)
        return "running"

    def close(self):
        self.gone = True  # the next terminal can get the same number
        if WINDOWS:
            self.pty.close(force=True)
        else:
            if self.process.poll() is None:
                os.killpg(self.process.pid, signal.SIGKILL); self.process.wait()
            self.reader.join(); os.close(self.master); os.close(self.slave)


def start():
    folder = tempfile.mkdtemp(prefix="px4-", dir=A.tmp); terminal = Terminal(W + [str(PX4), str(ETC)], folder); terminal.folder = folder
    ready = False; end = time.monotonic() + 60
    while not ready and time.monotonic() < end:  # in what arrives: on the screen a later line can cover it
        with terminal.lock: ready = b"Ready for takeoff" in re.sub(rb"\x1b\[[0-9;?]*[A-Za-z]", b"", terminal.raw)
        time.sleep(0.05)
    time.sleep(0.5); terminal.type("\r"); end = time.monotonic() + 5  # nothing else writes to the console now
    while terminal.line() != "pxh>" and time.monotonic() < end:
        time.sleep(0.05)
    if not check("prompt", ready and terminal.line() == "pxh>", repr(terminal.line())):
        print(terminal.text()[-2500:]); print(terminal.raw[-600:]); raise RuntimeError("no prompt")
    return terminal


def run(terminal, keys, expected):
    n = len(terminal.text()); terminal.type(keys); return terminal.wait_for(expected, 10, max(0, n - 5))


def t_editing():
    """commands, history, corrections, completion, letters that need several bytes"""
    t = start()
    check("command", run(t, "ver hw\r", "HW arch: PX4_SITL"), t.line())
    n = t.text().count("HW arch"); t.type("\x1b[A"); time.sleep(0.5); check("history.shows_the_last_one", t.line().endswith("ver hw"), t.line())
    t.type("\r"); time.sleep(0.7); check("history.runs_it", t.text().count("HW arch") == n + 1, t.text().count("HW arch"))
    t.type("ver hwx"); time.sleep(0.3); t.type("\x7f"); time.sleep(0.3); check("backspace", t.line().endswith("ver hw"), t.line()); t.type("\r"); time.sleep(0.5)
    t.type("er hw\x1b[D\x1b[D\x1b[D\x1b[D\x1b[D"); time.sleep(0.3); t.type("v"); time.sleep(0.4); check("arrow_left", t.line().endswith("ver hw"), t.line()); t.type("\r"); time.sleep(0.5)
    t.type("land_d\t"); time.sleep(0.5); check("tab", "land_detector" in t.line(), t.line()); t.type("\x7f" * 20); time.sleep(0.5)
    t.type("größe\r"); check("utf8", t.wait_for("Invalid command: größe", 5), t.text().splitlines()[-4:])
    t.type("shutdown\r"); check("shutdown", t.status(20) == 0, t.status(1)); t.close()


def t_ctrl_c():
    """Ctrl+C at the prompt ends px4 as on Linux, and the terminal is as before"""
    t = start(); t.type("ver"); time.sleep(0.3); t.type("\x03"); status = t.status(20)
    check("ctrl_c.status", status == 0, status); check("ctrl_c.message", "PX4 Exiting..." in t.text(), t.text().splitlines()[-3:] and [x for x in t.text().splitlines() if x][-3:])
    if not WINDOWS:
        import termios
        now = termios.tcgetattr(t.slave); check("ctrl_c.terminal_restored", now == t.before, [i for i in range(7) if now[i] != t.before[i]])
    t.close()


def t_client():
    """a client in its own terminal: colours as for a terminal, Ctrl+C ends it and not px4"""
    t = start(); c = Terminal(W + [str(PX4.with_name("px4-uorb" + EXE)), "top"], t.folder)
    check("client.top", c.wait_for("TOPIC NAME", 15), c.text().strip().splitlines()[:2]); c.type("\x03"); status = c.status(10); check("client.ends", status != "running", status); c.close()
    time.sleep(0.5); check("client.px4_lives", run(t, "ver hw\r", "HW arch: PX4_SITL")); t.type("\x03"); check("client.px4_ends", t.status(20) == 0); t.close()


def t_window_closed():
    """the terminal goes away"""
    t = start(); log = pathlib.Path(t.folder) / "fs/log"
    if WINDOWS:
        pid = t.pty.pid; t0 = time.monotonic(); t.pty.close(force=False)
        while time.monotonic() < t0 + 10 and str(pid) in subprocess.run(["tasklist", "/FI", f"PID eq {pid}"], capture_output=True, text=True).stdout:
            time.sleep(0.1)
        check("closed.ends", time.monotonic() - t0 < 6, f"after {time.monotonic() - t0:.1f} s")
    else:
        t.gone = True; t.reader.join(); os.close(t.slave); os.close(t.master)
        try:
            check("closed.ends", t.process.wait(10) is not None, t.process.returncode)
        except subprocess.TimeoutExpired:
            check("closed.ends", False, "still running"); os.killpg(t.process.pid, signal.SIGKILL)
    r = subprocess.run(W + [str(PX4.with_name("px4-ver" + EXE)), "hw"], capture_output=True, timeout=30, cwd=t.folder, env=ENV); check("closed.no_server_left", r.returncode == 255, (r.returncode, r.stdout[-60:]))


tests = {k[2:]: v for k, v in globals().items() if k.startswith("t_")}
for name in (A.only.split(",") if A.only else tests):
    print(f"{name}: {tests[name].__doc__}", flush=True)
    try:
        tests[name]()
    except Exception as error:
        check(f"{name}.no_exception", False, f"{type(error).__name__}: {str(error)[:300]}")
print("RESULT", "PASS" if not failed else f"FAIL {failed}", flush=True); os._exit(1 if failed else 0)
