#!/usr/bin/env python3
"""Run the commands of the Windows guide as it prints them.

    follow_windows_guide.py docs/en/dev_setup/dev_env_windows_native.md

Runs the code blocks that follow one of these comments, in the order of the page:

    <!-- run by compile_windows.yml -->
    <!-- run by compile_windows.yml until "Ready for takeoff!" -->

- A `powershell` block runs in a new PowerShell window of a computer that has nothing but Windows and
  Git: PATH has no compiler, no make and no Python, and PowerShell refuses to run scripts, which is the
  default on Windows 10 and 11. The CI runners have all these tools and a Windows Server that allows
  scripts, which hides what the guide leaves out.
- Any other block is typed at the prompt of the program that the last PowerShell block has started.
- "until" is the output that the reader waits for before the next step, while the program goes on.
  Without it the program has to end by itself, with exit code 0.

A line that only changes the folder is left out, because the repository is in another one here.
"""

import argparse
import io
import os
import pathlib
import re
import signal
import subprocess
import sys
import threading
import time
from typing import Dict, List, NamedTuple, Optional

MARKER = "<!-- run by compile_windows.yml"
BLOCK = re.compile(re.escape(MARKER) + r'(?: until "(?P<until>[^"]+)")? -->\s*'
                   r"^[ \t]*```(?P<language>\w*)\n(?P<commands>.*?)\n[ \t]*```", re.DOTALL | re.MULTILINE)
PROMPT = re.compile(r"(\x1b\[2K\r|pxh> )+")

POWERSHELL = ["powershell.exe", "-NoLogo", "-NoProfile", "-ExecutionPolicy", "Restricted", "-Command"]
STOP_AFTER_FAILURE = "if (-not $?) { exit 1 }"
# The variables that Windows sets for every user. A runner has more, such as the places of compilers
VARIABLES = ("ALLUSERSPROFILE", "APPDATA", "COMMONPROGRAMFILES", "COMMONPROGRAMFILES(X86)", "COMMONPROGRAMW6432",
             "COMPUTERNAME", "COMSPEC", "HOMEDRIVE", "HOMEPATH", "LOCALAPPDATA", "NUMBER_OF_PROCESSORS", "OS",
             "PATHEXT", "PROCESSOR_ARCHITECTURE", "PROCESSOR_IDENTIFIER", "PROGRAMDATA", "PROGRAMFILES",
             "PROGRAMFILES(X86)", "PROGRAMW6432", "PUBLIC", "SYSTEMDRIVE", "SYSTEMROOT", "TEMP", "TMP", "USERNAME",
             "USERPROFILE", "WINDIR")


class Block(NamedTuple):
    language: str
    commands: List[str]
    until: Optional[str]


def blocks_of(guide: str) -> List[Block]:
    """The marked code blocks of a page."""
    blocks = []
    for match in BLOCK.finditer(guide):
        lines = [line.strip() for line in match["commands"].splitlines()]
        commands = [line for line in lines if line and not re.fullmatch(r"cd \S+", line)]
        blocks.append(Block(match["language"], commands, match["until"]))
    if len(blocks) != guide.count(MARKER):
        raise ValueError(f"{guide.count(MARKER)} markers, but {len(blocks)} of them have a code block behind them")
    if not any(block.until for block in blocks):
        raise ValueError(f'no "{MARKER} until ..." in front of the command that starts PX4')
    return blocks


def new_computer() -> Dict[str, str]:
    """The environment of a new computer after the installation of Git."""
    variables = {name: value for name, value in os.environ.items() if name.upper() in VARIABLES}
    windows, programs = os.environ["SystemRoot"], os.environ["ProgramFiles"]
    variables["PATH"] = ";".join([windows + r"\System32", windows, windows + r"\System32\Wbem",
                                  windows + r"\System32\WindowsPowerShell\v1.0", programs + r"\Git\cmd"])
    return variables


