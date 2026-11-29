// Path Intersection: tree path tools - is x on path u-v, intersection of two paths, the shortest
//                    path containing two paths, and how many of k paths cover each node / edge.
// Use when: "common part of the routes a-b and c-d", "does the walk u-v pass x", "length of the
//           union of k paths", "is this set of nodes one path", "edges used by at least one trip".
// Usage: Path_Intersection T(n); T.add_edge(u, v); T.build(root = 1);
//        T.lca(u, v); T.dist(u, v); T.is_anc(a, u); T.on_path(x, u, v);
//        auto [x, y] = T.intersect(a, b, c, d);  // common path x-y, {-1, -1} if empty
//        auto [x, y] = T.merge(p, q);  // p, q = {u, v}: shortest path containing both, or
//                                     // {-1, -1} if none. {0, 0} = empty (identity): fold it
//                                     // over {v, v} to test "these nodes lie on one path"
//        auto ne = T.edge_cover(paths);  // ne[v] = paths using edge (v, parent v); ne[root] = 0
//        auto nv = T.node_cover(paths);  // nv[v] = paths containing node v
//        T.union_edges(paths);           // edges in the union of all paths (= count ne[v] > 0)
// Handles: u == v (one-node paths), shared endpoints, disjoint paths, paths = {} (all zeros).
// Time: build O(n log n) | lca / dist / on_path / intersect / merge O(log n) | is_anc O(1)
//       edge_cover / node_cover / union_edges O(n + k log n)
// Indexing: 1-based nodes; dist counts edges, so intersection length in nodes = dist(x, y) + 1
// Note: one tree (connected). Iterative, so a path-shaped tree of 2e5 is fine.

#include <bits/stdc++.h>
using namespace std;

struct Path_Intersection {
    int n, LOG, timer = 0;
    vector<vector<int>> adj, up;
    vector<int> dep, tin, tout, order;

    Path_Intersection(int n) : n(n), adj(n + 1), dep(n + 1), tin(n + 1), tout(n + 1) {
        LOG = 1;
        while ((1 << LOG) <= n + 1) LOG++;
        up.assign(LOG, vector<int>(n + 1, 0));
    }

    void add_edge(int u, int v) { adj[u].push_back(v), adj[v].push_back(u); }

    void build(int root = 1) {
        order.clear(), timer = 0;
        vector<int> it(n + 1, 0), st{root};
        up[0][root] = root, dep[root] = 0, tin[root] = timer++, order.push_back(root);
        while (!st.empty()) {
            int u = st.back();
            if (it[u] < (int)adj[u].size()) {
                int v = adj[u][it[u]++];
                if (v == up[0][u]) continue;
                up[0][v] = u, dep[v] = dep[u] + 1, tin[v] = timer++;
                order.push_back(v), st.push_back(v);
            } else tout[u] = timer++, st.pop_back();
        }
        for (int k = 1; k < LOG; k++)
            for (int v = 1; v <= n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
    }

    bool is_anc(int a, int u) { return tin[a] <= tin[u] && tout[u] <= tout[a]; } // a above u

    int lca(int u, int v) {
        if (is_anc(u, v)) return u;
        if (is_anc(v, u)) return v;
        for (int k = LOG - 1; k >= 0; k--)
            if (!is_anc(up[k][u], v)) u = up[k][u];
        return up[0][u];
    }

    int dist(int u, int v) { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }

    bool on_path(int x, int u, int v) {
        int l = lca(u, v);
        return is_anc(l, x) && (is_anc(x, u) || is_anc(x, v));
    }

    pair<int, int> intersect(int a, int b, int c, int d) {
        int cand[4] = {lca(a, c), lca(a, d), lca(b, c), lca(b, d)};
        sort(cand, cand + 4, [&](int x, int y) { return dep[x] > dep[y]; });
        int x = cand[0], y = cand[1];
        if (!on_path(x, a, b) || !on_path(x, c, d)) return {-1, -1};
        return {x, y};
    }

    pair<int, int> merge(pair<int, int> p, pair<int, int> q) {
        if (p.first == 0) return q;
        if (q.first == 0) return p;
        if (p.first == -1 || q.first == -1) return {-1, -1};
        int c[4] = {p.first, p.second, q.first, q.second};
        for (int a : c)
            for (int b : c) {
                bool ok = true;
                for (int x : c) ok = ok && on_path(x, a, b);
                if (ok) return {a, b};
            }
        return {-1, -1};
    }

    vector<int> edge_cover(const vector<pair<int, int>> &paths) {
        vector<int> cnt(n + 1, 0);
        for (auto [u, v] : paths) cnt[u]++, cnt[v]++, cnt[lca(u, v)] -= 2;
        for (int i = n - 1; i > 0; i--) cnt[up[0][order[i]]] += cnt[order[i]];
        cnt[order[0]] = 0;
        return cnt;
    }

    vector<int> node_cover(const vector<pair<int, int>> &paths) {
        vector<int> cnt(n + 1, 0);
        int root = order[0];
        for (auto [u, v] : paths) {
            int l = lca(u, v);
            cnt[u]++, cnt[v]++, cnt[l]--;
            if (l != root) cnt[up[0][l]]--;
        }
        for (int i = n - 1; i > 0; i--) cnt[up[0][order[i]]] += cnt[order[i]];
        return cnt;
    }

    int union_edges(const vector<pair<int, int>> &paths) {
        auto cnt = edge_cover(paths);
        int r = 0;
        for (int v = 1; v <= n; v++) r += cnt[v] > 0;
        return r;
    }
};
