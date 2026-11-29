// Prim MST: minimum spanning tree grown from a node, heap version for sparse graphs and an
//           O(n^2) version for dense / complete graphs whose weights come from a formula.
// Use when: "connect all points, cost = distance between them" (complete graph, n <= ~5000),
//           or any MST where Kruskal's edge list would be n^2 long.
// Usage: Prim_MST p(n); p.add_edge(u, v, w); ll c = p.build();          // sparse, O(m log n)
//        ll c = p.build_dense([&](int u, int v) { return cost; });      // dense, O(n^2)
//        p.is_spanning(); p.par[v] (0 for a root); p.par_w[v]; p.edges() -> {par, v, w}
// Handles: disconnected graphs (spanning forest, one root per component), multi-edges, self
//          loops, negative weights. build_dense: return Prim_MST::INF from cost for "no edge".
// Time: build O(m log n) | build_dense O(n^2) calls of cost
// Indexing: 1-based nodes 1..n
// Note: build_dense ignores add_edge edges. Maximum spanning tree: negate the weights.

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Prim_MST {
    static constexpr ll INF = numeric_limits<ll>::max() / 4;

    int n, comps = 0;
    vector<vector<pair<int, ll>>> adj;
    vector<int> par;   // tree parent, 0 for the root of each component
    vector<ll> par_w;  // weight of the edge v - par[v]
    ll total = 0;

    Prim_MST(int n) : n(n), adj(n + 1), par(n + 1, 0), par_w(n + 1, 0) {}

    void add_edge(int u, int v, ll w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    ll build() { // heap Prim on the add_edge graph; returns the forest weight
        vector<ll> best(n + 1, INF);
        vector<char> done(n + 1, 0);
        par.assign(n + 1, 0), par_w.assign(n + 1, 0);
        total = 0, comps = 0;
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
        for (int r = 1; r <= n; r++) {
            if (done[r]) continue;
            comps++;
            best[r] = 0;
            pq.push({0, r});
            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (done[u] || d != best[u]) continue;
                done[u] = 1;
                total += d;
                par_w[u] = d;
                for (auto [v, w] : adj[u])
                    if (!done[v] && w < best[v]) best[v] = w, par[v] = u, pq.push({w, v});
            }
        }
        return total;
    }

    template <class F> ll build_dense(F cost) { // cost(u, v) = weight of u - v, INF = no edge
        vector<ll> best(n + 1, INF);
        vector<char> done(n + 1, 0);
        par.assign(n + 1, 0), par_w.assign(n + 1, 0);
        total = 0, comps = 0;
        for (int it = 0; it < n; it++) {
            int u = -1;
            for (int v = 1; v <= n; v++)
                if (!done[v] && (u == -1 || best[v] < best[u])) u = v;
            if (best[u] == INF) best[u] = 0, par[u] = 0, comps++; // new component root
            done[u] = 1;
            total += best[u];
            par_w[u] = best[u];
            for (int v = 1; v <= n; v++) {
                if (done[v]) continue;
                ll w = cost(u, v);
                if (w < best[v]) best[v] = w, par[v] = u;
            }
        }
        return total;
    }

    bool is_spanning() { return comps <= 1; }
    int component_count() { return comps; }

    vector<array<ll, 3>> edges() { // the chosen edges {par[v], v, w}
        vector<array<ll, 3>> res;
        for (int v = 1; v <= n; v++)
            if (par[v]) res.push_back({par[v], v, par_w[v]});
        return res;
    }
};
