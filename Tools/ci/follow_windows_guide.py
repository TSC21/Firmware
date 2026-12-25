#!/usr/bin/env python3
"""Run the commands of the Windows guide as it prints them.

    follow_windows_guide.py docs/en/dev_setup/dev_env_windows_native.md

Runs the code blocks that follow the comment "<!-- run by compile_windows.yml -->", each one in a new
PowerShell window of a computer that has nothing but Windows and Git:

- PATH has no compiler, no make and no Python. The images of the CI runners have all of them, which
  hides what the guide leaves out.
- PowerShell refuses to run scripts. That is the default on Windows 10 and 11, but not on the Windows
  Server of the runners.

A line that only changes the folder is left out, because the repository is in another one there. When
a command has started PX4, px4-shutdown stops it. Every command has to succeed, and one of them has to
start PX4.
"""

import argparse
import os
import pathlib
import re
import subprocess
import sys
import threading

MARKER = "<!-- run by compile_windows.yml -->"
STARTED = "Startup script returned successfully"
PROMPT = re.compile(r"(\x1b\[2K\r|pxh> )+")  # without a terminal PX4 repeats it until it stops

POWERSHELL = ["powershell.exe", "-NoLogo", "-NoProfile", "-ExecutionPolicy", "Restricted", "-Command"]
STOP_AFTER_FAILURE = "if (-not $?) { exit 1 }"


def windows_and_git():
    """The PATH of a new computer after the installation of Git."""
    windows = os.environ.get("SystemRoot", r"C:\Windows")
    programs = os.environ.get("ProgramFiles", r"C:\Program Files")
    return ";".join([windows + r"\System32", windows, windows + r"\System32\Wbem",
                     windows + r"\System32\WindowsPowerShell\v1.0", programs + r"\Git\cmd"])


def blocks_of(guide):
    """The commands of every code block that follows the marker."""
    blocks = []
    for match in re.finditer(re.escape(MARKER) + r"\s*```\w*\n(.*?)\n[ \t]*```", guide, re.DOTALL):
        lines = [line.strip() for line in match.group(1).splitlines()]
        blocks.append([line for line in lines if line and not re.fullmatch(r"cd \S+", line)])
    return blocks


def run(commands, shell, stop_after_failure, path, timeout):
    """Run the commands in one shell, stop PX4 once it runs. Returns (exit code, whether PX4 started)."""
    script = "\n".join(f"{command}\n{stop_after_failure}" for command in commands)
    started = False
    with subprocess.Popen([*shell, script], env=dict(os.environ, PATH=path), stdin=subprocess.DEVNULL,
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding="utf-8",
                          errors="replace") as process:
        timer = threading.Timer(timeout, process.kill)
        timer.start()
        assert process.stdout
        for line in process.stdout:
            print(PROMPT.sub("", line), end="", flush=True)
            if STARTED in line and not started:
                started = True
                for client in pathlib.Path("build").glob("*/bin/px4-shutdown*"):
                    subprocess.run([client], check=False, timeout=60)
        exit_code = process.wait()
        timer.cancel()
    return exit_code, started


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("guide", type=pathlib.Path)
    parser.add_argument("--timeout", type=float, default=1800, help="seconds for one code block")
    parser.add_argument("--sh", action="store_true", help="use sh and the present PATH, to test this script")
    args = parser.parse_args()

    blocks = blocks_of(args.guide.read_text(encoding="utf-8"))
    if not any(blocks):
        sys.exit(f"error: {args.guide} has no commands after {MARKER}")

    px4_started = False
    for commands in blocks:
        print("PS> " + "\nPS> ".join(commands), flush=True)
        if args.sh:
            exit_code, started = run(commands, ["sh", "-c"], "[ $? = 0 ] || exit 1", os.environ["PATH"], args.timeout)
        else:
            exit_code, started = run(commands, POWERSHELL, STOP_AFTER_FAILURE, windows_and_git(), args.timeout)
        px4_started = px4_started or started
        if exit_code != 0:
            sys.exit(f"error: exit code {exit_code} from these commands of {args.guide}: {commands}")
    if not px4_started:
        sys.exit(f"error: no command of {args.guide} has started PX4")


if __name__ == "__main__":
    main()
