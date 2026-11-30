// Use when: O(n) tree DP f_v[d] over the nodes d levels below v: CF 1009F, "pairs at distance
//           exactly k" (CF 161D), when small-to-large is too slow / too much memory.
// Usage: Long_Path_Decomposition T(n); T.build(root); T.run<ll>(init, merge, done);
//          init(v)                   -> f_v[0]
//          merge(v, T* f, const T* g, lg) : light child c, g[d] = f_c[d] (d < lg) -> f[d + 1]
//          done(v, T* f, int lv)    : f_v final (size lv); answer v's queries here
// Note: after done(v) the heavy child's array is overwritten.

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
