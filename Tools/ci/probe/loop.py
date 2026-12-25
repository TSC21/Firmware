#!/usr/bin/env python3
"""Fork only. One round of a build loop on a Windows runner.

Waits for a new commit on the feed branch, checks it out over the last one, builds with ninja -k 0
(only what changed) and leaves the log, a summary and the output of the experiment in ./round.
"""
import argparse
import json
import os
import pathlib
import re
import shutil
import subprocess
import sys
import time

LANES = {
    # lane: (environment of Pixi, suffix of the build folder, arguments for make)
    'gcc': ('default', '', []),
    'cl': ('msvc', '_msvc', []),
    'clang-cl': ('clang', '_clang', []),
    'clang-gnu': ('clang', '_clang_gnu',
                  ['BUILD_DIR_SUFFIX=_clang_gnu', 'CMAKE_ARGS=-DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++']),
}


def git(*args):
    return subprocess.run(['git', *args], capture_output=True, text=True, encoding='utf-8', errors='replace')


def run(command, log, timeout, env=None):
    """Run a command with its output in a file, return its exit code (None: it took too long)."""
    with open(log, 'ab') as out:
        process = subprocess.Popen(command, stdout=out, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL, env=env)
        try:
            return process.wait(timeout)
        except subprocess.TimeoutExpired:
            subprocess.run(['taskkill', '/F', '/T', '/PID', str(process.pid)], capture_output=True)
            return None


