#!/usr/bin/env python3
"""Smallest external simulator for PX4 SITL: a quadcopter that only moves up and down.

Listens on TCP 4560, starts px4 itself, and exchanges HIL messages in lockstep.
Used to check the text of the "Connecting Your Own Simulator" section."""
import os, subprocess, sys, time, threading
from pymavlink import mavutil
from pymavlink.dialects.v20 import common as M

etc, px4, rundir, model = sys.argv[1:5]
os.makedirs(rundir, exist_ok=True)
sim = mavutil.mavlink_connection("tcpin:127.0.0.1:4560", source_system=1, source_component=51, dialect="common")
env = dict(os.environ, PX4_SIM_MODEL=model)
log = open(os.path.join(rundir, "px4.log"), "wb")
proc = subprocess.Popen([px4, "-d", etc], cwd=rundir, env=env, stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT)

G = 9.80665
MASS, FMAX = 1.5, 2 * 1.5 * G      # hovers at half throttle
z = vz = 0.0                        # up, m
t = 0                               # us
DT = 4000                           # 250 Hz
acts = [0.0] * 4
n = answered = 0
t0 = time.time()
peak = 0.0
state = {"armed": False}

def baro(alt):
    return 1013.25 * (1 - 2.25577e-5 * alt) ** 5.25588

def gcs():
    g = mavutil.mavlink_connection("udpin:127.0.0.1:14550", source_system=255)
    last = 0
    tk = 0
    while proc.poll() is None:
        if time.time() - last > 0.5:
            g.mav.heartbeat_send(M.MAV_TYPE_GCS, M.MAV_AUTOPILOT_INVALID, 0, 0, 0); last = time.time()
        m = g.recv_match(blocking=True, timeout=0.1)
        if m and m.get_type() == "HEARTBEAT" and m.get_srcSystem() == 1:
            state["armed"] = bool(m.base_mode & M.MAV_MODE_FLAG_SAFETY_ARMED)
        if m and m.get_type() == "STATUSTEXT": state.setdefault("texts", []).append(m.text)
        if not state["armed"] and time.time() - tk > 2 and time.time() - t0 > 8:
            nan = float("nan")
            g.mav.command_long_send(1, 1, M.MAV_CMD_NAV_TAKEOFF, 0, nan, 0, 0, nan, nan, nan, nan)
            g.mav.command_long_send(1, 1, M.MAV_CMD_COMPONENT_ARM_DISARM, 0, 1, 0, 0, 0, 0, 0, 0); tk = time.time()
threading.Thread(target=gcs, daemon=True).start()

import random
while time.time() - t0 < float(sys.argv[5]) and proc.poll() is None:
    t += DT
    thrust = FMAX * sum(max(a, 0) for a in acts[:4]) / 4
    az = thrust / MASS - G
    if z <= 0 and az < 0: az = 0.0; vz = 0.0; z = 0.0
    vz += az * DT * 1e-6; z += vz * DT * 1e-6
    peak = max(peak, z)
    r = lambda s: random.gauss(0, s)
    sim.mav.hil_sensor_send(t, r(.02), r(.02), -(az + G) + r(.02), r(.001), r(.001), r(.001), 0.21 + r(.0005), 0.01 + r(.0005), 0.43 + r(.0005), baro(488 + z) + r(.02), 0.0, 488 + z, 20.0, 0x1fff)
    if n % 25 == 0:
        sim.mav.hil_gps_send(t, 3, 473977420, 85455940, int((488 + z) * 1000), 40, 60, 0, 0, 0, int(-vz * 100), 65535, 12)
    n += 1
    if n > 500 or answered:
        # lockstep: wait for the actuator message before the next step
        end = time.time() + (0.02 if not answered else 0.5)
        while time.time() < end:
            m = sim.recv_match(blocking=True, timeout=0.02)
            if m is not None and m.get_type() == "HIL_ACTUATOR_CONTROLS":
                acts = list(m.controls); answered += 1; break
    else:
        sim.recv_match(blocking=False); time.sleep(0.001)
wall = time.time() - t0
print(f"steps {n}, answered {answered}, sim {t/1e6:.1f} s in wall {wall:.1f} s, armed {state['armed']}, peak {peak:.2f} m, z {z:.2f} m")
print("texts", state.get("texts", [])[-6:])
bindir = os.path.dirname(px4)
subprocess.run([os.path.join(bindir, "px4-shutdown" + (".exe" if os.name == "nt" else ""))], cwd=rundir, timeout=20)
ended = None
try: ended = proc.wait(10); print("px4 exit", ended)
except subprocess.TimeoutExpired: proc.kill(); print("killed")
sys.exit(0 if answered > 1000 and peak > 2 and ended == 0 else 1)
