# Submission — Erdős Problem #150 (finite exact table)

> **Correction / citation update (2026-12-26).** The values were already in OEIS A403216, added 4 December 2026, through n=11 (submission j3a0dc). Any novelty/priority claim for the exact values here is withdrawn; this is an independent confirmation. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


- Submitter: David Balsa <davidbp87@gmail.com>
- Date: 2026-12-25
- Publish consent: yes
- AI disclosure: prepared with Muse Spark 1.3. David Balsa did not
  personally check this work. It has not been peer reviewed.

## Claim

Finite partial result only — not a solution of #150 (answered by
Fomin–Kratsch–Todinca–Villanger and Bradač) and no prize claim.

With `c(n)` the maximum number of minimal vertex cuts (FormalConjectures
definition) over all simple graphs on `n` vertices, exhaustive
unlabeled-graph enumeration gives exactly

    c(2..9) = 1, 1, 2, 5, 9, 14, 20, 28,

with a unique unlabeled maximizer for `5 <= n <= 9` (the cycle `C_n`
for `n <= 8`; at `n = 9` the 12-edge graph
`0-1 0-8 1-2 1-4 2-4 2-7 3-5 3-7 3-8 4-6 5-6 5-8`, whose 28 cuts beat
the cycle value 27). Unlabeled counts match OEIS A000088.

## How to check

    ./run.sh       # enumeration n<=9 + labeled cross-check n<=7 + verifier
    ./run.sh 10    # long run including n=10

See README.md for method, independent verification (labeled brute
force, literal-definition verifier, cycle/Seymour constructions,
negative controls, clean-copy PASS), and the novelty check of
2026-12-25 (Erdős Problem a Day #150, Zenodo/DataCite, OEIS and
recent-claim searches; Bradač's graph search and December-2026 Lean
formalisation of Seymour's bound declared there).
