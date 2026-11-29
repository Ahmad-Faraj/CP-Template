// Steiner Tree: cheapest connected subgraph (a tree) containing all k terminal nodes, other
//               nodes may be used as relays. DP over terminal subsets + Dijkstra.
// Use when: "connect these k special cities (k <= ~10) as cheaply as possible, any other city
//           may be used", "minimum cost to connect the houses to the power plants".
// Usage: Steiner_Tree st(n); st.add_edge(u, v, w); ll c = st.solve(terminals);
//        st.dp[mask][v] : min cost of a tree joining terminals in mask and node v
// Handles: k = 0 or 1 (cost 0), duplicate terminals, disconnected terminals (returns INF).
// Time: O(3^k * n + 2^k * m log m)
// Indexing: 1-based nodes 1..n; terminals is a list of node ids
// Note: memory 2^k * n ll (k = 10, n = 1e4 -> 80 MB). Weights >= 0. Undirected edges.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Steiner_Tree {
    static constexpr ll INF = LLONG_MAX / 4;
    int n;
    vector<vector<pair<int, ll>>> adj;
    vector<vector<ll>> dp;

    Steiner_Tree(int n) : n(n), adj(n + 1) {}

    void add_edge(int u, int v, ll w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    ll solve(vector<int> term) {
        sort(term.begin(), term.end());
        term.erase(unique(term.begin(), term.end()), term.end());
        int k = term.size();
        if (k <= 1) return 0;
        int full = (1 << k) - 1;
        dp.assign(1 << k, vector<ll>(n + 1, INF));
        for (int i = 0; i < k; i++) dp[1 << i][term[i]] = 0;
        for (int mask = 1; mask <= full; mask++) {
            auto &cur = dp[mask];
            for (int sub = (mask - 1) & mask; sub > 0; sub = (sub - 1) & mask) {
                if (sub < (mask ^ sub)) continue; // each split once
                auto &a = dp[sub], &b = dp[mask ^ sub];
                for (int v = 1; v <= n; v++)
                    if (a[v] < INF && b[v] < INF) cur[v] = min(cur[v], a[v] + b[v]);
            }
            priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
            for (int v = 1; v <= n; v++)
                if (cur[v] < INF) pq.push({cur[v], v});
            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (d > cur[u]) continue;
                for (auto [v, w] : adj[u])
                    if (d + w < cur[v]) cur[v] = d + w, pq.push({cur[v], v});
            }
        }
        return dp[full][term[0]];
    }
};
