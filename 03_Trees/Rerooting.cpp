// Rerooting: a rooted tree DP evaluated for EVERY choice of root in O(n) merges.
// Use when: "for each vertex, if it were the root ...", "sum of distances from every node",
//           "farthest node from every vertex", answers per root of the same subtree DP.
// Usage: Rerooting<T> r(n); r.add_edge(u, v, w = 1);
//        vector<T> ans = r.solve(id, merge, edge, add_root);
//          id                 : identity of merge (the value of "no children")
//          merge(T a, T b)    : combine two children's contributions (associative, commutative)
//          edge(T x, ll w)    : turn a child's dp into its contribution through an edge of weight w
//          add_root(T x, int v): turn the merged contributions of v's children into dp[v]
//        dp[v] = add_root(merge over children c of edge(dp[c], w(v, c)), v);
//        ans[r] = dp[r] when the tree is rooted at r
// Example (sum of distances): T = pair<ll, ll> {size, sum}; id = {0, 0};
//        merge = [](T a, T b) { return T{a.first + b.first, a.second + b.second}; };
//        edge = [](T x, ll w) { return T{x.first, x.second + x.first * w}; };
//        add_root = [](T x, int v) { return T{x.first + 1, x.second}; }; // ans[v].second
// Handles: forests (each component separately), n = 1, weighted edges, path-shaped trees.
// Time: O(n) calls of each lambda
// Indexing: 1-based nodes 1..n
// Note: iterative (no recursion). merge must not depend on child order.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <typename T> struct Rerooting {
    int n;
    vector<vector<pair<int, ll>>> adj;

    Rerooting(int n) : n(n), adj(n + 1) {}

    void add_edge(int u, int v, ll w = 1) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    template <typename M, typename E, typename R>
    vector<T> solve(T id, M merge, E edge, R add_root) {
        vector<int> par(n + 1, -1), order;
        vector<ll> pw(n + 1, 0); // weight of the edge to the parent
        vector<char> seen(n + 1, 0);
        for (int s = 1; s <= n; s++) {
            if (seen[s]) continue;
            seen[s] = 1;
            size_t head = order.size();
            order.push_back(s);
            while (head < order.size()) {
                int u = order[head++];
                for (auto [v, w] : adj[u])
                    if (!seen[v]) seen[v] = 1, par[v] = u, pw[v] = w, order.push_back(v);
            }
        }
        vector<T> down(n + 1, id), up(n + 1, id), ans(n + 1, id);
        // up[v] = contribution of the parent side of v, already pushed through the edge to v
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            T acc = id;
            for (auto [v, w] : adj[u])
                if (v != par[u]) acc = merge(acc, edge(down[v], w));
            down[u] = add_root(acc, u);
        }
        vector<T> pre, val;
        for (int u : order) {
            val.clear();
            vector<int> kids;
            vector<ll> kw;
            for (auto [v, w] : adj[u])
                if (v != par[u])
                    kids.push_back(v), kw.push_back(w), val.push_back(edge(down[v], w));
            int k = kids.size();
            pre.assign(k + 1, id);
            for (int i = 0; i < k; i++) pre[i + 1] = merge(pre[i], val[i]);
            T top = par[u] == -1 ? id : up[u];
            ans[u] = add_root(merge(top, pre[k]), u);
            T suf = id;
            for (int i = k - 1; i >= 0; i--) {
                T without = merge(top, merge(pre[i], suf));
                up[kids[i]] = edge(add_root(without, u), kw[i]);
                suf = merge(val[i], suf);
            }
        }
        return ans;
    }
};
