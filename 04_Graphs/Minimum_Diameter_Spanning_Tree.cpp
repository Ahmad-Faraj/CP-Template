// Use when:
//   - spanning tree with the smallest longest path, n <= 500
//   - place one facility anywhere on the roads, minimize the farthest distance (= D / 2)
// Note: 1-based. D = -1 if disconnected.
// Time: O(n^3 + n m log n)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Minimum_Diameter_Spanning_Tree {
    static constexpr ll INF = LLONG_MAX / 4;
    int n;
    vector<array<ll, 3>> es; // u, v, 2w
    vector<pair<int, int>> tree; // the tree's edges {u, v}
    vector<int> tree_id;         // their index in add_edge order
    int cu = 1, cv = 1;          // best point: on edge cu - cv, off2 / 2 away from cu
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
