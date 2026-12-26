#!/usr/bin/env python3
"""Fork only. Starts "make px4_sitl gz_x500" (or any other command), types into PX4's prompt what a user
types, and checks the flight: PX4's own position over MAVLink, and the position of the model in Gazebo.

Everything runs in the window of the environment: pixi run -e gazebo -m Tools\\setup\\windows python gazebo_probe.py ...
"""
import argparse
import json
import math
import os
import pathlib
import re
import subprocess
import sys
import threading
import time

import psutil
from pymavlink import mavutil

M = mavutil.mavlink


class Probe:
    def __init__(self, args):
        self.args = args
        self.t0 = time.monotonic()
        self.checks, self.numbers, self.last, self.texts = {}, {}, {}, []
        self.log = b""
        self.position = 0

    def say(self, text):
        print(f"[{time.monotonic() - self.t0:7.2f}] {text}", flush=True)

    def check(self, name, ok, detail=""):
        self.checks[name] = bool(ok)
        self.say(f"{'PASS' if ok else 'FAIL'} {name} {detail}")
        return ok

    # ---- PX4 and its prompt
    def start(self):
        env = dict(os.environ, GZ_IP="127.0.0.1")
        env.pop("HEADLESS", None)
        if not self.args.gui:
            env["HEADLESS"] = "1"
        for setting in self.args.env:
            name, _, value = setting.partition("=")
            env[name] = value
        self.env = env
        self.say(f"starting: {self.args.command} in {self.args.cwd}")
        self.proc = subprocess.Popen(self.args.command, cwd=self.args.cwd, env=env, shell=True,
                                     stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        self.reader = threading.Thread(target=self.read_log, daemon=True)
        self.reader.start()

    def read_log(self):
        line_start = True
        while True:
            data = self.proc.stdout.read1(65536)
            if not data:
                return
            self.log += data
            text = data.decode(errors="replace").replace("\r", "")
            for part in re.split(r"(\n)", text):
                if part == "\n":
                    sys.stdout.write("\n")
                    line_start = True
                elif part:
                    if line_start:
                        sys.stdout.write(f"[{time.monotonic() - self.t0:7.2f}] | ")
                        line_start = False
                    sys.stdout.write(part)
            sys.stdout.flush()

    def type(self, line):
        self.say(f"typing: {line}")
        self.proc.stdin.write(line.encode() + b"\n")
        self.proc.stdin.flush()

    def wait_for_log(self, pattern, seconds):
        end = time.monotonic() + seconds
        while time.monotonic() < end:
            found = re.search(pattern.encode(), self.log[self.position:])
            if found:
                self.position += found.end()
                return found.group(0).decode(errors="replace")
            if self.proc.poll() is not None:
                self.say(f"the command ended with {self.proc.returncode}")
                return None
            self.pump(0.2)
        return None

    # ---- MAVLink: a small ground station, without which PX4 does not arm
    def connect(self):
        self.mav = mavutil.mavlink_connection("udpin:0.0.0.0:14550", source_system=255)
        self.last_heartbeat = 0.0
        self.partner = False

    def pump(self, seconds, until=None):
        end = time.monotonic() + seconds
        while time.monotonic() < end:
            if self.partner and time.monotonic() - self.last_heartbeat > 1:
                self.mav.mav.heartbeat_send(M.MAV_TYPE_GCS, M.MAV_AUTOPILOT_INVALID, 0, 0, 0)
                self.last_heartbeat = time.monotonic()
            message = self.mav.recv_match(blocking=True, timeout=0.1)
            if message is None:
                if self.proc.poll() is not None:
                    return None
                continue
            kind = message.get_type()
            if kind == "HEARTBEAT" and message.get_srcSystem() == 1:
                self.partner = True
            self.last[kind] = message
            if kind == "STATUSTEXT":
                self.texts.append(message.text)
                self.say(f"MAVLink: {message.text}")
            if until is not None:
                value = until(message)
                if value:
                    return value
        return None

    def altitude(self):
        message = self.last.get("LOCAL_POSITION_NED")
        return math.nan if message is None else -message.z

    def is_armed(self):
        message = self.last.get("HEARTBEAT")
        return message is not None and bool(message.base_mode & M.MAV_MODE_FLAG_SAFETY_ARMED)

    # ---- Gazebo
    def gazebo_pose(self):
        """The position of the model in the simulator, which PX4's estimator has no part in."""
        try:
            out = subprocess.run([self.args.ruby, self.args.gz, "model", "-m", self.args.model, "-p"], env=self.env,
                                 stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=60).stdout.decode(errors="replace")
        except (subprocess.TimeoutExpired, OSError) as error:
            return None, repr(error)
        found = re.search(r"\[\s*(-?[\d.e+-]+)\s+(-?[\d.e+-]+)\s+(-?[\d.e+-]+)\s*\]", out)
        return (tuple(float(x) for x in found.groups()) if found else None), out

    def processes(self):
        found = []
        for process in psutil.process_iter(["pid", "ppid", "name", "cmdline"]):
            is_gazebo = os.name == "posix" and "sim" in (process.info["cmdline"] or []) and "gz" in " ".join(process.info["cmdline"] or [])
            if (process.info["name"] or "").lower() in ("ruby.exe", "px4.exe", "sh.exe", "gz.exe", "px4") or is_gazebo:
                found.append(process.info)
        return found

    # ---- the flight
    def run(self):
        self.connect()
        self.start()
        try:
            self.fly()
        except Exception as error:  # the report must always be written
            self.check("no exception", False, repr(error))
        self.stop()
        failed = [name for name, ok in self.checks.items() if not ok]
        result = {"command": self.args.command, "checks": self.checks, "numbers": self.numbers, "failed": failed}
        if self.args.out:
            pathlib.Path(self.args.out).write_text(json.dumps(result, indent=1))
            pathlib.Path(self.args.out + ".log").write_bytes(self.log)
        print("RESULT", self.args.name, "PASS" if not failed else f"FAIL {failed}", json.dumps(self.numbers), flush=True)
        return 1 if failed else 0

    def fly(self):
        heartbeat = None
        end = time.monotonic() + self.args.boot_timeout
        while heartbeat is None and time.monotonic() < end and self.proc.poll() is None:
            heartbeat = self.pump(5, lambda m: m.get_type() == "HEARTBEAT" and m.get_srcSystem() == 1)
        self.numbers["heartbeat_after_s"] = round(time.monotonic() - self.t0, 1)
        if not self.check("heartbeat", heartbeat is not None):
            return
        if self.args.no_build:
            before = self.log.split(b"px4 starting")[0]
            built = re.findall(rb"^.*(?:Building|Linking|Generating|Re-running CMake).*$", before, re.M)
            self.check("make builds nothing", not built, f"{len(built)} steps, such as {built[:3]}" if built else "")
        self.check("startup script", self.wait_for_log(r"Startup script returned successfully", 120) is not None)
        self.numbers["startup_script_done_after_s"] = round(time.monotonic() - self.t0, 1)
        self.check("ready for takeoff", self.wait_for_log(r"Ready for takeoff", 120) is not None)
        self.numbers["ready_after_s"] = round(time.monotonic() - self.t0, 1)
        if self.args.gui:
            for process in self.processes():
                self.say(f"process: {process}")
            window = [p for p in self.processes() if p["name"].lower() == "ruby.exe" and "-g" in (p["cmdline"] or [])]
            self.check("Gazebo's window process runs", len(window) > 0, str(window)[:300])

        pose, out = self.gazebo_pose()
        self.check("Gazebo knows the model", pose is not None, str(pose) if pose else out[-600:])
        ground = pose[2] if pose else math.nan

        for _ in range(3):
            self.type("commander takeoff")
            if self.pump(20, lambda m: self.is_armed()):
                break
        if not self.check("armed", self.is_armed(), "" if self.is_armed() else self.texts[-5:]):
            return
        up = self.pump(60, lambda m: self.altitude() > 2.0)
        self.check("takeoff above 2 m", up, f"{self.altitude():.2f} m")
        self.numbers["takeoff_after_s"] = round(time.monotonic() - self.t0, 1)

        altitudes, tilts, first, last = [], [], None, None

        def hover(message):
            nonlocal first, last
            if message.get_type() == "LOCAL_POSITION_NED":
                altitudes.append(-message.z)
                last = (message.time_boot_ms, time.monotonic())
                first = first or last
            if message.get_type() == "ATTITUDE":
                tilts.append(math.degrees(max(abs(message.roll), abs(message.pitch))))

        self.pump(self.args.hover, hover)
        pose, out = self.gazebo_pose()
        if pose:
            self.numbers["gazebo_height_m"] = round(pose[2] - ground, 2)
        self.check("Gazebo has the model above 2 m", pose is not None and pose[2] - ground > 2.0, str(pose) if pose else out[-600:])
        if first and last and last[1] > first[1]:
            self.numbers["realtime_factor"] = round((last[0] - first[0]) / 1000.0 / (last[1] - first[1]), 3)
        tail = altitudes[len(altitudes) // 2:]
        if tail:
            spread = max(tail) - min(tail)
            self.numbers.update(hover_height_m=round(sum(tail) / len(tail), 2), hover_spread_m=round(spread, 3),
                                max_tilt_deg=round(max(tilts or [0]), 2), samples=len(altitudes))
            self.check("hover is stable", spread < 0.6 and max(tilts or [0]) < 20, f"spread {spread:.3f} m, tilt {max(tilts or [0]):.1f} deg")
        else:
            self.check("hover is stable", False, "no position")
        if self.args.gui:
            window = [p for p in self.processes() if p["name"].lower() == "ruby.exe" and "-g" in (p["cmdline"] or [])]
            self.check("Gazebo's window process still runs", len(window) > 0, str(window)[:300])

        self.type("commander land")
        down = self.pump(90, lambda m: m.get_type() == "HEARTBEAT" and m.get_srcSystem() == 1 and not self.is_armed())
        self.check("landed and disarmed", down, f"{self.altitude():.2f} m")

    def stop(self):
        if self.proc.poll() is None:
            for process in self.processes():
                self.say(f"process: {process['pid']} parent {process['ppid']} {' '.join(process['cmdline'] or [])[:300]}")
            try:
                self.type("shutdown")
                code = self.proc.wait(timeout=40)
                self.check("shutdown ends the command", code == 0, f"exit {code}")
            except (subprocess.TimeoutExpired, OSError) as error:
                self.check("shutdown ends the command", False, repr(error))
        else:
            self.check("shutdown ends the command", False, f"it ended before, exit {self.proc.returncode}")
        time.sleep(3)
        left = self.processes()
        self.check("nothing is left running", not left, str([(p["pid"], p["name"], " ".join(p["cmdline"] or [])[:120]) for p in left]))
        for process in left:  # only what this run has started: the machine is a runner without another Gazebo
            try:
                psutil.Process(process["pid"]).kill()
            except psutil.Error:
                pass
        self.reader.join(5)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--name", default="gz_x500")
    parser.add_argument("--command", default="make px4_sitl gz_x500")
    parser.add_argument("--cwd", default=".")
    parser.add_argument("--gui", action="store_true")
    parser.add_argument("--no-build", action="store_true", help="the build is there, and make must not touch it")
    parser.add_argument("--env", action="append", default=[])
    parser.add_argument("--model", default="x500_0")
    parser.add_argument("--ruby", default="ruby")
    parser.add_argument("--gz", default=os.path.join(os.environ.get("CONDA_PREFIX", ""), "Library", "bin", "gz"))
    parser.add_argument("--boot-timeout", type=float, default=300)
    parser.add_argument("--hover", type=float, default=20)
    parser.add_argument("--out", default="")
    parser.add_argument("--watchdog", type=float, default=900)
    arguments = parser.parse_args()
    watchdog = threading.Timer(arguments.watchdog, lambda: (print("RESULT", arguments.name, "FAIL watchdog", flush=True), os._exit(2)))
    watchdog.daemon = True
    watchdog.start()
    sys.exit(Probe(arguments).run())
