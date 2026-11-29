// Difference Constraints: find integers x_1..x_n with x_a - x_b <= c for every given constraint,
//                         or report that none exist (Bellman-Ford on the constraint graph).
// Use when: "x_a - x_b <= c", "a happens at least c after b", "x_a <= x_b + c", ranges on prefix
//           sums (x = prefix sums), "is the schedule consistent", max / min of x_t - x_s.
// Usage: Difference_Constraints dc(n);
//        dc.add_le(a, b, c);  // x_a - x_b <= c        dc.add_ge(a, b, c); // x_a - x_b >= c
//        dc.add_eq(a, b, c);  // x_a - x_b == c
//        dc.upper(a, c);      // x_a <= c              dc.lower(a, c);     // x_a >= c
//        bool ok = dc.solve(); dc.x[a];               // a solution with x_0 = 0
//        dc.max_diff(s, t);   // max x_t - x_s over all solutions (INF = unbounded, NEG = none)
// Handles: negative c, unreachable variables (free), equalities, contradictory systems.
// Time: solve, max_diff O(n * m)
// Indexing: 1-based variables 1..n; variable 0 is the constant zero used by upper / lower
// Note: solve() gives one valid solution (shifted so x_0 = 0); for the best value of one
//       difference use max_diff. min x_t - x_s = -max_diff(t, s). Integer c gives integer x.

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