def main():
    sys.stdout.reconfigure(encoding='utf-8', errors='replace')
    parser = argparse.ArgumentParser()
    parser.add_argument('--round', type=int, required=True)
    parser.add_argument('--lane', choices=LANES, required=True)
    parser.add_argument('--feed', required=True)
    parser.add_argument('--wait', type=int, default=30 * 60)
    parser.add_argument('--build', help='the commit is checked out already')
    args = parser.parse_args()
    script = pathlib.Path(__file__).resolve()
    script_text = script.read_text(encoding='utf-8')
    root = pathlib.Path.cwd()
    state_file = root.parent / f'loop-{args.lane}.json'
    state = json.loads(state_file.read_text()) if state_file.exists() else {'sha': '', 'done': False}
    out = root / 'round'
    shutil.rmtree(out, ignore_errors=True)

    if state['done']:
        return 0

    deadline = time.monotonic() + args.wait
    while not args.build:
        if git('fetch', '-q', '--depth', '1', 'origin', args.feed).returncode == 0:
            sha = git('rev-parse', 'FETCH_HEAD').stdout.strip()
            message = git('log', '-1', '--format=%B', sha).stdout
            if '[stop]' in message:
                state['done'] = True
                break
            lanes = re.search(r'\[lanes: ([^\]]*)\]', message)
            if sha != state['sha'] and (not lanes or args.lane in lanes[1].split()):
                break
        if time.monotonic() > deadline:
            state['done'] = True
            break
        time.sleep(4)

    if state['done']:
        state_file.write_text(json.dumps(state))
        print('the loop ends')
        return 0

    if args.build:
        sha = args.build
        message = git('log', '-1', '--format=%B', sha).stdout

    out.mkdir()
    state['sha'] = sha
    state_file.write_text(json.dumps(state))
    print('round', args.round, 'commit', sha, message.splitlines()[0])
    checkout = git('checkout', '-q', '-f', sha)
    (out / 'commit.txt').write_text(sha + '\n' + message + '\n' + checkout.stderr, encoding='utf-8')

    if not args.build and script.read_text(encoding='utf-8') != script_text:
        shutil.rmtree(out) # the commit brought a new version of this script
        return subprocess.call([sys.executable, str(script), '--round', str(args.round), '--lane', args.lane, '--feed', args.feed, '--build', sha])

    environment, suffix, arguments = LANES[args.lane]
    build_dir = root / f'build/px4_sitl_sih{suffix}'
    env = dict(os.environ, PX4_SBOM_DISABLE='1')
    pixi = root / 'Tools/setup/windows'
    in_environment = [str(pixi / '.pixi/bin/pixi.exe'), 'run', '--frozen', '--environment', environment,
                      '--manifest-path', str(pixi / 'pixi.toml')]

    if '[clean]' in message:
        shutil.rmtree(build_dir, ignore_errors=True)

    begin = time.monotonic()
    code = 0
    if '[nobuild]' not in message:
        code = run([*in_environment, 'make', '--no-print-directory', 'px4_sitl_sih', 'j=5 -k 0', *arguments], out / 'build.log', 45 * 60, env)
        summary = subprocess.run([sys.executable, 'Tools/ci/probe/build_errors.py', str(out / 'build.log')],
                                 capture_output=True, text=True, encoding='utf-8', errors='replace')
        (out / 'summary.txt').write_text(f'LANE {args.lane} COMMIT {sha[:11]} EXIT {code} SECONDS {time.monotonic() - begin:.0f}\n'
                                         + summary.stdout + summary.stderr, encoding='utf-8')
        print(summary.stdout[:6000])
        if args.round == 1 or '[commands]' in message:
            for name in ('compile_commands.json', 'CMakeCache.txt'):
                if (build_dir / name).exists():
                    shutil.copy(build_dir / name, out / name)

    if '[exe]' in message and (build_dir / 'bin/px4.exe').exists():
        # what a flight under Wine needs
        target = out / 'px4'
        (target / 'bin').mkdir(parents=True)
        for name in ('px4.exe', 'px4-alias.sh'):
            shutil.copy(build_dir / 'bin' / name, target / 'bin' / name)
        shutil.copytree(build_dir / 'etc', target / 'etc')
        for path in build_dir.rglob('px4_commands.txt'):
            shutil.copy(path, target / 'px4_commands.txt')

    if '[tests]' in message:
        # PX4's unit tests: everything that builds, then ctest on it
        begin = time.monotonic()
        test_dir = root / f'build/px4_sitl_test{suffix}'
        only = re.search(r'\[only: ([^\]]*)\]', message)
        target = re.search(r'\[target: ([^\]]*)\]', message)
        code = run([*in_environment, 'make', '--no-print-directory', 'px4_sitl_test', 'j=5 -k 0', *arguments, *(target[1].split() if target else ['test_results'])], out / 'build-tests.log', 90 * 60, env)
        summary = subprocess.run([sys.executable, 'Tools/ci/probe/build_errors.py', str(out / 'build-tests.log')],
                                 capture_output=True, text=True, encoding='utf-8', errors='replace')
        text = f'LANE {args.lane} TESTS COMMIT {sha[:11]} EXIT {code} SECONDS {time.monotonic() - begin:.0f}\n' + summary.stdout + summary.stderr
        (out / 'summary-tests.txt').write_text(text, encoding='utf-8')
        begin = time.monotonic()
        code = run([*in_environment, 'ctest', '--test-dir', str(test_dir), '-j', '1', '--timeout', '300', '--output-on-failure',
                    '--output-junit', str(out / 'ctest.xml'), *(['-R', only[1]] if only else [])], out / 'ctest.log', 60 * 60, env)
        with open(out / 'ctest.log', 'a', encoding='utf-8') as log:
            log.write(f'\nCTEST EXIT {code} SECONDS {time.monotonic() - begin:.0f}\n')
        if '[commands]' in message and (test_dir / 'compile_commands.json').exists():
            shutil.copy(test_dir / 'compile_commands.json', out / 'compile_commands-tests.json')

    experiment = root / 'Tools/ci/probe/experiment.py'
    if experiment.exists():
        begin = time.monotonic()
        code = run([*in_environment, 'python', str(experiment), args.lane, str(build_dir), str(out)], out / 'experiment.log', 40 * 60, env)
        with open(out / 'experiment.log', 'a', encoding='utf-8') as log:
            log.write(f'\nEXPERIMENT EXIT {code} SECONDS {time.monotonic() - begin:.0f}\n')

    if '[fly]' in message and (build_dir / 'bin/px4.exe').exists():
        subprocess.run([sys.executable, '-m', 'pip', 'install', '-q', 'pymavlink', 'psutil'])
        for speed in ('1', '5'):
            rundir = pathlib.Path(os.environ['RUNNER_TEMP']) / f'probe-{args.round}-{speed}'
            code = run([sys.executable, 'Tools/ci/probe/flight_probe.py', '--lane', args.lane, '--speed', speed,
                        '--px4', str(build_dir / 'bin/px4.exe'), '--etc', str(build_dir / 'etc'), '--rundir', str(rundir),
                        '--out', str(out / f'flight-{speed}.json')], out / f'flight-{speed}.log', 15 * 60)
            with open(out / f'flight-{speed}.log', 'a', encoding='utf-8') as log:
                log.write(f'\nFLIGHT {speed} EXIT {code}\n')
    return 0


sys.exit(main())
