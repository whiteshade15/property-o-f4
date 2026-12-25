"""Check that the oriented 4-graph in f4_52.txt has Property O.

    python3 verify.py [f4_52.txt]

Standard library only. Checks: every line is a 4-tuple of distinct vertices; no two tuples share
the same underlying 4-set; every linear order of the vertex set has some tuple (a,b,c,d) with
a < b < c < d in that order. Brute force over all n! orders (n = 8: 40320 orders, a few seconds).
"""
import itertools, sys

path = sys.argv[1] if len(sys.argv) > 1 else "f4_52.txt"
E = [tuple(map(int, l.split())) for l in open(path) if l.strip() and not l.startswith("#")]
k = 4
assert all(len(e) == k and len(set(e)) == k for e in E), "each line must be 4 distinct vertices"
assert len({frozenset(e) for e in E}) == len(E), "two tuples on the same 4-set"
V = sorted({v for e in E for v in e})
missed = 0
for perm in itertools.permutations(V):
    pos = {v: i for i, v in enumerate(perm)}
    if not any(pos[a] < pos[b] < pos[c] < pos[d] for a, b, c, d in E):
        missed += 1
print(f"{len(E)} tuples on {len(V)} vertices; orders with no consistent tuple: {missed}")
print("PROPERTY O: yes" if missed == 0 else "PROPERTY O: NO")
sys.exit(0 if missed == 0 else 1)
