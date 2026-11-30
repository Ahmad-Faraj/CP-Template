// What: from k marked nodes, a small tree of the marked nodes plus their pairwise LCAs (at most
//       2k - 1 nodes, ancestor order kept), so a tree DP per query costs O(k log k), not O(n).
// Use when:
//   - many queries, each gives k nodes (sum of k <= 2e5), and each needs a tree DP over them
//   - "min total weight of edges to cut so no marked node reaches the root", per query
// Note: 1-based. nodes come in dfs order, nodes[0] = top (vpar -1): go in reverse for a
//       bottom-up DP.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Virtual_Tree {
    int n;
    vector<vector<pair<int, ll>>> adj;
    vector<int> par, dep, tin, order, vpar; // vpar[x] = parent in the virtual tree, -1 at top
    vector<ll> wdep;
    vector<vector<int>> st, ch;             // ch[x] = children in the virtual tree
    vector<int> last; // nodes of the previous make()

    Virtual_Tree(int n) : n(n), adj(n + 1) {}

    void add_edge(int u, int v, ll w = 1) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    // internal
    int shallow(int a, int b) const { return dep[a] < dep[b] ? a : b; }

    void build(int root = 1) {
        par.assign(n + 1, 0), dep.assign(n + 1, 0), tin.assign(n + 1, -1), wdep.assign(n + 1, 0);
        vpar.assign(n + 1, -1), ch.assign(n + 1, {}), order.clear();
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
        int m = order.size(), lg = 1;
        while ((1 << lg) < m) lg++;
        st.assign(lg, vector<int>(m));
        st[0] = order;
        for (int k = 1; k < lg; k++)
            for (int i = 0; i + (1 << k) <= m; i++)
                st[k][i] = shallow(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
    }

    int lca(int u, int v) const { // returns the lowest common ancestor
        if (u == v) return u;
        int a = tin[u], b = tin[v];
        if (a > b) swap(a, b);
        a++;
        int k = __lg(b - a + 1);
        return par[shallow(st[k][a], st[k][b - (1 << k) + 1])];
    }

    // returns the total weight of the path u..v
    ll dist(int u, int v) const { return wdep[u] + wdep[v] - 2 * wdep[lca(u, v)]; }
    // returns the weight of the path x .. vpar[x] (0 at top)
    ll len(int x) const { return vpar[x] == -1 ? 0 : wdep[x] - wdep[vpar[x]]; }

    vector<int> make(vector<int> keys) { // returns the virtual tree nodes; fills vpar, ch
        for (int x : last) ch[x].clear(), vpar[x] = -1;
        auto by_tin = [&](int a, int b) { return tin[a] < tin[b]; };
        sort(keys.begin(), keys.end(), by_tin);
        keys.erase(unique(keys.begin(), keys.end()), keys.end());
        int k = keys.size();
        for (int i = 0; i + 1 < k; i++) keys.push_back(lca(keys[i], keys[i + 1]));
        sort(keys.begin(), keys.end(), by_tin);
        keys.erase(unique(keys.begin(), keys.end()), keys.end());
        for (int i = 1; i < (int)keys.size(); i++) {
            int p = lca(keys[i - 1], keys[i]); // parent of keys[i] in the virtual tree
            vpar[keys[i]] = p;
            ch[p].push_back(keys[i]);
        }
        last = keys;
        return keys;
    }
};
