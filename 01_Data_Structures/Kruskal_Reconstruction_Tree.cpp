// Kruskal Reconstruction Tree: Kruskal's merges as a tree; leaves = vertices, each internal node =
// one merge carrying its edge weight, so "edges with weight <= w" = one subtree.
// Use when: "reachable from u using only edges of weight <= w" (count / k-th / max over that set),
//           "minimise the largest edge on a path u..v" (minimax / bottleneck path), offline
//           "after the roads with cost <= w are built", Peaks-style queries.
// Usage: Kruskal_Reconstruction_Tree krt(n, edges);   // edges: vector<array<ll,3>> {w, u, v}
//        int x = krt.component(u, w);   // KRT node whose leaves = vertices u reaches with <= w
//        krt.lo[x], krt.hi[x];          // its leaves are krt.leaf_order[lo[x] .. hi[x] - 1]
//        krt.component_size(u, w); krt.vertices(x); krt.val[x] (merge weight, 0 at a leaf)
//        krt.max_edge(u, v);            // minimax edge on any u-v path; LLONG_MAX if disconnected
//        krt.connected(u, v); krt.lca(u, v); krt.roots (one per component)
// Handles: disconnected graphs, multi-edges, self loops, u == v (max_edge = 0), isolated vertices.
// Time: build O(m log m + n log n) | component / max_edge / lca O(log n)
// Indexing: vertices 1..n are the leaves, internal nodes n+1 .. total-1, node 0 = sentinel;
//           lo / hi are positions in leaf_order (Euler order of leaves), half-open [lo, hi)
// Note: vertex v sits at position lo[v] in leaf_order, so "subtree of x" is a contiguous range:
//       build any array / segment tree over leaf_order. For "edges >= w" (max bottleneck) pass
//       {-w, u, v} and negate the answers.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Kruskal_Reconstruction_Tree {
    int n, total, LOG;
    vector<int> dsu, lo, hi, leaf_order, roots;
    vector<ll> val; // merge weight of an internal node; 0 at a leaf
    vector<array<int, 2>> child;
    vector<vector<int>> up;

    int find(int x) {
        int r = x;
        while (dsu[r] != r) r = dsu[r];
        while (dsu[x] != r) {
            int nx = dsu[x];
            dsu[x] = r, x = nx;
        }
        return r;
    }

    Kruskal_Reconstruction_Tree(int n, vector<array<ll, 3>> edges) : n(n) {
        sort(edges.begin(), edges.end());
        dsu.resize(2 * n + 1);
        iota(dsu.begin(), dsu.end(), 0);
        val.assign(2 * n + 1, 0);
        child.assign(2 * n + 1, {0, 0});
        int id = n;
        for (auto &e : edges) {
            int a = find((int)(e[1])), b = find((int)(e[2]));
            if (a == b) continue;
            ++id;
            dsu[a] = dsu[b] = id;
            val[id] = e[0], child[id] = {a, b};
        }
        total = id + 1;
        LOG = 1;
        while ((1 << LOG) <= total) LOG++;
        up.assign(LOG, vector<int>(total, 0));
        lo.assign(total, 0), hi.assign(total, 0);
        vector<char> has_parent(total, 0);
        for (int x = n + 1; x < total; x++) has_parent[child[x][0]] = has_parent[child[x][1]] = 1;
        for (int x = 1; x < total; x++)
            if (!has_parent[x]) roots.push_back(x);
        for (int r : roots) { // iterative DFS: the tree can be a chain of depth n
            vector<pair<int, int>> st{{r, 0}};
            while (!st.empty()) {
                auto [u, done] = st.back();
                st.pop_back();
                if (done) { hi[u] = (int)(leaf_order.size()); continue; }
                lo[u] = (int)(leaf_order.size());
                for (int k = 1; k < LOG; k++) up[k][u] = up[k - 1][up[k - 1][u]];
                st.push_back({u, 1});
                if (u <= n) leaf_order.push_back(u);
                else
                    for (int c : child[u]) up[0][c] = u, st.push_back({c, 0});
            }
        }
    }

    bool is_anc(int a, int b) { return lo[a] <= lo[b] && hi[b] <= hi[a]; } // a ancestor of b

    int component(int u, ll w) { // highest ancestor of leaf u whose weight is <= w
        for (int k = LOG - 1; k >= 0; k--)
            if (up[k][u] && val[up[k][u]] <= w) u = up[k][u];
        return u;
    }

    int component_size(int u, ll w) {
        int x = component(u, w);
        return hi[x] - lo[x];
    }

    vector<int> vertices(int x) { // the original vertices in x's subtree
        return vector<int>(leaf_order.begin() + lo[x], leaf_order.begin() + hi[x]);
    }

    bool connected(int u, int v) { return find(u) == find(v); }

    int lca(int u, int v) { // requires connected(u, v)
        if (is_anc(u, v)) return u;
        for (int k = LOG - 1; k >= 0; k--)
            if (up[k][u] && !is_anc(up[k][u], v)) u = up[k][u];
        return up[0][u];
    }

    ll max_edge(int u, int v) { // smallest w such that u, v connect with edges <= w
        if (!connected(u, v)) return LLONG_MAX;
        return val[lca(u, v)];
    }
};
