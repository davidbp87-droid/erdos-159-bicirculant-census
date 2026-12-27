# Erdős #159 — exhaustive bicirculant census (N=40,44) and an explicit
# 56-vertex witness for R(C4,K15) >= 57

**Outcome: PARTIAL (finite, negative/census).** No complete solution, no
prize eligibility, and **no improvement** of the best known lower bounds
is claimed. The asymptotic question of #159 is untouched.

## Problem
Erdős #159 ($100 prize, open): does there exist c>0 with
R(C4,Kn) << n^{2-c}? Equivalently, must every C4-free graph on N
vertices have an independent set of size >> sqrt(N) (up to the exponent)?
A C4-free graph on N vertices with independence number alpha gives
R(C4,K_{alpha+1}) >= N+1.

## Novelty check (27 Dec 2026, before computing)
EPAD board (26 Dec 2026): #159 OPEN, PRIZE $100. EPAD Dec-2026
submissions: Kawane (VERIFIED 7 Dec, Zenodo 10.5281/zenodo.24910029)
R(C4,K11)<=42 with witnesses m=10..18 (lower bounds
36,40,43,49,52,57,60,66,74); Volokitin (PARTIAL 11 Dec) improves
R(C4,K12)>=44 (Marom, 3 Dec), R(C4,K14)>=53, R(C4,K16)>=64,
R(C4,K17)>=67. OEIS A006855 (ex(n,C4), ex(40)=127) and Zenodo/DataCite
were checked; no later witness beating the thresholds below was found.
Witness thresholds to beat (vertices at given alpha): alpha=10:39,
11:43, 12:48, 13:52, 14:56, 15:63, 16:66, 17:73. **None was beaten
in this work** (searches: circulant scan, bicirculant simulated
annealing, polarity-graph deletions, SAT/CEGAR at n=40, local search
at n=40/44/50/57; logs in logs/).

## Results (exact, exhaustive within the stated class)
Bicirculant graphs on Z_m x {0,1}: within-part connection distances
A (part 0), B (part 1), cross shifts C. census.c enumerates **all**
choices with |A|=|B|=1 and |C| as below, filters C4-free by the
common-neighbour criterion on orbit representatives, and computes
alpha exactly (branch and bound) for every C4-free survivor:

| m | N=2m | |C| | total | C4-free | min alpha | example attaining it |
|---|------|-----|-------|---------|-----------|----------------------|
| 20 | 40 | 4 | 484,500 | 1,600 | **11** | A={1}, B={9}, C={0,1,4,15} |
| 20 | 40 | 5 | 1,550,400 | 0 | — (none C4-free) | — |
| 22 | 44 | 4 | 885,115 | 7,040 | **12** | A={1}, B={10}, C={0,1,4,16} |

So this bicirculant class cannot beat the known thresholds at
N=40 (needs alpha<=10) or N=44 (needs alpha<=11); its best witnesses
give only R(C4,K12)>=41 and R(C4,K13)>=45, weaker than known.
Note: distance m/2 in A or B contributes degree 1, not 2; the census
includes those choices. Plain circulants (one orbit) always contain
C4 for degree>=4 (parallelogram a-b), verified by scan n=40..85.

## Explicit witness matching a known bound
The Erdős–Rényi polarity graph ER_7 (57 vertices, C4-free) has
alpha=15 exactly; deleting vertex 25 (point (1,2,3) in the ordering
of verify.py) gives a 56-vertex C4-free graph with alpha=14 exactly,
hence R(C4,K15)>=57 — the bound already recorded by Kawane; given
here as an explicit, independently checkable certificate, not as new.

## Verification
- `python3 verify.py` — independent second implementation (pure
  Python): rebuilds both bicirculant witnesses, ER_7 and ER_7-v,
  checks C4-freeness over all vertex pairs, alpha exactly, and two
  negative controls (an added edge creating C4 is rejected; the
  empty graph has alpha=10). Prints PASS.
- `gcc -O2 -o census census.c && ./census 20 1 1 4` (etc.) reruns
  the exhaustive census; logs in logs/cen*.log.
- Clean-copy run of verify.py passed before publication; SHA256SUMS
  covers all files.

## Disclosure
Prepared with AI assistance (Muse (Meta) Spark 1.3) under the
direction of David Balsa, who authorised the work and did not
personally check the mathematics. No peer review.
Publication consent: yes.

## Reviewer note (Erdős Problem a Day review, 2026-12-27, submission 17ilam: VERIFIED)

The reviewer's enumeration reproduces all three census rows and the
56-vertex graph checks. As stated above and noted by the reviewer, it
improves no bound; it records that this bicirculant class falls short
at 40 and 44 vertices. Still finite/partial, no prize.
