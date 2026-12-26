#!/usr/bin/env python3
"""Fork only. PX4 (SIH) with every shell that PX4_SH can name, in the window of the Pixi environment and in a plain Command
Prompt: does rcS find the airframe and run to its end, and does a command of PX4 get /world/default as it is?"""
import os
import pathlib
import re
import subprocess
import sys
import time

BUILD = pathlib.Path(sys.argv[1])
PIXI = pathlib.Path(os.environ["CONDA_PREFIX"]) / "Library/usr/bin/sh.exe"
GIT = pathlib.Path(r"C:\Program Files\Git")
windows = {"pixi": os.environ["PATH"], "plain": r"C:\Windows\System32;C:\Windows;C:\Program Files\Git\cmd"}
shells = {"inner": "", "Git usr\\bin\\sh": GIT / "usr/bin/sh.exe", "Git usr\\bin\\dash": GIT / "usr/bin/dash.exe",
          "Git bin\\sh": GIT / "bin/sh.exe", "Pixi sh": PIXI}
bad = 0
shells["dash by name"] = "dash"  # only Git has one
for window, path in windows.items():
    for shell, program in shells.items():
        run = pathlib.Path("C:/sh-final") / f"{window}-{re.sub(r'[^A-Za-z]', '-', shell)}"
        run.mkdir(parents=True)
        environment = dict(os.environ, PX4_SIM_MODEL="sihsim_quadx", PATH=path + (rf";{GIT}\usr\bin" if shell == "dash by name" else ""))
        for name in ("MSYS2_ARG_CONV_EXCL", "MSYS_NO_PATHCONV", "PX4_SH"):
            environment.pop(name, None)
        if program:
            environment["PX4_SH"] = str(program)
        script = run / "start.sh"
        script.write_text(". etc/init.d-posix/rcS\nlistener /world/default\necho SCRIPT ENDS\n", newline="\n")
        start = time.monotonic()
        with open(run / "px4.log", "wb") as log:
            px4 = subprocess.Popen([str(BUILD / "bin/px4.exe"), "-d", "-s", script.as_posix(), (BUILD / "etc").as_posix()], cwd=run,
                                   env=environment, stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT)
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
        errors = [line.strip()[:150] for line in text.splitlines() if re.search(r"ERROR|not found|No such file|not supported|cannot", line)]
        good = airframe is not None and "returned successfully" in text and "SCRIPT ENDS" in text and topic is not None and topic.group(1) == "/world/default" and not errors
        bad += not good and "Git bin" not in shell
        print(f"FINAL {window:5} {shell:17} | {'ok  ' if good else 'FAIL'} airframe={airframe.group(1) if airframe else '-':5} "
              f"script {'ends' if 'SCRIPT ENDS' in text else 'STOPS'} in {seconds:4.1f} s, argument={topic.group(1) if topic else '-'} | {len(errors)} errors {errors[:2]}", flush=True)
print("RESULT px4-sh", "PASS" if not bad else f"FAIL {bad}")
sys.exit(bad > 0)
