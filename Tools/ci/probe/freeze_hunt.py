#!/usr/bin/env python3
"""Does simulated time ever stand still, and with which changes?

usage: freeze_hunt.py --up folder --label name [--minutes 40] [--gdb gdb] [--sudo]

up/main, up/barrier and up/sleeps have px4 as it is, with the change of the lockstep barrier (PR #30605), and with that and the
change that lets the logger wait in real time (split/lockstep-sleeps). Two loops fly the scripted flight of lockstep_runs.py
again and again, with the three trees in turns, so that all have the same computer: one at 10x with the settings of PX4, the
other at 20x with a write buffer of 60 KiB in the logger and not 1000, so that it is full more often. A flight takes 6 to 11 s.
If one has not ended after --limit seconds, gdb writes the stacks of all threads and the state of the lockstep scheduler,
twice with some seconds in between: the same time in both means that the simulation stands still. A tree that has frozen
--stop-after times in a loop does not fly there any more.
"""
import argparse, os, pathlib, shutil, signal, subprocess, sys, tempfile, threading, time

SCRIPT = """#!/bin/sh
. etc/init.d-posix/rcS
px4-sleep --instance $1 12
px4-commander --instance $1 takeoff
px4-sleep --instance $1 25
px4-commander --instance $1 land
px4-sleep --instance $1 15
px4-shutdown --instance $1
"""
GDB = """set pagination off
set print thread-events off
set width 0
info threads
print lockstep_scheduler
print lockstep_scheduler._time_us
thread apply all bt 14
detach
"""
p = argparse.ArgumentParser()
for name, kw in (("--up", {}), ("--label", {}), ("--minutes", {"type": float, "default": 40}), ("--gdb", {"default": "gdb"}), ("--sudo", {"action": "store_true"}), ("--limit", {"type": float, "default": 50}), ("--stop-after", {"type": int, "default": 3}), ("--tmp", {"default": None}), ("--wrapper", {"default": ""})): p.add_argument(name, **kw)
a = p.parse_args(); up = pathlib.Path(a.up).resolve(); end = time.monotonic() + a.minutes * 60; lock = threading.Lock(); TREES = [t for t in ("main", "barrier", "sleeps") if (up / t).exists()]
px4 = {t: next(f for f in (up / t / "px4.exe", up / t / "px4") if f.exists()) for t in TREES}; good = {}; frozen = {}; other = {}; longest = [0]
for t, f in px4.items():
    if not f.with_name("px4-sleep" + f.suffix).exists(): os.link(f, f.with_name("px4-sleep" + f.suffix)) if f.suffix else os.symlink("px4", f.with_name("px4-sleep"))
small = up / "etc-small"
if not small.exists():
    shutil.copytree(up / "etc", small); rc = small / "init.d-posix/rcS"; text = rc.read_bytes(); assert text.count(b"set LOGGER_BUF 1000\n") == 1; rc.write_bytes(text.replace(b"set LOGGER_BUF 1000\n", b"set LOGGER_BUF 60\n"))


def snapshot(pid, program):
    commands = pathlib.Path(tempfile.mkdtemp()) / "commands"; commands.write_text(GDB)
    try: r = subprocess.run((["sudo"] if a.sudo else []) + [a.gdb, "-q", "-batch", "-x", str(commands), "-p", str(pid)] + ([str(program)] if program.suffix else []), capture_output=True, text=True, errors="replace", timeout=240); return r.stdout + r.stderr[-1500:]
    except (subprocess.TimeoutExpired, OSError) as error: return f"no snapshot: {error}"


def loop(i, speed, etc, name):
    n = i  # so that the loops start with different trees
    while time.monotonic() < end:
        left = [t for t in TREES if frozen.get((name, t), 0) < a.stop_after]
        if not left: return
        tree = left[n % len(left)]; n += 1; key = (name, tree)
        folder = pathlib.Path(tempfile.mkdtemp(prefix="hunt-", dir=a.tmp)); (folder / "flight.sh").write_bytes(SCRIPT.encode())
        env = dict(os.environ, PX4_SIM_MODEL="sihsim_quadx", PX4_SIM_SPEED_FACTOR=str(speed), PX4_PARAM_SDLOG_PROFILE="1041", PX4_PARAM_SDLOG_MODE="1", PX4_PARAM_COM_DISARM_LAND="2", PX4_PARAM_NAV_DLL_ACT="0")
        out = open(folder / "out.log", "wb"); t = time.monotonic()
        process = subprocess.Popen(a.wrapper.split() + [str(px4[tree]), "-d", "-i", str(i), "-s", "flight.sh", str(etc)], cwd=folder, env=env, stdin=subprocess.DEVNULL, stdout=out, stderr=subprocess.STDOUT, start_new_session=os.name != "nt")
        try:
            status = process.wait(a.limit)
            with lock: (good if status == 0 else other)[key] = (good if status == 0 else other).get(key, 0) + 1; longest[0] = max(longest[0], time.monotonic() - t)
            if status != 0: print(f"exit {status} of {name} {tree}:", (folder / "out.log").read_text(errors="replace")[-600:], flush=True)
        except subprocess.TimeoutExpired:
            with lock:
                first = snapshot(process.pid, px4[tree]); time.sleep(5); second = snapshot(process.pid, px4[tree]); frozen[key] = frozen.get(key, 0) + 1
                times = [next((l.split("=", 1)[-1].strip() for l in s.splitlines() if l.startswith("$2 =")), "?") for s in (first, second)]
                print(f"######## FROZEN {name} {tree} after {good.get(key, 0)} good flights, simulated time {times[0]} and 5 s later {times[1]}\n" + (folder / "out.log").read_text(errors="replace")[-700:] + "\n---- first snapshot\n" + first + "\n---- end of the first snapshot", flush=True)
            subprocess.run(["taskkill", "/F", "/T", "/PID", str(process.pid)], capture_output=True) if os.name == "nt" else os.killpg(process.pid, signal.SIGKILL); process.wait()
        out.close(); shutil.rmtree(folder, ignore_errors=True)


loops = [threading.Thread(target=loop, args=x) for x in ((0, 10, up / "etc", "normal-10x"), (1, 20, small, "small-buffer-20x"))]; [x.start() for x in loops]; [x.join() for x in loops]
for name in ("normal-10x", "small-buffer-20x"):
    for t in TREES: k = (name, t); print(f"RESULT {a.label} {name:17} {t:8} {good.get(k, 0):4} flights ended, {frozen.get(k, 0)} frozen, {other.get(k, 0)} with another exit status")
print(f"longest flight {longest[0]:.1f} s")
