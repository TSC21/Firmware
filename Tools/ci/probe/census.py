#!/usr/bin/env python3
"""Fork only. census.py BUILD_DIR OUT: which GNU extensions do PX4's sources still use? Asks Clang, file by file."""
import collections, concurrent.futures, json, pathlib, re, subprocess, sys
build, out = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2])
flags = ['-fsyntax-only', '-Wno-error', '-Wno-fatal-errors', '-ferror-limit=0', '-fno-color-diagnostics', '-Wgnu-case-range', '-Wzero-length-array', '-Wvariadic-macros',
         '-Wvla', '-Wvla-extension', '-Wgnu-statement-expression', '-Wgnu-conditional-omitted-operand', '-Wembedded-directive', '-Wgnu-folding-constant',
         '-Wgnu-designator', '-Wgnu-empty-struct', '-Wgnu-flexible-array-initializer', '-Wgnu-label-as-value', '-Wgnu-union-cast', '-Wlanguage-extension-token', '-Wmicrosoft', '-Wbitfield-enum-conversion',
         '-Wbitfield-width', '-Wgnu-binary-literal', '-Wgnu-imaginary-constant', '-Wgnu-array-member-paren-init', '-Wgnu-redeclared-enum', '-Wgnu-compound-literal-initializer', '-Wgnu-auto-type']
def one(entry):
    command = re.sub(r' -o \S+', ' ', entry['command']).replace(' -c ', ' ')
    r = subprocess.run(command + ' ' + ' '.join(flags), cwd=entry['directory'], capture_output=True, text=True, errors='replace')
    return re.findall(r'^(.*?):(\d+):\d+: warning: (.*?) \[(-W[^\]]+)\]', r.stderr, flags=re.M)
places = collections.defaultdict(set)
entries = json.load(open(build / 'compile_commands.json'))
with concurrent.futures.ThreadPoolExecutor(5) as pool:
    for found in pool.map(one, entries):
        for path, line, text, flag in found:
            places[flag].add((path.replace('\\', '/').split('/Firmware/Firmware/')[-1], int(line), text[:110]))
for flag, where in sorted(places.items(), key=lambda x: -len(x[1])):
    print(f'\n{flag} {len(where)} places')
    for p, l, t in sorted(where)[:25]: print(f'    {p}:{l} {t}')
