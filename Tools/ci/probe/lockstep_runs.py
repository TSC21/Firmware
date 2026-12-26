#!/usr/bin/env python3
"""Is simulated time exact, and is a flight on one system the same as on another?

usage: lockstep_runs.py fly --px4 px4[.exe] --etc etc [--wrapper wine] --speed 5 --runs 5 [--first 0] [--seed 1] --out folder
       lockstep_runs.py plan --up folder --label linux [--plan seeds] [--wrapper wine]      the flights of the cloud lanes
       lockstep_runs.py reduce folder...                                                   logs of earlier flights
       lockstep_runs.py compare folder [folder...]

fly: px4 itself flies the scenario in simulated time (takeoff, 20 s hover, land), with its own commands in a startup
script, so that the speed of the machine has no part in it. The log has the default topics, and those of the control loop
and the sensors at full rate (SDLOG_PROFILE 1041). Of each log only the signals below are kept, as <run>.npz.
--seed N: run n flies with the noise of seed N + n. Needs the variant of px4 that reads NOISE_SEED (variant-seed.diff).
compare: for every folder the steps of simulated time and the age of the data at each stage of the control loop, then for
every two folders the distance between the flights, inside of each and between them, and the probability p that a random
split of the same flights is as far apart (energy distance, permutation test). A small p means: these are different flights.
"""
import argparse, itertools, os, pathlib, shutil, signal, subprocess, sys, tempfile, time

import numpy as np

SCRIPT = """#!/bin/sh
. etc/init.d-posix/rcS
px4-sleep 12
px4-commander takeoff
px4-sleep 25
px4-commander land
px4-sleep 15
px4-shutdown
"""
LOOP = ("vehicle_angular_velocity", "vehicle_torque_setpoint", "actuator_motors", "vehicle_attitude")
GRID = np.arange(-1, 38, 0.02)  # seconds since the vehicle has left the ground
STEP = 4000  # us, SIH runs at 250 Hz


def reduce_log(log, target):
    from pyulog import ULog
    u = ULog(str(log)); d = {}
    for x in u.data_list: d.setdefault((x.name, x.multi_id), x.data)
    land, armed = d[("vehicle_land_detected", 0)], d[("actuator_armed", 0)]
    out = {"up": land["timestamp"][np.argmax(land["landed"] == 0)], "arm": armed["timestamp"][np.argmax(armed["armed"] == 1)], "dropouts": len(u.dropouts)}
    for topic in LOOP:
        x = d[(topic, 0)]; out[topic] = x["timestamp"].astype(np.int64); out[topic + ".age"] = np.unique(x["timestamp"].astype(np.int64) - x["timestamp_sample"].astype(np.int64))
    for name, topic in (("estimate", "vehicle_local_position"), ("truth", "vehicle_local_position_groundtruth")):
        p = d[(topic, 0)]; out[name] = np.stack([np.interp(GRID, (p["timestamp"].astype(np.int64) - int(out["up"])) / 1e6, p[c].astype(float)) for c in "xyz"])
    np.savez_compressed(target, **out)


def fly(a):
    px4 = pathlib.Path(a.px4).resolve(); etc = pathlib.Path(a.etc).resolve(); out = pathlib.Path(a.out).resolve(); out.mkdir(parents=True, exist_ok=True)
    sleep = px4.with_name("px4-sleep" + px4.suffix)
    if not sleep.exists():  # a command of px4 without a link of its own
        os.link(px4, sleep) if px4.suffix else os.symlink("px4", sleep)
    bad = 0
    for n in range(a.first, a.first + a.runs):
        folder = pathlib.Path(tempfile.mkdtemp(prefix="lockstep-", dir=a.tmp)); (folder / "flight.sh").write_bytes(SCRIPT.encode())
        env = dict(os.environ, PX4_SIM_MODEL="sihsim_quadx", PX4_SIM_SPEED_FACTOR=str(a.speed), PX4_PARAM_SDLOG_PROFILE="1041", PX4_PARAM_SDLOG_MODE="1", PX4_PARAM_COM_DISARM_LAND="2", PX4_PARAM_NAV_DLL_ACT="0")
        if a.seed: env["NOISE_SEED"] = str(a.seed + n)
        t = time.monotonic(); log = open(folder / "out.log", "wb")
        p = subprocess.Popen(a.wrapper.split() + [str(px4), "-d", "-s", "flight.sh", str(etc)], cwd=folder, env=env, stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT, start_new_session=os.name != "nt")
        try: status = p.wait(300)
        except subprocess.TimeoutExpired:
            status = "timeout"; subprocess.run(["taskkill", "/F", "/T", "/PID", str(p.pid)]) if os.name == "nt" else os.killpg(p.pid, signal.SIGKILL); p.wait()
        wall = time.monotonic() - t; log.close(); logs = sorted((folder / "fs/log").rglob("*.ulg"), key=lambda f: f.stat().st_size)
        if logs: reduce_log(logs[-1], out / f"{n:02}.npz")
        print(f"{out.name} run {n}: exit {status}, {wall:.1f} s of wall time, log {logs[-1].stat().st_size if logs else 'missing'}", flush=True)
        if status != 0 or not logs: bad += 1; print((folder / "out.log").read_text(errors="replace")[-1500:])
        shutil.rmtree(folder, ignore_errors=True)
    return bad


