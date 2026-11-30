// What: a tree DP answer computed with EVERY node as the root, O(n) total.
// Use when:
//   - sum of distances from each node to all others (CSES 1133)
//   - for each node, the distance to the farthest node (CSES 1132)
// Usage: callbacks and a ready sum-of-distances recipe: see the comment above solve()
// Note: 1-based. merge must not depend on child order.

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

    // returns ans[v] = dp of v when v is the root, where
    // dp[v] = add_root(merge over children c of edge(dp[c], w(v, c)), v)
    // sum of distances: T = pair<ll, ll> {size, sum}; id = {0, 0}; answer = ans[v].second
    //   merge = [](T a, T b) { return T{a.first + b.first, a.second + b.second}; };
    //   edge = [](T x, ll w) { return T{x.first, x.second + x.first * w}; };
    //   add_root = [](T x, int v) { return T{x.first + 1, x.second}; };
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
