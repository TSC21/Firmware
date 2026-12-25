"""How long can one command of PX4's build be on Windows?

CMake's Ninja generator writes a custom command to a .bat file once its commands are longer than about
4000 characters, so the limit that counts is that of one line in a batch file. This runs a python that
prints the length of what it received, from batch files with lines of growing length.
"""
import pathlib
import subprocess
import sys
import tempfile

print("python", sys.version.split()[0], "| works at 27.3k is known from CI run 47678015495 (uORB compressed fields)")
with tempfile.TemporaryDirectory() as folder:
    script = pathlib.Path(folder, "count.py")
    script.write_text("import sys\nprint(sum(len(a) + 1 for a in sys.argv[1:]))\n")
    for length in (4000, 8000, 8300, 16000, 24000, 28000, 31000, 32000, 32500, 33000, 40000, 55000):
        prefix = f'"{sys.executable}" "{script}" '
        argument = "D:/a/PX4-Autopilot/msg/Message.msg "
        line = (prefix + argument * (length // len(argument)))[:length]
        for how in ("batch file", "cmd /C", "CreateProcess"):
            if how == "batch file":
                batch = pathlib.Path(folder, "line.bat")
                batch.write_text("@echo off\n" + line + " || (set FAIL_LINE=2& goto :ABORT)\ngoto :EOF\n\n:ABORT\nexit /b 1\n")
                command = str(batch)
            elif how == "cmd /C":
                command = f'cmd.exe /C "cd /D {folder} && {line}"'
            else:
                command = line
            try:
                run = subprocess.run(command, capture_output=True, text=True, timeout=60)
                result = f"exit {run.returncode}, received {run.stdout.strip() or '-'} {run.stderr.strip()[:70]}"
            except OSError as error:
                result = f"OSError {error}"
            print(f"{length:6d} {how:14s} {result}")
