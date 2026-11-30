// Use when:
//   - "split into two teams so no two friends share a team" (CSES 1668)
//   - "is the graph bipartite", "is there an odd cycle"
// Note: 1-based, c[v] in {1, 2}. run() returns an EMPTY vector when impossible (odd cycle or
//       self loop): check before c[v].

#include <bits/stdc++.h>
using namespace std;

struct Bipartite_Check {
    int n;
    vector<vector<int>> adj;
    vector<int> color;

    Bipartite_Check(int n) : n(n), adj(n + 1), color(n + 1) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    bool bfs(int s) { // colors the component of s; false on a conflict
        queue<int> q;
        color[s] = 1;
        q.push(s);
        while (q.size()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (!color[v]) {
                    color[v] = color[u] % 2 + 1;
                    q.push(v);
                } else if (color[v] == color[u])
                    return false;
            }
        }
        return true;
    }

    vector<int> run() { // returns color[0..n] (c[0] unused), empty if impossible
        color.assign(n + 1, 0);
        for (int i = 1; i <= n; i++)
            if (!color[i] && !bfs(i)) return {};
        return color;
    }
};
