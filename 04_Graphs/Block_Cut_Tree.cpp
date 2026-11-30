// What: the blocks (pieces that stay connected after removing any one vertex) and cut vertices,
//       linked into a tree.
// Use when:
//   - "must every path from u to v pass through x?": yes iff x is a cut vertex strictly inside
//     the u-v tree path
//   - "how many vertices are on every u-v path"
//   - DP / counting over the pieces that survive the loss of any one vertex
// Usage: build() first; tree node of vertex v = v (1-based), of block b = n + 1 + b (b 0-based)
// Note: dfs recurses up to n deep: big stack near 2e5.

#include <bits/stdc++.h>
using namespace std;

struct Block_Cut_Tree {
    int n, timer = 0;
    vector<vector<int>> g, comps, tree;
    vector<int> tin, low, st;
    vector<char> is_cut;

    Block_Cut_Tree(int n) : n(n), g(n + 1) {}

    void add_edge(int u, int v) {
        if (u == v) return;
        g[u].push_back(v), g[v].push_back(u);
    }

    void dfs(int u, int p) {
        tin[u] = low[u] = ++timer;
        st.push_back(u);
        for (int v : g[u]) {
            if (!tin[v]) {
                dfs(v, u);
                low[u] = min(low[u], low[v]);
                if (low[v] >= tin[u]) {
                    comps.push_back({u});
                    int x;
                    do x = st.back(), st.pop_back(), comps.back().push_back(x);
                    while (x != v);
                }
            } else if (v != p) low[u] = min(low[u], tin[v]);
        }
    }

    void build() { // run once after all edges; fills comps, is_cut, tree
        tin.assign(n + 1, 0), low.assign(n + 1, 0), comps.clear(), timer = 0;
        for (int v = 1; v <= n; v++)
            if (!tin[v]) {
                dfs(v, 0);
                st.clear();
                if (g[v].empty()) comps.push_back({v});
            }
        is_cut.assign(n + 1, 0);
        vector<int> blocks_of(n + 1, 0);
        tree.assign(n + 1 + comps.size(), {});
        for (int b = 0; b < (int)comps.size(); b++)
            for (int v : comps[b]) {
                blocks_of[v]++;
                tree[v].push_back(n + 1 + b), tree[n + 1 + b].push_back(v);
            }
        for (int v = 1; v <= n; v++) is_cut[v] = blocks_of[v] > 1;
    }
};
