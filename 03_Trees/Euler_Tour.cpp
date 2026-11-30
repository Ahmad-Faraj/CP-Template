// Use when: update a node, query the subtree of u (CSES 1137), "is u an ancestor of v".
// Usage: Euler_Tour E(n); E.build(root);  // subtree of u = positions [start[u], finish[u]]
// Indexing: 1-based nodes and positions · Note: recursive: big stack for a 2e5 path.

#include <bits/stdc++.h>
using namespace std;

struct Euler_Tour {
    int n, timer = 0;
    vector<vector<int>> adj;
    vector<int> start, finish, order; // subtree of u = positions start[u] .. finish[u]

    Euler_Tour(int n) : n(n), adj(n + 1), start(n + 1), finish(n + 1), order(n + 1) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void euler_tour(int src, int par) {
        start[src] = ++timer;
        order[timer] = src;
        for (int child : adj[src])
            if (child != par) euler_tour(child, src);
        finish[src] = timer;
    }

    void build(int root = 1) {
        timer = 0;
        fill(start.begin(), start.end(), 0);
        euler_tour(root, 0);
        for (int v = 1; v <= n; v++)
            if (!start[v]) euler_tour(v, 0);
    }

    bool is_ancestor(int u, int v) { return start[u] <= start[v] && finish[v] <= finish[u]; }

    template <class T> vector<T> flatten(const vector<T> &val) { // val[u] -> out[start[u]]
        vector<T> out(n + 1);
        for (int u = 1; u <= n; u++) out[start[u]] = val[u];
        return out;
    }
};
