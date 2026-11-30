// Use when:
//   - connect all cities with roads at least total cost (CSES 1675 Road Reparation)
//   - the most expensive spanning tree: build(true)
//   - minimise the largest edge on the path between two nodes (it lies on the MST)
// Note: 1-based; call build once. Disconnected: is_spanning() = false, cost = forest cost.

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct MST_Kruskal {
    struct Edge {
        int id, u, v;
        ll w;
    };

    int n, joined = 0;
    vector<Edge> edges;
    vector<int> parent, rnk, chosen; // chosen holds edge ids, in increasing weight order
    ll total = 0;

    MST_Kruskal(int n) : n(n), parent(n + 1), rnk(n + 1, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    // undirected; edge id = order added, 0-based
    void add_edge(int u, int v, ll w) { edges.push_back({(int)edges.size(), u, v, w}); }

    int find(int u) { // internal DSU
        while (parent[u] != u) u = parent[u] = parent[parent[u]];
        return u;
    }

    bool join(int u, int v) { // internal DSU
        u = find(u), v = find(v);
        if (u == v) return false;
        if (rnk[u] < rnk[v]) swap(u, v);
        parent[v] = u;
        if (rnk[u] == rnk[v]) rnk[u]++;
        joined++;
        return true;
    }

    ll build(bool maximum = false) { // total weight of the spanning tree, or of the spanning forest
        vector<Edge> sorted = edges;
        sort(sorted.begin(), sorted.end(),
             [&](const Edge &a, const Edge &b) { return maximum ? a.w > b.w : a.w < b.w; });
        total = 0;
        chosen.clear();
        for (const Edge &e : sorted)
            if (join(e.u, e.v)) {
                total += e.w;
                chosen.push_back(e.id);
            }
        return total;
    }

    bool is_spanning() { return joined == n - 1; }        // false when the graph was disconnected
    int component_count() { return n - joined; }          // number of components after build
    ll cost() { return total; }                           // returns the last build() total
    vector<int> edge_ids() { return chosen; }             // the ids of the edges taken

    vector<vector<pair<int, ll>>> tree() {                // the chosen edges as an adjacency list
        vector<vector<pair<int, ll>>> adj(n + 1);
        for (int id : chosen) {
            const Edge &e = edges[id];
            adj[e.u].push_back({e.v, e.w});
            adj[e.v].push_back({e.u, e.w});
        }
        return adj;
    }
};
