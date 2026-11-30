// Use when:
//   - "which cities, if destroyed, disconnect the network"
//   - "is there a single point of failure" in an undirected graph
// Usage: ap.solve() before ap.get_articulation_points() · 1-based
// Note: recursive (depth up to n): can overflow an 8 MB stack near 2e5 nodes.

#include <bits/stdc++.h>
using namespace std;

template <typename T = int> struct Articulation_points {

    T dfs_timer;
    vector<T> dfs_num, dfs_low, vis;
    vector<vector<T>> adj;
    set<T> articulation_points;

    Articulation_points() = default;

    Articulation_points(T n) {
        dfs_timer = 0;
        adj = vector<vector<T>>(n + 1);
        dfs_num = dfs_low = vis = vector<T>(n + 1);
    }

    void add_edge(T u, T v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void tarjan(T node, T parent) {
        dfs_num[node] = dfs_low[node] = ++dfs_timer;
        vis[node] = true;
        T children = 0;
        for (auto child : adj[node]) {
            if (child == parent) continue;
            if (!dfs_num[child]) {
                tarjan(child, node);
                dfs_low[node] = min(dfs_low[node], dfs_low[child]);
                if (dfs_low[child] >= dfs_num[node] && parent != -1) {
                    articulation_points.insert(node);
                }
                ++children;
            } else if (vis[child]) {
                dfs_low[node] = min(dfs_low[node], dfs_num[child]);
            }
        }
        if (parent == -1 && children > 1) {
            articulation_points.insert(node);
        }
    }

    void solve() { // run once after all edges
        for (T i = 1; i < (int)adj.size(); ++i)
            if (!dfs_num[i]) tarjan(i, -1);
    }

    void print() { // prints the count, then one vertex per line
        cout << (int)articulation_points.size() << "\n";
        for (auto &x : articulation_points) {
            cout << x << "\n";
        }
    }

    // returns the cut vertices, sorted
    set<T> get_articulation_points() { return articulation_points; }
};