class Window:
    """A shell that runs commands. Prints their output and finds texts in it."""

    def __init__(self, commands: List[str], shell: List[str], stop_after_failure: str, env: Dict[str, str]) -> None:
        script = "\n".join(f"{command}\n{stop_after_failure}" for command in commands)
        self._process = subprocess.Popen([*shell, script], env=env, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                                         stderr=subprocess.STDOUT, encoding="utf-8", errors="replace",
                                         start_new_session=True)
        self._output = ""
        self._found = 0  # where the last text ends that was found
        self._changed = threading.Condition()
        self._reader = threading.Thread(target=self._read, daemon=True)
        self._reader.start()

    def _read(self) -> None:
        assert self._process.stdout
        for line in self._process.stdout:
            line = PROMPT.sub("", line)
            print(line, end="", flush=True)
            with self._changed:
                self._output += line
                self._changed.notify()

    def type(self, command: str) -> None:
        assert self._process.stdin
        try:
            self._process.stdin.write(command + "\n")
            self._process.stdin.flush()
        except OSError:
            raise RuntimeError(f"the program has ended with exit code {self._process.wait()}") from None

    def wait_for(self, text: str, timeout: float) -> None:
        """Wait until the text comes, after the last one that was found."""
        end = time.monotonic() + timeout
        with self._changed:
            while (position := self._output.find(text, self._found)) < 0:
                if not self._reader.is_alive():
                    raise RuntimeError(f'the program has ended with exit code {self._process.wait()} before "{text}"')
                if time.monotonic() > end:
                    raise RuntimeError(f'no "{text}" within {timeout:.0f} s')
                self._changed.wait(0.2)
            self._found = position + len(text)

    def wait_for_end(self, timeout: float) -> None:
        self._reader.join(timeout)
        if self._reader.is_alive():
            raise RuntimeError(f"still running after {timeout:.0f} s")
        if exit_code := self._process.wait():
            raise RuntimeError(f"exit code {exit_code}")

    def close(self) -> None:
        """End the shell and everything it has started, if it still runs."""
        if self._reader.is_alive():
            if sys.platform == "win32":
                subprocess.run(["taskkill", "/T", "/F", "/PID", str(self._process.pid)], check=False)
            else:
                os.killpg(self._process.pid, signal.SIGKILL)
            self._reader.join(10)
        with self._process:  # closes the pipes
            pass


def follow(blocks: List[Block], shell: List[str], stop_after_failure: str, env: Dict[str, str],
           timeout: float) -> None:
    """Run the blocks. Raises a RuntimeError with the step that did not work."""
    window: Optional[Window] = None
    try:
        for block in blocks:
            step = "; ".join(block.commands)
            try:
                if block.language == "powershell":
                    print(f"PS> {step}", flush=True)
                    if window:
                        raise RuntimeError("nothing has stopped the program before")
                    window = Window(block.commands, shell, stop_after_failure, env)
                else:
                    print(f"pxh> {step}", flush=True)
                    if not window:
                        raise RuntimeError("no program is running")
                    for command in block.commands:
                        window.type(command)

                if block.until:
                    window.wait_for(block.until, timeout)
                else:
                    window.wait_for_end(timeout)
                    window.close()
                    window = None
            except RuntimeError as error:
                raise RuntimeError(f"{step}: {error}") from None
        if window:
            raise RuntimeError("no step stops the program")
    finally:
        if window:
            window.close()


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("guide", type=pathlib.Path)
    parser.add_argument("--timeout", type=float, default=1500, help="seconds for one step")
    parser.add_argument("--sh", action="store_true", help="use sh and the present environment, to test this script")
    args = parser.parse_args()

    # The tools print characters that the code page of Windows does not have
    if sys.platform == "win32" and isinstance(sys.stdout, io.TextIOWrapper):
        sys.stdout.reconfigure(encoding="utf-8", errors="replace")

    try:
        blocks = blocks_of(args.guide.read_text(encoding="utf-8"))
        if args.sh:
            follow(blocks, ["sh", "-c"], "[ $? = 0 ] || exit 1", dict(os.environ), args.timeout)
        else:
            follow(blocks, POWERSHELL, STOP_AFTER_FAILURE, new_computer(), args.timeout)
    except (RuntimeError, ValueError) as error:
        sys.exit(f"error: {args.guide}: {error}")


if __name__ == "__main__":
    main()
