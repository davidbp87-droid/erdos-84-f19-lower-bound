# Adversarial self-audit (no independent reviewer was available: depth limit)

Objections considered and how they are resolved:

1. **Mask encoding off by one.** Bit (l-3) for cycle length l, so length 19
   is bit 16. Checked: the fan graph with apex joined only to the path ends
   is a single 19-cycle; its recorded mask is 0x10000, and `verify.py`
   recomputes it. The brute-force cross-check in `test_verify.py`
   (1,200 random graphs on 3..8 vertices, permutation enumeration vs
   `verify.cycle_mask`) pins the encoding at small lengths.

2. **Cycle enumeration missing cycles.** Both enumerators (C++ search,
   Python verifier) enumerate simple paths from the smallest vertex s of
   the cycle through vertices > s and record a cycle when an edge returns
   to s. Every simple cycle has a unique smallest vertex and is found
   (in both directions). The Python verifier is a separate implementation
   (iterative stack, adjacency lists) from the C++ search (recursion,
   bitmask adjacency). Negative controls in `test_verify.py`: flipped
   mask bit, duplicate mask, cleared 19-bit and removed edge are all
   rejected.

3. **Node-cap aborts contaminating the witness list.** In `search.cpp`,
   a graph whose enumeration exceeds the node cap is discarded
   (`consider` returns without recording), except when the mask is already
   full (all lengths 3..19 found), in which case the mask is exact
   regardless of unexplored paths. 1,088 graphs were skipped this way in
   the seed-2 run; none was recorded. In any case `verify.py` recomputes
   every recorded mask with no cap, so a contaminated entry would be
   caught.

4. **Double counting against the 21,342.** Padded 18-vertex graphs have
   cycle sets inside {3..18}; every mask here contains 19. The two
   families of cycle sets are disjoint. Distinctness within
   `witnesses.tsv` is checked by the verifier.

5. **Reliance on the f(18) claim.** Only the lower bound f(18) >= 21,342
   is used. That half was verified by the erdosproblemaday reviewer on
   23 Dec 2026 by recomputing all 21,342 witness graphs
   (submission jxdpxt). The exactness f(18) = 21,342 is NOT used.
   If that lower bound were nevertheless wrong, our unconditional
   statement is: at least 7,599 cycle-length sets containing 19 are
   realised on 19 vertices, so f(19) >= f(18) + 7,599 for the true f(18),
   and in particular f(19) >= 5,947 + 7,599 using OEIS A399654's f(16).

6. **Graphs not simple / wrong vertex count.** Verifier asserts
   0 <= u < v < 19 for every edge and no duplicate edges; vertices are
   0..18 (isolated vertices allowed, though a 19-cycle forces none here).

7. **Novelty.** Searches on 23 Dec 2026 found f(17), f(18) claims but no
   f(19) value or bound. This is a search result, not a proof of priority;
   the README and submission say so, and an exact f(19) computation by
   others (the order-18 author used ~23 CPU-hours) would supersede the
   bound. The witness list itself is the contribution.

8. **Asymptotic overclaim.** None made: the bound is finite, the ratio
   f(19)/2^(19/2) is stated only for scale, and #84's divergence question
   is explicitly left open. No prize attaches to #84.
