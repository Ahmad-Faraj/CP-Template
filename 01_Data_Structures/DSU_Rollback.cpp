// Use when: offline connectivity with edge deletions, divide and conquer over time.
// Usage: DSU dsu(n); int cp = dsu.stk.size(); ... dsu.rollback(dsu.stk.size() - cp); · 1-based
// Note: every join() pushes one entry (even a no-op), so rollback(k) undoes exactly k joins.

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

    int find(int u) {
        while (u != parent[u]) u = parent[u];
        return u;
    }

    void join(int u, int v) {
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
