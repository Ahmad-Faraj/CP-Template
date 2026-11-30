#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Difference_Constraints.cpp"
mt19937 rng(13);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    int cases = 0, feas = 0;
    const int B = 20;
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 3), m = rnd(0, 6);
        Difference_Constraints dc(n);
        vector<array<int, 3>> C; // x_a - x_b <= c
        for (int i = 0; i < m; i++) {
            int t = rnd(0, 4), a = rnd(1, n), b = rnd(0, n), c = rnd(-3, 3);
            if (t == 0) dc.add_le(a, b, c), C.push_back({a, b, c});
            if (t == 1) dc.add_ge(a, b, c), C.push_back({b, a, -c});
            if (t == 2) dc.add_eq(a, b, c), C.push_back({a, b, c}), C.push_back({b, a, -c});
            if (t == 3) dc.upper(a, c), C.push_back({a, 0, c});
            if (t == 4) dc.lower(a, c), C.push_back({0, a, -c});
        }
        auto okx = [&](vector<int> &x) { for (auto [a, b, c] : C) if (x[a] - x[b] > c) return false; return true; };
        // brute over box with x0 = 0
        vector<int> x(n + 1, 0); bool any = false;
        int s = rnd(0, n), t = rnd(0, n);
        ll best = LLONG_MIN;
        int tot = 1; for (int i = 0; i < n; i++) tot *= 2 * B + 1;
        for (int k = 0; k < tot; k++) {
            int y = k; for (int v = 1; v <= n; v++) x[v] = y % (2 * B + 1) - B, y /= 2 * B + 1;
            if (okx(x)) any = true, best = max(best, x[t] - x[s]);
        }
        bool got = dc.solve();
        assert(got == any);
        if (got) { feas++; assert(dc.x[0] == 0 && okx(dc.x));
            // reachability s -> t in constraint graph (edge b -> a)
            vector<int> r(n + 1, 0); r[s] = 1;
            for (int rep = 0; rep <= n; rep++) for (auto [a, b, c] : C) if (r[b]) r[a] = 1;
            ll md = dc.max_diff(s, t);
            if (!r[t]) assert(md == Difference_Constraints::INF);
            else assert(md == best);
        }
        cases++;
    }
    printf("ok %lld (feasible %lld)\n", cases, feas);
}
