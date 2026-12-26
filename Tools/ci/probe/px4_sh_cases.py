#!/usr/bin/env python3
"""Fork only. Which shell in PX4_SH runs PX4's startup script (SIH) on Windows, and does a command of PX4 get an argument such
as /world/default as it is? Every shell with and without the variables that switch off MSYS's conversion of arguments, with and
without its folder first in PATH, in the window of the Pixi environment and in a plain Command Prompt."""
import itertools
import os
import pathlib
import re
import subprocess
import sys
import time

BUILD = pathlib.Path(sys.argv[1])
CONDA = pathlib.Path(os.environ["CONDA_PREFIX"])
GIT = pathlib.Path(r"C:\Program Files\Git\usr\bin")
MSYS = CONDA / "Library" / "usr" / "bin"
# A PC has only Git\cmd in PATH, the runner has more. Library\bin has the DLLs of this px4.exe, and none of the tools
windows = {"pixi": os.environ["PATH"],
           "plain": ";".join([str(CONDA / "Library" / "bin"), r"C:\Windows\System32", r"C:\Windows", r"C:\Program Files\Git\cmd"])}
shells = {"inner": None, "git-sh": GIT / "sh.exe", "git-dash": GIT / "dash.exe", "pixi-sh": MSYS / "sh.exe"}

print("== Two MSYS installations")
for command in (rf'"{MSYS}\ls.exe" -d /c/px4', rf'"{GIT}\ls.exe" -d /c/px4', rf'"{MSYS}\mount.exe"', rf'"{GIT}\mount.exe"', rf'type "{CONDA}\Library\etc\fstab"',
                rf'"{GIT}\sh.exe" -c "command -v ls; ls -d /c/px4; echo status $?"',
                rf'set MSYS_NO_PATHCONV=1& set MSYS2_ARG_CONV_EXCL=*& "{GIT}\sh.exe" -c "command -v ls; ls -d /c/px4; echo status $?"'):
    out = subprocess.run(command, shell=True, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    print(">", command, "\n" + out.stdout.decode(errors="replace").strip(), flush=True)

number = 0
for window, (shell, program), variables, first in itertools.product(windows, shells.items(), (False, True), (False, True)):
    if program is None and (variables or first):
        continue
    number += 1
    run = pathlib.Path(rf"C:\sh-cases\{number}")
    run.mkdir(parents=True)
    environment = dict(os.environ, PX4_SIM_MODEL="sihsim_quadx", PATH=(f"{program.parent};" if first else "") + windows[window])
    environment.pop("MSYS2_ARG_CONV_EXCL", None)  # vs2022_win-64 sets it for the options of cl.exe
    if program is not None:
        environment["PX4_SH"] = str(program)
    if variables:
        environment.update(MSYS_NO_PATHCONV="1", MSYS2_ARG_CONV_EXCL="*")
    script = run / "start.sh"
    script.write_text(". etc/init.d-posix/rcS\nlistener /world/default\n", newline="\n")
    log = open(run / "px4.log", "wb")
    start = time.monotonic()
    px4 = subprocess.Popen([str(BUILD / "bin/px4.exe"), "-d", "-s", script.as_posix(), (BUILD / "etc").as_posix()], cwd=run, env=environment,
                           stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT)
    text = ""
    while time.monotonic() - start < 90 and px4.poll() is None and "Startup script returned" not in text:
        time.sleep(0.1)
        text = (run / "px4.log").read_text(errors="replace")
    seconds = time.monotonic() - start
    time.sleep(1)
    if px4.poll() is None:
        subprocess.run([str(BUILD / "bin/px4-shutdown.exe")], cwd=run, env=environment, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, timeout=60)
        try:
            px4.wait(20)
        except subprocess.TimeoutExpired:
            px4.kill()
    text = (run / "px4.log").read_text(errors="replace")
    airframe = re.search(r"SYS_AUTOSTART=(\d+)", text)
    topic = re.search(r"Topic (.*) did not match", text)
    errors = [line.strip()[:170] for line in text.splitlines() if re.search(r"ERROR|not found|No such file|not supported|cannot", line)]
    print(f"CASE {window:5} {shell:8} variables={'yes' if variables else 'no ':3} folder-first={'yes' if first else 'no ':3} | "
          f"airframe={airframe.group(1) if airframe else 'NOT FOUND':9} rcS={'ok  ' if 'returned successfully' in text else 'FAIL'} {seconds:5.1f} s "
          f"argument={topic.group(1) if topic else '(not reached)'} | {len(errors)} errors {errors[:2]}", flush=True)
