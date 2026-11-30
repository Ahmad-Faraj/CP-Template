// Use when:
//   - edges are added and removed, "components after each change", solved offline with divide
//     and conquer over time (CSES 2133)
//   - DFS over a tree of states: join on the way down, undo on the way back
// Usage: int cp = d.stk.size(); ...joins...; d.rollback(d.stk.size() - cp);  // back to cp
// Note: 1-based. No path compression: do not add it.

#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, gsize;
    stack<pair<int, int>> stk;
    int sets;

    DSU(int n) : sets(n) {
        parent = gsize = vector<int>(n + 1, 1);
        for (int i = 1; i <= n; i++) parent[i] = i;
    }

    int find(int u) { // returns the root of u
        while (u != parent[u]) u = parent[u];
        return u;
    }

    void join(int u, int v) { // merges the groups of u and v (always pushes one undo entry)
        u = find(u), v = find(v);
        if (u == v) {
            stk.push({-1, -1});
            return;
        }
        if (gsize[u] < gsize[v]) swap(u, v);
        parent[v] = u;
        gsize[u] += gsize[v];
        stk.push({u, v});
        sets--;
    }

    void rollback(int k) { // undo the last k calls to join()
        while (k-- && !stk.empty()) {
            auto [u, v] = stk.top();
            stk.pop();
            if (u == -1) continue;
            parent[v] = v;
            gsize[u] -= gsize[v];
            sets++;
        }
    }

    int get_sets() { return sets; }                        // number of components
    int get_size(int u) { return gsize[find(u)]; }         // size of u's component
    bool same(int u, int v) { return find(u) == find(v); } // are u and v connected
};
