// Replacement Paths: shortest s-t distance in an undirected weighted graph when each single edge is
//                    deleted (or its weight changed), all edges at once.
// Use when: "for each road, the shortest route from s to t if that road is closed", "most vital
//           edge", "q queries: edge i now has weight x, shortest 1 -> n" (CF 1163F).
// Usage: Replacement_Paths g(n); int id = g.add_edge(u, v, w);   // undirected, ids 0, 1, ...
//        auto r = g.solve(s, t);   // r[id] = shortest s-t without edge id, -1 if disconnected
//        g.with_weight(id, x);     // shortest s-t if edge id gets weight x (after solve)
//        g.ds[v], g.dt[v] : distances from s and to t;  g.on_path[id] : edge on the chosen path
// Handles: multi-edges, self loops, s == t (all 0), t unreachable (all -1), several shortest paths.
// Time: O((n + m) log n)
// Indexing: 1-based nodes, 0-based edge ids in insertion order
// Note: weights must be > 0 (zero-weight edges break the distance-order DP). ll distances.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Replacement_Paths {
    static constexpr ll INF = LLONG_MAX / 4;
    int n;
    struct E { int u, v; ll w; };
    vector<E> es;
    vector<vector<pair<int, int>>> adj; // (to, edge id)
    vector<ll> ds, dt, ans;
    vector<char> on_path;
    ll best = INF;

    Replacement_Paths(int n) : n(n), adj(n + 1) {}
    int add_edge(int u, int v, ll w) {
        int id = es.size();
        es.push_back({u, v, w});
        adj[u].push_back({v, id});
        if (u != v) adj[v].push_back({u, id});
        return id;
    }

    vector<ll> dijkstra(int s, vector<int> &pe) {
        vector<ll> d(n + 1, INF);
        pe.assign(n + 1, -1);
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
        d[s] = 0, pq.push({0, s});
        while (!pq.empty()) {
            auto [du, u] = pq.top();
            pq.pop();
            if (du != d[u]) continue;
            for (auto [v, id] : adj[u])
                if (du + es[id].w < d[v]) d[v] = du + es[id].w, pe[v] = id, pq.push({d[v], v});
        }
        return d;
    }

    vector<ll> solve(int s, int t) {
        int m = es.size();
        vector<int> pe, tmp;
        ds = dijkstra(s, pe), dt = dijkstra(t, tmp);
        on_path.assign(m, 0), ans.assign(m, -1), best = ds[t];
        if (ds[t] >= INF) return ans;
        vector<int> pid(m, -1), path; // path edges s -> t, pid = index on the path
        for (int x = t; x != s; x = es[pe[x]].u ^ es[pe[x]].v ^ x) path.push_back(pe[x]);
        reverse(path.begin(), path.end());
        int P = path.size();
        for (int i = 0; i < P; i++) pid[path[i]] = i, on_path[path[i]] = 1;
        // l[v]: some shortest s -> v path uses only path edges with index < l[v] + 1 (-1 = none)
        // r[v]: some shortest v -> t path uses only path edges with index >= r[v]
        vector<int> l(n + 1, P), r(n + 1, -1), ord;
        for (int v = 1; v <= n; v++)
            if (ds[v] < INF) ord.push_back(v);
        sort(ord.begin(), ord.end(), [&](int a, int b) { return ds[a] < ds[b]; });
        l[s] = -1;
        for (int u : ord)
            for (auto [v, id] : adj[u])
                if (v != u && ds[u] + es[id].w == ds[v])
                    l[v] = min(l[v], on_path[id] ? pid[id] : l[u]);
        ord.clear();
        for (int v = 1; v <= n; v++)
            if (dt[v] < INF) ord.push_back(v);
        sort(ord.begin(), ord.end(), [&](int a, int b) { return dt[a] < dt[b]; });
        r[t] = P;
        for (int u : ord)
            for (auto [v, id] : adj[u])
                if (v != u && dt[u] + es[id].w == dt[v])
                    r[v] = max(r[v], on_path[id] ? pid[id] : r[u]);
        // edge u -> v off the path covers path indices (l[u], r[v])
        vector<vector<pair<ll, int>>> ev(P + 1);
        for (int id = 0; id < m; id++) {
            if (on_path[id] || es[id].u == es[id].v) continue;
            for (int k = 0; k < 2; k++) {
                int u = k ? es[id].v : es[id].u, v = k ? es[id].u : es[id].v;
                if (ds[u] >= INF || dt[v] >= INF) continue;
                if (l[u] + 1 <= r[v] - 1) {
                    ll c = ds[u] + es[id].w + dt[v];
                    ev[l[u] + 1].push_back({c, 1}), ev[r[v]].push_back({c, -1});
                }
            }
        }
        multiset<ll> cur;
        for (int i = 0; i < P; i++) {
            for (auto [c, a] : ev[i])
                if (a == 1) cur.insert(c);
                else cur.erase(cur.find(c));
            ans[path[i]] = cur.empty() ? -1 : *cur.begin();
        }
        for (int id = 0; id < m; id++)
            if (!on_path[id]) ans[id] = ds[t];
        return ans;
    }

    ll with_weight(int id, ll x) { // shortest s-t if edge id weighs x instead
        if (best >= INF) return -1; // t unreachable; a new weight cannot connect it
        ll r = ans[id] == -1 ? INF : ans[id];
        int u = es[id].u, v = es[id].v;
        if (ds[u] < INF && dt[v] < INF) r = min(r, ds[u] + x + dt[v]);
        if (ds[v] < INF && dt[u] < INF) r = min(r, ds[v] + x + dt[u]);
        return r >= INF ? -1 : r;
    }
};
