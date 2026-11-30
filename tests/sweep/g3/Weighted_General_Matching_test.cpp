#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Weighted_General_Matching.cpp"
mt19937 rng(19);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    int cases = 0;
    for (int it = 0; it < 20000; it++) {
        int n = it % 10 == 0 ? rnd(9, 12) : rnd(1, 8), m = rnd(0, n * (n - 1) / 2 + 3);
        bool big = rnd(0, 9) == 0;
        Weighted_General_Matching M(n);
        vector<vector<ll>> W(n + 1, vector<ll>(n + 1, 0));
        for (int i = 0; i < m; i++) {
            int u = rnd(1, n), v = rnd(1, n); ll w = big ? (ll)1e12 + rnd(0, 5) : rnd(-1, 6);
            M.add_edge(u, v, w);
            if (u != v && w > 0) W[u][v] = W[v][u] = max(W[u][v], w);
        }
        vector<ll> dp(1 << n, 0);
        for (int mask = 1; mask < (1 << n); mask++) {
            int i = __builtin_ctzll(mask); int r = mask ^ (1LL << i);
            dp[mask] = dp[r];
            for (int j = 0; j < n; j++) if ((r >> j & 1) && W[i + 1][j + 1] > 0) dp[mask] = max(dp[mask], dp[r ^ (1LL << j)] + W[i + 1][j + 1]);
        }
        auto [w, c] = M.solve();
        if (w != dp[(1 << n) - 1]) { printf("bad n %lld got %lld exp %lld\n", n, w, dp[(1 << n) - 1]); return 1; }
        ll s = 0; int pc = 0;
        for (int v = 1; v <= n; v++) { int p = M.match[v]; if (p) { assert(p >= 1 && p <= n && p != v && M.match[p] == v && W[v][p] > 0); if (v < p) s += W[v][p], pc++; } }
        assert(s == w && pc == c);
        auto P = M.pairs(); assert((int)P.size() == c);
        for (auto [u, v] : P) assert(u < v && M.match[u] == v);
        cases++;
    }
    printf("ok %lld\n", cases);
}
