# Erdős #84: a lower bound for f(19) (cycle-length sets)

**Result (partial, finite).** Let f(n) be the number of distinct cycle-length
sets of simple graphs on n vertices (Erdős Problem #84). This package gives
explicit witness graphs on 19 vertices for **7,599 distinct cycle-length sets
that contain 19**. Combined with the previously verified lower bound
f(18) >= 21,342, this gives

    f(19) >= 21,342 + 7,599 = 28,941.

This does not determine f(19) exactly and does not address the asymptotic
question in #84 (whether f(n)/2^(n/2) -> infinity), which remains open.
No prize is attached to #84.

## Why the two counts add

- Padding a graph on at most 18 vertices with isolated vertices to reach
  exactly 19 vertices does not change its cycle-length set, which is then a
  subset of {3, ..., 18} (in particular it does not contain 19). The
  21,342 such sets are from Juan Rusakiewicz's order-18 computation
  (erdosproblemaday.com/submission/jxdpxt, reviewed 23 December 2026):
  the reviewer recomputed every witness graph and verified
  f(18) >= 21,342. We rely on that verified lower bound only, not on the
  claimed exactness f(18) = 21,342, whose upper-bound half was not rerun
  by the reviewer.
- Every witness graph in `witnesses.tsv` here has 19 vertices and a
  cycle-length set containing 19, so none of these sets coincides with a
  padded 18-vertex set. The 7,599 masks in the file are pairwise distinct
  (checked by the verifier).

Hence f(19) >= 21,342 + 7,599 = 28,941.

## Files

- `witnesses.tsv` — one line per mask: `mask_hex <TAB> source <TAB> edges`,
  vertices 0..18, edges `u-v` comma-separated. Bit (l-3) of the mask is set
  iff the graph has a simple cycle of length l (l = 3..19; bit 16 = length 19).
- `verify.py` — independent verifier (Python 3, standard library only).
  Recomputes every graph's cycle-length set by depth-first enumeration of
  simple cycles from their smallest vertex, and checks the recorded mask,
  that 19 is present, and that all masks are distinct.
- `search.cpp` — the search program that produced the witnesses
  (fan / theta / circulant families (dense circulants exceeding the
  enumeration node cap were discarded) plus seeded random
  Hamiltonian-cycle-with-chords, subdivided-core, bipartite, two-apex-fan,
  mutation and sparse-random generators; graphs whose cycle enumeration
  exceeded a node cap were discarded, never recorded).
- `run_all.sh` — builds the search program, reruns a short seeded search
  into a scratch file as a smoke test, and verifies `witnesses.tsv`.
- `ADVERSARIAL.md` — self-audit notes and negative controls.
- `SUBMISSION.md` — submission text prepared for erdosproblemaday.com.

## How to check

    python3 verify.py witnesses.tsv

Expected output: `OK 7,599 witness graphs, ...` and the bound above.

To regenerate/extend the witness list (seeded, appends only new masks):

    g++ -O2 -std=c++17 -o search search.cpp
    ./search SEED TRIALS witnesses.tsv

## Context and novelty caveat

Exact values: f(16) = 5,947 (OEIS A399654, P. Boutarin); f(17) = 11,273
and f(18) = 21,342 claimed by exhaustive computation in December 2026
(erdosproblemaday.com/submission/jb2exp and /submission/jxdpxt; lower
bounds verified by the reviewer, upper bounds not fully rerun). Searches
on 23 December 2026 (erdosproblemaday #84 page and submissions, OEIS
A399654, web search for f(19) cycle sets) found no value or lower bound
for f(19); the exact value is presumably still unknown and may be
computed by others soon, which would supersede this bound. No priority
claim is made beyond the explicit witness list in this repository.

The asymptotic lower-bound question f(n)/2^(n/2) -> infinity remains open;
a November 2026 Zenodo preprint claims f(n) >= 37.18 * 2^(n/2) for
n >= 1024 (not reviewed here). Our finite bound gives
f(19)/2^(19/2) >= 39.97, which is not asymptotic progress.

## Authorship / AI disclosure

Prepared for David Balsa <davidbp87@gmail.com>, who authorised the work
and publication and did not personally check the mathematics. The search,
code and text were produced by Muse Spark 1.3 (AI) with an independent
verifier implementation and adversarial self-audit (see ADVERSARIAL.md).
No human peer review is claimed.
