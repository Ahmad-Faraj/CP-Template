// Use when: root a tree / forest: par, depth, subtree size, in / out times, bipartite check
// Usage: D.add_edge(u, v, true); bool bip = D.dfs(); D.par / depth / in / out
//        u ancestor of v iff in[u] <= in[v] && out[v] <= out[u] · 1-based, root par 0
// Note: bip is meaningful only with two-way edges.
//       Recursive (depth = tree height): a 2e5 path needs a big stack.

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

    bool dfs() {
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

    bool dfs_visit(int u) {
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
