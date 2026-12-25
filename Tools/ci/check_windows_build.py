#!/usr/bin/env python3
"""Check that a Windows build of SITL is the one that was asked for.

    check_windows_build.py build/px4_sitl_default [--build-type RelWithDebInfo] [--allow DLL...]

- The build type is the expected one. CMake starts the Visual C++ compilers with Debug, and nothing
  else fails when a change brings that back.
- No source file is compiled without optimization (skipped for the Debug build type).
- px4.exe only needs DLLs that are part of Windows, or the redistributable Visual C++ runtime. The
  debug runtime is only on computers with Visual Studio and must not be redistributed, and the DLLs
  of GCC are only on computers with that compiler. --allow names DLLs that the build puts next to
  px4.exe.
"""

import argparse
import json
import pathlib
import re
import struct
import sys

# Part of every Windows 10 and 11
SYSTEM = re.compile(r"(api-ms-win-.*|kernel32|ntdll|msvcrt|ucrtbase|ws2_32|iphlpapi|winmm|dbghelp|psapi|user32"
                    r"|gdi32|winspool\.drv|shell32|ole32|oleaut32|advapi32|comdlg32|bcrypt|secur32|shlwapi)(\.dll)?")
# In the Visual C++ Redistributable
VISUAL_CPP = re.compile(r"(vcruntime140|vcruntime140_1|msvcp140|msvcp140_1|msvcp140_2|msvcp140_atomic_wait)\.dll")
SOURCES = (".c", ".cc", ".cpp", ".cxx")
DEBUG_RUNTIME = re.compile(r"(vcruntime\d+(_\d)?d|msvcp\d+(_\w+)?d|ucrtbased|concrt\d+d|msvcrtd)\.dll")


def imported_dlls(path):
    """The names in the import and delay-import tables of a PE file, in lower case."""
    data = path.read_bytes()
    if data[:2] != b"MZ":
        raise ValueError(f"{path} is not a Windows executable")
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    sections, optional_size = struct.unpack_from("<H12xH", data, pe + 6)
    optional = pe + 24
    is_64_bit = struct.unpack_from("<H", data, optional)[0] == 0x20B
    directories = optional + (112 if is_64_bit else 96)

    def offset(rva):
        for i in range(sections):
            size, address, raw_size, raw = struct.unpack_from("<IIII", data, optional + optional_size + 40 * i + 8)
            if address <= rva < address + max(size, raw_size):
                return raw + rva - address
        raise ValueError(f"address {rva:#x} is in no section of {path}")

    names = set()
    # directory index, size of one entry, position of the name in it
    for index, entry_size, name_field in ((1, 20, 12), (13, 32, 4)):
        table = struct.unpack_from("<I", data, directories + 8 * index)[0]
        if not table:
            continue
        entry = offset(table)
        while (name := struct.unpack_from("<I", data, entry + name_field)[0]):
            start = offset(name)
            names.add(data[start:data.index(b"\0", start)].decode("ascii").lower())
            entry += entry_size
    return names


def check(build_dir, build_type, allowed):
    problems = []

    cache = (build_dir / "CMakeCache.txt").read_text(encoding="utf-8", errors="replace")
    match = re.search(r"^CMAKE_BUILD_TYPE:\w+=(.*)$", cache, re.M)
    configured = match.group(1) if match else "(none)"
    if configured != build_type:
        problems.append(f"the build type is {configured}, expected {build_type}")

    commands = json.loads((build_dir / "compile_commands.json").read_text(encoding="utf-8"))
    commands = [entry for entry in commands if entry["file"].lower().endswith(SOURCES)]  # no resource files
    if not commands:
        problems.append("compile_commands.json has no source files")
    if build_type != "Debug":
        unoptimized = []
        for entry in commands:
            levels = re.findall(r"(?<=\s)[-/]O([0-9a-zA-Z]+)(?=\s|$)", entry["command"])
            levels = [level for level in levels if not level.startswith("b")]  # /Ob is about inlining
            if not levels or levels[-1] in ("0", "d", "g"):
                unoptimized.append(entry["file"])
        if unoptimized:
            problems.append(f"{len(unoptimized)} of {len(commands)} files are compiled without optimization, "
                            f"for example {unoptimized[0]}")

    executable = build_dir / "bin" / "px4.exe"
    dlls = imported_dlls(executable)
    for dll in sorted(dlls):
        if DEBUG_RUNTIME.fullmatch(dll):
            problems.append(f"px4.exe needs {dll}, the debug runtime of Visual C++")
        elif not SYSTEM.fullmatch(dll) and not VISUAL_CPP.fullmatch(dll) and dll not in allowed:
            problems.append(f"px4.exe needs {dll}, which is not part of Windows")

    print(f"{executable}: {configured}, {executable.stat().st_size / 1e6:.1f} MB, {len(commands)} files compiled")
    print("needs " + ", ".join(sorted(dlls)))
    return problems


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("build_dir", type=pathlib.Path)
    parser.add_argument("--build-type", default="RelWithDebInfo")
    parser.add_argument("--allow", nargs="+", type=str.lower, default=[], metavar="DLL")
    args = parser.parse_args()
    found = check(args.build_dir, args.build_type, args.allow)
    for problem in found:
        print(f"error: {problem}", file=sys.stderr)
    sys.exit(1 if found else 0)
