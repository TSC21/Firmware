#!/usr/bin/env python3
"""
Check that PX4 inside another program keeps to itself: the library exports only its own functions, and nothing linked
into it calls a function that acts on the whole process.

usage: check_border.py LIBRARY BUILD_FOLDER
"""

import argparse
import pathlib
import subprocess
import sys

# border.cpp has its own version of each, or PX4 has no business calling it inside another program
WHOLE_PROCESS = """
    _exit abort execl execv execve execvp exit fork kill popen quick_exit raise system vfork
    access chdir chmod chown creat fopen getcwd link lstat mkdir open opendir readlink remove rename rmdir scandir stat
    statfs statvfs symlink truncate unlink utimes
    clearenv getenv putenv setenv unsetenv
    dup dup2 isatty perror printf putchar puts scanf stderr stdout vprintf
    rand random setlocale srand srandom umask
    pthread_kill sigaction signal sigprocmask
    clock_settime mlockall nice settimeofday sleep usleep
    calloc free malloc realloc strdup
    pthread_create pthread_detach pthread_join
""".split()


def symbols(file: str, *options: str) -> set[str]:
    output = subprocess.run(["nm", "--format=posix", *options, file], stdout=subprocess.PIPE, check=True, text=True).stdout
    lines = [line.split() for line in output.splitlines()]
    return {line[0].split("@")[0].removeprefix("_") if sys.platform == "darwin" else line[0].split("@")[0]
            for line in lines if len(line) >= 2}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("library")
    parser.add_argument("build", type=pathlib.Path, help="its archives are what the library is linked from")
    arguments = parser.parse_args()

    exported = symbols(arguments.library, "--extern-only", "--defined-only", *([] if sys.platform == "darwin" else ["-D"]))
    foreign = sorted(name for name in exported if not name.startswith("px4_embed_"))
    defined = symbols(arguments.library, "--defined-only")
    called = set().union(*(symbols(str(file), "--undefined-only") for file in arguments.build.rglob("*.a")))
    inside = called & set(WHOLE_PROCESS) & defined
    missing = sorted((called & set(WHOLE_PROCESS)) - defined)

    for name in foreign:
        print(f"{arguments.library} exports {name}: other libraries of the program would use it")

    for name in missing:
        print(f"PX4 calls {name}(), which acts on the whole program: add a version to border.cpp")

    print(f"{len(exported)} exported functions, {len(inside)} functions of the C library stay inside")
    return 1 if foreign or missing else 0


if __name__ == "__main__":
    sys.exit(main())
