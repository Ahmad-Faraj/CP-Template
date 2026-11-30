// Use when:
//   - "the k cheapest flight routes from 1 to n" (CSES 1196 Flight Routes)
//   - k-th shortest walk / route length, to every node at once (solve_all)
// Note: 1-based. add_edge is DIRECTED by default. Weights >= 0. Not simple paths: nodes repeat.

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

template <typename T = ll> struct K_Shortest_Paths {
    int n;
    vector<vector<pair<int, T>>> adj;

    K_Shortest_Paths(int n) : n(n), adj(n + 1) {}

    void add_edge(int u, int v, T w, bool bidirectional = false) { // one-way by default
        adj[u].push_back({v, w});
        if (bidirectional) adj[v].push_back({u, w});
    }

    vector<vector<T>> solve_all(int s, int k) { // returns [v] = k smallest s -> v lengths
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
