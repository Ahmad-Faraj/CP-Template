// Use when:
//   - MST of a complete graph whose cost is a formula of (u, v), n <= ~5000 (build_dense)
//   - "connect all cities at least cost" on an ordinary edge list (build)
// Usage: ll c = p.build_dense([&](int u, int v) { return cost; }); · 1-based
// Note: build_dense ignores add_edge; its cost returns Prim_MST::INF for "no edge".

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

    bool is_spanning() { return comps <= 1; }   // true if the result is one tree
    int component_count() { return comps; }     // number of trees

    vector<array<ll, 3>> edges() { // the chosen edges {par[v], v, w}
        vector<array<ll, 3>> res;
        for (int v = 1; v <= n; v++)
            if (par[v]) res.push_back({par[v], v, par_w[v]});
        return res;
    }
};
