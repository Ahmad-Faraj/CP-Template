// Use when:
//   - up to ~1e6 LCA / distance queries, or LCA inside a hot loop
//   - weighted tree: total weight of the path u..v
// Note: 1-based. Only root's component is built.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct LCA_O1 {
    int n;
    vector<vector<pair<int, ll>>> adj;
    vector<int> par, dep, tin, tout, order; // order[tin[u]] = u (preorder)
    vector<ll> wdep;                        // weighted depth from the root
    vector<vector<int>> st;                 // st[k][i] = shallowest node in order[i, i + 2^k)

    LCA_O1(int n) : n(n), adj(n + 1) {}

    void add_edge(int u, int v, ll w = 1) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    // internal
    int shallow(int a, int b) const { return dep[a] < dep[b] ? a : b; }

    void build(int root = 1) {
        par.assign(n + 1, 0), dep.assign(n + 1, 0), tin.assign(n + 1, -1), tout = tin;
        wdep.assign(n + 1, 0), order.clear();
        vector<int> stk{root};
        vector<char> seen(n + 1, 0);
        seen[root] = 1;
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            tin[u] = order.size(), order.push_back(u);
            for (auto [v, w] : adj[u])
                if (!seen[v]) {
                    seen[v] = 1, par[v] = u, dep[v] = dep[u] + 1, wdep[v] = wdep[u] + w;
                    stk.push_back(v);
                }
        }
        int m = order.size();
        vector<int> sz(n + 1, 1);
        for (int i = m - 1; i > 0; i--) sz[par[order[i]]] += sz[order[i]];
        for (int u : order) tout[u] = tin[u] + sz[u] - 1;
        int lg = 1;
        while ((1 << lg) < m) lg++;
        st.assign(lg, vector<int>(m));
        st[0] = order;
        for (int k = 1; k < lg; k++)
            for (int i = 0; i + (1 << k) <= m; i++)
                st[k][i] = shallow(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
    }

    int lca(int u, int v) const {
        if (u == v) return u;
        int a = tin[u], b = tin[v];
        if (a > b) swap(a, b);
        a++; // the shallowest node in order(a, b] is a child of the LCA
        int k = __lg(b - a + 1);
        return par[shallow(st[k][a], st[k][b - (1 << k) + 1])];
    }

    // returns edges from the root to u
    int depth(int u) const { return dep[u]; }
    bool is_anc(int u, int v) const { return tin[u] <= tin[v] && tout[v] <= tout[u]; } // u above v
    // returns the total weight of the path u..v
    ll dist(int u, int v) const { return wdep[u] + wdep[v] - 2 * wdep[lca(u, v)]; }
    // returns the number of edges on the path u..v
    int edges_between(int u, int v) const { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
};
