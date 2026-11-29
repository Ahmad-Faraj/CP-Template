// Minimum Diameter Spanning Tree: spanning tree of a weighted undirected graph with the smallest
//                                 diameter, via the absolute center (a point, maybe mid-edge).
// Use when: "spanning tree minimising the longest path", "place a hospital anywhere on the roads
//           (also inside a road) to minimise the farthest distance" (absolute 1-center), n <= 500.
// Usage: Minimum_Diameter_Spanning_Tree g(n); g.add_edge(u, v, w);
//        ll D = g.solve();            // min diameter of a spanning tree (= 2 * min eccentricity)
//        g.tree                       // n - 1 edges {u, v} (original edge ids in g.tree_id)
//        g.cu, g.cv, g.off2           // absolute center: on edge cu-cv, off2 / 2 away from cu
//        g.ecc2                       // min eccentricity * 2 (= D); center may be at a half-unit
// Handles: multi-edges, self loops (ignored), n = 1 (D = 0, no edges), center on a vertex.
// Time: O(n^3 + n m log n)
// Indexing: 1-based nodes, edge ids 0-based in insertion order
// Note: graph must be connected (else D = -1). Weights >= 0; ll, internally doubled.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Minimum_Diameter_Spanning_Tree {
    static constexpr ll INF = LLONG_MAX / 4;
    int n;
    vector<array<ll, 3>> es; // u, v, 2w
    vector<pair<int, int>> tree;
    vector<int> tree_id;
    int cu = 1, cv = 1;
    ll off2 = 0, ecc2 = 0;

    Minimum_Diameter_Spanning_Tree(int n) : n(n) {}
    void add_edge(int u, int v, ll w) { es.push_back({u, v, 2 * w}); }

    ll solve() {
        tree.clear(), tree_id.clear();
        int m = es.size();
        cu = cv = 1, off2 = ecc2 = 0;
        if (n == 1) return 0;
        vector<vector<ll>> d(n + 1, vector<ll>(n + 1, INF));
        for (int i = 1; i <= n; i++) d[i][i] = 0;
        for (auto [u, v, w] : es) d[u][v] = min(d[u][v], w), d[v][u] = min(d[v][u], w);
        for (int k = 1; k <= n; k++)
            for (int i = 1; i <= n; i++)
                if (d[i][k] < INF)
                    for (int j = 1; j <= n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        for (int j = 2; j <= n; j++)
            if (d[1][j] >= INF) return -1;
        ll glob = INF, far = 0;
        int ed = -1;
        vector<int> id(n);
        for (int u = 1; u <= n; u++) {
            iota(id.begin(), id.end(), 1);
            sort(id.begin(), id.end(), [&](int i, int j) { return d[u][i] > d[u][j]; });
            for (int e = 0; e < m; e++) {
                auto [a, b, w] = es[e];
                if (a == b || a != u) continue;
                int v = b, last = id[0];
                ll opt = 0, val = d[u][last];
                for (int it = 1; it < n; it++) {
                    int i = id[it];
                    if (d[v][i] <= d[v][last]) continue;
                    ll x = (w - d[u][i] + d[v][last]) / 2, y = (w + d[u][i] + d[v][last]) / 2;
                    if (val > y) val = y, opt = x;
                    last = i;
                }
                if (val > d[v][last]) val = d[v][last], opt = w;
                if (val < glob) glob = val, ed = e, far = opt;
            }
        }
        // value is in doubled units: eccentricity * 2 = diameter
        ecc2 = glob, cu = (int)es[ed][0], cv = (int)es[ed][1], off2 = far;
        // shortest path tree from the center point (node 0), doubled weights
        vector<vector<array<ll, 3>>> g(n + 1);
        for (int e = 0; e < m; e++) {
            auto [a, b, w] = es[e];
            if (a == b || e == ed) continue;
            g[a].push_back({b, w, e}), g[b].push_back({a, w, e});
        }
        g[0].push_back({cu, far, ed}), g[0].push_back({cv, es[ed][2] - far, ed});
        vector<ll> dist(n + 1, INF);
        vector<int> par(n + 1, -1), pe(n + 1, -1);
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
        dist[0] = 0, pq.push({0, 0});
        while (!pq.empty()) {
            auto [du, u] = pq.top();
            pq.pop();
            if (du != dist[u]) continue;
            for (auto [v, w, e] : g[u])
                if (du + w < dist[v])
                    dist[v] = du + w, par[v] = u, pe[v] = (int)e, pq.push({dist[v], (int)v});
        }
        int kids = 0;
        for (int v = 1; v <= n; v++) {
            if (par[v] == 0) kids++;
            else tree.push_back({par[v], v}), tree_id.push_back(pe[v]);
        }
        if (kids == 2) tree.push_back({cu, cv}), tree_id.push_back(ed);
        return glob;
    }
};
