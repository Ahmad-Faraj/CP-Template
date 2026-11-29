// Johnson: all-pairs shortest paths on a sparse directed graph with negative edges (no negative
//          cycle), Bellman-Ford potentials + n Dijkstras.
// Use when: all pairs are needed, weights can be negative, n too big for Floyd (n ~ 1000-3000,
//           m sparse); also "reweight so Dijkstra works" (potential h[]).
// Usage: Johnson J(n); J.add_edge(u, v, w); if (!J.build()) { /* negative cycle */ }
//        J.d[u][v] (INF if unreachable); J.is_inf(x); J.h[v] (the potentials);
//        J.from(s) -> distances from s only, without building the whole table
// Handles: negative edges, negative cycle detection (anywhere in the graph), unreachable pairs,
//          multi-edges, self loops.
// Time: Bellman-Ford O(n * m) + n * Dijkstra O(m log n); memory O(n^2) for d
// Indexing: 1-based nodes 1..n; directed edges (add both ways for undirected)
// Note: an undirected negative edge is already a negative cycle. from() needs build() first.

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
