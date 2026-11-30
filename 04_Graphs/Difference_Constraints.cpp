// Use when: find x with x_a - x_b <= c for every constraint, "a happens at least c after b"
// Usage: dc.add_le / add_ge / add_eq(a, b, c) on x_a - x_b; dc.upper / lower(a, c) on x_a
//        bool ok = dc.solve(); dc.x[a] (x_0 = 0); dc.max_diff(s, t) = max x_t - x_s
//        (INF unbounded, NEG none); min x_t - x_s = -max_diff(t, s) · 1-based
// Time: O(n * m)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Difference_Constraints {
    static constexpr ll INF = LLONG_MAX / 4, NEG = LLONG_MIN / 4;
    struct E {
        int u, v;
        ll w;
    };
    int n;
    vector<E> edges; // u -> v with weight w means x_v - x_u <= w
    vector<ll> x;

    Difference_Constraints(int n) : n(n) {}

    void add_le(int a, int b, ll c) { edges.push_back({b, a, c}); }
    void add_ge(int a, int b, ll c) { add_le(b, a, -c); }
    void add_eq(int a, int b, ll c) { add_le(a, b, c), add_ge(a, b, c); }
    void upper(int a, ll c) { add_le(a, 0, c); }
    void lower(int a, ll c) { add_ge(a, 0, c); }

    bool solve() { // all start at 0 = a virtual source joined to every variable by 0 edges
        x.assign(n + 1, 0);
        for (int it = 0; it <= n + 1; it++) {
            bool changed = false;
            for (auto &e : edges)
                if (x[e.u] + e.w < x[e.v]) x[e.v] = x[e.u] + e.w, changed = true;
            if (!changed) {
                ll z = x[0];
                for (ll &v : x) v -= z;
                return true;
            }
        }
        return false; // negative cycle: contradictory
    }

    ll max_diff(int s, int t) { // shortest path s -> t in the constraint graph
        vector<ll> d(n + 1, INF);
        d[s] = 0;
        for (int it = 0; it <= n + 1; it++) {
            bool changed = false;
            for (auto &e : edges)
                if (d[e.u] < INF && d[e.u] + e.w < d[e.v]) d[e.v] = d[e.u] + e.w, changed = true;
            if (!changed) return d[t];
        }
        return NEG; // a negative cycle reachable from s (the system may still be fine elsewhere)
    }
};
