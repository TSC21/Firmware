#!/usr/bin/env python3
"""How px4 starts, runs, talks to its clients and ends. The same tests for every system.

usage: runtime_tests.py --px4 BUILD/bin/px4[.exe] --etc BUILD/etc [--wrapper wine] [--only a,b] [--skip c]

Each test starts its own px4 (SIH quadrotor) in a new folder and prints PASS or FAIL. "--only boots" starts px4 BOOTS=20
times in a row. What the tests expect is what px4 of main does on Linux.
"""
import argparse, contextlib, os, pathlib, re, shutil, signal, socket, subprocess, sys, tempfile, threading, time

WINDOWS = os.name == "nt"
p = argparse.ArgumentParser()
p.add_argument("--px4", required=True); p.add_argument("--etc", required=True); p.add_argument("--wrapper", default="")
p.add_argument("--only", default=""); p.add_argument("--skip", default=""); p.add_argument("--tmp", default=None)
A = p.parse_args()
PX4 = pathlib.Path(A.px4).resolve(); ETC = pathlib.Path(A.etc).resolve(); W = A.wrapper.split(); EXE = PX4.suffix
ENV = {k: v for k, v in os.environ.items() if not k.startswith("PX4_")}
BOOTED = "Startup script returned successfully"
failed, notes, alive = [], [], []


def check(name, ok, detail=""):
    print(f"  {'PASS' if ok else 'FAIL'} {name}  {detail}", flush=True)
    if not ok:
        failed.append(name)
    return ok


