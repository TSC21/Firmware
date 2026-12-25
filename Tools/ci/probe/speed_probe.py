#!/usr/bin/env python3
"""How fast SIH runs against what was asked for, and what it costs.

usage: speed_probe.py --px4 px4[.exe] --etc etc [--wrapper wine] --speeds 1,2,5,10,20 --seconds 12 --label text
One line for each speed: real-time factor from MAVLink's SYSTEM_TIME in hover, processor time of px4 in percent of one
core, and the counters of the instrumented loop: how many steps had to wait for the actuator outputs, sleeps per such
step, and wall time lost in the wait per step.
"""
import argparse, os, pathlib, re, signal, subprocess, sys, tempfile, time

import psutil
from pymavlink import mavutil

p = argparse.ArgumentParser()
p.add_argument("--px4", required=True); p.add_argument("--etc", required=True); p.add_argument("--wrapper", default=""); p.add_argument("--speeds", default="1,2,5,10,20")
p.add_argument("--seconds", type=float, default=12); p.add_argument("--label", default=""); p.add_argument("--tmp", default=None)
a = p.parse_args(); M = mavutil.mavlink; px4 = pathlib.Path(a.px4).resolve(); etc = pathlib.Path(a.etc).resolve(); W = a.wrapper.split(); NAN = float("nan")


def cpu(process):
    total = 0.0
    for x in [process] + process.children(recursive=True):
        try: t = x.cpu_times(); total += t.user + t.system
        except psutil.Error: pass
    return total


for speed in a.speeds.split(","):
    folder = tempfile.mkdtemp(prefix="speed-", dir=a.tmp); log = open(os.path.join(folder, "out.log"), "wb")
    env = dict(os.environ, PX4_SIM_MODEL="sihsim_quadx", PX4_SIM_SPEED_FACTOR=speed)
    proc = subprocess.Popen(W + [str(px4), "-d", str(etc)], cwd=folder, env=env, stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT, start_new_session=os.name != "nt")
    link = mavutil.mavlink_connection("udpin:0.0.0.0:14550", source_system=255); alive = 0.0
    try:
        def pump(seconds, kind=None):
            global alive
            end = time.monotonic() + seconds
            while time.monotonic() < end:
                if time.monotonic() - alive > 0.3 / max(1.0, float(speed) / 5):
                    link.mav.heartbeat_send(M.MAV_TYPE_GCS, M.MAV_AUTOPILOT_INVALID, 0, 0, 0); alive = time.monotonic()
                m = link.recv_match(blocking=True, timeout=0.05)
                if m is not None and kind is not None and m.get_type() == kind and m.get_srcSystem() == 1: return m
        def command(cmd, *params): link.mav.command_long_send(1, 1, cmd, 0, *(list(params) + [0] * (7 - len(params))))
        if pump(60, "HEARTBEAT") is None: print(f"{a.label:24} {speed:>4}x  no heartbeat", flush=True); continue
        command(M.MAV_CMD_SET_MESSAGE_INTERVAL, M.MAVLINK_MSG_ID_SYSTEM_TIME, 100000)
        armed = False
        for _ in range(60):
            command(M.MAV_CMD_NAV_TAKEOFF, NAN, 0, 0, NAN, NAN, NAN, NAN); pump(0.2); command(M.MAV_CMD_COMPONENT_ARM_DISARM, 1); pump(0.5)
            hb = pump(2, "HEARTBEAT")
            if hb is not None and hb.base_mode & M.MAV_MODE_FLAG_SAFETY_ARMED: armed = True; break
        pump(8 / max(1.0, float(speed)) + 1)
        me = psutil.Process(proc.pid); first = pump(10, "SYSTEM_TIME"); t0 = time.monotonic(); c0 = cpu(me); n0 = os.path.getsize(log.name)
        pump(a.seconds); last = pump(10, "SYSTEM_TIME"); t1 = time.monotonic(); c1 = cpu(me)
        factor = (last.time_boot_ms - first.time_boot_ms) / 1000 / (t1 - t0) if first and last else NAN
        stats = re.findall(rb"SIHSTAT steps (\d+) waits (\d+) sleeps (\d+) wait_us (\d+)", open(log.name, "rb").read()); text = "no counters"
        if len(stats) >= 2:
            s0, s1 = [[int(x) for x in s] for s in (stats[0], stats[-1])]; d = [y - x for x, y in zip(s0, s1)]
            text = f"steps {d[0]:6} waiting {100 * d[1] / d[0]:5.1f} %, {d[2] / max(1, d[1]):4.2f} sleeps each, {d[3] / d[0]:6.1f} us per step"
        print(f"{a.label:24} {speed:>4}x  factor {factor:7.4f}  processor {100 * (c1 - c0) / (t1 - t0):5.1f} %  {'flying' if armed else 'NOT FLYING'}  {text}", flush=True)
    finally:
        link.close()
        if os.name == "nt": subprocess.run(["taskkill", "/F", "/T", "/PID", str(proc.pid)], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        else:
            try: os.killpg(proc.pid, signal.SIGKILL)
            except ProcessLookupError: pass
        proc.wait(); log.close(); time.sleep(1)
