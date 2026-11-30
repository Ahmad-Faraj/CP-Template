#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Chinese_Postman.cpp"
mt19937 rng(8);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    int cases = 0, neg = 0;
    for (int it = 0; it < 20000; it++) {
        int n = rnd(1, 6), m = rnd(0, 7);
        vector<array<int, 3>> E;
        Chinese_Postman cp(n);
        for (int i = 0; i < m; i++) {
            int u = rnd(1, n), v = rnd(1, n), w = rnd(0, 1) ? rnd(0, 3) : (ll)1e12 + rnd(0, 3);
            if (rnd(0, 5) == 0) v = u;
            cp.add_edge(u, v, w), E.push_back({u, v, w});
        }
        int mode = rnd(0, 2), a = 0, b = 0;
        if (mode) { a = rnd(1, n); b = mode == 1 ? a : rnd(1, n); }
        ll got = mode ? cp.solve(a, b) : cp.solve();
        // brute: Dijkstra on (node, covered mask)
        int F = 1 << m; const ll INF = LLONG_MAX / 4;
        auto run = [&](int s) {
            vector<ll> d(n + 1LL << m, INF);
            priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
            d[s << m] = 0; pq.push({0, s << m});
            while (!pq.empty()) {
                auto [dd, x] = pq.top(); pq.pop();
                if (dd != d[x]) continue;
                int u = x >> m, mk = x & (F - 1);
                for (int i = 0; i < m; i++) for (int t = 0; t < 2; t++) if (E[i][t] == u) {
                    int v = E[i][1 - t], y = (v << m) | mk | (1LL << i);
                    if (dd + E[i][2] < d[y]) d[y] = dd + E[i][2], pq.push({d[y], y});
                }
            }
            return d;
        };
        ll exp;
        if (!mode) {
            if (!m) exp = 0;
            else { exp = INF; for (int s = 1; s <= n; s++) { auto d = run(s); exp = min(exp, d[(s << m) | (F - 1)]); } }
        } else { auto d = run(a); exp = d[(b << m) | (F - 1)]; }
        if (exp == INF) exp = -1;
        if (got != exp) { printf("bad got %lld exp %lld mode %lld a %lld b %lld n %lld\n", got, exp, mode, a, b, n); for (auto e : E) printf("%lld %lld %lld\n", e[0], e[1], e[2]); return 1; }
        if (got >= 0) {
            auto t = cp.tour();
            multiset<pair<int, int>> need; ll w = 0;
            auto add = [&](int id) { auto e = E[id]; need.insert({min(e[0], e[1]), max(e[0], e[1])}); w += e[2]; };
            for (int i = 0; i < m; i++) add(i);
            for (int id : cp.extra) add(id);
            assert(w == got);
            if (!m) { if (mode) assert(t.size() == 1 && t[0] == a); }
            else {
                assert(t.size() == need.size() + 1);
                if (mode) assert(t.front() == a && t.back() == b); else assert(t.front() == t.back());
                for (size_t i = 0; i + 1 < t.size(); i++) {
                    auto it2 = need.find({min(t[i], t[i + 1]), max(t[i], t[i + 1])});
                    assert(it2 != need.end()); need.erase(it2);
                }
            }
        } else neg++;
        cases++;
    }
    printf("ok %lld (neg %lld)\n", cases, neg);
}
