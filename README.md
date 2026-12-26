# Property O for k = 4: f(4) ≤ 52

An oriented 4-uniform hypergraph (4-digraph) is a set of ordered 4-tuples (a, b, c, d) of distinct
vertices, with at most one tuple on each underlying 4-set. A tuple is *consistent* with a linear
order < of the vertices if a < b < c < d. The hypergraph has **Property O** if every linear order of
its vertex set is consistent with at least one tuple. Let f(k) be the minimum number of tuples of a
k-uniform hypergraph with Property O (Duffus, Kay and Rödl).

**Result.** The 4-digraph in [`f4_52.txt`](f4_52.txt), on the 8 vertices 1..8, has 52 tuples on 52
distinct 4-sets and has Property O. Hence

    f(4) ≤ 52,

improving the previous upper bound f(4) ≤ 60 given by the general construction of Kronenberg,
Kusch, Lamaison, Micek and Tran, (⌊k/2⌋ + 1)·k! − ⌊k/2⌋·(k − 1)! = 72 − 12 = 60 for k = 4.
The lower bound f(4) ≥ 4! + 1 = 25 is unchanged.

**Vertices.** The example has only 8 vertices, so the minimum number n(4) of vertices of an oriented
4-graph with Property O satisfies n(4) ≤ 8. Since C(6,4) = 15 < 25 tuples are too few, n(4) ≥ 7.
Whether 7 vertices suffice is open (short local searches and SAT runs on 7 vertices found no example
and no proof of impossibility).

## Check it

    python3 verify.py f4_52.txt

The script (standard library only) checks the format, that no two tuples share a 4-set, and all
8! = 40 320 orders by brute force. It prints `orders with no consistent tuple: 0`.

## How it was found

A weighted swap local search for a cover of all n! orders by oriented 4-tuples ([`search.cpp`](search.cpp)),
with tabu and weights on uncovered orders. The same program finds 10-edge 3-digraphs with
Property O (f(3) = 10, Barbosa 2026) in seconds. Short runs on 8 vertices with 51 tuples left at
least 6 orders uncovered; whether f(4) ≤ 51 is open.

## Sources

- D. Duffus, B. Kay, V. Rödl, The minimum number of edges in uniform hypergraphs with property O,
  Combin. Probab. Comput. 27 (2018) 531–538, arXiv:1608.06621.
- G. Kronenberg, C. Kusch, A. Lamaison, P. Micek, T. Tran, A note on the minimum number of edges in
  hypergraphs with property O, European J. Combin. 81 (2019) 172–177, arXiv:1703.09767.
- R. P. Barbosa, The minimum number of edges in 3-digraphs with Property O, arXiv:2612.16926 (2026),
  which proves f(3) = 10 and asks for f(4).
- Z. Xu, An asymptotically tight upper bound for Property O, arXiv:2612.34718 (2026).

A search of the works citing these papers (December 2026) found no upper bound below 60 for k = 4.

## Author

Cyrus White (whiteshade15), December 2026. Found with AI assistance (Claude).

MIT License.
