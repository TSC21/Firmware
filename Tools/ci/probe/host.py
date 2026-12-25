#!/usr/bin/env python3
"""PX4 inside Python: take off, climb, land. usage: host.py FOLDER_OF_THE_LIBRARY ETC_FOLDER WORK_FOLDER"""
from ctypes import CDLL, CFUNCTYPE, POINTER, Structure, byref, c_char_p, c_size_t, c_uint32, c_void_p, create_string_buffer, sizeof
import struct
import sys

LOG = CFUNCTYPE(None, c_void_p, c_char_p)


class Config(Structure):
    _fields_ = [("struct_size", c_uint32), ("instance", c_uint32), ("etc_dir", c_char_p), ("work_dir", c_char_p),
                ("environment", POINTER(c_char_p)), ("log", LOG), ("log_user", c_void_p), ("timeout_ms", c_uint32), ("network", c_uint32)]


library, etc, work = (argument.encode() for argument in sys.argv[1:4])
px4 = CDLL(f"{library.decode()}/" + {"win32": "px4_embed.dll", "darwin": "libpx4_embed.dylib"}.get(sys.platform, "libpx4_embed.so"))
log = LOG(lambda user, line: print("   ", line.decode()))
environment = (c_char_p * 2)(b"PX4_SIM_MODEL=sihsim_quadx", None)
config = Config(sizeof(Config), 0, etc, work, environment, log)
vehicle, output = c_void_p(), create_string_buffer(512)
if px4.px4_embed_start(byref(config), byref(vehicle), output, c_size_t(512)):
    sys.exit(output.value.decode())
ground, top = None, 0.0
for step in range(15000):
    size = c_size_t(512)
    assert px4.px4_embed_step(vehicle, None, c_size_t(0), output, byref(size)) == 0
    controls = 12 + output.raw[1]  # length of HIL_ACTUATOR_CONTROLS, HIL_STATE_QUATERNION follows
    payload = output.raw[controls + 10:controls + 10 + output.raw[controls + 1]].ljust(64, b"\0")
    altitude = struct.unpack_from("<i", payload, 44)[0] / 1000
    ground = altitude if ground is None else ground
    top = max(top, altitude - ground)
    if step == 3000:
        px4.px4_embed_command(vehicle, b"commander takeoff", 0, None)
    elif step == 7000:
        px4.px4_embed_command(vehicle, b"commander land", 0, None)
print(f"climbed to {top:.2f} m, landed at {altitude - ground:.2f} m, stop: {px4.px4_embed_stop(vehicle)}")
