#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Chromatic_Number.cpp"
mt19937 rng(9);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    int cases = 0;
    for (int it = 0; it < 4000; it++) {
        int n = rnd(0, 7), m = n ? rnd(0, 18) : 0;
        Chromatic_Number g(n);
        vector<pair<int, int>> E; bool loop = false;
        for (int i = 0; i < m; i++) { int u = rnd(1, n), v = rnd(1, n); if (u == v && rnd(0, 4)) continue; if (u == v) loop = true; g.add_edge(u, v), E.push_back({u, v}); }
        int exp = -1;
        if (!loop) for (int k = 0; k <= n && exp < 0; k++) { // brute k-colouring
            vector<int> c(n + 1, 0); bool found = false;
            int tot = 1; for (int i = 0; i < n; i++) tot *= k;
            if (n == 0) found = true;
            for (int x = 0; x < tot && !found; x++) {
                int y = x; for (int v = 1; v <= n; v++) c[v] = y % k, y /= k;
                bool ok = true; for (auto [u, v] : E) if (c[u] == c[v]) ok = false;
                if (ok) found = true;
            }
            if (found) exp = k;
        }
        int got = g.solve();
        if (got != exp) { printf("bad n %lld got %lld exp %lld\n", n, got, exp); return 1; }
        for (int k = 0; k <= n + 1; k++) if (g.colorable(k) != (exp >= 0 && k >= exp)) { printf("col n %lld k %lld exp %lld got %d\n", n, k, exp, (int)g.colorable(k)); return 1; }
        assert(g.colorable((ll)1e18) == (exp >= 0));
        cases++;
    }
    { Chromatic_Number g(20); for (int i = 1; i <= 20; i++) for (int j = i + 1; j <= 20; j++) g.add_edge(i, j); assert(g.solve() == 20); }
    { Chromatic_Number g(20); for (int i = 1; i <= 20; i++) g.add_edge(i, i % 20 + 1); assert(g.solve() == 2); }
    { Chromatic_Number g(19); for (int i = 1; i <= 19; i++) g.add_edge(i, i % 19 + 1); assert(g.solve() == 3); }
    printf("ok %lld\n", cases);
}
