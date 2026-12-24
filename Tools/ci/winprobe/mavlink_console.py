#!/usr/bin/env python3
"""Type 'ver hwbuildid' into the MAVLink console (as QGroundControl does) and report what comes back. Needs pymavlink."""
import sys, time
from pymavlink import mavutil
m = mavutil.mavlink_connection(sys.argv[1] if len(sys.argv) > 1 else "udpin:0.0.0.0:14550", source_system=255)
if not m.wait_heartbeat(timeout=60): print("mavlink console: no heartbeat"); sys.exit(1)
def send(text):
    data = text.encode(); flags = mavutil.mavlink.SERIAL_CONTROL_FLAG_EXCLUSIVE | mavutil.mavlink.SERIAL_CONTROL_FLAG_RESPOND
    m.mav.serial_control_send(mavutil.mavlink.SERIAL_CONTROL_DEV_SHELL, flags, 0, 0, len(data), list(data) + [0] * (70 - len(data)))
send("\n"); time.sleep(0.5); send("ver hwbuildid\n"); out = b""; end = time.time() + 10
while time.time() < end:
    r = m.recv_match(type="SERIAL_CONTROL", blocking=True, timeout=1)
    if r and r.count: out += bytes(r.data[:r.count])
print(f"mavlink console: {len(out)} bytes came back: {out[:200]!r}"); sys.exit(0 if out else 1)
