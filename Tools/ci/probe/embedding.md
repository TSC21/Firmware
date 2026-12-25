# PX4 Inside Your Simulator

<Badge type="tip" text="main (PX4 v2.0)" /> <Badge type="warning" text="Experimental" />

PX4 SITL can run as a library inside your own program, such as a simulator, a game engine, or a Python script.
Your program starts a vehicle, and then moves the simulated time with one function call for each simulation step.

Unlike [connecting your simulator to the px4 executable](../simulation/index.md#custom_simulator), this needs no network ports and no second process, and PX4 stands still whenever your program does.

::: warning
PX4 shares the memory of your program: if PX4 crashes, your program ends too.
If this is not acceptable, connect to the `px4` executable instead.
It uses the same messages.
:::

The library can be built on Linux, macOS and Windows.

## Build the Library

To build the library, use this command (on Windows, in the [PX4 environment](../dev_setup/dev_env_windows_native.md#environment)):

```sh
make px4_sitl_embed
```

Your program needs two parts of `build/px4_sitl_embed/`:

- The startup scripts in `etc/`.
- The library in `bin/`: `libpx4_embed.so` on Linux, `libpx4_embed.dylib` on macOS, or `px4_embed.dll` on Windows.

## Fly an Example

This Python program flies a quadcopter with [SIH](../sim_sih/index.md).
Save it as `fly.py` in the PX4 directory:

```python
from ctypes import *
import os
import sys

BUILD = os.path.abspath("build/px4_sitl_embed")
LIBRARY = {"darwin": "libpx4_embed.dylib", "win32": "px4_embed.dll"}
LogFunction = CFUNCTYPE(None, c_void_p, c_char_p)


class Config(Structure):  # px4_embed_config_t
    _fields_ = [
        ("struct_size", c_uint32), ("instance", c_uint32),
        ("etc_dir", c_char_p), ("work_dir", c_char_p),
        ("environment", POINTER(c_char_p)),
        ("log", LogFunction), ("log_user", c_void_p),
        ("timeout_ms", c_uint32), ("network", c_uint32),
    ]


px4 = CDLL(BUILD + "/bin/" + LIBRARY.get(sys.platform, "libpx4_embed.so"))
vehicle, buffer = c_void_p(), create_string_buffer(512)
config = Config(
    struct_size=sizeof(Config),
    etc_dir=(BUILD + "/etc").encode(),
    work_dir=b"px4_work",
    environment=(c_char_p * 2)(b"PX4_SIM_MODEL=sihsim_quadx", None),
    log=LogFunction(lambda user, line: print(line.decode())),
)

if px4.px4_embed_start(byref(config), byref(vehicle),
                       buffer, c_size_t(512)) != 0:
    raise SystemExit(buffer.value.decode())

for step in range(10000):  # 40 s of simulated time
    if step == 3000:
        px4.px4_embed_command(vehicle, b"commander takeoff", 0, None)

    size = c_size_t(512)
    px4.px4_embed_step(vehicle, None, c_size_t(0), buffer, byref(size))

px4.px4_embed_stop(vehicle)
```

Then run it (on Windows, with `python` instead of `python3`):

```sh
python3 fly.py
```

It prints the output of PX4, including `Takeoff detected`, and simulates 40 seconds of flight in a few seconds.
Parameters and logs are saved in the folder `px4_work`.

For a program in C that also has a vehicle model of its own, see [host.c](https://github.com/PX4/PX4-Autopilot/blob/main/platforms/posix/embed/example/host.c).

## Functions

The interface is a small C header, [px4_embed.h](https://github.com/PX4/PX4-Autopilot/blob/main/platforms/posix/embed/px4_embed.h), which describes all options:

| Function              | What it does                                                           |
| --------------------- | ---------------------------------------------------------------------- |
| `px4_embed_start()`   | Boots a vehicle. The simulated time stands still until the first step. |
| `px4_embed_step()`    | Runs one simulation step, and returns when PX4 has finished it.        |
| `px4_embed_command()` | Runs a PX4 shell command, such as `commander takeoff`.                 |
| `px4_embed_stop()`    | Saves the parameters, closes the log, and ends the vehicle.            |

You can start and stop vehicles as often as you like.
Stop every vehicle before your program ends, so that PX4 can save its parameters and close its log.

The variable `PX4_SIM_MODEL` in the `environment` of the configuration selects who simulates the vehicle:

- With a [SIH model](../sim_sih/index.md#supported-vehicle-types) such as `sihsim_quadx`, PX4 does.
  Call `px4_embed_step()` without input.
- With `none_iris`, your program does.
  The input of each step is a `HIL_SENSOR` message, with other messages such as `HIL_GPS` when you have them, and the output is `HIL_ACTUATOR_CONTROLS`.
  These messages are described in [Simulator MAVLink API](../simulation/index.md#simulator-mavlink-api).

### Linking on Windows {#windows}

On Windows, programs in C and C++ also need an import library:

- For GCC, use `libpx4_embed.dll.a`, which is next to the library.
- For Visual C++, open the _x64 Native Tools Command Prompt_, and create `px4_embed.lib`:

  ```sh
  cd C:\px4\build\px4_sitl_embed\bin
  lib /def:px4_embed.def /machine:x64 /out:px4_embed.lib
  ```

Programs that load the library by name do not need it, for example Python scripts and game engines.

## Time

Only `px4_embed_step()` moves the simulated time, so the speed of the computer does not matter:

![Timeline of a program with four frames and a pause. In each frame it runs four steps of PX4, which move the simulated time by 16 ms. During the pause, PX4 and the simulated time stand still](../../assets/simulation/embedding/time.svg)

- With SIH each step takes 4 ms of simulated time.
  With your own model, the `time_usec` field of `HIL_SENSOR` sets the new time.
- A frame of a game engine is several steps: at 60 frames per second, call the function four or five times for each frame.
- Time cannot go back.
  To start again, stop the vehicle and start a new one.

## Several Vehicles and QGroundControl

Several vehicles can run in one program.
Give each one its own `instance` number and `work_dir`.

PX4 opens no network ports by default.
Set `network` to `1` to use the same ports as the `px4` executable, for example for _QGroundControl_. <!-- CHECK: telemetry arrives at port 14550 (tested on Linux); no ground station has been connected yet (embed) -->

## Debugging

PX4 writes its output to `px4.log` in the work directory, or calls the `log` function of your program.

Each vehicle runs in a private copy of the library.
Add `PX4_EMBED_KEEP_COPY=1` to the `environment` to keep this copy as a file, so that debuggers and profilers can find it.

## Limitations

- The state of a vehicle cannot be saved and restored.
- Only your program can end a vehicle: PX4 refuses a shutdown command over MAVLink.
- On macOS, the memory of a vehicle is only freed when your program ends.
- Two flights with the same input are similar, but not identical, because some PX4 modules run in threads that a step does not wait for.
- [Zenoh](../middleware/zenoh.md) is not included.
