// What: for every node u, the set of values in u's subtree; here: how many distinct values each
//       subtree has.
// Use when:
//   - number of distinct colours in every subtree (CSES 1139)
//   - any per-subtree set / map answer
// Note: 1-based. run() empties colors[]. Recursive: big stack for a 2e5 path.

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

    void dfs(int node, int par) { // internal
        for (int child : adj[node]) {
            if (child == par) continue;
            dfs(child, node);
            if (colors[node].size() < colors[child].size()) swap(colors[node], colors[child]);
            for (int item : colors[child]) colors[node].insert(item);
            colors[child].clear();
        }
        distinct_num[node] = (int)colors[node].size();
    }

    vector<int> run(int root = 1) { // returns d[u] = distinct values in u's subtree
        dfs(root, 0);
        return distinct_num;
    }
};
