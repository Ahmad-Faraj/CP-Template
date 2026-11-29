// Chromatic Number: the fewest colours for the nodes of a small graph so that no edge joins two
//                   equal colours (inclusion-exclusion over independent sets).
// Use when: n <= ~20 and "minimum number of groups / days / frequencies so that conflicting
//           items are apart", "can the graph be k-coloured".
// Usage: Chromatic_Number g(n); g.add_edge(u, v); int k = g.solve(); bool ok = g.colorable(k);
// Handles: n = 0 (answer 0), no edges (answer 1), self loops (no colouring: solve() returns -1),
//          multi-edges.
// Time: solve O(n * 2^n); colorable(k) O(2^n log k); memory O(2^n)
// Indexing: 1-based nodes 1..n
// Note: exact counts are taken mod two primes; a false "not colourable" needs both to vanish
//       (never seen in practice). Gives the number only, not a colouring.

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Chromatic_Number {
    int n;
    vector<int> adj; // adj[u] bitmask of neighbours, 0-based bits
    bool loop = false;

    Chromatic_Number(int n) : n(n), adj(n, 0) {}

    void add_edge(int u, int v) {
        u--, v--;
        if (u == v) loop = true;
        adj[u] |= 1 << v;
        adj[v] |= 1 << u;
    }

    // f(k) = sum over S of (-1)^(n - |S|) * ind(S)^k  ( > 0 iff k-colourable ), for each mod
    vector<vector<ll>> ind_cache;
    void prepare() {
        if (!ind_cache.empty()) return;
        const ll mods[2] = {1000000007LL, 998244353LL};
        int N = 1 << n;
        vector<ll> ind(N);
        ind[0] = 1; // ind[S] = number of independent subsets of S
        for (int S = 1; S < N; S++) {
            int u = __builtin_ctz((unsigned)S);
            ind[S] = ind[S ^ (1 << u)] + ind[(S ^ (1 << u)) & ~adj[u]];
        }
        for (int t = 0; t < 2; t++) {
            vector<ll> v(N);
            for (int S = 0; S < N; S++) v[S] = ind[S] % mods[t];
            ind_cache.push_back(v);
        }
    }

    bool colorable(int k) {
        if (loop) return false;
        if (n == 0) return true;
        if (k <= 0) return false;
        prepare();
        const ll mods[2] = {1000000007LL, 998244353LL};
        int N = 1 << n;
        for (int t = 0; t < 2; t++) {
            ll md = mods[t], f = 0;
            for (int S = 0; S < N; S++) {
                ll b = ind_cache[t][S], p = 1;
                for (int e = k; e; e >>= 1, b = b * b % md)
                    if (e & 1) p = p * b % md;
                bool neg = (n - __builtin_popcount((unsigned)S)) & 1;
                f = (f + (neg ? md - p : p)) % md;
            }
            if (f) return true;
        }
        return false;
    }

    int solve() { // -1 if a self loop makes colouring impossible
        if (loop) return -1;
        if (n == 0) return 0;
        prepare();
        const ll mods[2] = {1000000007LL, 998244353LL};
        int N = 1 << n, best = n;
        for (int t = 0; t < 2; t++) {
            ll md = mods[t];
            vector<ll> pw(N, 1); // pw[S] = ind(S)^k, raised one step per k
            for (int k = 1; k < best; k++) {
                ll f = 0;
                for (int S = 0; S < N; S++) {
                    pw[S] = pw[S] * ind_cache[t][S] % md;
                    bool neg = (n - __builtin_popcount((unsigned)S)) & 1;
                    f += neg ? md - pw[S] : pw[S];
                }
                if (f % md) { best = k; break; }
            }
        }
        return best;
    }
};
