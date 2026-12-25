"""longest.py DIR: the longest paths below PX4's directory, and the longest commands of its build"""
import os, re, sys
root = os.path.abspath(sys.argv[1]); print("the directory has", len(root), "characters")
files, folders = [], []
for r, d, f in os.walk(root):
    rel = os.path.relpath(r, root); folders.append(rel); files += [os.path.join(rel, x) for x in f]
for what, l, limit in (("file", files, 259), ("directory", folders, 247)):
    l.sort(key=len, reverse=True); print(f"longest {what}s below it:"); [print(f"  {len(x)}  {x}") for x in l[:3]]
    print(f"RESULT INFO room for a directory of {limit - 1 - len(l[0])} characters by the longest {what} ({len(l[0])}, limit {limit})")
top = 0
for r, d, f in os.walk(os.path.join(root, "build")):
    for x in f:
        if x == "build.ninja":
            for line in open(os.path.join(r, x), encoding="utf-8", errors="replace"):
                m = re.match(r"\s+(COMMAND|command) = (.*)", line)
                if m and len(m.group(2)) > top: top = len(m.group(2)); first = m.group(2)[:120]
print("RESULT INFO longest command in build.ninja:", top, "characters of 32767:", first if top else "")
