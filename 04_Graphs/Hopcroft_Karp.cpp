// Use when:
//   - assign workers to jobs / boys to girls, max number of pairs (CSES 1696 School Dance)
//   - bipartite: min vertex cover = matching size, max independent set = n + m - matching
// Note: left 1..n, right 1..m. M.l[u] = v + n, not v (0 = free); M.r[v + n] = u.

#include <bits/stdc++.h>
using namespace std;

struct HopcroftKarp {
    static const int inf = 1e9;
    int n;
    vector<int> l, r, d, ptr;
    vector<vector<int>> g;

    HopcroftKarp(int _n, int _m)
        : n(_n), l(_n + _m + 1), r(_n + _m + 1), d(_n + _m + 1), ptr(_n + 1), g(_n + 1) {}

    void add_edge(int u, int v) { g[u].push_back(v + n); } // left u, right v

    bool bfs() { // internal
        queue<int> q;
        fill(ptr.begin(), ptr.end(), 0);
        for (int u = 1; u <= n; u++) {
            if (!l[u]) d[u] = 0, q.push(u);
            else d[u] = inf;
        }
        d[0] = inf;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (d[u] >= d[0]) continue; // only shortest augmenting paths belong to this phase
            for (int v : g[u])
                if (d[r[v]] == inf) {
                    d[r[v]] = d[u] + 1;
                    q.push(r[v]);
                }
        }
        return d[0] != inf;
    }
    bool dfs(int start) { // internal: iterative, so long augmenting paths do not exhaust the stack
        vector<int> path{start};
        while (!path.empty()) {
            int u = path.back();
            bool advanced = false;
            while (ptr[u] < (int)g[u].size()) {
                int v = g[u][ptr[u]++];
                if (d[r[v]] != d[u] + 1) continue;
                if (!r[v]) {
                    for (auto it = path.rbegin(); it != path.rend(); ++it) {
                        int old = l[*it];
                        l[*it] = v, r[v] = *it, v = old;
                    }
                    return true;
                }
                path.push_back(r[v]);
                advanced = true;
                break;
            }
            if (!advanced) d[u] = inf, path.pop_back();
        }
        return false;
    }
    int maximum_matching() { // returns the number of pairs, fills l, r
        fill(l.begin(), l.end(), 0);
        fill(r.begin(), r.end(), 0);
        int ans = 0;
        while (bfs())
            for (int u = 1; u <= n; u++)
                if (!l[u] && dfs(u)) ans++;
        return ans;
    }
    vector<pair<int, int>> pairs() { // matched (left, right) pairs, right in 1..m
        vector<pair<int, int>> out;
        for (int u = 1; u <= n; u++)
            if (l[u]) out.push_back({u, l[u] - n});
        return out;
    }
};
