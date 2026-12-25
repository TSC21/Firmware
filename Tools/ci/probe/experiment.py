#!/usr/bin/env python3
"""Fork only. experiment.py LANE BUILD_DIR OUT: is the layout of every MAVLink message the one on the wire?"""
import pathlib
import re
import subprocess
import sys

lane, build, out = sys.argv[1], pathlib.Path(sys.argv[2]), pathlib.Path(sys.argv[3])
compiler = {'cl': ['cl', '/nologo', '/W3', '/std:c11'], 'clang-cl': ['clang-cl', '/nologo', '/W3', '/std:c11'],
            'clang-gnu': ['clang', '-Wall', '-std=c11'], 'linux': ['cc', '-Wall', '-std=gnu11'],
            'linux-ms': ['cc', '-Wall', '-std=gnu11', '-mms-bitfields']}[lane]
bad = 0
for dialect in ('common', 'uAvionix'):
    headers = build / 'mavlink'
    messages = {}
    for path in headers.rglob('mavlink_msg_*.h'):
        text = path.read_text(errors='replace')
        for name, length in re.findall(r'^#define MAVLINK_MSG_ID_([A-Z0-9_]+?)_LEN (\d+)', text, flags=re.M):
            struct = re.search(r'\bmavlink_' + name.lower() + r'_t\b', text)
            if struct:
                messages[name] = (struct[0], int(length))
    source = out / f'layout_{dialect}.c'
    checks = '\n'.join(f'#ifdef MAVLINK_MSG_ID_{n}\n_Static_assert(sizeof({s}) >= {l}, "{n}");\n#define HAS_{n} 1\n#else\n#define HAS_{n} 0\n#endif'
                       for n, (s, l) in sorted(messages.items()))
    total = ' + '.join(f'HAS_{n}' for n in sorted(messages)) or '0'
    source.write_text(f'''#define MAVLINK_USE_MESSAGE_INFO
#include <stddef.h>
#include <stdio.h>
#include <{dialect}/mavlink.h>
{checks}
static const mavlink_message_info_t all[] = MAVLINK_MESSAGE_INFO;
int main(void)
{{
	unsigned fields = 0, bad = 0;
	for (unsigned m = 0; m < sizeof(all) / sizeof(all[0]); m++) {{
		for (unsigned f = 0; f < all[m].num_fields; f++, fields++) {{
			if (all[m].fields[f].wire_offset != all[m].fields[f].structure_offset) {{
				printf("%s.%s: byte %u on the wire, %u in the struct\\n", all[m].name, all[m].fields[f].name, all[m].fields[f].wire_offset, all[m].fields[f].structure_offset);
				bad++;
			}}
		}}
	}}
	printf("{dialect}: %d messages have room for all bytes of the wire, %u messages with %u fields, %u at a wrong place\\n", {total}, (unsigned)(sizeof(all) / sizeof(all[0])), fields, bad);
	return bad != 0;
}}
''')
    program = out / f'layout_{dialect}.exe'
    target = [f'/Fe:{program}', f'/Fo:{out}\\'] if lane in ('cl', 'clang-cl') else ['-o', str(program)]
    built = subprocess.run([*compiler, '-I', str(headers), str(source), *target], capture_output=True, text=True)
    print(built.stdout[-3000:], built.stderr[-3000:])
    if built.returncode:
        bad += 1
        continue
    ran = subprocess.run([str(program)], capture_output=True, text=True)
    print(ran.stdout)
    bad += ran.returncode != 0
    program.unlink()
# does atan2f() of the runtime depend on the processor?
source = out / 'atan.c'
source.write_text('''#include <math.h>
#include <stdio.h>
int main(void)
{
	volatile float y = 5.0f, x = -5.0f;
	const float r = atan2f(y, x);
	printf("atan2f(5, -5) = %.9g %a, off by %g\\n", r, r, r - (1.57079632f + 0.78539816f));
	return 0;
}
''')
program = out / 'atan.exe'
target = [f'/Fe:{program}', f'/Fo:{out}\\'] if lane in ('cl', 'clang-cl') else ['-o', str(program)]
built = subprocess.run([*compiler, str(source), *target], capture_output=True, text=True)
print(built.stdout[-1000:], built.stderr[-1000:])
print(subprocess.run([str(program)], capture_output=True, text=True).stdout)
print(subprocess.run(['powershell', '-Command', '(Get-CimInstance Win32_Processor).Name'], capture_output=True, text=True).stdout)
print(subprocess.run([str(build).replace('px4_sitl_sih', 'px4_sitl_test') + '\\unit-PurePursuit.exe'], capture_output=True, text=True).stdout[-1500:])
# finding: the memory of unit-test_px4 grows by 8 MB with cl.exe
test = str(build).replace('px4_sitl_sih', 'px4_sitl_test') + '\\bin\\unit-test_px4.exe'
if not pathlib.Path(test).exists():
    test = test.replace('\\bin\\', '\\')
for arguments in (['--gtest_filter=Lockstep.LocksOnTheStackCostNothing', '--gtest_repeat=3'], []):
    try:
        ran = subprocess.run([test, *arguments], capture_output=True, text=True, timeout=200)
        print('\n'.join(l for l in (ran.stdout + ran.stderr).splitlines() if 'MEMORY' in l or 'FAILED' in l or 'actual' in l), ran.returncode)
    except Exception as problem:
        print('no result', problem)
sys.exit(bad)
