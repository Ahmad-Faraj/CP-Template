// What: tree DP where each node v keeps an array f_v[d] = something about the nodes exactly d
//       levels below v (e.g. how many there are), O(n) total.
// Use when:
//   - for each v, the depth d with the most nodes d levels below v (CF 1009F)
//   - number of pairs at distance exactly k (CF 161D)
//   - any DP indexed by depth where small-to-large is too slow
// Usage: T.build(root) first, then T.run<ll>(init, merge, done); callbacks: comment above run()
// Note: 1-based. f_v is overwritten after done(v, ...): answer v's queries inside done.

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

    // f_v[d + 1] starts as the deepest child's f[d]; init(v) returns f_v[0];
    // merge(v, f, g, lg): add another child's g[0..lg) into f[1..];
    // done(v, f, lv): f = f_v final, size lv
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
