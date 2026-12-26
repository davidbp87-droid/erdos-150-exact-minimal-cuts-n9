# Erdős Problem #150 — exact c(n) for n ≤ 9

> **Correction / citation update (2026-12-26).** The values were already in OEIS A403216, added 4 December 2026, through n=11 (submission j3a0dc). Any novelty/priority claim for the exact values here is withdrawn; this is an independent confirmation. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


Finite partial result only. Erdős Problem #150 (Erdős–Nešetřil) asks
whether `c(n)^{1/n} -> alpha` for some `alpha < 2`, where `c(n)` is the
maximum number of minimal vertex cuts in an `n`-vertex graph. That was
answered affirmatively by Fomin–Kratsch–Todinca–Villanger (2008) and
independently by Bradač (2024); the current best bounds are
`1.4457 <= alpha <= (1+sqrt(5))/2`. This package does **not** solve or
re-prove #150, does not determine `alpha`, and claims no prize. It
computes the exact finite values `c(n)` for `n <= 9`.

## Definition used

The FormalConjectures definition: `T` is a minimal cut of `G` iff
`G - T` is not preconnected and `G - S` is preconnected for every
proper subset `S` of `T`. (Empty and singleton remainders are
preconnected.) Equivalently, `G - T` is disconnected and `G - (T - t)`
is connected for every `t` in `T`. In particular a disconnected graph
has exactly one minimal cut, `T = empty`, and a complete graph has
none.

## Result

| n | c(n) | unlabeled maximizers | example maximizer (edges) |
|---:|---:|---:|---|
| 2 | 1 | 1 | (empty graph) |
| 3 | 1 | 3 | (empty graph) |
| 4 | 2 | 2 | 0-1 1-2 2-3 |
| 5 | 5 | 1 | 0-1 0-4 1-3 2-3 2-4 (C5) |
| 6 | 9 | 1 | 0-1 0-5 1-2 2-4 3-4 3-5 (C6) |
| 7 | 14 | 1 | 0-1 0-6 1-3 2-4 2-6 3-5 4-5 (C7) |
| 8 | 20 | 1 | 0-1 0-7 1-2 2-4 3-5 3-7 4-6 5-6 (C8) |
| 9 | 28 | 1 | 0-1 0-8 1-2 1-4 2-4 2-7 3-5 3-7 3-8 4-6 5-6 5-8 |

So `c(2..9) = 1, 1, 2, 5, 9, 14, 20, 28`. Note `c(9) = 28` exceeds
the cycle value `9*6/2 = 27`, and the unique (unlabeled) maximizer at
`n = 9` is the 12-edge graph above; for `5 <= n <= 8` the unique
maximizer is the cycle `C_n`, whose minimal cuts are the nonadjacent
vertex pairs, `n(n-3)/2` of them.

## Method

`gen.c` enumerates all unlabeled graphs by canonical augmentation:
from each representative on `n` vertices, add a vertex with every
neighbor subset, and dedupe by canonical form (individualization–
refinement; maximum adjacency encoding over leaf orderings). The
unlabeled counts obtained are `1, 2, 4, 11, 34, 156, 1044, 12346,
274668` for `n = 1..9`, matching OEIS A000088 exactly — a strong check
that the enumeration is complete and duplicate-free. For each
representative, minimal cuts are counted by the equivalent
characterization above (connectivity of every remainder by flood
fill). Computation under `nice -n 10`; the `n <= 9` run takes about
20–70 s depending on host load (`gen9.log`).

## Independent verification

- `brute_labeled.c`: exhaustive labeled enumeration (all `2^(n choose
  2)` graphs) with the literal component definition, `n <= 7`:
  `c = 1, 1, 2, 5, 9, 14`, matching the table.
- `verify.py`: counts minimal cuts by the literal FormalConjectures
  definition (all proper subsets checked) for every example maximizer
  in `results.json`; checks the cycle construction
  (`n(n-3)/2` cuts, `n = 4..12`) and Seymour's construction
  (`c(3m+2) >= 3^m`, `m = 0..4`; actual counts 1, 3, 20, 43, 102);
  negative controls: `K6` has 0 minimal cuts, the empty graph on 6
  vertices has exactly `[()]`, and claiming `c(n)+1` cuts for an
  example is rejected by the literal count; checks `gen9.log`
  unlabeled counts against A000088 and `c` values against
  `results.json`. **PASS.**
- Clean-copy test: package copied to a fresh directory, `./run.sh 9`
  regenerated the table, the labeled cross-check, and the verifier:
  **PASS.**

## Reproduce

    ./run.sh       # exact table n<=9 + labeled cross-check + verifier
    ./run.sh 10    # long run: also n=10 (12,005,168 unlabeled graphs)

## Novelty check (2026-12-25, dated-search caveat)

Checked before computing, and again before packaging: Erdős Problem a
Day submissions/board for #150 (board lists #150 as proved/Lean; no
reader submission found), Zenodo/DataCite title searches for
"Erdos Problem 150" (no December-2026 claim found), OEIS searches by
topic and by the value sequence `1,1,2,5,9,14` (no sequence for `c(n)`
found; hits were unrelated partition-type sequences), and general web
search. Declared prior work: Bradač (arXiv:2409.02974) states that a
search of all graphs on up to 10 vertices yields no construction with
`g(k)^{1/k} > 3^{1/3}` for the two-terminal variant `g`, but publishes
no table of `c(n)` values; December-2026 Lean formalisations of
Seymour's lower bound `3^m <= c(3m+2)` and of the Erdős–Nešetřil
variant exist (Palomar PALOMAR-2026-12-19-000148, registered
2026-12-19; openagentswarms commit b4f5aa3566, accepted 2026-12-08;
solveopenproblems certificates). No published exact table of `c(n)`
was found in these searches; absence in dated searches is not a
priority proof, and strict "untouched by anyone" does not hold for
this problem — it is a solved problem, chosen because no Erdős
Problem a Day submission and no Zenodo December-2026 claim were
located.

## Disclosure

Prepared with Muse Spark 1.3. David Balsa did not personally check
this work. It has not been peer reviewed.
