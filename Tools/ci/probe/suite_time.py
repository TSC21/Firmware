"""usage: suite_time.py build-folder build.log [source-folder]: what the conformance suite of the POSIX layer adds to `make tests`

Without the build folder ("-") only the tests are counted."""
import collections, pathlib, re, sys
build = pathlib.Path(sys.argv[1]); log = re.sub(r"\x1b\[[0-9;]*m", "", pathlib.Path(sys.argv[2]).read_text(errors="replace"))
topics = {"unit-" + f.stem for f in (pathlib.Path(sys.argv[3] if len(sys.argv) > 3 else ".") / "platforms/posix/test/conformance").glob("test_*.cpp")}
tests = re.findall(r"Test\s+#\d+: (\S+) \.+\s*(\S.*?)\s+([\d.]+) sec", log); suite = [t for t in tests if t[0] in topics]
total = lambda rows: sum(float(t[2]) for t in rows)
print(f"RESULT ran {len(tests)} tests in {total(tests):.1f} s; of them the suite: {len(suite)} in {total(suite):.1f} s; not passed: {[t[0] for t in tests if t[1] != 'Passed']}")
print("longest of the suite:", ", ".join(f"{n} {float(s):.1f}" for n, _, s in sorted(suite, key=lambda t: -float(t[2]))[:8]))
if (build / ".ninja_log").exists():
    time, steps = collections.Counter(), collections.Counter()
    for line in (build / ".ninja_log").read_text().splitlines()[1:]:
        start, end, _, output, _ = line.split("\t"); mine = "test/conformance" in output or pathlib.Path(output).name in topics
        time[mine] += (int(end) - int(start)) / 1000; steps[mine] += 1
    print(f"compiler time: suite {time[True]:.0f} s in {steps[True]} steps, everything else {time[False]:.0f} s in {steps[False]} steps")
print("warnings:", len(re.findall(r"warning:", log)), sorted(set(re.findall(r"warning:.*", log)))[:10])
print("\n".join(re.findall(r"^\d+% tests passed.*|^Total Test time.*", log, re.M)))
