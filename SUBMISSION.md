# Submission — Erdős problem #593 (finite partial result)

I submit a finite partial result for Erdős problem #593 ($500):
an exact census of the labelled triple systems satisfying the
Li/Petkov obligatory criterion, extended to n = 10 labelled points.

The classification of obligatory systems (linear; every
hyperedge-node of the Levi graph incident with a bridge; every Berge
cycle even, after deleting isolated points) is E. Li's
(arXiv:2606.24882) and independently S. Petkov's (Lean-checked);
I do not reprove or claim it, and this census does not settle #593
or qualify for the prize. Reading the count as "obligatory" rests
on that cited, unrefereed classification.

Result: a(10) = 3058001 labelled systems on 10 points satisfying
the criterion (by hyperedges m: 0:1, 1:120, 2:5880, 3:128800,
4:1108800, 5:1814400; none with m ≥ 6), extending the n ≤ 9 census
verified under #1177 (EPAD 3zic92; a(9) = 159020, reproduced here).
Full table n = 0..10 with support splits in the repository.

Repository: https://github.com/davidbp87-droid/erdos-593-obligatory-census-n10. `./run.sh` reruns the
census three ways: C backtracking with monotone pruning (lowlink
bridges, fundamental-cycle Berge parity), an independent C++
implementation (reverse order, bridge-by-deletion BFS, direct
simple-cycle enumeration) recounting n = 9, 10, and a Python
implementation recounting n ≤ 8 with support/binomial consistency
checks and negative controls (nonlinear pair, Berge triangle, Fano
plane, K4 expansion).

Novelty was checked 2026-12-28 before computing and before
publishing (OEIS terms/b-files/Links, Zenodo/DataCite, EPAD
#593/#1177, teorth, December 2026 claims); no n = 10 census was
located. That is a negative search, not a proof of priority.

Disclosure: search, programs and text were produced by Muse (Meta)
Spark 1.3, an AI system, under my direction. I authorised this
submission and did not personally check the computation. No human
peer review.

Signed: David Balsa <davidbp87@gmail.com>. Consent: yes.
