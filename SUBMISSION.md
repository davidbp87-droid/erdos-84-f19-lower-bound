# Submission text for erdosproblemaday.com (prepared, NOT sent by subagent)

Problem: 84
Claim class: PARTIAL (finite lower bound / explicit witnesses)
Submitter: David Balsa <davidbp87@gmail.com>
Repository: https://github.com/davidbp87-droid/erdos-84-f19-lower-bound

Title: f(19) >= 28,941 for Erdős #84: 7,599 explicit cycle-length sets
containing 19, on top of the verified f(18) >= 21,342

Body:
Let f(n) be the number of distinct cycle-length sets of simple graphs on
n vertices (Erdős #84; the divergence f(n)/2^(n/2) -> infinity is open,
no prize). We give explicit witness graphs on 19 vertices for 7,599
distinct cycle-length sets that contain 19 (witnesses.tsv in the repo:
mask + edge list per graph). Padding graphs on at most 18 vertices with
isolated vertices gives cycle sets inside {3..18}, disjoint from ours,
so f(19) >= f(18) + 7,599. Using the verified lower bound
f(18) >= 21,342 from submission jxdpxt (reviewed 23 Dec 2026; we do not
use the claimed exactness), f(19) >= 28,941.

Method: fan/theta/circulant families (dense circulants exceeding the node
cap discarded) plus seeded random
generators (Hamiltonian cycle with chords, subdivided cores, bipartite
Hamiltonian, two-apex fans, mutations of earlier witnesses, sparse
random graphs), keeping the first witness graph for each new mask.
Graphs whose cycle enumeration exceeded a node cap were discarded.

How to check: `python3 verify.py witnesses.tsv` (stdlib only) recomputes
every graph's cycle-length set by DFS enumeration of simple cycles and
checks the recorded mask, presence of 19, and distinctness of all 7,599
masks. `test_verify.py` cross-checks the verifier against brute-force
permutation enumeration on 1,200 random small graphs and runs negative
controls (corrupted mask / duplicate / cleared 19-bit / removed edge,
all rejected). `./run_all.sh` does a seeded smoke search plus both checks.

Limits: f(19) is not determined; the asymptotic question is untouched.
Novelty checked 23 Dec 2026 against the #84 page/submissions (f(17) and
f(18) claimed, lower bounds verified), OEIS A399654 (to f(16)=5,947) and
web search; no f(19) value or bound found. An exact f(19) computation
would supersede this. No priority claim beyond the witness list.

Tools/AI disclosure: Muse Spark 1.3 produced the search, code and text
at David Balsa's direction and with his authorisation to publish/submit;
he did not personally check the mathematics. Independent verifier
implementation and adversarial self-audit are in the repo
(ADVERSARIAL.md); no human peer review is claimed.
