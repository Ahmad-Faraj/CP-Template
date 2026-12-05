// Use when:
//   - root a tree: par, depth, subtree size
//   - "is u an ancestor of v": in[u] <= in[v] && out[v] <= out[u]
//   - flatten a subtree into a range of entry times
// Note: 1-based. add_edge is DIRECTED unless the 3rd arg is true; dfs() returns "bipartite",
//       meaningful only with two-way edges.
// Note: the timer ticks on entry AND exit (times go up to 2n); root par = 0.
// Note: iterative traversal; a deep path does not require a larger call stack.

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
                par[i] = depth[i] = color[i] = 0;
                ok &= dfs_visit(i);
            }
        }
        return ok;
    }

    bool dfs_visit(int u) { // DFS from u only (call dfs() normally)
        vector<pair<int, int>> stack{{u, 0}};
        in[u] = ++timer, vis[u] = 1, subtree[u] = 1;
        bool res = true;
        while (!stack.empty()) {
            int x = stack.back().first;
            int &next = stack.back().second;
            if (next == (int)adj[x].size()) {
                out[x] = ++timer;
                stack.pop_back();
                if (!stack.empty()) subtree[stack.back().first] += subtree[x];
                continue;
            }
            int v = adj[x][next++];
            if (!vis[v]) {
                par[v] = x;
                depth[v] = depth[x] + 1;
                color[v] = 1 - color[x];
                in[v] = ++timer, vis[v] = 1, subtree[v] = 1;
                stack.push_back({v, 0});
            } else if (color[v] == color[x]) {
                res = false;
            }
        }
        return res;
    }
};
