#!/usr/bin/env python3
"""Fork only. Runs the MAVSDK suite and writes one line per test case: result, wall time, times from its logs.

    suite_table.py OUT.tsv -- COMMAND...      the command is mavsdk_test_runner.py with its arguments

Passes the output on as it comes. The exit code is that of the command.
"""
import os
import re
import subprocess
import sys
import time

out, command = sys.argv[1], sys.argv[sys.argv.index('--') + 1:]
start = time.monotonic()
model, rows, began = '', [], 0.0
env = dict(os.environ, PYTHONUNBUFFERED='1')
with subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=env) as process:
    for raw in process.stdout:
        line = raw.decode('utf-8', 'replace').rstrip('\r\n')
        now = time.monotonic() - start
        plain = re.sub(r'\x1b\[[0-9;]*m', '', line)
        print(f'{now:8.1f} {line}'.encode('ascii', 'backslashreplace').decode(), flush=True)
        if m := re.match(r'==> Running tests for (\S+)', plain):
            model = m[1]
        elif re.match(r"--> Test case \d+ of \d+: '", plain):
            began = now
        elif m := re.match(r"--- Test case \d+ of \d+: '(.*)' (succeeded|failed)", plain):
            rows.append((model, m[1], m[2], f'{now - began:.1f}'))
with open(out, 'w', encoding='utf-8') as f:
    for row in rows:
        f.write('\t'.join(row) + '\n')
failed = [r for r in rows if r[2] != 'succeeded']
total = time.monotonic() - start
print(f'SUITE {len(rows)} cases, {len(rows) - len(failed)} succeeded, {len(failed)} failed, {total:.0f} s, exit {process.returncode}')
for row in rows:
    print('CASE ' + '\t'.join(row))
for row in failed:
    print('FAILED ' + ' '.join(row))
sys.exit(process.returncode)
