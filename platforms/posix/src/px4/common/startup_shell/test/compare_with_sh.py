#!/usr/bin/env python3
"""Compare the shell inside PX4 with /bin/sh of Debian and Ubuntu (dash).

usage: compare_with_sh.py [--sh dash] <shell_runner> constructs <file>...
       compare_with_sh.py [--sh dash] <shell_runner> startup <PX4 source folder>

constructs  runs small scripts, one for each rule of the standard and each error. The files say how they are written.
startup     runs the startup scripts of all airframes, of the boards and of the SITL tests with many settings, and with PX4
            commands that only write down how they were called. New scripts, airframes and commands are found in the sources.

Both shells start in an empty folder with the same environment. What they print, their exit status, the files that they leave
behind and the PX4 commands that they call have to be the same. If one prints an error, the other one has to do it too.
"""

import argparse
import concurrent.futures
import os
import pathlib
import re
import signal
import subprocess
import sys
import tempfile

# A Gazebo that has started at once and answers what px4-rc.gzsim asks
FAKE_GAZEBO = """#!/bin/sh
PATH=/usr/bin:/bin
case "$1 $2" in
"sim --versions") echo "8.9.0" ;;
"topic -l") [ -e gz_started ] && echo "/world/default/clock" ;;
"service -i") echo "Service providers [address, request_message_type, response_message_type]:" ;;
"service -s") printf '%s\\n' "$*" | tr '\\n' ' ' >> gz_calls ; echo >> gz_calls ;;
sim*) echo "$*" >> gz_calls ; touch gz_started ;;
esac
"""


def run(command, folder, environment):
    """Run a shell in a folder and return everything that must not depend on which shell it is."""
    process = subprocess.Popen(command, cwd=folder, env=environment, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                               stderr=subprocess.PIPE, start_new_session=True)

    try:
        output, error = process.communicate(timeout=60)
        status = process.returncode
    except subprocess.TimeoutExpired:
        os.killpg(process.pid, signal.SIGKILL)  # and everything that the script has started
        output, error = process.communicate()
        status = f"{command[0]} did not end"

    files = {}

    for path in pathlib.Path(folder).rglob("*"):
        if path.is_file() and os.access(path, os.R_OK):
            files[str(path.relative_to(folder))] = path.read_text(errors="replace").replace(folder, "<folder>")

    return status, output.decode(errors="replace").replace(folder, "<folder>"), files, error.decode(errors="replace")


def describe(names, results):
    """Say in which way two results differ."""
    lines = []

    for name, (status, output, files, error) in zip(names, results):
        changed = {key: value for key, value in files.items() if any(other[2].get(key) != value for other in results)}
        lines += [f"  {name:5} status {status}, output {output[-600:]!r}, error {error[-600:]!r}"]
        lines += [f"        file {key}: {value[-600:]!r}" for key, value in changed.items()]

    return "\n".join(lines)


class Constructs:
    """Small scripts. A line "#### title" comes before each. "refused:" starts the title of those that PX4's shell cannot run."""

    def __init__(self, options, _):
        self.options = options
        self.cases = []

        for name in options.source:
            parts = re.split(r"^#### (.*)\n", pathlib.Path(name).read_text(), flags=re.MULTILINE)
            self.cases += zip(parts[1::2], parts[2::2])

    def compare(self, script):
        """Run a script with both shells and return the difference."""
        results = []

        # No program for PX4's shell: the standard ones have to be inside
        for shell, path in ((self.options.sh, "/usr/bin:/bin"), (self.options.runner, "/nowhere")):
            with tempfile.TemporaryDirectory(prefix="shell-") as folder:
                pathlib.Path(folder, "script").write_text(script[1])
                environment = {"PATH": path, "HOME": "/home/px4", "LANG": "C"}
                results.append(run([shell, "script", "first", "second one"], folder, environment))

        expected, found = results

        if script[0].startswith("refused:"):
            is_same = found[0] == 2 and "not supported, set PX4_SH" in found[3]
        else:
            is_same = expected[:3] == found[:3] and bool(expected[3]) == bool(found[3])

        return "" if is_same else describe((self.options.sh, "px4"), results)


