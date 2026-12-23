#!/usr/bin/env python3
"""Independent verifier: recompute the cycle-length set of every witness
graph in witnesses.tsv by depth-first enumeration of simple cycles
(each cycle counted from its smallest vertex), check the recorded mask,
that 19 is in the set, and that all masks are distinct.
Usage: python3 verify.py [witnesses.tsv] [--limit K]
"""
import sys, time
path = sys.argv[1] if len(sys.argv) > 1 else "witnesses.tsv"
limit = None
if "--limit" in sys.argv:
    limit = int(sys.argv[sys.argv.index("--limit") + 1])

def cycle_mask(edges, n=19):
    adj = [[] for _ in range(n)]
    for u, v in edges:
        adj[u].append(v); adj[v].append(u)
    mask = 0
    # iterative DFS of simple paths starting at s, visiting only vertices > s
    for s in range(n):
        stack = [(s, 1 << s, 1)]
        while stack:
            v, vis, depth = stack.pop()
            for w in adj[v]:
                if w == s:
                    if depth >= 3:
                        mask |= 1 << (depth - 3)
                elif w > s and not (vis >> w) & 1:
                    stack.append((w, vis | (1 << w), depth + 1))
    return mask

def main():
    t0 = time.time(); seen = set(); count = 0
    with open(path) as f:
        for line in f:
            line = line.strip()
            if not line:
                continue
            mask_s, src, es = line.split("\t")
            mask = int(mask_s, 16)
            edges = []
            for tok in es.split(","):
                u, v = tok.split("-"); u, v = sorted((int(u), int(v)))
                assert 0 <= u < v < 19, (u, v)
                edges.append((u, v))
            assert len(set(edges)) == len(edges), "duplicate edge"
            got = cycle_mask(edges)
            assert got == mask, f"mask mismatch: recorded {mask:x} recomputed {got:x} src={src}"
            assert mask >> 16 & 1, "19 not in cycle set"
            assert mask not in seen, "duplicate mask"
            seen.add(mask); count += 1
            if limit and count >= limit:
                break
    print(f"OK {count} witness graphs, all masks distinct, all contain 19, "
          f"all recomputed exactly ({time.time()-t0:.1f}s)")
    print(f"Hence f(19) >= f(18) + {count} >= 21342 + {count} = {21342+count},")
    print("using the verified lower bound f(18) >= 21342 (see README) and padding")
    print("18-vertex graphs with an isolated vertex (cycle sets not containing 19).")

if __name__ == "__main__":
    main()
