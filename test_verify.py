#!/usr/bin/env python3
"""Cross-check verify.cycle_mask against brute-force permutation enumeration
on random small graphs, and run negative controls on the witness file."""
import itertools, random, subprocess, sys
sys.argv = ["verify.py", "witnesses.tsv"]
import verify

def brute(edges, n):
    adj = [[False]*n for _ in range(n)]
    for u, v in edges:
        adj[u][v] = adj[v][u] = True
    mask = 0
    for L in range(3, n+1):
        if any(all(adj[p[i]][p[(i+1) % L]] for i in range(L))
               for p in itertools.permutations(range(n), L)):
            mask |= 1 << (L-3)
    return mask

rng = random.Random(7); tested = 0
for n in range(3, 9):
    pairs = [(i, j) for i in range(n) for j in range(i+1, n)]
    for _ in range(200):
        edges = [p for p in pairs if rng.random() < 0.4]
        assert verify.cycle_mask(edges, n) == brute(edges, n), (n, edges)
        tested += 1
print(f"brute-force cross-check OK: {tested} random graphs, n=3..8")

lines = open("witnesses.tsv").read().splitlines()[:50]
m, s, e = lines[0].split("\t")
bad_cases = {
    "flipped mask bit": [f"{int(m,16)^1:x}\t{s}\t{e}"] + lines[1:],
    "duplicate mask": lines + [lines[0]],
    "19 bit cleared": [f"{int(m,16)&~(1<<16):x}\t{s}\t{e}"] + lines[1:],
    "edge removed": [f"{m}\t{s}\t" + ",".join(e.split(",")[:-1])] + lines[1:],
}
for name, ls in bad_cases.items():
    open("/tmp/wbad.tsv", "w").write("\n".join(ls) + "\n")
    r = subprocess.run([sys.executable, "verify.py", "/tmp/wbad.tsv"],
                       capture_output=True, text=True)
    assert r.returncode != 0, name
    print(f"negative control OK (rejected): {name}")
print("ALL TESTS PASS")
