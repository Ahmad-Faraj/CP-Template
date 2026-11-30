// Use when: number of distinct colours in every subtree (CSES 1139), per-subtree sets / maps.
// Usage: Small_To_Large S(n); S.colors[u].insert(c); auto d = S.run(root);  // d[u] · 1-based
// Time: O(n log^2 n) · Note: run() empties colors[]. Recursive.

#include <bits/stdc++.h>
using namespace std;

struct Small_To_Large {
    int n;
    vector<vector<int>> adj;
    vector<set<int>> colors; // the values sitting on each node; fill before run()
    vector<int> distinct_num;

    Small_To_Large(int n) : n(n), adj(n + 1), colors(n + 1), distinct_num(n + 1) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs(int node, int par) {
        for (int child : adj[node]) {
            if (child == par) continue;
            dfs(child, node);
            if (colors[node].size() < colors[child].size()) swap(colors[node], colors[child]);
            for (int item : colors[child]) colors[node].insert(item);
            colors[child].clear();
        }
        distinct_num[node] = (int)colors[node].size();
    }

    vector<int> run(int root = 1) {
        dfs(root, 0);
        return distinct_num;
    }
};
