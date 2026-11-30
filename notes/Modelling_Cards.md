# Modelling Cards

## Flow
- **Max flow = min cut.** After max flow, vertices reachable from `s` in the residual graph = the
  source side; saturated edges from that side to the other = the cut.
- **Choose a side per item (min cut):** item `v` costs `a_v` on side S, `b_v` on side T:
  `s -> v` cap `b_v`, `v -> t` cap `a_v`. Penalty `c` when `u` in S and `v` in T: `u -> v` cap `c`.
  "u in S forces v in S": `u -> v` cap INF.
- **Max closure / project selection:** profit `p_v` (may be negative), "taking u needs v" = `u -> v`
  INF. Positive `p`: `s -> v` cap `p`; negative: `v -> t` cap `-p`. Answer = sum of positives - min cut.
- **Vertex capacity:** split `v` into `v_in -> v_out` with cap `c_v`; edges enter `v_in`, leave `v_out`.
  Vertex-disjoint paths: all splits cap 1. Edge-disjoint paths: all edges cap 1.
- **Lower bounds `l <= f(e) <= r`:** cap `r - l`, `excess[v] += l`, `excess[u] -= l`. New `S'`, `T'`:
  `S' -> v` cap `excess > 0`, `v -> T'` cap `-excess`. Circulation exists iff max flow `S' -> T'`
  saturates all. With source/sink: add `t -> s` INF first; then the flow on `t -> s` is a feasible
  value; for max flow remove that edge and push `s -> t` again.
- **Bipartite (König):** max matching = min vertex cover; max independent set = `V` - matching;
  min edge cover = `V` - matching (no isolated vertices). Min cover vertices: from unmatched left
  vertices walk alternating paths; cover = (left NOT visited) + (right visited).
- **DAG min path cover:** vertex-disjoint = `n` - max matching on (out-copy, in-copy); paths may share
  vertices: take transitive closure first. Dilworth: min chains = max antichain.
- **Assignment / matching with costs:** min cost flow, or Hungarian for dense `n <= 500`.
- **Time layers:** "per day / per step" capacities: copy the graph per time unit, edges `(v, t) -> (v, t+1)`.
- **Hall:** a left set `X` all matchable iff `|N(Y)| >= |Y|` for every `Y` in `X`; deficiency = max(`|Y| - |N(Y)|`).

## 2-SAT
- Variables `x`, literal `!x`. Clause `(a or b)` = edges `!a -> b`, `!b -> a`. Satisfiable iff no `x`
  in the same SCC as `!x`; assignment: `x = true` iff comp[x] comes after comp[!x] in topological order
  (Tarjan: comp[x] < comp[!x] with reverse-topological ids).
- Force `a` true: `(a or a)`, i.e. edge `!a -> a`. `a xor b`: `(a or b)` and `(!a or !b)`.
  `a == b`: `(a or !b)` and `(!a or b)`. `a -> b`: `(!a or b)`.
- **At most one of a group** (size k): prefix variables `p_i` = "some of the first i chosen":
  `x_i -> p_i`, `p_{i-1} -> p_i`, `p_{i-1} -> !x_i`. O(k) clauses instead of O(k^2).
- Typical cues: each item has 2 choices (side / colour / orientation / time slot) and conflicts are
  between pairs. Three choices is NP-hard: look for a different structure.

## Probability and expected value
- **Linearity:** E[sum] = sum E[X_i], even when dependent. Count by indicators: E[#good] = sum P(i good).
- E[#distinct values in k draws from n] = n * (1 - ((n-1)/n)^k).
- E[#fixed points of a random permutation] = 1; E[#records] = H_n; E[#cycles] = H_n.
- **Geometric:** success with probability p each try: E[tries] = 1/p. Coupon collector: n * H_n.
- **Contribution trick:** E[max] = sum_{k>=1} P(max >= k) (non-negative integers).
- **States:** E[v] = c + sum p(v,u) E[u]; on a DAG go backwards; with cycles solve linear equations
  (Gauss) or express E[v] = a_v + b_v * E[start] and solve for E[start].
- Probability of i before j among random order: depends only on the two items (1/2 for symmetric).
- Modular answers: P/Q -> P * Q^{-1} mod p. Keep fractions, never doubles, when the answer is mod p.
- **Expected value of a ratio is not the ratio of expectations.** Variance: E[X^2] - E[X]^2,
  E[X^2] by pairs: sum_i sum_j P(i and j).

## Nim and games
- Normal play, sum of games: XOR of Grundy values; non-zero = first player wins.
- Grundy(v) = mex of the options. Splits into two games: option value = g(a) XOR g(b).
- Misere Nim: like Nim unless all piles <= 1: then first wins iff the count of 1-piles is even.
- Staircase: XOR of odd steps. Moore Nim_k (up to k piles per move): lost iff every bit count is
  divisible by k + 1. Bachet (remove 1..k): n mod (k+1). Lasker (remove or split): 4k+3 <-> 4k+4.
- Wythoff (one pile or both equally): lost iff (floor(k*phi), floor(k*phi) + k).
- Unknown game: brute-force the Grundy table and look for a period
  (`08_Game_Theory/Nim_Variants.cpp` grundy_table + find_period).
- Symmetry strategy: second player mirrors (or first player makes it symmetric, then mirrors).
- Code: `Nim_Variants.cpp`, `Impartial_Games.cpp`, `Wythoff.cpp`, `Games_On_Graph.cpp` (cycles / draws).
