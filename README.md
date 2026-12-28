# Erdős #593 — census of obligatory triple systems, labelled n ≤ 10

Finite partial result for Erdős problem #593 ($500): *characterize the
finite 3-uniform hypergraphs occurring in every 3-uniform hypergraph
of chromatic number > ℵ₀.* This package does **not** solve #593 and is
not prize-eligible. The classification itself is due to E. Li
(arXiv:2606.24882, June 2026) and independently S. Petkov (Lean-checked,
unrefereed); it is cited, not reproved or claimed here.

By that classification, a finite triple system is obligatory iff,
after deleting isolated points, (1) it is linear, (2) every
hyperedge-node of its Levi (incidence) graph is incident with a
bridge, and (3) every Berge cycle is even.

## Result

Exact count a(n) of labelled triple systems on n labelled points
(isolated points allowed) satisfying the criterion, split by number
of hyperedges m and by support size. The values n ≤ 9 reproduce the
census verified on Erdős Problem a Day under #1177 (submission
3zic92; 159020 at n = 9). The new value is n = 10:

| n | a(n) |
|---|---:|
| 0 | 1 |
| 1 | 1 |
| 2 | 1 |
| 3 | 2 |
| 4 | 5 |
| 5 | 26 |
| 6 | 121 |
| 7 | 1156 |
| 8 | 12937 |
| 9 | 159020 |
| 10 | **3058001** |

n = 10 by m: 0:1, 1:120, 2:5880, 3:128800, 4:1108800, 5:1814400
(no system on 10 points satisfying the criterion has m ≥ 6).
n = 10 by support: 0:1, 3:120, 5:3780, 6:2100, 7:88200, 8:264600,
9:768250, 10:1930950. Full table in `data/claimed.json`.

Reading a(n) as "obligatory" rests on the cited Li/Petkov
classification; the census itself is a direct enumeration of the
stated criterion and adds no information about #593 beyond it.

## Method and verification

`./run.sh` (C, C++, Python 3 standard library; a few minutes):
- `code/census.c` — backtracking over triples in lex order with
  pair-disjointness (linearity) and monotone pruning: a partial system
  containing an odd Berge cycle, or a hyperedge-node with no incident
  bridge, can never be repaired by adding hyperedges, so the search
  enumerates exactly the systems satisfying the criterion. Bridges by
  DFS lowlink; Berge parity by fundamental cycles (length divisible
  by 4 in the Levi graph). Counts n = 0..10, checked against
  `data/claimed.json`.
- `code/census2.cpp` — second implementation: reverse lex order,
  bridges by deleting each incidence and BFS, Berge cycles by direct
  simple-cycle enumeration. Recounts n = 9 and n = 10.
- `code/verify.py` — third implementation in Python recounting
  n ≤ 8, support/binomial consistency of the whole table
  (a(n) = Σ_s C(n,s)·b(s) with b(s) agreeing across n), and negative
  controls (nonlinear pair, Berge triangle, Fano plane, K4 expansion,
  mutation of the Berge 4-cycle) plus positive controls.

## Novelty check (2026-12-28, before computing and before publishing)

OEIS term search (2, 5, 26, 121, 1156 and 159020; no sequence for this
census located, incl. b-files/Links of neighbouring triple-system
sequences), Zenodo/DataCite, Erdős Problem a Day (#593 submission
88u3mx, adapter only; #1177 submission 3zic92, census n ≤ 9),
teorth/erdosproblems and December 2026 claims: no census at n = 10
located. Negative search, not a proof of priority.

## Disclosure

Search, programs and text were produced by Muse (Meta) Spark 1.3, an
AI system, under the direction of David Balsa. David authorised this
submission and did not personally check the computation. No human
peer review.

Signed: David Balsa <davidbp87@gmail.com>. Consent: yes.
