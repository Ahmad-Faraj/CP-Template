// K Shortest Paths: the k smallest s -> t walk lengths (walks may repeat nodes and edges),
//                   Dijkstra where every node may be popped k times.
// Use when: "the k cheapest flight routes" (CSES 1196), "second shortest path" (k = 2, walks),
//           "k-th shortest route"; equal lengths count as different routes.
// Usage: K_Shortest_Paths<ll> g(n); g.add_edge(u, v, w); vector<ll> r = g.solve(s, t, k);
//        auto all = g.solve_all(s, k);   // all[v] = k smallest s -> v lengths, for every v
// Handles: directed (default) or undirected edges, multi-edges, self loops, s == t (the empty
//          walk of length 0 counts), fewer than k walks (shorter result).
// Time: O(k * (n + m) log(k * m))
// Indexing: 1-based nodes 1..n
// Note: non-negative weights only. Walks, not simple paths: for k shortest SIMPLE paths use Yen.
//       add_edge is DIRECTED by default here (unlike Dijkstra.cpp).

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

template <typename T = ll> struct K_Shortest_Paths {
    int n;
    vector<vector<pair<int, T>>> adj;

    K_Shortest_Paths(int n) : n(n), adj(n + 1) {}

    void add_edge(int u, int v, T w, bool bidirectional = false) {
        adj[u].push_back({v, w});
        if (bidirectional) adj[v].push_back({u, w});
    }

    vector<vector<T>> solve_all(int s, int k) {
        vector<vector<T>> res(n + 1);
        priority_queue<pair<T, int>, vector<pair<T, int>>, greater<>> pq;
        pq.push({0, s});
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if ((int)res[u].size() >= k) continue;
            res[u].push_back(d);
            for (auto [v, w] : adj[u])
                if ((int)res[v].size() < k) pq.push({d + w, v});
        }
        return res;
    }

    vector<T> solve(int s, int t, int k) { // sorted ascending, size min(k, number of walks)
        vector<int> cnt(n + 1, 0);
        vector<T> res;
        priority_queue<pair<T, int>, vector<pair<T, int>>, greater<>> pq;
        pq.push({0, s});
        while (!pq.empty() && (int)res.size() < k) {
            auto [d, u] = pq.top();
            pq.pop();
            if (cnt[u] >= k) continue;
            cnt[u]++;
            if (u == t) res.push_back(d);
            for (auto [v, w] : adj[u])
                if (cnt[v] < k) pq.push({d + w, v});
        }
        return res;
    }
};
