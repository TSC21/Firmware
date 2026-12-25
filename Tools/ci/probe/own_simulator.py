#!/usr/bin/env python3
"""Two vehicles in a simulator of one's own, with the steps of docs/en/simulation/index.md#custom_simulator.

usage: own_simulator.py BIN [--etc ETC] [--first-is-running]
BIN has px4 and px4-<command> (.exe on Windows). Without --etc px4 finds its scripts in its build directory.
--first-is-running: vehicle 0 is started by somebody else, for example with `make px4_sitl none_iris`.

The simulator listens on TCP port 4560 + instance, starts one px4 -d for each vehicle, and exchanges HIL messages in
lockstep. It controls the vehicles only with the px4-<command> programs. The vehicles can only move up and down.
Prints "RESULT PASS|FAIL <claim>" and "RESULT COUNT", and fails if one of the claims does not hold or is missing.
"""
import argparse, os, random, re, subprocess, sys, tempfile, threading, time
from pymavlink import mavutil

p = argparse.ArgumentParser(); p.add_argument("bin"); p.add_argument("--etc"); p.add_argument("--first-is-running", action="store_true")
a = p.parse_args(); BIN = os.path.abspath(a.bin); EXE = ".exe" if os.name == "nt" else ""; G = 9.80665; DT = 4000
work = tempfile.mkdtemp(prefix="own-simulator-"); reported = failed = 0


def report(claim, holds, detail=""):
    global reported, failed
    reported += 1; failed += not holds; print(f"RESULT {'PASS' if holds else 'FAIL'} {claim}  {detail}", flush=True)


class Vehicle(threading.Thread):
    """The physics of one vehicle, and its px4"""
    def __init__(self, instance, start=True):
        super().__init__(daemon=True)
        self.instance, self.z, self.t, self.answered, self.go, self.end = instance, 0.0, 0, 0, threading.Event(), False
        self.link = mavutil.mavlink_connection(f"tcpin:127.0.0.1:{4560 + instance}", source_system=1, source_component=51, dialect="common")
        self.go.set(); self.px4 = None
        if start:
            folder = os.path.join(work, str(instance)); os.makedirs(folder)
            command = [os.path.join(BIN, "px4" + EXE), "-d"] + ([a.etc] if a.etc else []) + (["-i", str(instance)] if instance else [])
            self.log = open(os.path.join(folder, "px4.log"), "wb")
            self.px4 = subprocess.Popen(command, cwd=folder, env=dict(os.environ, PX4_SIM_MODEL="none_iris"), stdin=subprocess.DEVNULL, stdout=self.log, stderr=subprocess.STDOUT)

    def run(self):
        v, acts, n, r = 0.0, [0.0] * 4, 0, lambda s: random.gauss(0, s)
        while not self.end:
            self.go.wait()  # the simulation stands still
            self.t += DT; up = 4 * G * sum(max(x, 0) for x in acts) / 4 / 2 - G  # hovers at half throttle
            if self.z <= 0 and up < 0: up = v = self.z = 0.0
            v += up * DT * 1e-6; self.z += v * DT * 1e-6; h = 488 + self.z
            self.link.mav.hil_sensor_send(self.t, r(.02), r(.02), -(up + G) + r(.02), r(.001), r(.001), r(.001), 0.21 + r(.0005), 0.01 + r(.0005), 0.43 + r(.0005),
                                          1013.25 * (1 - 2.25577e-5 * h) ** 5.25588 + r(.02), 0.0, h, 20.0, 0x1fff)
            if n % 25 == 0: self.link.mav.hil_gps_send(self.t, 3, 473977420, 85455940, int(h * 1000), 40, 60, 0, 0, 0, int(-v * 100), 65535, 12)
            n += 1; end = time.time() + (0.5 if self.answered else 0.01)
            while time.time() < end and not self.end:  # wait for the answer to this step
                m = self.link.recv_match(blocking=True, timeout=0.01)
                if m is not None and m.get_type() == "HIL_ACTUATOR_CONTROLS": acts = list(m.controls)[:4]; self.answered += 1; break

    def command(self, *words):
        select = ["--instance", str(self.instance)] if self.instance else []
        return subprocess.Popen([os.path.join(BIN, "px4-" + words[0] + EXE)] + select + list(words[1:]), stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace")

    def ask(self, *words, seconds=20):
        c = self.command(*words)
        try: return c.communicate(timeout=seconds)[0]
        except subprocess.TimeoutExpired: c.kill(); c.communicate(); return "NO ANSWER"


def until(condition, seconds):
    end = time.time() + seconds
    while time.time() < end:
        if condition(): return True
        time.sleep(0.2)
    return False


vehicles = [Vehicle(0, not a.first_is_running), Vehicle(1)]
for v in vehicles: v.start()
for v in vehicles: report(f"vehicle {v.instance} is connected on port {4560 + v.instance} and ready", until(lambda: "check: OK" in v.ask("commander", "check"), 150), f"{v.answered} steps answered")
first, second = vehicles
ids = [re.sub(r"\D", "", v.ask("param", "show", "-q", "MAV_SYS_ID")) for v in vehicles]
report("the MAVLink system ID is the instance number plus 1", ids == ["1", "2"], str(ids))
second.ask("commander", "takeoff"); up = until(lambda: second.z > 2, 60)
report("px4-commander --instance 1 takeoff: only vehicle 1 takes off", up and first.z < 0.1, f"{second.z:.2f} m, vehicle 0 at {first.z:.2f} m")
# the simulator stands still while a command runs
first.go.clear(); time.sleep(0.5); c = first.command("commander", "takeoff"); time.sleep(5); stuck = c.poll() is None; before = first.t
first.go.set(); began = time.time()
try: c.communicate(timeout=20); ended = time.time() - began
except subprocess.TimeoutExpired: ended = None; c.kill()
report("without simulation steps, px4-commander takeoff does not end; with them it does", stuck and ended is not None, f"still running after 5 s: {stuck}, ended {ended and round(ended, 2)} s after the steps went on")
report("and vehicle 0 takes off", until(lambda: first.z > 2, 60), f"{first.z:.2f} m")
for v in vehicles: v.ask("commander", "land")
report("both land", until(lambda: all(v.z < 0.1 for v in vehicles), 60), f"{first.z:.2f} m, {second.z:.2f} m")
speed = [round(v.t / 1e6, 1) for v in vehicles]
for v in vehicles: v.command("shutdown")
codes = [v.px4.wait(20) if v.px4 else None for v in vehicles]
report("px4-shutdown ends each of them", all(x in (0, None) for x in codes), f"exit codes {codes}, simulated {speed} s")
for v in vehicles: v.end = True
if failed:
    for v in vehicles:
        if v.px4: print(f"--- px4 {v.instance}\n" + open(os.path.join(work, str(v.instance), "px4.log"), errors="replace").read()[-1500:])
print(f"RESULT COUNT {reported} of 8 reported, {failed} failed"); os._exit(0 if reported == 8 and not failed else 1)