def plan(a):
    up = pathlib.Path(a.up); exe = next(x for x in ("px4.exe", "px4") if (up / "bin" / x).exists()); bad = 0
    plans = {"systems": (("bin", 1, 3, 0, "1x"), ("bin", 5, 10, 0, "5x"), ("bin", 20, 6, 0, "20x"), ("variant-seed", 5, 12, 100, "5x-seeds")), "seeds": (("variant-seed", 10, 60, 1000, "10x-seeds"),)}
    for program, speed, runs, seed, name in plans[a.plan]:
        bad += fly(argparse.Namespace(px4=up / program / exe, etc=up / "etc", wrapper=a.wrapper, speed=speed, runs=runs, first=0, seed=seed, tmp=a.tmp, out=pathlib.Path(a.out) / f"{a.label}-{name}"))
    print("RESULT", "PASS" if not bad else f"FAIL {bad}"); return bad


def compare(folders):
    flights = {}
    for folder in map(pathlib.Path, folders):
        runs = [dict(np.load(f)) for f in sorted(folder.glob("*.npz"))]
        if not runs: print(f"== {folder.name}: nothing here"); continue
        flights[folder.name] = runs; print(f"== {folder.name}: {len(runs)} flights, {sum(int(r['dropouts']) for r in runs)} dropouts")
        for topic in LOOP:
            d = np.concatenate([np.diff(r[topic]) for r in runs]); d = d[d > 0]; off = int((d % STEP != 0).sum())
            ages = np.unique(np.concatenate([r[topic + ".age"] for r in runs]))
            print(f"   {topic:26} {len(d):7} steps, {off} of them not a multiple of {STEP} us, {100 * (d == STEP).mean():.2f} % one step (the log leaves out the others), age of the sample {ages[:5]} us")
        up = np.array([(int(r["up"]) - int(r["arm"])) / 1e6 for r in runs]); z = np.array([-r["truth"][2] for r in runs]); hover = z[:, (GRID > 12) & (GRID < 22)]
        print(f"   truth: leaves the ground {up.mean():.3f} +- {up.std():.3f} s after arming, highest {z.max(1).mean():.3f} +- {z.max(1).std():.3f} m, hover at {hover.mean():.3f} m, moves by {hover.std(1).mean():.4f} +- {hover.std(1).std():.4f} m")
    rng = np.random.default_rng(1)
    for a, b in itertools.combinations(flights, 2):
        line = f"{a:18} {b:18}"
        for signal_ in ("truth", "estimate"):
            X = np.stack([r[signal_] for r in flights[a] + flights[b]]); na, n = len(flights[a]), len(X)
            D = np.sqrt(((X[:, None] - X[None]) ** 2).sum(2).mean(2)); every = np.arange(n)
            def energy(i): j = np.setdiff1d(every, i); return 2 * D[np.ix_(i, j)].mean() - D[np.ix_(i, i)].mean() - D[np.ix_(j, j)].mean()
            within = [D[np.ix_(i, i)][np.triu_indices(len(i), 1)].mean() if len(i) > 1 else np.nan for i in (every[:na], every[na:])]
            found = energy(every[:na]); null = [energy(rng.permutation(n)[:na]) for _ in range(4000)]
            line += f" | {signal_}: within {within[0]:.3f} and {within[1]:.3f} m, between {D[:na, na:].mean():.3f} m, p {(1 + sum(x >= found - 1e-12 for x in null)) / 4001:.4f}"
        print(line, flush=True)


p = argparse.ArgumentParser(); s = p.add_subparsers(dest="what", required=True)
common = (("--wrapper", {"default": ""}), ("--tmp", {"default": None}))
f = s.add_parser("fly"); g = s.add_parser("plan")
for name, kw in (("--px4", {}), ("--etc", {}), ("--speed", {"default": "1"}), ("--runs", {"type": int, "default": 5}), ("--first", {"type": int, "default": 0}), ("--seed", {"type": int, "default": 0}), ("--out", {}), *common): f.add_argument(name, **kw)
for name, kw in (("--up", {}), ("--label", {}), ("--out", {"default": "flights"}), ("--plan", {"default": "systems"}), *common): g.add_argument(name, **kw)
for name in ("compare", "reduce"): s.add_parser(name).add_argument("folders", nargs="+")
a = p.parse_args()
if a.what == "fly": sys.exit(fly(a) != 0)
if a.what == "plan": sys.exit(plan(a) != 0)
if a.what == "reduce": [reduce_log(x, x.with_suffix(".npz")) for folder in a.folders for x in pathlib.Path(folder).glob("*.ulg")]
if a.what == "compare": compare(a.folders)
