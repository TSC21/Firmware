#!/usr/bin/env python3
"""Fork only. Sums up a build log of ninja -k 0: which files fail, and which first errors they share."""
import collections
import re
import sys

text = open(sys.argv[1], encoding='utf-8', errors='replace').read().replace('\r', '')
steps = re.split(r'^(?=\[\d+/\d+\]|FAILED: )', text, flags=re.M)
error = re.compile(r'^(?P<where>[^\n]*?[:(]\d+[^\n]*?)\s*(?:fatal )?error\s*(?P<code>[A-Z]+\d+)?\s*:\s*(?P<text>[^\n]*)', re.M)
driver = re.compile(r'^(?P<where>[\w.+-]+):\s*(?:fatal )?error:\s*(?P<code>)(?P<text>[^\n]*)', re.M)
other = re.compile(r'^(?P<text>.*(?:undefined reference|unresolved external|LNK\d+|multiple definition|ninja: error|CMake Error|\*\*\*).*)$', re.M)
groups, failed = collections.defaultdict(list), 0
for step in steps:
    if not step.startswith('FAILED: '):
        continue
    failed += 1
    target = step.split('\n', 1)[0][8:].strip()
    found = error.search(step) or driver.search(step)
    if found:
        key = (found['code'] or '') + ' ' + re.sub(r"['‘’\"].*?['‘’\"]", '«»', found['text'])
        groups[key.strip()].append((found['where'].strip(), found['text'].strip(), len(error.findall(step))))
    else:
        found = other.search(step)
        groups['(no compile error found)'].append((target, found['text'].strip() if found else step[-300:].strip(), 1))
progress = re.findall(r'^\[(\d+)/(\d+)\]', text, flags=re.M)
print(f'STEPS {progress[-1][0]} of {progress[-1][1]}' if progress else 'STEPS none', f'FAILED {failed}', f'KINDS {len(groups)}')
warnings = collections.Counter(re.findall(r'\b(?:warning (C\d+|D\d+|LNK\d+)|warning: [^\n]*(\[-W[^\]]+\]))', text))
for (a, b), n in warnings.most_common(25):
    print(f'WARNING {n:5} {a or b}')
for key, places in sorted(groups.items(), key=lambda g: -len(g[1])):
    print(f'\nERROR {len(places):4} files: {key[:200]}')
    for where, message, count in places[:14]:
        print(f'    {where[-150:]}  {message[:200]}  ({count} in this file)')
    if len(places) > 14:
        print(f'    and {len(places) - 14} more')
for line in dict.fromkeys(m['text'] for m in other.finditer(text)):
    print('OTHER', line[:300])
if not failed and not progress:
    print('---- end of the log ----\n' + text[-6000:])
elif 'CMake Error' in text or not failed:
    print('---- end of the log ----\n' + text[-3000:])
