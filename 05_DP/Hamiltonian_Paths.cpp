// Hamiltonian Paths: number of paths from s to t that visit every vertex exactly once, in a
// directed multigraph, by bitmask DP; plus a yes/no check with one path.
// Use when: "count routes from city 1 to city n visiting each city once" (CSES 1690 Hamiltonian
// Flights), "is there an order visiting all n <= 20 nodes", TSP-like counting.
// Usage: Hamiltonian_Paths h(n);  h.add_edge(u, v);   // directed; call twice for undirected
//        ll ways = h.count(s, t, mod);                 // default s = 0, t = n - 1, mod 1e9+7
//        vector<int> p = h.find_path(s, t);            // one path s..t, empty if none
// Handles: multi-edges (counted with multiplicity), self-loops (ignored), n = 1 with s == t.
// Time: count O(2^n * n^2) (masks without s skipped) | find_path O(2^n * n^2)
// Indexing: 0-based vertices
// Note: n <= 20, mod < 2^31 (dp is int32). Memory 2^n * n * 4 bytes (80 MB at n = 20).
//       If s == t the answer is 1 when n == 1 and 0 otherwise
//       (for Hamiltonian cycles: sum count(s, u) * edges(u -> s) over u != s).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Hamiltonian_Paths {
    int n;
    vector<vector<ll>> mult;   // mult[u][v] = number of edges u -> v
    Hamiltonian_Paths(int n) : n(n), mult(n, vector<ll>(n, 0)) {}
    void add_edge(int u, int v) {
        if (u != v) mult[u][v]++;
    }

    ll count(int s = 0, int t = -1, ll mod = 1000000007) {
        if (t < 0) t = n - 1;
        if (s == t) return n == 1 ? 1 % mod : 0;
        vector<vector<pair<int, ll>>> in(n);   // in[v] = (u, multiplicity mod)
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++)
                if (mult[u][v]) in[v].push_back({u, mult[u][v] % mod});
        int full = (1 << n) - 1;
        vector<int32_t> dp((size_t)n << n, 0);   // dp[mask * n + v]
        dp[((size_t)1 << s) * n + s] = 1 % mod;
        for (int mask = 1; mask <= full; mask++) {
            if (!(mask >> s & 1)) continue;
            if ((mask >> t & 1) && mask != full) continue;   // t must be last
            for (int v = 0; v < n; v++) {
                if (!(mask >> v & 1) || v == s) continue;
                int prev = mask ^ (1 << v);
                ll acc = 0;
                for (auto [u, c] : in[v])
                    if (prev >> u & 1) acc = (acc + dp[(size_t)prev * n + u] * c) % mod;
                dp[(size_t)mask * n + v] = acc;
            }
        }
        return dp[(size_t)full * n + t];
    }

    vector<int> find_path(int s = 0, int t = -1) {
        if (t < 0) t = n - 1;
        if (s == t) return n == 1 ? vector<int>{s} : vector<int>{};
        int full = (1 << n) - 1;
        vector<int32_t> par((size_t)n << n, -2);   // -2 unreachable, -1 start
        par[((size_t)1 << s) * n + s] = -1;
        for (int mask = 1; mask <= full; mask++) {
            if (!(mask >> s & 1)) continue;
            for (int u = 0; u < n; u++) {
                if (par[(size_t)mask * n + u] == -2) continue;
                if (u == t && mask != full) continue;
                for (int v = 0; v < n; v++)
                    if (!(mask >> v & 1) && mult[u][v]) {
                        size_t id = (size_t)(mask | 1 << v) * n + v;
                        if (par[id] == -2) par[id] = u;
                    }
            }
        }
        if (par[(size_t)full * n + t] == -2) return {};
        vector<int> path;
        for (int mask = full, v = t; v != -1;) {
            path.push_back(v);
            int u = par[(size_t)mask * n + v];
            mask ^= 1 << v, v = u;
        }
        reverse(path.begin(), path.end());
        return path;
    }
};
