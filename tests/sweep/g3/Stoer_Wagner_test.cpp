#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Stoer_Wagner.cpp"
mt19937 rng(17);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    int cases = 0;
    for (int it = 0; it < 20000; it++) {
        int n = rnd(2, 8), m = rnd(0, 16);
        bool big = rnd(0, 9) == 0;
        Stoer_Wagner sw(n);
        vector<vector<ll>> W(n + 1, vector<ll>(n + 1, 0));
        for (int i = 0; i < m; i++) { int u = rnd(1, n), v = rnd(1, n); ll w = big ? (ll)5e16 + rnd(0, 3) : rnd(0, 4); sw.add_edge(u, v, w); if (u != v) W[u][v] += w, W[v][u] += w; }
        ll best = LLONG_MAX;
        for (int mask = 1; mask < (1 << n) - 1; mask++) {
            ll c = 0; for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if ((mask >> i & 1) && !(mask >> j & 1)) c += W[i + 1][j + 1];
            best = min(best, c);
        }
        auto [cut, side] = sw.min_cut();
        if (cut != best) { printf("bad cut %lld exp %lld\n", cut, best); return 1; }
        set<int> s(side.begin(), side.end());
        assert(s.size() == side.size() && !s.empty() && (int)s.size() < n);
        ll c = 0; for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) if (s.count(i) && !s.count(j)) c += W[i][j];
        assert(c == cut);
        cases++;
    }
    printf("ok %lld\n", cases);
}
