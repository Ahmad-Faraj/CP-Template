// What: from weighted edges: the vertices u reaches using only edges of weight <= w, and the
//       smallest possible largest edge on a path u..v.
// Use when:
//   - "minimise the largest edge on a path from u to v" for many pairs
//   - count / list / k-th of the vertices u reaches with edges <= w
//   - offline "after the roads with cost <= w are built, how big is u's region"
// Usage: edges are {w, u, v}, 1..n; x = krt.component(u, w), then krt.vertices(x) lists them
// Note: max_edge = LLONG_MAX if disconnected. For "edges >= w" pass {-w, u, v} and negate.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Kruskal_Reconstruction_Tree {
    int n, total, LOG;
    vector<int> dsu, lo, hi, leaf_order, roots;
    vector<ll> val; // merge weight of an internal node; 0 at a leaf
    vector<array<int, 2>> child;
    vector<vector<int>> up;

    int find(int x) { // internal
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

    int component_size(int u, ll w) { // returns how many vertices u reaches with edges <= w
        int x = component(u, w);
        return hi[x] - lo[x];
    }

    vector<int> vertices(int x) { // the original vertices in x's subtree
        return vector<int>(leaf_order.begin() + lo[x], leaf_order.begin() + hi[x]);
    }

    // returns whether u and v are connected at all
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
