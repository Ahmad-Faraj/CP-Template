// Use when:
//   - "make every road one-way so every city can still reach every other" (CF 118E)
//   - fewest groups after orienting the roads (= components + bridges)
// Note: 0-based nodes and edge ids. Recursive, depth up to n.

#include <bits/stdc++.h>
using namespace std;

struct Strong_Orientation {
    int n, timer = 0, comp_cnt = 0, bridge_cnt = 0;
    vector<vector<pair<int, int>>> adj;
    vector<pair<int, int>> edges;
    vector<int> tin, low;
    vector<bool> edge_used;
    string orient; // orient[i]: '>' = u -> v as added, '<' = v -> u

    Strong_Orientation(int n) : n(n), adj(n) {}

    int add_edge(int a, int b) { // returns the edge id
        adj[a].push_back({b, (int)edges.size()});
        adj[b].push_back({a, (int)edges.size()});
        edges.push_back({a, b});
        return (int)edges.size() - 1;
    }

    void find_bridges(int v) { // internal
        low[v] = tin[v] = timer++;
        for (auto p : adj[v]) {
            if (edge_used[p.second]) continue;
            edge_used[p.second] = true;
            orient[p.second] = v == edges[p.second].first ? '>' : '<';
            int nv = p.first;
            if (tin[nv] == -1) {
                find_bridges(nv);
                low[v] = min(low[v], low[nv]);
                if (low[nv] > tin[v]) bridge_cnt++;
            } else {
                low[v] = min(low[v], tin[nv]);
            }
        }
    }

    int run() { // returns the minimum number of SCCs; fills orient, comp_cnt, bridge_cnt
        int m = (int)edges.size();
        tin.assign(n, -1), low.assign(n, -1);
        edge_used.assign(m, false);
        orient.assign(m, '>');
        timer = comp_cnt = bridge_cnt = 0;
        for (int v = 0; v < n; v++)
            if (tin[v] == -1) comp_cnt++, find_bridges(v);
        return comp_cnt + bridge_cnt;
    }
};
