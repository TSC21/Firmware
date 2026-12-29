"""same.py SAME BIN ETC FOLDER TIMES PLACES [PREFIX...]: each kind of flight TIMES times for each place, eight at a time, with two busy processes more. How many different flights are there of each kind?"""
import collections, os, re, shutil, subprocess, sys, threading, queue, time
same, bin_, etc, folder, times, places, prefix = sys.argv[1], os.path.abspath(sys.argv[2]), os.path.abspath(sys.argv[3]), os.path.abspath(sys.argv[4]), int(sys.argv[5]), sys.argv[6].split(','), sys.argv[7:]
os.makedirs(folder, exist_ok=True); jobs, results, lock, began = queue.Queue(), collections.defaultdict(collections.Counter), threading.Lock(), time.time(); starts, bad = collections.defaultdict(list), []
library = [f for f in (f'{bin_}/libpx4.so', f'{bin_}/libpx4.dylib', f'{bin_}/px4.framework/px4') if os.path.exists(f)]
for i in range(times):
    for flight in ('hover', 'model', 'vtol', 'gnss'):
        for place in places: jobs.put((flight, place))
load = [subprocess.Popen([sys.executable, '-c', 'while True: pass']) for _ in range(2)]
def work(number):
    while True:
        try: flight, place = jobs.get_nowait()
        except queue.Empty: return
        mine = f'{folder}/{number}'; shutil.rmtree(mine, ignore_errors=True)
        try: r = subprocess.run([*prefix, same, place, library[0] if place == 'inside' else f'{bin_}/px4', etc, mine, flight, str(number)], capture_output=True, text=True, errors='replace', timeout=600, stdin=subprocess.DEVNULL); line = re.findall(r'SAME (?:beside|inside) .*', r.stdout); line = line[-1] if line else f'BAD: exit code {r.returncode} {r.stdout[-300:]} {r.stderr[-300:]}'
        except subprocess.TimeoutExpired: line = 'BAD: no end after 600 s'
        with lock:
            m = re.match(r'SAME (\w+) good (\w+) (\w+)', line)
            if m: results[flight][m[3]] += 1; starts[place].append(float(re.search(r'started in (\d+) ms', line)[1])); (results[flight][m[3]] == 1) and print(line, flush=True)
            else: bad.append(line); print(f'{flight} {place}:', line, flush=True)
workers = [threading.Thread(target=work, args=(n,)) for n in range(8)]
for w in workers: w.start()
for w in workers: w.join()
for p in load: p.kill()
for flight, numbers in results.items(): print(f'RESULT {flight}: {sum(numbers.values())} flights ({" and ".join(places)}), {len(numbers)} different {dict(numbers)}')
for place, ms in starts.items(): ms.sort(); print(f'RESULT start {place}: median {ms[len(ms) // 2]:.0f} ms, largest {ms[-1]:.0f} ms, with eight at a time')
print(f'RESULT {len(bad)} bad, {time.time() - began:.0f} s'); shutil.rmtree(folder, ignore_errors=True); sys.exit(bool(bad) or any(len(n) != 1 for n in results.values()) or len(results) != 4)