def kill(process):
    if process.poll() is None:
        if WINDOWS:
            subprocess.run(["taskkill", "/F", "/T", "/PID", str(process.pid)], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        else:
            with contextlib.suppress(ProcessLookupError):
                os.killpg(process.pid, signal.SIGKILL)
    process.wait(20)


def kill_px4(px):
    kill(px.process)
    server = os.environ.get("WINESERVER") or shutil.which("wineserver")
    if A.wrapper and server:  # it keeps the ports of a program that is killed in the middle of a send, until it ends itself
        subprocess.run([server, "-k"], stderr=subprocess.DEVNULL); subprocess.run([server, "-w"], stderr=subprocess.DEVNULL)


class Px4:
    def __init__(self, folder=None, args=(), env=None, program=PX4, etc=ETC, daemon=True, stdin=subprocess.DEVNULL):
        self.program = pathlib.Path(program)
        self.folder = pathlib.Path(folder or tempfile.mkdtemp(prefix="px4-", dir=A.tmp)); self.folder.mkdir(parents=True, exist_ok=True)
        self.out = self.folder / f"out-{time.monotonic_ns()}.log"; self.log = open(self.out, "wb")
        self.t0 = time.monotonic()
        command = W + [str(self.program), *(["-d"] if daemon else []), *args, str(etc)]
        self.process = subprocess.Popen(command, cwd=self.folder, env={**ENV, "PX4_SIM_MODEL": "sihsim_quadx", **(env or {})}, stdin=stdin,
                                        stdout=self.log, stderr=subprocess.STDOUT, start_new_session=not WINDOWS)
        alive.append(self)

    def text(self):
        return self.out.read_bytes().decode(errors="replace")

    def wait_for(self, text, seconds=60):
        end = time.monotonic() + seconds
        while time.monotonic() < end:
            if text in self.text():
                return time.monotonic() - self.t0
            if self.process.poll() is not None:
                return time.monotonic() - self.t0 if text in self.text() else None
            time.sleep(0.05)
        return None

    def booted(self):
        return self.wait_for(BOOTED)

    def client(self, name, *args, timeout=30):
        command = W + [str(self.program.with_name(f"px4-{name}{EXE}")), *args]
        try:
            r = subprocess.run(command, cwd=self.folder, env=ENV, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=timeout)
            return r.returncode, r.stdout.decode(errors="replace").strip()
        except subprocess.TimeoutExpired:
            return "timeout", ""

    def start_client(self, name, *args):
        command = W + [str(self.program.with_name(f"px4-{name}{EXE}")), *args]
        return subprocess.Popen(command, cwd=self.folder, env=ENV, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, start_new_session=not WINDOWS)

    def shutdown(self, *args):
        self.client("shutdown", *args)
        try:
            return self.process.wait(20)
        except subprocess.TimeoutExpired:
            return "still running"

    def stop(self):
        kill(self.process); self.log.close()


def t_boot():
    """a new folder: the script ends, the files are where they belong, the clients answer, px4 ends with 0"""
    px = Px4(); t = px.booted()
    if not check("boot.script", t is not None, f"after {t if t is None else round(t, 2)} s"):
        return print(px.text()[-1500:])
    check("boot.files", all((px.folder / "fs" / n).exists() for n in ("dataman", "log", "eeprom")), sorted(x.name for x in (px.folder / "fs").iterdir()))
    r = px.client("param", "show", "-q", "SYS_AUTOSTART"); check("boot.client", r == (0, "10040"), r)
    r = px.client("commander", "status"); check("boot.commander", r[0] == 0 and "arm" in r[1].lower(), r[0])
    r = px.client("ver", "all"); check("boot.ver", r[0] == 0 and "OS:" in r[1], re.findall(r"OS.*", r[1]))
    t = time.monotonic(); status = px.shutdown(); check("boot.shutdown", status == 0, f"exit {status} after {time.monotonic() - t:.2f} s")


def t_exit_codes():
    """the exit status of px4 and of its clients"""
    px = Px4(args=("-h",)); px.process.wait(20); check("exit.help", px.process.returncode == 0 and "Usage for Server" in px.text(), px.process.returncode)
    px = Px4(args=("-x",)); px.process.wait(20); check("exit.unknown_option", px.process.returncode == 255, px.process.returncode)
    r = px.client("param", "show"); check("exit.client_without_server", r[0] == 255 and "PX4 server not running" in r[1], r)
    px = Px4(args=("-s", "no/such/file")); px.process.wait(20); check("exit.no_script", px.process.returncode == 255 and "does not exist" in px.text(), px.process.returncode)
    px = Px4(); px.booted()
    r = px.client("param", "show", "-q", "NO_SUCH"); check("exit.failing_command", r[0] == 1, r)
    other = Px4(folder=px.folder); other.process.wait(20)
    check("exit.second_server", other.process.returncode == 255 and "already running for instance 0" in other.text(), other.process.returncode)
    r = px.client("param", "show", "-q", "SYS_AUTOSTART"); check("exit.first_server_lives", r == (0, "10040"), r); px.shutdown()
    broken = pathlib.Path(tempfile.mkdtemp(prefix="px4-etc-", dir=A.tmp)); (broken / "init.d-posix").mkdir(); (broken / "init.d-posix/rcS").write_bytes(b"#!/bin/sh\necho broken\nexit 3\n")
    px = Px4(etc=broken); px.process.wait(30); check("exit.failing_script", px.process.returncode == 255 and "broken" in px.text(), (px.process.returncode, px.text().strip().splitlines()[-1:]))


def t_clients():
    """several at once, one that is killed, a large output"""
    px = Px4(); px.booted(); ask = ("param", "show", "-q", "SYS_AUTOSTART")
    top = px.start_client("uorb", "top"); time.sleep(2)
    t = time.monotonic(); r = px.client(*ask); check("clients.next_to_a_running_one", r == (0, "10040"), f"{r} after {time.monotonic() - t:.2f} s")
    kill(top); time.sleep(0.5); r = px.client(*ask); check("clients.after_a_killed_one", r == (0, "10040"), r)
    results = []; threads = [threading.Thread(target=lambda: results.append(px.client(*ask))) for _ in range(12)]
    [x.start() for x in threads]; [x.join() for x in threads]; check("clients.twelve_at_once", results == [(0, "10040")] * 12, set(results))
    r = px.client("param", "show", "-a"); n = len(r[1].splitlines()); check("clients.all_parameters", r[0] == 0 and n > 1500, f"{n} lines, {len(r[1])} bytes")
    r = px.client("listener", "vehicle_status", "-n", "3"); check("clients.listener", r[0] == 0 and r[1].count("nav_state:") >= 3, r[1].count("nav_state:"))
    t = time.monotonic(); [px.client(*ask) for _ in range(20)]; notes.append(f"a client takes {(time.monotonic() - t) / 20 * 1000:.0f} ms")
    check("clients.px4_lives", px.shutdown() == 0)


def t_restart():
    """parameters survive, also when px4 is killed"""
    ask = ("param", "show", "-q", "MPC_XY_CRUISE")
    px = Px4(); px.booted(); r = px.client("param", "set", "MPC_XY_CRUISE", "4.5"); check("restart.set", r[0] == 0, r); time.sleep(3.5)
    check("restart.shutdown", px.shutdown() == 0)
    again = Px4(folder=px.folder); check("restart.boots_again", again.booted() is not None)
    r = again.client(*ask); check("restart.parameter", r == (0, "4.5000"), r)
    again.client("param", "set", "MPC_XY_CRUISE", "6.5"); time.sleep(3.5); kill_px4(again)
    third = Px4(folder=px.folder); check("restart.boots_after_a_kill", third.booted() is not None, third.text()[-200:] if third.process.poll() is not None else "")
    r = third.client(*ask); check("restart.parameter_after_a_kill", r == (0, "6.5000"), r); check("restart.end", third.shutdown() == 0)


def t_environment():
    """what the startup script takes from the environment"""
    px = Px4(env={"PX4_PARAM_MPC_XY_CRUISE": "3.5", "PX4_SIM_SPEED_FACTOR": "2.5", "PX4_UXRCE_DDS_NS": "", "PX4_HOME_LAT": "47.1"}); check("environment.boot", px.booted() is not None)
    r = px.client("param", "show", "-q", "MPC_XY_CRUISE"); check("environment.PX4_PARAM", r == (0, "3.5000"), r)
    r = px.client("param", "show", "-q", "COM_DL_LOSS_T"); check("environment.speed_factor_with_a_fraction", r == (0, "25"), r)
    r = px.client("param", "show", "-q", "SIH_LOC_LAT0"); check("environment.PX4_HOME_LAT", r[0] == 0 and r[1].startswith("47.1"), r); px.shutdown()


def t_names():
    """folders with blanks, accents and other scripts. The working folder has no blank: main's startup scripts stop there, see rev-build-028"""
    root = pathlib.Path(tempfile.mkdtemp(prefix="px4-", dir=A.tmp)) / "Ünïcode größe 日本 a b"; (root / "bin").mkdir(parents=True)
    names = ["px4-param", "px4-shutdown"] + ["px4-" + m for m in re.findall(r"px4-(\w+) ", (PX4.parent / "px4-alias.sh").read_text())]
    shutil.copy(PX4, root / "bin" / PX4.name)
    for name in sorted(set(names)):
        os.link(root / "bin" / PX4.name, root / "bin" / (name + EXE)) if EXE else os.symlink("px4", root / "bin" / name)
    shutil.copy(PX4.parent / "px4-alias.sh", root / "bin"); shutil.copytree(ETC, root / "my etc")
    work = root.parent / "wörk日本"; px = Px4(folder=work, program=root / "bin" / PX4.name, etc=root / "my etc"); t = px.booted()
    if check("names.boot", t is not None, "" if t else px.text()[-600:]):
        r = px.client("param", "show", "-q", "SYS_AUTOSTART"); check("names.client", r == (0, "10040"), r)
        check("names.files", (work / "fs" / "dataman").exists(), sorted(x.name for x in work.iterdir()))
        check("names.shutdown", px.shutdown() == 0)
    if WINDOWS:  # a relative path as somebody types it
        r = subprocess.run('"bin\\PX4-Param.exe" show', cwd=root, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=ENV, shell=True)
        check("names.backslashes_and_capitals", r.returncode == 255 and b"server not running" in r.stdout, r.stdout[-80:])


def heartbeats(seconds, port=14550):
    from pymavlink import mavutil
    link = mavutil.mavlink_connection(f"udpin:0.0.0.0:{port}", source_system=255); seen = {}; end = time.monotonic() + seconds
    while time.monotonic() < end:
        m = link.recv_match(type="HEARTBEAT", blocking=True, timeout=0.3)
        if m is not None and m.type != 6:
            seen[m.get_srcSystem()] = seen.get(m.get_srcSystem(), 0) + 1
    link.close(); return seen


def t_quick_restarts():
    """a px4 that starts right after another one has ended, or was killed, gets the same UDP ports"""
    failures = {"ended": 0, "killed": 0}
    for how in failures:
        px = Px4(); px.booted()
        for n in range(int(os.environ.get("RESTARTS", "10"))):
            if how == "ended": px.shutdown()
            else: kill_px4(px)
            px.stop(); px = Px4(); px.booted(); failures[how] += "bind failed" in px.text()
        px.shutdown(); px.stop()
    check("quick_restarts.ports_are_free", not any(failures.values()), f"starts with a port that was in use: {failures}")


def t_instances():
    """three vehicles next to each other"""
    pxs = [Px4(args=("-i", str(i))) for i in range(3)]
    times = [px.booted() for px in pxs]; check("instances.boot", None not in times, times)
    seen = heartbeats(5); check("instances.heartbeats", sorted(seen) == [1, 2, 3] and min(seen.values()) >= 4, seen)
    for i, px in enumerate(pxs):
        r = px.client("param", "--instance", str(i), "show", "-q", "MAV_SYS_ID"); check(f"instances.client_{i}", r == (0, str(i + 1)), r)
    ends = [px.shutdown("--instance", str(i)) for i, px in enumerate(pxs)]; check("instances.shutdown", ends == [0, 0, 0], ends)


def t_log():
    """the log of a vehicle that was armed opens in pyulog"""
    from pyulog import ULog
    px = Px4(); px.booted(); time.sleep(8); r = px.client("commander", "arm", "-f"); check("log.arm", r[0] == 0, r)
    time.sleep(4); px.client("commander", "disarm", "-f"); time.sleep(3); px.shutdown()
    logs = sorted((px.folder / "fs/log").rglob("*.ulg")); check("log.file", len(logs) >= 1, [str(x.relative_to(px.folder)) for x in logs])
    u = ULog(str(logs[-1])); topics = {d.name for d in u.data_list}; dropouts = sum(d.duration for d in u.dropouts)
    check("log.opens", len(topics) > 60, f"{len(topics)} topics, {(u.last_timestamp - u.start_timestamp) / 1e6:.1f} s, {len(u.dropouts)} dropouts of {dropouts} ms")
    check("log.system", u.msg_info_dict.get("sys_name") == "PX4", {k: u.msg_info_dict.get(k) for k in ("sys_os_name", "sys_os_ver_release", "ver_hw", "ver_sw_release")})


def t_dds():
    """the uXRCE-DDS client sends to its agent, whose port comes from the environment, and stops"""
    server = socket.socket(socket.AF_INET, socket.SOCK_DGRAM); server.bind(("127.0.0.1", 0)); server.settimeout(0.5); port = server.getsockname()[1]
    got = []; done = threading.Event()

    def listen():
        while not done.is_set():
            with contextlib.suppress(OSError):
                got.append(server.recvfrom(2048)[0])
    thread = threading.Thread(target=listen); thread.start()
    try:
        px = Px4(env={"PX4_UXRCE_DDS_PORT": str(port)}); check("dds.boot", px.booted() is not None); time.sleep(3)
        r = px.client("uxrce_dds_client", "status"); check("dds.sends", len(got) >= 2 and got[0][4:5] == b"\x02", f"{len(got)} datagrams, the first asks who is there: {got[:1]}")
        check("dds.status", r[0] == 0 and "Running" in r[1], r[1].splitlines()[:3])
        r = px.client("uxrce_dds_client", "stop"); check("dds.stop", r[0] == 0, r); check("dds.end", px.shutdown() == 0)
    finally:
        done.set(); thread.join(); server.close()


def t_relative_paths():
    """etc and -w are relative to the folder in which somebody starts px4, and then etc to the one of -w"""
    root = pathlib.Path(tempfile.mkdtemp(prefix="px4-", dir=A.tmp)); shutil.copytree(ETC, root / "my-etc")
    px = Px4(folder=root, etc="my-etc"); check("relative.etc", px.booted() is not None); px.shutdown()
    px = Px4(folder=root, args=("-w", "a/b/c"), etc="../../../my-etc"); check("relative.etc_from_the_working_folder", px.booted() is not None and (root / "a/b/c/fs/dataman").exists()); px.shutdown()
    px = Px4(folder=root, args=("-w", "d"), etc="my-etc"); px.process.wait(20); check("relative.no_etc_there", px.process.returncode == 255 and "does not exist: etc/init.d-posix/rcS" in px.text(), px.process.returncode)


def t_boots():
    """starts in a row: the ground station (14550) and the onboard computer (14540) hear the vehicle each time"""
    from pymavlink import mavutil
    count = int(os.environ.get("BOOTS", "20")); times, bad = [], []
    for n in range(count):
        links = [mavutil.mavlink_connection(f"udpin:0.0.0.0:{port}", source_system=255) for port in (14550, 14540)]
        px = Px4(); heard = {}; end = time.monotonic() + 15
        while len(heard) < 2 and time.monotonic() < end:
            for port, link in zip((14550, 14540), links):
                m = link.recv_match(type="HEARTBEAT", blocking=False)
                if m is not None and m.get_srcSystem() == 1:
                    heard.setdefault(port, time.monotonic() - px.t0)
            time.sleep(0.005)
        booted = px.booted(); status = px.shutdown(); [link.close() for link in links]
        if len(heard) == 2 and booted is not None and status == 0: times.append(max(heard.values()))
        else: bad.append((n, heard, booted, status))
        px.stop(); shutil.rmtree(px.folder, ignore_errors=True)
    check("boots.all_heard", not bad, f"{len(times)} of {count}, first heartbeat after {min(times, default=0):.2f} to {max(times, default=0):.2f} s {bad[:3]}")


def t_no_console():
    """without -d, but the input ends at once: px4 goes on"""
    px = Px4(daemon=False); check("no_console.boot", px.booted() is not None); time.sleep(2); check("no_console.lives", px.process.poll() is None)
    r = px.client("param", "show", "-q", "SYS_AUTOSTART"); check("no_console.client", r == (0, "10040"), r); check("no_console.end", px.shutdown() == 0)


def t_external_simulator():
    """another program simulates the vehicle: px4 finds it on this computer without a setting, and both step through time together"""
    from pymavlink import mavutil
    server = socket.create_server(("127.0.0.1", 4560)); server.settimeout(20); px = Px4(env={"PX4_SIM_MODEL": "none_iris"})
    try:
        link, _ = server.accept()
    except OSError:
        return check("external_simulator.connects", False, px.text()[-900:])
    finally:
        server.close()
    check("external_simulator.connects", px.wait_for("Simulator connected on TCP port 4560", 10) is not None)
    link.settimeout(0.05); mav = mavutil.mavlink.MAVLink(None, srcSystem=1); steps = answers = 0; end = time.monotonic() + 20
    while answers < 1000 and time.monotonic() < end:
        steps += 1; m = mavutil.mavlink.MAVLink_hil_sensor_message(steps * 4000, 0, 0, -9.81, 0, 0, 0, 0.21, 0.01, 0.43, 955.98, 0, 488, 20, 0x1FFF)
        try:
            link.sendall(m.pack(mav)); data = link.recv(4096)  # one step of px4, or nothing yet while it starts
            answers += sum(x.get_type() == "HIL_ACTUATOR_CONTROLS" for x in mav.parse_buffer(data) or [])
        except TimeoutError:
            pass
        except OSError:
            break
    check("external_simulator.steps", answers >= 1000, f"{answers} answers of px4 to {steps} steps")
    link.close()


def t_external_shell():
    """PX4_SH names a shell that runs the startup scripts in place of the built-in one, here those of Git for Windows"""
    shells = [p for p in (rf"C:\Program Files\Git\usr\bin\{n}.exe" for n in ("sh", "dash")) if WINDOWS and os.path.exists(p)]
    if not shells:
        return print("  not here: Windows with Git only")
    # trap is something that the built-in shell refuses, so this proves which one runs. The exit status is that of the script
    other = pathlib.Path(tempfile.mkdtemp(prefix="px4-etc-", dir=A.tmp)); (other / "init.d-posix").mkdir(); (other / "init.d-posix/rcS").write_bytes(b"#!/bin/sh\ntrap 'echo external $0 $1' EXIT\nexit 3\n")
    px = Px4(etc=other); px.process.wait(30); check("external_shell.built_in", px.process.returncode == 255 and "trap: not supported, set PX4_SH" in px.text(), (px.process.returncode, px.text().strip().splitlines()[-3:]))
    for sh in shells:
        name = pathlib.PureWindowsPath(sh).stem; px = Px4(etc=other, env={"PX4_SH": sh}); px.process.wait(30)
        check(f"external_shell.{name}_runs", px.process.returncode == 255 and "external etc/init.d-posix/rcS 0" in px.text(), (px.process.returncode, px.text().strip().splitlines()[-3:]))
        px = Px4(env={"PX4_SH": sh}); t = px.booted()
        if check(f"external_shell.{name}_boot", t is not None, f"after {round(t, 2)} s" if t else px.text()[-900:]):
            r = px.client("param", "show", "-q", "SYS_AUTOSTART"); check(f"external_shell.{name}_client", r == (0, "10040"), r); check(f"external_shell.{name}_shutdown", px.shutdown() == 0)


tests = {k[2:]: v for k, v in globals().items() if k.startswith("t_")}
for name in (A.only.split(",") if A.only else [n for n in tests if n not in A.skip.split(",") + ["boots"]]):
    print(f"{name}: {tests[name].__doc__ or ''}", flush=True); t = time.monotonic()
    try:
        tests[name]()
    except Exception as error:
        check(f"{name}.no_exception", False, f"{type(error).__name__}: {str(error)[:300]}")
    for px in alive:
        kill_px4(px) if px.process.poll() is None else None; px.stop()
    alive.clear(); print(f"  ({time.monotonic() - t:.1f} s)", flush=True)
print("notes:", "; ".join(notes)); print("RESULT", "PASS" if not failed else f"FAIL {failed}", flush=True); sys.exit(1 if failed else 0)
