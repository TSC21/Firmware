#!/usr/bin/env python3
"""Fork only. What goes wrong when the shell of one MSYS installation (Git) runs the programs of another one (Pixi)?"""
import os
import pathlib
import subprocess

CONDA = pathlib.Path(os.environ["CONDA_PREFIX"])
PIXI, GIT = CONDA / "Library/usr/bin", pathlib.Path(r"C:\Program Files\Git\usr\bin")
pathlib.Path(r"C:\mix\airframes").mkdir(parents=True, exist_ok=True)
for name in ("10040_x", "10041_y"):
    pathlib.Path(r"C:\mix\airframes", name).touch()
SCRIPT = r"""
echo "ls is $(command -v ls), sed is $(command -v sed)"
echo '--- ls of the directory'; ls /c/mix/airframes; echo "status $?"
echo '--- ls through a pipe'; ls /c/mix/airframes | cat; echo "status $?"
echo '--- ls in $( )'; a=$(ls /c/mix/airframes); echo "status $? [$a]"
echo '--- the expression of rcS'; echo 10040_x | sed -n 's/^\([0-9][0-9]*\)_x$/\1/p'; echo "status $?"
echo '--- a plain expression'; echo 10040_x | sed -n 's/^1/2/p'; echo "status $?"
D=$(dirname "$(command -v ls)")
echo '--- arguments that printf.exe gets'; "$D/printf" '[%s]\n' 's/^\([0-9][0-9]*\)_x$/\1/p' '\(' '\1' '[0-9]*' '*' 'a b' '"' "it's" '/world/default' '$x' 'a\\b'
echo '--- together'; ls /c/mix/airframes | sed -n 's/^\([0-9][0-9]*\)_'x'$/\1/p'; echo "status $?"
"""
script = pathlib.Path(r"C:\mix\script.sh")
script.write_text(SCRIPT, newline="\n")
system = r"C:\Windows\System32;C:\Windows"
for shell in (GIT / "sh.exe", GIT / "dash.exe", PIXI / "sh.exe"):
    for tools in (PIXI, GIT):
        for off in (False, True):
            environment = dict(os.environ, PATH=f"{tools};{system}")
            environment.pop("MSYS2_ARG_CONV_EXCL", None)
            if off:
                environment.update(MSYS_NO_PATHCONV="1", MSYS2_ARG_CONV_EXCL="*")
            print(f"\n######## {shell} with the tools of {'Pixi' if tools == PIXI else 'Git'}, conversion {'off' if off else 'on'}", flush=True)
            out = subprocess.run([str(shell), "C:/mix/script.sh"], env=environment, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=120)
            print(out.stdout.decode(errors="replace").strip(), flush=True)
