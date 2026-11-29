// Dynamic Diameter: weighted tree diameter (longest path) while edge weights change.
// Use when: "change the weight of edge i, then print the diameter" after every update
//           (CEOI 2019 Diameter / CF 1192B), longest path under edge updates.
// Usage: Dynamic_Diameter dd(n, edges);   // edges[i] = {u, v, w}, n - 1 of them, a tree
//        dd.set_weight(i, w);  ll d = dd.diameter();  dd.weight[i];
// Handles: n = 1 (diameter 0), star / path shapes, repeated updates of the same edge.
// Time: build O(n) | set_weight O(log n) | diameter O(1)
// Indexing: vertices 0-based, edges 0-based in input order
// Note: weights must be >= 0 (the answer uses depth[x] - 2 depth[y] + depth[z] over the Euler
//       tour). Path weight sum must fit ll.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Dynamic_Diameter {
    // over the Euler tour, f = depth: a = max f[x], b = max -2f[y], c = max f[x] - 2f[y],
    // d = max -2f[y] + f[z], e = max f[x] - 2f[y] + f[z], for x <= y <= z
    struct Info {
        ll a, b, c, d, e;
    };
    static Info combine(const Info &L, const Info &R) {
        return {max(L.a, R.a), max(L.b, R.b), max({L.c, R.c, L.a + R.b}),
                max({L.d, R.d, L.b + R.a}), max({L.e, R.e, L.c + R.a, L.a + R.d})};
    }
    static void shift(Info &x, ll v) { x.a += v, x.b -= 2 * v, x.c -= v, x.d -= v; }

    int n, m;
    vector<ll> weight;
    vector<int> child, tin, tout;
    vector<Info> st;
    vector<ll> lz;

    void build(int u, int lo, int hi, const vector<ll> &f) {
        if (lo == hi) {
            st[u] = {f[lo], -2 * f[lo], -f[lo], -f[lo], 0};
            return;
        }
        int mid = (lo + hi) / 2;
        build(2 * u, lo, mid, f), build(2 * u + 1, mid + 1, hi, f);
        st[u] = combine(st[2 * u], st[2 * u + 1]);
    }
    void add(int u, int lo, int hi, int l, int r, ll v) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) {
            shift(st[u], v), lz[u] += v;
            return;
        }
        for (int c : {2 * u, 2 * u + 1}) shift(st[c], lz[u]), lz[c] += lz[u];
        lz[u] = 0;
        int mid = (lo + hi) / 2;
        add(2 * u, lo, mid, l, r, v), add(2 * u + 1, mid + 1, hi, l, r, v);
        st[u] = combine(st[2 * u], st[2 * u + 1]);
    }

    Dynamic_Diameter(int n, const vector<array<ll, 3>> &edges)
        : n(n), weight(n - 1), child(n - 1), tin(n), tout(n) {
        vector<vector<pair<int, int>>> adj(n);
        for (int i = 0; i < n - 1; i++) {
            auto [u, v, w] = edges[i];
            weight[i] = w;
            adj[u].push_back({(int)v, i}), adj[v].push_back({(int)u, i});
        }
        vector<ll> depth(n, 0), tour_f;
        vector<int> par(n, -1), it(n, 0), stk{0};
        tin[0] = 0, tour_f.push_back(0);
        while (!stk.empty()) {
            int v = stk.back();
            if (it[v] < (int)adj[v].size()) {
                auto [to, id] = adj[v][it[v]++];
                if (to == par[v]) continue;
                par[to] = v, child[id] = to, depth[to] = depth[v] + weight[id];
                tin[to] = (int)tour_f.size(), tour_f.push_back(depth[to]);
                stk.push_back(to);
            } else {
                tout[v] = (int)tour_f.size() - 1;
                stk.pop_back();
                if (!stk.empty()) tour_f.push_back(depth[stk.back()]);
            }
        }
        m = (int)tour_f.size();
        st.assign(4 * m, Info{0, 0, 0, 0, 0}), lz.assign(4 * m, 0);
        build(1, 0, m - 1, tour_f);
    }

    void set_weight(int i, ll w) {
        int c = child[i];
        add(1, 0, m - 1, tin[c], tout[c], w - weight[i]);
        weight[i] = w;
    }
    ll diameter() { return st[1].e; }
};
