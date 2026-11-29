// Long Path Decomposition: O(n) tree DP indexed by depth - f_v[d] over the nodes at depth d below
//                          v - where v inherits its deepest child's array for free.
// Use when: "for each v, the depth with most nodes in its subtree" (CF 1009F), "count pairs at
//           distance exactly k" (CF 161D), "number of nodes k levels below v", per-depth DP whose
//           size is the subtree height (O(n log n) small-to-large is too slow / too much memory).
// Usage: Long_Path_Decomposition T(n); T.add_edge(u, v); T.build(root = 1);
//        T.run<ll>(init, merge, done);
//          init(v)                        -> T value of f_v[0] (v itself)
//          merge(v, T* f, const T* g, lg) : fold a light child c into v: g[d] = f_c[d] for
//                                           d < lg, and it lands on f[d + 1] (f = f_v, size len[v])
//          done(v, T* f, int lv)          : f_v is final (lv = len[v]); answer queries of v here
//        T.len[v] = height(v) + 1 = size of f_v;  T.heavy[v] = deepest child (0 for a leaf)
//        Example (nodes at each depth): init = 1; merge: for d < lg: f[d + 1] += g[d];
// Handles: n = 1, path-shaped trees (iterative), any root.
// Not: DPs where inheriting the deep child must change every entry (shift / add to all).
// Time: O(n) plus the cost of your merges (sum of lg over light children <= n)
// Indexing: 1-based nodes; f_v[d] = depth d below v, d = 0 is v
// Note: f_v aliases f_heavy shifted by one: after done(v) the heavy child's array is overwritten.
//       Memory: one buffer of n values of T.

#include <bits/stdc++.h>
using namespace std;

struct Long_Path_Decomposition {
    int n, root = 1;
    vector<vector<int>> adj;
    vector<int> par, len, heavy, order, off; // off[v] = index of f_v[0] in the buffer

    Long_Path_Decomposition(int n) : n(n), adj(n + 1), par(n + 1), len(n + 1), heavy(n + 1),
                                     off(n + 1) {}

    void add_edge(int u, int v) { adj[u].push_back(v), adj[v].push_back(u); }

    void build(int r = 1) {
        root = r, order.clear();
        vector<int> st{r};
        par[r] = 0;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back(), order.push_back(u);
            for (int v : adj[u])
                if (v != par[u]) par[v] = u, st.push_back(v);
        }
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            len[u] = 1, heavy[u] = 0;
            for (int v : adj[u])
                if (v != par[u] && len[v] + 1 > len[u]) len[u] = len[v] + 1, heavy[u] = v;
        }
        // preorder walking heavy children first; a path head gets a fresh block of len[head]
        int ptr = 0;
        order.clear(), st = {r};
        while (!st.empty()) {
            int u = st.back();
            st.pop_back(), order.push_back(u);
            if (u == r || heavy[par[u]] != u) off[u] = ptr, ptr += len[u];
            else off[u] = off[par[u]] + 1;
            for (int v : adj[u])
                if (v != par[u] && v != heavy[u]) st.push_back(v);
            if (heavy[u]) st.push_back(heavy[u]);
        }
    }

    template <class T, class I, class Mg, class Dn> vector<T> run(I init, Mg merge, Dn done) {
        vector<T> buf(n);
        for (int i = n - 1; i >= 0; i--) {
            int v = order[i];
            T *f = buf.data() + off[v];
            f[0] = init(v);
            for (int c : adj[v])
                if (c != par[v] && c != heavy[v])
                    merge(v, f, (const T *)buf.data() + off[c], len[c]);
            done(v, f, len[v]);
        }
        return buf;
    }
};
