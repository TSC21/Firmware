# Maintaining Windows Native Support

<Badge type="tip" text="main (PX4 v2.0)" /> <Badge type="warning" text="Experimental" />

This topic is for PX4 contributors.
It explains what your changes mean for Windows, what to do if a Windows job fails, and how to change and test the Windows code.

You do not need a Windows computer: CI builds and flies PX4 on Windows, and you can [build and run px4.exe on Linux](#linux).

To use PX4 on Windows, see [Windows Native Development Environment](../dev_setup/dev_env_windows_native.md) instead.

## What You Need to Do {#overview}

| What you change                                       | What to do for Windows                                                                                                                                        |
| ----------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Modules, libraries, drivers, messages, parameters     | Nothing. CI builds `px4.exe` with your change and flies it.<br>If this fails, see the next section.                                                           |
| The POSIX platform, or the build system               | The same. CI also builds PX4 with all compilers on Windows.                                                                                                   |
| Startup scripts (`ROMFS/px4fmu_common/init.d-posix/`) | Use only POSIX shell features, as on Linux.<br>On Windows a shell inside PX4 runs the scripts, and stops with a message at anything that it does not support. |
| Windows code                                          | Follow the [rules](#rules), and [run the tests](#tests).                                                                                                      |

## Fixing a Failed Windows Job {#ci_failure}

A failed Windows job does not stop your pull request from being merged, and you are not expected to learn Windows programming.

1. Open the failed job and find the first line that contains `error`.
   Later errors are often caused by the first one.
2. Look for the message in the table below, and fix the code.
3. Push the fix.
   To check it first, [build px4.exe on Linux](#linux).

If this does not help, ask for help in the pull request.
The contact for questions about Windows is Matthias Grob ([@MaEtUgR](https://github.com/MaEtUgR)).

| Message                                                                                                                                                                       | Cause and fix                                                                                                                                                                                      |
| ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `cast from 'void*' to 'long unsigned int' loses precision`                                                                                                                    | On Windows `long` has 32 bits, also in 64-bit programs.<br>Use `uintptr_t` for a number that holds a pointer.                                                                                      |
| `format '%lu' expects argument of type 'long unsigned int', but argument 2 has type 'uint64_t'`                                                                               | `long` has 32 bits on Windows, and `uint64_t` has 64.<br>Use the macros of `<inttypes.h>`: `"%" PRIu64`.                                                                                           |
| `error C2131: expression did not evaluate to a constant`                                                                                                                      | Visual C++ does not support arrays with a size that is only known when the program runs.<br>Use a constant maximum size, and check that the size you need fits in it.                              |
| `warning C5101: use of preprocessor directive in function-like macro argument list is undefined behavior`                                                                     | There is an `#if` inside `DEFINE_PARAMETERS()`.<br>Use [PARAMS_IF()](../advanced/parameters_and_configurations.md#c-api) instead.                                                                  |
| `error C2143` at `case 1 ... 5:`<br>`error C3861: 'typeof': identifier not found`                                                                                             | These are extensions of GCC and Clang.<br>Write one `case` for each value, and use `decltype()`.                                                                                                   |
| `fatal error: <name>.h: No such file or directory`<br>`error C1083: Cannot open include file`<br>`'<name>' was not declared`<br>`error C3861: '<name>': identifier not found` | PX4 does not provide this POSIX header or function on Windows.<br>See [POSIX Interfaces](#posix_interfaces).                                                                                       |
| `px4 exited with 3221225477`<br>`Unhandled page fault`                                                                                                                        | PX4 has crashed, which Linux calls a segmentation fault.<br>Wine prints the address, and this command finds the line: `x86_64-w64-mingw32-addr2line -e build/px4_sitl_mingw/bin/px4.exe <address>` |
| `No autopilot found within 25 s`                                                                                                                                              | PX4 did not start, or it ended early.<br>The reason is in the lines of PX4 above this message.                                                                                                     |

## Building px4.exe on Linux {#linux}

The _MinGW-w64_ compiler creates Windows executables on Linux, and _Wine_ runs them.

1. Install the compiler (Ubuntu 24.04):

   ```sh
   sudo apt install g++-mingw-w64-x86-64-posix
   ```

2. Install [Wine](https://gitlab.winehq.org/wine/wine/-/wikis/Debian-Ubuntu) 10 or later from WineHQ, because the version in Ubuntu 24.04 is too old.
3. Build PX4 and start it:

   ```sh
   make px4_sitl_mingw
   PX4_SIM_MODEL=sihsim_quadx wine build/px4_sitl_mingw/bin/px4.exe
   ```

To run the [flight tests](../test_and_ci/integration_testing_mavsdk.md) with it, add `--build-dir build/px4_sitl_mingw` to their command.

This finds most errors, but not those of Visual C++.

## How PX4 Runs on Windows {#architecture}

Windows is not a separate PX4 platform.
PX4 uses its POSIX platform ([platforms/posix](https://github.com/PX4/PX4-Autopilot/tree/main/platforms/posix)), as on Linux and macOS.
The _Windows POSIX layer_ provides the POSIX functions that Windows does not have:

![Diagram with four levels. PX4 modules and the POSIX platform are shared by all systems. Below them, Linux and macOS use their C library, and Windows uses the Windows POSIX layer, which is the only part written for Windows](../../assets/toolchain/windows_native/windows_posix_layer.svg)

- The headers of the layer have the POSIX names, such as `<poll.h>`, and come first in the include path.
- Its functions behave as POSIX describes, including the return value and `errno`.
  [POSIX Interfaces](#posix_interfaces) explains the exceptions.
- The clock, the scheduler and SIH are the same code as on Linux, and run in lockstep.
- The startup scripts run in a shell that is part of PX4.
  To use another one, set `PX4_SH` to its path, for example `C:\Program Files\Git\usr\bin\sh.exe` (the `sh.exe` in `Git\bin` does not work).
- `px4-commander.exe` and the other `px4-<command>.exe` files are hard links to `px4.exe`.
  They send the command to the running PX4 through a pipe that only the same user can open.

### Folders {#folders}

| Path                                            | Content                                      |
| ----------------------------------------------- | -------------------------------------------- |
| `platforms/posix/src/px4/windows/include/`      | POSIX headers                                |
| `platforms/posix/src/px4/windows/posix/`        | POSIX functions                              |
| `platforms/posix/src/px4/windows/px4/`          | What `px4.exe` needs besides these functions |
| `platforms/posix/src/px4/common/startup_shell/` | Shell for the startup scripts                |
| `platforms/posix/cmake/windows*.cmake`          | Compiler and linker options                  |
| `platforms/posix/test/conformance/`             | Tests of the POSIX layer                     |
| `Tools/setup/windows/`                          | List of the tools that Pixi installs         |
| `.github/workflows/compile_windows.yml`         | CI jobs                                      |

### Rules {#rules}

- Keep Windows code in these folders.
  If shared code has to differ on Windows, use `#if defined(__PX4_WINDOWS)` and explain the reason in a comment.
- A change for Windows must not change what PX4 does on Linux, macOS or NuttX.
- If a compiler rejects shared code, use standard C or C++ that all compilers accept.
- The same `px4.exe` runs on Windows and with Wine.
  Check for Wine only where it behaves differently from Windows, and describe the difference in a comment.

## POSIX Interfaces {#posix_interfaces}

Some POSIX functions behave differently on Windows.
These are the differences that matter most for PX4:

| Interface                       | On Windows                                                                                                                       |
| ------------------------------- | -------------------------------------------------------------------------------------------------------------------------------- |
| `pthread_kill()`                | The signal handler runs when the thread next calls a function that can wait.                                                     |
| `kill()`                        | Other processes only accept `SIGKILL` and `SIGTERM`, and both end them at once.                                                  |
| `SIGPIPE`, `SIGCHLD`            | Windows never sends these signals.<br>Look for the error `EPIPE`, and use `waitpid()`.                                           |
| `socket()` with `AF_UNIX`       | Only `SOCK_STREAM` is supported.                                                                                                 |
| `open()`, `mkdir()`, `rename()` | Names cannot contain `:`, `?`, `*`, `<`, `>`, `\|` or `"`, and names that differ only in upper and lower case are the same file. |
| `symlink()`                     | A link to a file needs administrator rights, or the _Developer Mode_ of Windows.<br>A link to a directory always works.          |
| `chmod()`, `umask()`            | Only the permission to write is kept.                                                                                            |

[known_limits.h](https://github.com/PX4/PX4-Autopilot/blob/main/platforms/posix/test/conformance/known_limits.h) lists more of them, each with its reason.

Windows does not support these interfaces at all, so code that uses them does not compile:

| Interface                                         | Use instead                                                               |
| ------------------------------------------------- | ------------------------------------------------------------------------- |
| `fork()`, `exec*()`, `daemon()`                   | `px4_task_spawn_cmd()` for a task, or `posix_spawn()` for another program |
| `alarm()`                                         | `hrt_call_after()` or `timer_create()`                                    |
| `mkfifo()`, `mknod()`                             | An `AF_UNIX` socket                                                       |
| `sem_open()`, `PTHREAD_PROCESS_SHARED`            | An `AF_UNIX` socket, if two processes have to work together               |
| `mlockall()`, `setuid()`, `setsid()`, `setpgid()` | There is no replacement                                                   |

[absent.cpp](https://github.com/PX4/PX4-Autopilot/blob/main/platforms/posix/test/conformance/absent.cpp) lists all of them.

### Adding a POSIX Interface {#add_interface}

1. Add tests for the function to the [conformance tests](#tests), for success and for every error that POSIX describes.
2. Run the tests on Linux.
   They must pass there, which shows that the tests are correct.
3. Declare the function in the header that POSIX names, in `platforms/posix/src/px4/windows/include/`, and implement it in `platforms/posix/src/px4/windows/posix/`.
   Never return success if the function did not do its work.
4. Run the tests on Windows, for example by pushing your branch, so that CI runs them.
   Tests [with Wine](#linux) are faster, but Wine does not behave like Windows in every detail.

If Windows supports only a part of what POSIX describes, add the difference to `known_limits.h`.
If it does not support the function at all, do not declare it, and add it to `absent.cpp`.
Code that uses it then does not compile, which is better than a function that does nothing.

## Running the Tests {#tests}

The conformance tests compare the POSIX layer with the behaviour that POSIX describes.
On Linux and macOS they test the functions of the operating system:

```sh
cmake -S platforms/posix/test/conformance -B build/posix_conformance -G Ninja
cmake --build build/posix_conformance
ctest --test-dir build/posix_conformance -j4
```

On Windows, run them in the [PX4 environment](../dev_setup/dev_env_windows_native.md#environment) with the same commands.

The [MAVSDK integration tests](../test_and_ci/integration_testing_mavsdk.md) fly PX4 on Windows and with Wine too.

In CI, the [Windows workflow](https://github.com/PX4/PX4-Autopilot/blob/main/.github/workflows/compile_windows.yml) builds PX4 with each compiler, runs the conformance tests, and flies on Windows and with Wine.
It sets PX4 up with the same commands as the [setup guide](../dev_setup/dev_env_windows_native.md), so change them in both places.

## Updating the Toolchain {#toolchain}

Everybody gets the versions of the compiler and the tools that are in `Tools/setup/windows/pixi.lock`.
To update them, install [Pixi](https://pixi.prefix.dev/latest/installation/) (on any system), and run:

```sh
pixi update -m Tools/setup/windows
```

## Limitations

- [Gazebo](../sim_gazebo_gz/index.md) is not available: the simulator on Windows is [SIH](../sim_sih/index.md).
- There is no native version for Windows on Arm, which runs the x64 version instead.
