"""Benchmark all structures on identical data and operation sequences."""
import csv, gc, pathlib, platform, random, sys, time, tracemalloc
ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "src"), str(ROOT / "data_scripts")]
from structures import STRUCTURES
from generate_data import generate, load

SIZES = [10000, 25000, 50000, 100000]
SMALL = [4, 8, 16, 32, 64, 128]

def build(cls, recs):
    s = cls()
    for r in recs:
        s.insert(r[:])
    return s

def timed(fn, args):
    t = time.perf_counter()
    for a in args:
        fn(*a)
    return (time.perf_counter() - t) * 1000

def bench(cls, records, extra):
    gc.collect()
    rng = random.Random(7)
    t = time.perf_counter()
    s = build(cls, records)
    row = {"build_ms": (time.perf_counter() - t) * 1000}
    ids = [r[0] for r in records]
    q = [(k,) for k in rng.sample(ids, 1000)]
    row["search_1k_ms"] = timed(s.search, q)
    row["update_1k_ms"] = timed(s.update_status, [(k, "Approved") for (k,) in q])
    row["insert_1k_ms"] = timed(s.insert, [(r[:],) for r in extra])
    row["delete_1k_ms"] = timed(s.delete, q)
    # 10,000 mixed operations: 60% search, 15% update, 15% insert, 10% delete
    live, ops, new = ids[:], [], 0
    for _ in range(10000):
        x = rng.random()
        if x < 0.60:
            ops.append((s.search, (rng.choice(live),)))
        elif x < 0.75:
            ops.append((s.update_status, (rng.choice(live), "Rejected")))
        elif x < 0.90:
            new += 1
            key = 200_000_000 + new
            live.append(key)
            ops.append((s.insert, ([key, "New", "SSC Attestation", "Peshawar", "2026-12-23", "Pending"],)))
        else:
            i = rng.randrange(len(live))
            live[i], live[-1] = live[-1], live[i]
            ops.append((s.delete, (live.pop(),)))
    # the mix runs on a fresh copy so all structures start from the same state
    s = build(cls, records)
    ops = [(getattr(s, f.__name__), a) for f, a in ops]
    t = time.perf_counter()
    for f, a in ops:
        f(*a)
    row["mixed_10k_ms"] = (time.perf_counter() - t) * 1000
    del s, ops
    gc.collect()
    # memory of the structure only (records are allocated before tracing starts)
    copies = [r[:] for r in records]
    tracemalloc.start()
    s = cls()
    for r in copies:
        s.insert(r)
    row["memory_mb"], row["peak_mb"] = (v / 2**20 for v in tracemalloc.get_traced_memory())
    tracemalloc.stop()
    return row

def save(name, rows):
    with open(ROOT / "benchmarks" / name, "w", newline="") as f:
        w = csv.DictWriter(f, rows[0].keys())
        w.writeheader()
        w.writerows(rows)

def run(sizes=SIZES):
    path = ROOT / "data" / "applications.csv"
    if not path.exists():
        generate(100000, path)
    data = load(path)
    extra = [[150_000_000 + i, *data[i][1:]] for i in range(1000)]
    rows = []
    for n in sizes:
        for name, cls in STRUCTURES.items():
            r = {"structure": name, "n": n}
            r.update({k: round(v, 3) for k, v in bench(cls, data[:n], extra).items()})
            rows.append(r)
            print(r)
    save("results.csv", rows)
    small = []
    for n in SMALL:                                   # crossover study
        keys = [random.Random(i).choice(data[:n])[0] for i in range(20000)]
        for name, cls in STRUCTURES.items():
            s = build(cls, data[:n])
            us = min(timed(s.search, [(k,) for k in keys]) for _ in range(3)) / 20
            small.append({"structure": name, "n": n, "search_us": round(us, 3)})
    save("small_n.csv", small)
    (ROOT / "benchmarks" / "machine.txt").write_text(
        f"{platform.platform()}; {platform.machine()}; CPU: {platform.processor() or 'n/a'}; Python {platform.python_version()}")

if __name__ == "__main__":
    run()
