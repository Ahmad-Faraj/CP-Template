// Use when:
//   - root a tree: par, depth, subtree size
//   - "is u an ancestor of v": in[u] <= in[v] && out[v] <= out[u]
//   - flatten a subtree into a range of entry times
// Note: 1-based. add_edge is DIRECTED unless the 3rd arg is true; dfs() returns "bipartite",
//       meaningful only with two-way edges.
// Note: the timer ticks on entry AND exit (times go up to 2n); root par = 0.
// Note: recursive (depth = tree height): a 2e5 path needs a big stack.

#include <bits/stdc++.h>
using namespace std;

struct DFS {
    int n;
    int timer;
    vector<vector<int>> adj;
    vector<int> vis;
    vector<int> par;
    vector<int> in;
    vector<int> out;
    vector<int> depth;
    vector<int> subtree;
    vector<int> color;

    DFS(int n) : n(n) {
        adj.resize(n + 1);
        vis.resize(n + 1);
        par.resize(n + 1);
        in.resize(n + 1);
        out.resize(n + 1);
        depth.resize(n + 1);
        subtree.resize(n + 1);
        color.resize(n + 1);
        timer = 0;
    }

    void add_edge(int u, int v, bool bidirectional = false) {
        adj[u].push_back(v);
        if (bidirectional) adj[v].push_back(u);
    }

    bool dfs() { // runs from every unvisited node; returns true if 2-colorable
        for (int i = 1; i <= n; ++i) {
            vis[i] = 0;
        }
        timer = 0;
        bool ok = true;
        for (int i = 1; i <= n; ++i) {
            if (!vis[i]) {
                ok &= dfs_visit(i);
            }
        }
        return ok;
    }

    bool dfs_visit(int u) { // DFS from u only (call dfs() normally)
        timer += 1;
        in[u] = timer;
        vis[u] = 1;
        subtree[u] = 1;
        bool res = true;
        for (auto v : adj[u]) {
            if (!vis[v]) {
                par[v] = u;
                depth[v] = depth[u] + 1;
                color[v] = 1 - color[u];
                res &= dfs_visit(v);
                subtree[u] += subtree[v];
            } else if (color[v] == color[u]) {
                res = false;
            }
        }
        timer += 1;
        out[u] = timer;
        return res;
    }
};
