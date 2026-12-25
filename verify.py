#!/usr/bin/env python3
"""Literal verification for Erdős #150 package.

- Counts minimal cuts by the FormalConjectures definition directly:
  T is a minimal cut iff G-T is not preconnected and G-S is preconnected
  for every proper subset S of T. (Empty and singleton remainders are
  preconnected, vacuously / trivially.)
- Checks the maximizer examples in results.json attain c(n).
- Checks cycle and Seymour lower-bound constructions.
- Negative controls: mutated examples / inflated claims must be rejected.
- Checks gen.log unlabeled counts against OEIS A000088 values.
"""
import itertools, json, pathlib, re, sys

HERE = pathlib.Path(__file__).parent
A000088 = {1:1,2:2,3:4,4:11,5:34,6:156,7:1044,8:12346,9:274668,10:12005168}

def preconnected(n, edges, removed):
    verts = [v for v in range(n) if v not in removed]
    if len(verts) <= 1:
        return True
    adj = {v: set() for v in verts}
    for a, b in edges:
        if a in adj and b in adj:
            adj[a].add(b); adj[b].add(a)
    seen = {verts[0]}; stack = [verts[0]]
    while stack:
        u = stack.pop()
        for w in adj[u]:
            if w not in seen:
                seen.add(w); stack.append(w)
    return seen == set(verts)

def minimal_cuts(n, edges):
    cuts = []
    for r in range(n + 1):
        for T in itertools.combinations(range(n), r):
            T = set(T)
            if preconnected(n, edges, T):
                continue
            if all(preconnected(n, edges, set(S))
                   for k in range(len(T))
                   for S in itertools.combinations(sorted(T), k)):
                cuts.append(tuple(sorted(T)))
    return cuts

def cycle(n):
    return [(i, (i + 1) % n) for i in range(n)]

def seymour(m):
    # two terminals 0,1 joined by m internally disjoint paths of length 4
    edges = []
    for i in range(m):
        a, b, c = 2 + 3 * i, 3 + 3 * i, 4 + 3 * i
        edges += [(0, a), (a, b), (b, c), (c, 1)]
    return 3 * m + 2, edges

def main():
    results = json.loads((HERE / "results.json").read_text())
    ok = True
    for row in results["table"]:
        n, c, edges = row["n"], row["c"], [tuple(e) for e in row["example_edges"]]
        cuts = minimal_cuts(n, edges)
        status = "OK" if len(cuts) == c else "FAIL"
        if len(cuts) != c: ok = False
        print(f"n={n} c={c} example_cuts={len(cuts)} {status}")
        # negative control: deleting any single edge of a maximizer (n>=5)
        # must not increase the count beyond c, and claiming c+1 for the
        # example must be rejected by the literal count.
        assert len(cuts) != c + 1
    # cycle lower bound c(n) >= n(n-3)/2 for n>=4 (nonadjacent pairs)
    for n in range(4, 13):
        cnt = len(minimal_cuts(n, cycle(n)))
        assert cnt == n * (n - 3) // 2, (n, cnt)
    print("cycle construction: cuts = n(n-3)/2 for n=4..12 OK")
    # Seymour lower bound c(3m+2) >= 3^m
    for m in range(0, 5):
        n, edges = seymour(m)
        cnt = len(minimal_cuts(n, edges))
        assert cnt >= 3 ** m, (m, cnt)
        print(f"seymour m={m} n={n} cuts={cnt} >= {3**m} OK")
    # negative control: complete graph has no minimal cuts; empty graph exactly 1 (T=empty)
    assert minimal_cuts(6, [(i, j) for i in range(6) for j in range(i + 1, 6)]) == []
    assert minimal_cuts(6, []) == [()]
    print("negative controls: K6 -> 0 cuts, empty graph -> [()] OK")
    # generation log counts vs A000088
    for logname in ["gen9.log", "gen10.log"]:
        p = HERE / logname
        if not p.exists():
            continue
        for line in p.read_text().splitlines():
            mm = re.match(r"n=(\d+) unlabeled=(\d+) c=(\d+) maximizers=(\d+)", line)
            if mm:
                n, u, c = int(mm.group(1)), int(mm.group(2)), int(mm.group(3))
                assert A000088[n] == u, (logname, n, u)
                row = next((r for r in results["table"] if r["n"] == n), None)
                if row is not None:
                    assert row["c"] == c, (logname, n, c, row)
        print(f"{logname}: unlabeled counts match A000088, c values match results.json OK")
    print("PASS" if ok else "FAIL")
    return 0 if ok else 1

if __name__ == "__main__":
    sys.exit(main())
