# Probe of #27297's POSIX layer

`probe.cpp` links the layer of #27297 (head 3e6b570ed22) unmodified and makes 41 checks against POSIX. `result-mingw13-wine11.txt` is the output of the MinGW build (Ubuntu 24.04, GCC 13) under Wine 11.0 stable: 38 deviations.

MinGW: `./build_mingw.sh <tree of #27297> probe27297.exe`, then run it on Windows or under Wine.

MSVC or clang-cl: `..\run_windows.cmd cl <tree of #27297>` from an x64 developer prompt.

What only real Windows answers: whether `close(-1)` and `access(X_OK)` end the process with 0xC0000409 on the UCRT (expected from Microsoft's documentation, not reproducible with the msvcrt.dll of the MinGW lane), how early `poll()` returns with the 15.6 ms steps of GetTickCount64, and errno for the C++ callers of the MSVC lane.
