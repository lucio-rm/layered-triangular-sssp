# layered-triangular-sssp

Exact $\Theta(N)$ two-pass dynamic programming for Single-Source Shortest Paths (and Minimum Simple Paths under arbitrary real weights) on **layered triangular digraphs with bidirectional intra-layer edges**.

> **Scope note:** The underlying graph is **not** a DAG—each layer $i$ induces a bidirectional path (a strongly connected component with 2-cycles), while inter-layer edges form a DAG of SCCs. Linear time $\Theta(N)$ for planar non-negative graphs is already implied by Henzinger et al. (1997); this repository provides a self-contained formalization, a decoupled $L/R$ extension for negative-weight simple paths, 4-bit exact path reconstruction, and C++20 benchmarks against binary-heap Dijkstra and Dial's algorithm.

## Key Properties
- **Time complexity:** $\Theta(N) = \Theta(n^2)$ where $n$ is the number of layers and $N = n(n+1)/2$ is the vertex count.
- **Memory & Reconstruction:** $O(n)$ active DP rows + $0.5N$ bytes (4-bit packed flags in C++20) producing $O(n)$ run-length path encoding `(row, enter_col, exit_col)`, immune to floating-point rounding and zero-weight cycles.
- **Arbitrary weights (simple paths):** Decoupled `In -> L` and `In -> R` sweeps solve minimum-weight simple paths in $\Theta(N)$ even with negative cycles (verified against exhaustive DFS oracle for $n \le 6$).

## Quick Verification (Gate A)
```bash
python3 tests/verify_v2.py
