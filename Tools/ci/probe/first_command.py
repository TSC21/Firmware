#!/usr/bin/env python3
"""first_command.py --px4 PATH --etc DIR [--wrapper wine] [--runs N] [--speed S] [--heartbeat]: does PX4 acknowledge a command that is the
first message of a ground station? One start of px4 per run. The second command, right after it, is the control. --heartbeat sends a heartbeat first."""
import argparse, os, pathlib, shutil, subprocess, sys, tempfile, time
from pymavlink import mavutil
os.environ["MAVLINK20"] = "1"
P = argparse.ArgumentParser(); P.add_argument("--px4", required=True); P.add_argument("--etc", required=True); P.add_argument("--wrapper", default=""); P.add_argument("--runs", type=int, default=50)
P.add_argument("--speed", default="5"); P.add_argument("--heartbeat", action="store_true"); P.add_argument("--tmp"); A = P.parse_args()
WIN = os.name == "nt"; lost = [0, 0]; executed = 0; no_heartbeat = 0; done = 0; waits = []
def ack(mav, seconds):
    end = time.monotonic() + seconds; t0 = time.monotonic()
    while time.monotonic() < end:
        m = mav.recv_match(type="COMMAND_ACK", blocking=True, timeout=max(0.01, end - time.monotonic()))
        if m and m.command == 511: return time.monotonic() - t0
    return None
for i in range(A.runs):
    folder = pathlib.Path(tempfile.mkdtemp(prefix="px4-first-", dir=A.tmp)); mav = mavutil.mavlink_connection("udpin:127.0.0.1:14550", source_system=255)
    env = {**os.environ, "PX4_SIM_MODEL": "sihsim_quadx", "PX4_SIM_SPEED_FACTOR": A.speed}
    px = subprocess.Popen(([A.wrapper] if A.wrapper else []) + [str(pathlib.Path(A.px4).resolve()), "-d", str(pathlib.Path(A.etc).resolve())], cwd=folder, env=env, stdin=subprocess.DEVNULL, stdout=open(folder / "log", "wb"), stderr=subprocess.STDOUT)
    if mav.recv_match(type="HEARTBEAT", blocking=True, timeout=30) is None: no_heartbeat += 1
    else:
        if A.heartbeat: mav.mav.heartbeat_send(6, 8, 0, 0, 0); time.sleep(0.2)
        for n, message in enumerate((26, 2)): # SCALED_IMU, which PX4 does not send unless asked, and SYSTEM_TIME
            mav.mav.command_long_send(1, 1, 511, 0, message, 100000, 0, 0, 0, 0, 0); t = ack(mav, 2)
            lost[n] += t is None; waits.append(t) if t else None
            if n == 0 and t is None: # did PX4 do it all the same?
                came = "SCALED_IMU" in mav.messages; executed += came; print(f"  start {i}: no answer in 2 s, SCALED_IMU {'arrives: only the answer is lost' if came else 'does not arrive: the command is lost'}", flush=True)
        done += 1
    if A.wrapper: subprocess.run([A.wrapper, str(pathlib.Path(A.px4).resolve()).replace("px4.exe", "px4-shutdown.exe")], cwd=folder, env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    else: px.kill()
    try: px.wait(20)
    except subprocess.TimeoutExpired: px.kill(); px.wait()
    mav.close(); shutil.rmtree(folder, ignore_errors=True)
waits.sort(); print(f"{done} starts at {A.speed}x{', a heartbeat first' if A.heartbeat else ''}: first command without an answer {lost[0]} ({executed} of them were carried out), second {lost[1]}, no heartbeat {no_heartbeat}; an answer takes {1000 * waits[len(waits) // 2] if waits else 0:.1f} ms (median)")
