"""The heartbeats of a ground station, twice a second. With Gazebo PX4 only arms if a ground station such as QGroundControl
is connected, and there is no room for one in the picture. Needs nothing but Python"""
import socket, struct, time


def crc(data):
    c = 0xFFFF
    for b in data:
        t = (b ^ c) & 0xFF; t = (t ^ (t << 4)) & 0xFF; c = ((c >> 8) ^ (t << 8) ^ (t << 3) ^ (t >> 4)) & 0xFFFF
    return c


link = socket.socket(socket.AF_INET, socket.SOCK_DGRAM); link.bind(("127.0.0.1", 14550)); link.setblocking(False); number = 0
while True:
    payload = struct.pack("<IBBBBB", 0, 6, 8, 0, 4, 3)  # HEARTBEAT: a ground station without an autopilot, active, MAVLink 3
    body = struct.pack("<BBBBBBBBB", len(payload), 0, 0, number & 255, 255, 190, 0, 0, 0) + payload; number += 1
    link.sendto(b"\xfd" + body + struct.pack("<H", crc(body + bytes([50]))), ("127.0.0.1", 18570))
    try:
        while link.recv(4096): pass
    except OSError: pass  # nothing more to read, or PX4 is not there yet
    time.sleep(0.5)
