// What: cd.par[v] = parent of v in a new tree of depth <= log n (-1 at the top) such that every
//       path u..v of the original tree goes through a common new ancestor of u and v.
// Use when:
//   - count paths of length k / with some property over all pairs (CSES 2080)
//   - "paint node red; distance from v to the nearest red node" (CF 342E): walk cd.par up from v
// Note: 1-based. Recursive: a 2e5 path needs a big stack.

#include <bits/stdc++.h>
using namespace std;

struct centroid_decomposition {
    int n;
    vector<int> sz, par;
    vector<bool> vis;
    vector<vector<int>> adj;

    centroid_decomposition(int n) : n(n), sz(n + 1), par(n + 1, -1), vis(n + 1), adj(n + 1) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int get_subtree_size(int u, int p) { // internal
        sz[u] = 1;
        for (auto v : adj[u]) {
            if (v == p || vis[v]) continue;
            sz[u] += get_subtree_size(v, u);
        }
        return sz[u];
    }

    int get_centroid(int u, int p, int tree_size) { // internal
        for (auto v : adj[u]) {
            if (v == p || vis[v]) continue;
            if (sz[v] * 2 > tree_size) return get_centroid(v, u, tree_size);
        }
        return u;
    }

    void decompose(int u = 1, int p = -1) {
        int tree_size = get_subtree_size(u, p);
        int centroid = get_centroid(u, p, tree_size);
        vis[centroid] = true;
        par[centroid] = p;
        for (auto v : adj[centroid]) {
            if (vis[v]) continue;
            decompose(v, centroid);
        }
    }
};