class Startup:
    """PX4's startup scripts with the settings that they know."""

    def __init__(self, options, folder):
        self.options = options
        self.folder = pathlib.Path(folder)
        source = pathlib.Path(options.source[0])
        commands = set()

        for name in source.glob("src/**/CMakeLists.txt"):
            commands.update(re.findall(r"^\s*MAIN\s+(\w+)", name.read_text(), flags=re.MULTILINE))

        # The programs of the commands, and the script that defines their short names
        programs = self.folder / "bin"
        programs.mkdir()
        (self.folder / "commands").write_text("\n".join(sorted(commands)))
        aliases = "\n".join(f"alias {name}='px4-{name} --instance $px4_instance'" for name in sorted(commands))
        template = (source / "platforms/posix/src/px4/common/px4-alias.sh_in").read_text()
        (programs / "px4-alias.sh").write_text(template.replace("${alias_string}", aliases))

        for name in commands:
            (programs / f"px4-{name}").symlink_to(options.runner)

        (self.folder / "gazebo").mkdir()
        (self.folder / "gazebo/gz").write_text(FAKE_GAZEBO)
        (self.folder / "gazebo/gz").chmod(0o755)
        self.background = set()

        for name in ("init.d", "init.d-posix"):
            self.copy_scripts(source / "ROMFS/px4fmu_common" / name, self.folder / "etc" / name)

        self.copy_scripts(source / "posix-configs", self.folder / "etc/posix-configs")
        self.cases = self.find_cases()

    def copy_scripts(self, source, target):
        """Copy scripts without their long pauses, and remember the commands that they start in the background."""
        for path in source.rglob("*"):
            if path.is_file():
                text = path.read_text(errors="replace")
                self.background.update(re.findall(r"^\s*(\w[\w ]*\w)\s*&\s*$", text, flags=re.MULTILINE))
                text = re.sub(r"^(\s*sleep) [0-9.]+", r"\1 0.01", text, flags=re.MULTILINE)
                text = text.replace("@cmd_name@", "hrt_test").replace("@test_name@", "tests float")
                name = target / path.relative_to(source)
                name.parent.mkdir(parents=True, exist_ok=True)
                name.write_text(text)

    def find_cases(self):
        """Return (title, (script, instance, environment, files that exist))."""
        cases = []

        def add(title, instance=0, files=(), script="init.d-posix/rcS", **environment):
            cases.append((title, (script, instance, environment, files)))

        for path in sorted((self.folder / "etc/init.d-posix/airframes").glob("[0-9]*_*")):
            if path.suffix != ".post":
                number, model = path.name.split("_", 1)
                add(f"airframe {number}", PX4_SYS_AUTOSTART=number)
                add(f"model {model}", PX4_SIM_MODEL=model)

        for path in sorted((self.folder / "etc/posix-configs").rglob("*")):
            if path.is_file():
                add(f"script {path.name}", script=str(path.relative_to(self.folder / "etc")))

        settings = {
            "speed": {"PX4_SIM_SPEED_FACTOR": ("0.5", "1", "5.0", "20", "1.25", "0.001", "123456", "fast", "")},
            "parameter": {"PX4_PARAM_MPC_XY_VEL_MAX": ("7.5", "", "a=b", "=", "two words", " x ", "*", "a\\nb", "$HOME")},
            "namespace": {"PX4_UXRCE_DDS_NS": ("drone", "")},
            "port": {"PX4_UXRCE_DDS_PORT": ("8890",)},
            "domain": {"ROS_DOMAIN_ID": ("7",)},
            "middleware": {"PX4_ROS2_MIDDLEWARE": ("uxrce_dds", "zenoh", "none", "bogus", "")},
            "locator": {"PX4_ZENOH_LOCATOR": ("tcp/10.0.0.1:7447",)},
            "interface": {"PX4_NET_INTERFACE": ("eth0",)},
            "home": {"PX4_HOME_LAT": ("47.39",), "PX4_HOME_LON": ("8.54",), "PX4_HOME_ALT": ("488",), "PX4_HOME_YAW": ("1.5",)},
            "terrain": {"PX4_SIH_TERRAIN": ("/data/dem.tif", "/my data/dem.tif")},
            "satellites": {"PX4_SIM_GPS_USED": ("0",)},
            "simulator": {"PX4_SIMULATOR": ("sihsim", "gz", "rotorpy", "xplane", "other")},
        }

        for title, variables in settings.items():
            for i in range(max(map(len, variables.values()))):
                environment = {name: values[min(i, len(values) - 1)] for name, values in variables.items()}

                for instance in (0, 12):
                    add(f"{title} {environment}, instance {instance}", instance, PX4_SIM_MODEL="sihsim_quadx", **environment)

        for model in ("", "none", "shell", "does_not_exist", ".*", "sihsim_quad*"):
            add(f"model {model!r}", PX4_SIM_MODEL=model)

        add("no model")
        add("unknown airframe", PX4_SYS_AUTOSTART="99999")
        add("no instance", instance="", PX4_SIM_MODEL="sihsim_quadx")
        add("parameters exist", files=("fs/parameters.bson",), PX4_SIM_MODEL="sihsim_quadx")
        add("only the backup exists", files=("fs/parameters_backup.bson",), PX4_SIM_MODEL="sihsim_quadx")
        add("a file in the folder", files=("*", "CAL_X"), PX4_SIM_MODEL="sihsim_quadx")
        add("import fails", files=("fs/parameters.bson", "fs/parameters_backup.bson"), PX4_SIM_MODEL="sihsim_quadx",
            FAKE_PX4_FAILURES="param import")

        for command in ("simulator_sih start", "param import", "replay tryapplyparams", "pwm_out_sim start -m sim"):
            add(f"{command} fails", PX4_SIM_MODEL="sihsim_quadx", FAKE_PX4_FAILURES=command)

        add("host name of the simulator", PX4_SIM_MODEL="gazebo-classic_iris", PX4_SIM_HOSTNAME="simhost")
        add("address of the simulator", PX4_SIM_MODEL="gazebo-classic_iris", PX4_SIM_HOST_ADDR="10.0.0.2")
        add("replay", files=("log.ulg", "replay_params.txt"), replay_mode="ekf2", replay="log.ulg")
        add("replay without a log", replay_mode="ekf2", replay="log.ulg")

        gazebo = {"GAZEBO": "yes", "PX4_SIM_MODEL": "gz_x500", "PX4_GZ_WORLDS": "/w", "PX4_GZ_MODELS": "/m"}

        for title, environment in {
            "gui": {}, "headless": {"HEADLESS": "1"}, "standalone": {"PX4_GZ_STANDALONE": "1"},
            "pose": {"PX4_GZ_MODEL_POSE": "1,2,,0,0,1.5"}, "speed": {"PX4_SIM_SPEED_FACTOR": "2"},
            "speed with a world": {"PX4_SIM_SPEED_FACTOR": "2", "PX4_GZ_WORLDS": "."}, "offset": {"PX4_GZ_FOLLOW_OFFSET_X": "-3"},
            "no follow": {"PX4_GZ_NO_FOLLOW": "1"}, "existing model": {"PX4_GZ_MODEL_NAME": "x500_0"},
            "home": {"PX4_HOME_LAT": "47", "PX4_HOME_LON": "8", "PX4_HOME_ALT": "0"}, "half a home": {"PX4_HOME_LAT": "47"},
            "render engine": {"PX4_GZ_SIM_RENDER_ENGINE": "ogre"}, "no Gazebo": {"GAZEBO": ""},
        }.items():
            add(f"Gazebo: {title}", files=("default.sdf",), **{**gazebo, "HEADLESS": "", **environment})

        return cases

    def compare(self, case):
        """Run a startup script with both shells and return the difference."""
        script, instance, settings, files = case[1]
        results = []

        for shell, path in ((self.options.sh, ":/usr/bin:/bin"), (self.options.runner, "")):
            with tempfile.TemporaryDirectory(prefix="startup-") as folder:
                environment = {"HOME": folder, "LANG": "C", **settings, "FAKE_PX4_COMMANDS": str(self.folder / "commands"),
                               "FAKE_PX4_LOG": folder + "/calls", "FAKE_PX4_PARAMETERS": folder + "/parameters",
                               "PATH": str(self.folder / "bin") + path}

                if environment.pop("GAZEBO", ""):
                    environment["PATH"] = f"{self.folder / 'gazebo'}:{environment['PATH']}"

                os.symlink(self.folder / "etc", folder + "/etc")

                for name in ("fs/unused", *files):
                    pathlib.Path(folder, name).parent.mkdir(exist_ok=True)
                    pathlib.Path(folder, name).write_text("<gravity>0 0 -9.8</gravity>\n<max_step_size>0.004</max_step_size>\n")

                results.append(run([shell, "etc/" + script, str(instance)], folder, environment))

        for result in results:
            # A command in the background can run at any time
            calls = result[2].get("calls", "").splitlines()
            result[2]["calls"] = "\n".join(sorted(calls, key=lambda call: call in self.background))
            result[2]["gz_calls"] = "\n".join(sorted(result[2].get("gz_calls", "").splitlines()))

        # A script that succeeds without a PX4 command would be a mistake in this test
        is_same = results[0][:3] == results[1][:3] and bool(results[0][3]) == bool(results[1][3])
        return "" if is_same and (calls or results[0][0]) else describe((self.options.sh, "px4"), results)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--sh", default="dash")
    parser.add_argument("runner", type=os.path.abspath)
    parser.add_argument("what", choices=("constructs", "startup"))
    parser.add_argument("source", nargs="+")
    options = parser.parse_args()

    with tempfile.TemporaryDirectory(prefix="shell-") as folder:
        test = {"constructs": Constructs, "startup": Startup}[options.what](options, folder)

        with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as executor:
            differences = list(executor.map(test.compare, test.cases))

    failed = 0

    for case, difference in zip(test.cases, differences):
        if difference:
            failed += 1
            print(f"DIFFERENT {case[0]}\n{difference}")

    print(f"{len(test.cases)} scripts, {failed} different from {options.sh}")
    sys.exit(failed > 0 or not test.cases)


if __name__ == "__main__":
    main()
