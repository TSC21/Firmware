"""Fork only. What does mavsdk_test_runner.py do when px4 prints a byte that is not UTF-8? A stand-in for px4 prints one."""
import json
import os
import pathlib
import subprocess
import sys

root = pathlib.Path.cwd()
bin_dir = root / 'build' / 'fake' / 'bin'
bin_dir.mkdir(parents=True, exist_ok=True)
(root / 'fake.py').write_text("import sys, time\nsys.stdout.buffer.write(b'odd byte \\xff and an arrow \\xe2\\x86\\x92\\n')\nsys.stdout.flush()\ntime.sleep(3)\n")
# px4.exe is a copy of the interpreter's launcher, started with the script through PYTHONSTARTUP-free arguments
code = f"import sys, runpy; sys.argv = ['mavsdk_test_runner.py', '--build-dir', 'build/fake', '--verbose', '--model', 'quadx', '--case', '*test_takeoff_and_land', 'test/mavsdk_tests/configs/sih-sitl.json']\n" \
       f"sys.path.insert(0, 'test/mavsdk_tests')\n" \
       f"import integration_test_runner.process_helper as ph\n" \
       f"ph.px4_command = lambda build_dir: [sys.executable, {str(root / 'fake.py')!r}]\n" \
       f"import mavsdk_test_runner as r\n" \
       f"r.is_everything_ready = lambda config, build_dir: True\n" \
       f"r.main()\n"
p = subprocess.run([sys.executable, '-c', code], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=120)
text = p.stdout.decode('utf-8', 'replace')
print('UnicodeEncodeError' in text and 'THE RUNNER CRASHED: ' + [l for l in text.splitlines() if 'UnicodeEncodeError' in l][0] or 'the runner went on')
print([l for l in text.splitlines() if 'odd byte' in l][:1], 'Overall result' in text)
