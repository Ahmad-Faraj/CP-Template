// Use when: all-pairs shortest paths, negative edges, sparse, n ~ 1000-3000 (too big for Floyd)
// Usage: if (!J.build()) negative cycle; J.d[u][v] (INF: J.is_inf); J.from(s) after build()
//        J.h[v] gives w(u, v) + h[u] - h[v] >= 0 · 1-based, directed
// Time: O(n m log n), memory O(n^2)
// Note: an undirected negative edge is already a negative cycle.

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Johnson {
    static constexpr ll INF = numeric_limits<ll>::max() / 4;

    int n;
    vector<vector<pair<int, ll>>> adj;
    vector<ll> h;
    vector<vector<ll>> d;

    Johnson(int n) : n(n), adj(n + 1), h(n + 1, 0) {}

    void add_edge(int u, int v, ll w) { adj[u].push_back({v, w}); }

    bool is_inf(ll x) { return x >= INF / 2; }

    bool potentials() { // Bellman-Ford from a virtual source joined to all with weight 0
        h.assign(n + 1, 0);
        for (int it = 0; it <= n; it++) {
            bool changed = false;
            for (int u = 1; u <= n; u++)
                for (auto [v, w] : adj[u])
                    if (h[u] + w < h[v]) h[v] = h[u] + w, changed = true;
            if (!changed) return true;
        }
        return false; // still relaxing after n + 1 rounds: negative cycle
    }

    vector<ll> from(int s) { // real distances from s (after potentials / build)
        vector<ll> dist(n + 1, INF);
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
        dist[s] = 0;
        pq.push({0, s});
        while (!pq.empty()) {
            auto [du, u] = pq.top();
            pq.pop();
            if (du != dist[u]) continue;
            for (auto [v, w] : adj[u]) {
                ll nd = du + w + h[u] - h[v]; // reduced weight is >= 0
                if (nd < dist[v]) dist[v] = nd, pq.push({nd, v});
            }
        }
        for (int v = 1; v <= n; v++)
            if (dist[v] != INF) dist[v] += h[v] - h[s];
        return dist;
    }

    bool build() { // false on a negative cycle (d stays empty)
        d.clear();
        if (!potentials()) return false;
        d.assign(n + 1, {});
        for (int s = 1; s <= n; s++) d[s] = from(s);
        return true;
    }
};
