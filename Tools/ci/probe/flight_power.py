"""usage: flight_power.py folder 10x-seeds

How large a difference between two groups of flights does the permutation test find? And what are the differences of the means?"""
import itertools, pathlib, sys, numpy as np
R = pathlib.Path(sys.argv[1]); rng = np.random.default_rng(3); GRID = np.arange(-1, 38, 0.02)
load = lambda n: np.stack([np.load(f, allow_pickle=False)["truth"] for f in sorted((R / n).glob("*.npz"))])
def p_value(A, B, runs=400):
    X = np.concatenate([A, B]); na, n = len(A), len(X); D = np.sqrt(((X[:, None] - X[None]) ** 2).sum(2).mean(2)); every = np.arange(n)
    def e(i): j = np.setdiff1d(every, i); return 2 * D[np.ix_(i, j)].mean() - D[np.ix_(i, i)].mean() - D[np.ix_(j, j)].mean()
    f = e(every[:na]); return (1 + sum(e(rng.permutation(n)[:na]) >= f - 1e-12 for _ in range(runs))) / (runs + 1)
S = sys.argv[2]; names = sorted(f.name[:-len(S) - 1] for f in R.glob(f"*-{S}")); g = {k: load(f"{k}-{S}") for k in names}; N = min(map(len, g.values())); pool = np.concatenate(list(g.values())); print("flights", {k: v.shape for k, v in g.items()})
hover = (GRID > 8) & (GRID < 24)
for a, b in itertools.combinations(names, 2):
    d = g[b][:, :, hover].mean(2) - g[a][:, :, hover].mean(2)
    m, s = d.mean(0), d.std(0, ddof=1) / np.sqrt(len(d)); print(f"{b:8} - {a:8} mean position in the hover, same seed: x {m[0]*100:+.1f} +- {s[0]*100:.1f} cm, y {m[1]*100:+.1f} +- {s[1]*100:.1f} cm, z {m[2]*100:+.2f} +- {s[2]*100:.2f} cm")
for name, shift in (("offset in x", lambda s: np.array([s, 0, 0])[:, None] * np.ones(len(GRID))), ("offset in z", lambda s: np.array([0, 0, s])[:, None] * np.ones(len(GRID)))):
    for s in (0.02, 0.05, 0.1, 0.15):
        hits = 0
        for _ in range(60): i = rng.permutation(len(pool)); hits += p_value(pool[i[:N]], pool[i[N:2 * N]] + shift(s), 200) < 0.05
        print(f"{name} of {s*100:.0f} cm: found in {hits} of 60", flush=True)
hits = sum(p_value(pool[(i := rng.permutation(len(pool)))[:N]], pool[i[N:2 * N]], 200) < 0.05 for _ in range(100)); print("no difference: a false alarm in", hits, "of 100")
