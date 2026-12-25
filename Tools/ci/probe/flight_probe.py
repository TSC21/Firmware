#!/usr/bin/env python3
"""Fly px4 SITL (SIH) end to end and report what happened as JSON.

Starts px4 as a background process, acts as a minimal ground station on UDP
14550, takes off, hovers, lands, disarms, runs a few px4-<module> clients and
stops px4. Works for a native Windows executable, for one started through a
wrapper such as wine, and for a Linux build.
"""
import argparse
import json
import math
import os
import pathlib
import subprocess
import sys
import threading
import time

from pymavlink import mavutil

M = mavutil.mavlink
NAN = float("nan")


class Probe:
    def __init__(self, args):
        self.args = args
        self.results = {"lane": args.lane, "model": args.model, "speed": args.speed, "checks": {}, "numbers": {}}
        self.t0 = time.monotonic()
        self.last = {}
        self.texts = []

    def check(self, name, ok, detail=""):
        self.results["checks"][name] = {"ok": bool(ok), "detail": str(detail), "at_s": round(time.monotonic() - self.t0, 2)}
        print(f"[{time.monotonic() - self.t0:7.2f}] {'PASS' if ok else 'FAIL'} {name} {detail}", flush=True)
        return ok

    def start(self):
        run = pathlib.Path(self.args.rundir).resolve()
        run.mkdir(parents=True, exist_ok=True)
        env = dict(os.environ, PX4_SIM_MODEL=self.args.model, PX4_SIM_SPEED_FACTOR=f"{self.args.speed:g}")
        self.log = open(run / "px4.log", "wb")
        cmd = self.args.wrapper.split() + [self.args.px4, "-d", self.args.etc]
        print("starting:", cmd, "in", run, flush=True)
        self.proc = subprocess.Popen(cmd, cwd=run, env=env, stdin=subprocess.DEVNULL, stdout=self.log, stderr=subprocess.STDOUT)

    def pump(self, seconds, until=None):
        end = time.monotonic() + seconds
        while time.monotonic() < end:
            if self.proc.poll() is not None:
                raise RuntimeError(f"px4 exited with {self.proc.returncode}")
            if time.monotonic() - self.last_hb > 1:
                self.mav.mav.heartbeat_send(M.MAV_TYPE_GCS, M.MAV_AUTOPILOT_INVALID, 0, 0, 0)
                self.last_hb = time.monotonic()
            msg = self.mav.recv_match(blocking=True, timeout=0.2)
            if msg is None:
                continue
            kind = msg.get_type()
            self.last[kind] = msg
            if kind == "STATUSTEXT":
                self.texts.append(msg.text)
            if until is not None:
                value = until(msg)
                if value:
                    return value
        return None

    def command(self, cmd, params, timeout=5):
        self.mav.mav.command_long_send(self.mav.target_system, self.mav.target_component, cmd, 0, *params)
        ack = self.pump(timeout, lambda m: m if m.get_type() == "COMMAND_ACK" and m.command == cmd else None)
        return None if ack is None else ack.result

    def altitude(self):
        msg = self.last.get("LOCAL_POSITION_NED")
        return NAN if msg is None else -msg.z

    def fly(self):
        self.mav = mavutil.mavlink_connection("udpin:0.0.0.0:14550", source_system=255)
        self.last_hb = 0.0
        hb = self.pump(self.args.boot_timeout, lambda m: m if m.get_type() == "HEARTBEAT" and m.get_srcSystem() == 1 else None)
        if not self.check("heartbeat", hb is not None):
            return
        self.mav.target_system, self.mav.target_component = 1, 1
        self.command(M.MAV_CMD_SET_MESSAGE_INTERVAL, (M.MAVLINK_MSG_ID_EXTENDED_SYS_STATE, 200000, 0, 0, 0, 0, 0))
        self.command(M.MAV_CMD_SET_MESSAGE_INTERVAL, (M.MAVLINK_MSG_ID_SYSTEM_TIME, 100000, 0, 0, 0, 0, 0))
        armed = False
        for _ in range(60):
            if self.command(M.MAV_CMD_NAV_TAKEOFF, (NAN, 0, 0, NAN, NAN, NAN, NAN), 2) != 0:
                self.pump(1)
                continue
            if self.command(M.MAV_CMD_COMPONENT_ARM_DISARM, (1, 0, 0, 0, 0, 0, 0), 2) == 0:
                armed = True
                break
            self.pump(1)
        if not self.check("armed", armed, "" if armed else self.texts[-5:]):
            return
        start = self.last.get("SYSTEM_TIME")
        wall = time.monotonic()
        up = self.pump(60, lambda m: self.altitude() > 2.0)
        self.check("takeoff above 2 m", up, f"{self.altitude():.2f} m")
        alts, tilts, gaps, last_wall = [], [], [], time.monotonic()

        def hover(msg):
            nonlocal last_wall
            if msg.get_type() == "LOCAL_POSITION_NED":
                alts.append(-msg.z)
                gaps.append(time.monotonic() - last_wall)
                last_wall = time.monotonic()
            if msg.get_type() == "ATTITUDE":
                tilts.append(math.degrees(max(abs(msg.roll), abs(msg.pitch))))
            return None

        self.pump(self.args.hover, hover)
        end = self.last.get("SYSTEM_TIME")
        if start and end and end.time_boot_ms > start.time_boot_ms:
            rtf = (end.time_boot_ms - start.time_boot_ms) / 1000.0 / (time.monotonic() - wall)
            self.results["numbers"]["realtime_factor"] = round(rtf, 4)
            self.check("real-time factor", rtf > 0.9 * self.args.speed, f"{rtf:.4f} at {self.args.speed}x")
        tail = alts[len(alts) // 2:]
        if tail:
            spread = max(tail) - min(tail)
            self.results["numbers"].update(hover_spread_m=round(spread, 3), max_tilt_deg=round(max(tilts or [0]), 2), max_gap_ms=round(1000 * max(gaps), 1), samples=len(alts))
            self.check("hover is stable", spread < 0.6 and max(tilts or [0]) < 20, f"spread {spread:.3f} m, tilt {max(tilts or [0]):.1f} deg")
        self.check("land accepted", self.command(M.MAV_CMD_NAV_LAND, (0, 0, 0, NAN, NAN, NAN, NAN)) == 0)
        down = self.pump(90, lambda m: m.get_type() == "HEARTBEAT" and m.get_srcSystem() == 1 and not m.base_mode & M.MAV_MODE_FLAG_SAFETY_ARMED)
        self.check("landed and disarmed", down, f"{self.altitude():.2f} m")

    def clients(self):
        """Run some px4-<module> clients against the running server."""
        bindir = pathlib.Path(self.args.px4).resolve().parent
        suffix = ".exe" if str(self.args.px4).endswith(".exe") else ""
        for name, argv, expect in (("commander", ["status"], "arm"), ("listener", ["vehicle_status", "-n", "1"], "nav_state"),
                                   ("param", ["show", "MAV_SYS_ID"], "MAV_SYS_ID"), ("mavlink", ["status"], "instance #0")):
            exe = bindir / f"px4-{name}{suffix}"
            if not exe.exists():
                self.check(f"client {name}", False, f"{exe.name} is missing")
                continue
            try:
                out = subprocess.run(self.args.wrapper.split() + [str(exe)] + argv, cwd=self.args.rundir, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=30)
                text = out.stdout.decode(errors="replace")
                self.check(f"client {name}", out.returncode == 0 and expect.lower() in text.lower(), f"exit {out.returncode}, {len(text)} bytes")
            except subprocess.TimeoutExpired:
                self.check(f"client {name}", False, "no answer in 30 s")

    def stop(self):
        bindir = pathlib.Path(self.args.px4).resolve().parent
        suffix = ".exe" if str(self.args.px4).endswith(".exe") else ""
        exe = bindir / f"px4-shutdown{suffix}"
        if exe.exists() and self.proc.poll() is None:
            try:
                subprocess.run(self.args.wrapper.split() + [str(exe)], cwd=self.args.rundir, stdin=subprocess.DEVNULL, timeout=30)
            except subprocess.TimeoutExpired:
                pass
        try:
            code = self.proc.wait(timeout=20)
            self.check("px4-shutdown ends px4", True, f"exit {code}")
        except subprocess.TimeoutExpired:
            self.check("px4-shutdown ends px4", False, "still running after 20 s, killed")
            self.proc.kill()
        self.log.close()

    def run(self):
        self.start()
        try:
            self.fly()
            self.clients()
        except Exception as error:  # the report must always be written
            self.check("no exception", False, repr(error))
        self.stop()
        self.results["statustexts"] = self.texts[-40:]
        failed = [k for k, v in self.results["checks"].items() if not v["ok"]]
        self.results["failed"] = failed
        pathlib.Path(self.args.out).write_text(json.dumps(self.results, indent=1))
        tail = (pathlib.Path(self.args.rundir) / "px4.log").read_bytes()[-6000:].decode(errors="replace")
        print("---- px4 log tail ----\n" + tail, flush=True)
        print("RESULT", "PASS" if not failed else f"FAIL {failed}", json.dumps(self.results["numbers"]), flush=True)
        return 1 if failed else 0


if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("--px4", required=True)
    p.add_argument("--etc", required=True)
    p.add_argument("--rundir", required=True)
    p.add_argument("--out", required=True)
    p.add_argument("--lane", default="")
    p.add_argument("--wrapper", default="")
    p.add_argument("--model", default="sihsim_quadx")
    p.add_argument("--speed", type=float, default=1)
    p.add_argument("--hover", type=float, default=20)
    p.add_argument("--boot-timeout", type=float, default=90)
    watchdog = threading.Timer(600, lambda: (print("RESULT FAIL watchdog", flush=True), os._exit(2)))
    watchdog.daemon = True
    watchdog.start()
    sys.exit(Probe(p.parse_args()).run())
