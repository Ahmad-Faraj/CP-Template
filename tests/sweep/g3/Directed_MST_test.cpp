#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Directed_MST.cpp"
mt19937 rng(14);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    int cases = 0, neg = 0;
    for (int it = 0; it < 20000; it++) {
        int n = rnd(1, 5), m = rnd(0, 9);
        bool big = rnd(0, 5) == 0;
        Directed_MST d(n);
        vector<array<int, 3>> E;
        for (int i = 0; i < m; i++) {
            int u = rnd(1, n), v = rnd(1, n), w = big ? rnd(-1, 1) * (ll)1e17 + rnd(-3, 3) : rnd(-3, 3);
            d.add_edge(u, v, w, i), E.push_back({u, v, w});
        }
        int root = rnd(1, n);
        // brute
        vector<vector<int>> in(n + 1);
        for (int i = 0; i < m; i++) if (E[i][0] != E[i][1] && E[i][1] != root) in[E[i][1]].push_back(i);
        ll best = LLONG_MAX; vector<int> ch(n + 1, -1);
        function<void(int)> rec = [&](int v) {
            if (v > n) {
                // check all reach root
                for (int x = 1; x <= n; x++) { int y = x, steps = 0; while (y != root && steps <= n) y = E[ch[y]][0], steps++; if (y != root) return; }
                ll s = 0; for (int x = 1; x <= n; x++) if (x != root) s += E[ch[x]][2];
                best = min(best, s); return;
            }
            if (v == root) { rec(v + 1); return; }
            for (int i : in[v]) { ch[v] = i; rec(v + 1); }
        };
        rec(1);
        ll exp = best == LLONG_MAX ? -1 : best;
        ll got = d.solve(root);
        if (exp == -1) { if (got != -1) { printf("bad got %lld exp -1\n", got); return 1; } neg++; cases++; continue; }
        if (got != exp) { printf("bad got %lld exp %lld n %lld root %lld\n", got, exp, n, root); for (auto e : E) printf("%lld %lld %lld\n", e[0], e[1], e[2]); return 1; }
        assert(d.par[root] == root);
        ll s = 0;
        for (int v = 1; v <= n; v++) if (v != root) {
            int id = d.par_id[v]; assert(id >= 0 && id < m && E[id][1] == v && E[id][0] == d.par[v]); s += E[id][2];
            int y = v, st = 0; while (y != root && st <= n) y = d.par[y], st++; assert(y == root);
        }
        assert(s == got);
        cases++;
    }
    printf("ok %lld (unreachable %lld)\n", cases, neg);
}
