// Chinese Postman: cheapest closed walk using every edge of an undirected weighted graph at least
//                  once (or an a -> b walk), by pairing odd-degree nodes with shortest paths.
// Use when: "street sweeper / postman must traverse every road and return", "inspect every
//           corridor", route inspection; "start at a, finish at b" with solve(a, b).
// Usage: Chinese_Postman cp(n); cp.add_edge(u, v, w); ll c = cp.solve();    // closed, -1 if none
//        ll c = cp.solve(a, b);                                              // walk a -> b
//        vector<int> walk = cp.tour();   // nodes in visiting order, after solve() != -1
// Handles: multi-edges, self loops, isolated nodes (ignored), no edges (cost 0), a == b.
// Time: k Dijkstras O(k * m log n) + O(2^k * k), k = number of odd-degree nodes
// Indexing: 1-based nodes 1..n; edge ids 0-based in the order added
// Note: k <= ~22 (memory 2^k). Weights >= 0. -1 when the edges (and a, b) are not all in one
//       connected component. Directed version is a min cost flow problem, not this.

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Chinese_Postman {
    static constexpr ll INF = numeric_limits<ll>::max() / 4;

    int n, start = 0;
    vector<array<ll, 3>> edges;            // {u, v, w}
    vector<vector<pair<int, int>>> adj;    // (to, edge id)
    vector<int> extra;                     // edge ids walked a second (third, ...) time

    Chinese_Postman(int n) : n(n), adj(n + 1) {}

    void add_edge(int u, int v, ll w) {
        int id = (int)edges.size();
        edges.push_back({u, v, w});
        adj[u].push_back({v, id});
        if (u != v) adj[v].push_back({u, id});
    }

    ll solve(int a = 0, int b = 0) { // a = b = 0: closed walk starting anywhere
        extra.clear();
        vector<int> deg(n + 1, 0);
        ll total = 0;
        for (auto &e : edges) deg[e[0]]++, deg[e[1]]++, total += e[2];
        // connectivity of every node that must be visited
        start = a ? a : (edges.empty() ? 0 : (int)edges[0][0]);
        if (!start) return 0;
        vector<char> vis(n + 1, 0);
        vector<int> st = {start};
        vis[start] = 1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (auto [v, id] : adj[u])
                if (!vis[v]) vis[v] = 1, st.push_back(v);
        }
        for (int v = 1; v <= n; v++)
            if (deg[v] && !vis[v]) return -1;
        if (b && !vis[b]) return -1;
        vector<char> odd(n + 1, 0);
        for (int v = 1; v <= n; v++) odd[v] = deg[v] & 1;
        if (a && b && a != b) odd[a] ^= 1, odd[b] ^= 1;
        vector<int> o;
        for (int v = 1; v <= n; v++)
            if (odd[v]) o.push_back(v);
        int k = (int)o.size();
        // shortest paths from every odd node, with parent edges
        vector<vector<ll>> dist(k);
        vector<vector<int>> pe(k);
        for (int i = 0; i < k; i++) {
            dist[i].assign(n + 1, INF), pe[i].assign(n + 1, -1);
            priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
            dist[i][o[i]] = 0;
            pq.push({0, o[i]});
            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (d != dist[i][u]) continue;
                for (auto [v, id] : adj[u])
                    if (d + edges[id][2] < dist[i][v])
                        dist[i][v] = d + edges[id][2], pe[i][v] = id, pq.push({dist[i][v], v});
            }
        }
        // min-weight perfect matching on the odd nodes, bitmask DP
        int full = (1 << k) - 1;
        vector<ll> dp(full + 1, INF);
        vector<int> choice(full + 1, -1);
        dp[0] = 0;
        for (int mask = 1; mask <= full; mask++) {
            if (__builtin_popcount((unsigned)mask) & 1) continue;
            int i = __builtin_ctz((unsigned)mask);
            for (int j = i + 1; j < k; j++) {
                if (!(mask >> j & 1)) continue;
                ll prev = dp[mask ^ (1 << i) ^ (1 << j)];
                if (prev == INF || dist[i][o[j]] == INF) continue;
                if (prev + dist[i][o[j]] < dp[mask])
                    dp[mask] = prev + dist[i][o[j]], choice[mask] = j;
            }
        }
        if (dp[full] == INF) return -1;
        for (int mask = full; mask;) {
            int i = __builtin_ctz((unsigned)mask), j = choice[mask];
            for (int v = o[j]; v != o[i];) { // walk the shortest path j -> i, duplicating edges
                int id = pe[i][v];
                extra.push_back(id);
                v = (int)(edges[id][0] == v ? edges[id][1] : edges[id][0]);
            }
            mask ^= (1 << i) ^ (1 << j);
        }
        return total + dp[full];
    }

    vector<int> tour() { // Hierholzer on edges + extra, from start (a if given)
        if (!start) return {};
        int m = (int)edges.size(), tot = m + (int)extra.size();
        vector<vector<pair<int, int>>> g(n + 1);
        for (int i = 0; i < tot; i++) {
            auto &e = edges[i < m ? i : extra[i - m]];
            g[e[0]].push_back({(int)e[1], i});
            if (e[0] != e[1]) g[e[1]].push_back({(int)e[0], i});
        }
        vector<int> it(n + 1, 0), res, st = {start};
        vector<char> used(tot, 0);
        while (!st.empty()) {
            int u = st.back();
            while (it[u] < (int)g[u].size() && used[g[u][it[u]].second]) it[u]++;
            if (it[u] == (int)g[u].size()) {
                res.push_back(u);
                st.pop_back();
            } else {
                auto [v, id] = g[u][it[u]];
                used[id] = 1;
                st.push_back(v);
            }
        }
        reverse(res.begin(), res.end());
        return res;
    }
};
