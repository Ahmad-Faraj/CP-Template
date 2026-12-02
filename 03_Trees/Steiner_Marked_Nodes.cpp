// Use when:
//   - "mark / unmark node v; length of the smallest subtree connecting all marked nodes"
//   - "how many edges must stay so the marked cities remain connected", with updates
//   - k marked nodes per query (offline): Virtual_Tree; one changing set: this
// Usage: S(n); S.add_edge(u, v, w); S.build(root); S.toggle(v); S.length(); S.edges();
//        length() = total edge weight of the connecting subtree (0 if <= 1 node marked).
// Note: 1-based. edges() = number of edges (same as length() when all w = 1).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Steiner_Marked_Nodes {
    int n, LOG;
    vector<vector<pair<int, ll>>> adj;
    vector<vector<int>> up;
    vector<int> tin, who, dep;
    vector<ll> dw; // weighted depth
    set<int> on;   // tin of marked nodes
    ll sum = 0, sumE = 0; // cyclic sum of distances between tin-neighbours

    Steiner_Marked_Nodes(int n) : n(n), adj(n + 1) {}
    void add_edge(int u, int v, ll w = 1) { adj[u].push_back({v, w}), adj[v].push_back({u, w}); }

    void build(int root = 1) {
        LOG = 1;
        while ((1 << LOG) <= n) LOG++;
        up.assign(LOG, vector<int>(n + 1, root));
        tin.assign(n + 1, 0), who.assign(n + 1, 0), dep.assign(n + 1, 0), dw.assign(n + 1, 0);
        vector<int> st = {root}, seen(n + 1, 0);
        seen[root] = 1;
        int t = 0;
        while (!st.empty()) { // iterative preorder
            int u = st.back();
            st.pop_back(), tin[u] = t, who[t++] = u;
            for (auto [v, w] : adj[u])
                if (!seen[v]) {
                    seen[v] = 1, up[0][v] = u, dep[v] = dep[u] + 1, dw[v] = dw[u] + w;
                    st.push_back(v);
                }
        }
        for (int k = 1; k < LOG; k++)
            for (int v = 1; v <= n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
    }
    int lca(int a, int b) const {
        if (dep[a] < dep[b]) swap(a, b);
        for (int k = LOG - 1; k >= 0; k--)
            if (dep[a] - (1 << k) >= dep[b]) a = up[k][a];
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--)
            if (up[k][a] != up[k][b]) a = up[k][a], b = up[k][b];
        return up[0][a];
    }
    ll dist(int a, int b) const { return dw[a] + dw[b] - 2 * dw[lca(a, b)]; }
    ll dist_e(int a, int b) const { return dep[a] + dep[b] - 2 * dep[lca(a, b)]; }

    void apply(int v, int sign) { // add / remove v's contribution between its tin-neighbours
        if (on.empty()) return;
        auto it = on.lower_bound(tin[v]);
        int nx = who[it == on.end() ? *on.begin() : *it];
        int pv = who[it == on.begin() ? *on.rbegin() : *prev(it)];
        sum += sign * (dist(pv, v) + dist(v, nx) - dist(pv, nx));
        sumE += sign * (dist_e(pv, v) + dist_e(v, nx) - dist_e(pv, nx));
    }
    void toggle(int v) {
        if (on.count(tin[v])) on.erase(tin[v]), apply(v, -1);
        else apply(v, +1), on.insert(tin[v]);
    }
    bool marked(int v) const { return on.count(tin[v]); }
    ll length() const { return sum / 2; }
    ll edges() const { return sumE / 2; }
};
