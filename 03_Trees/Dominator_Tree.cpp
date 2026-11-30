// Dominator Tree: for a directed graph and a root, idom[v] = the closest node that EVERY path
//                 root -> v must pass through (Lengauer-Tarjan).
// Use when: "nodes that every path from 1 to v visits", "critical / unavoidable rooms",
//           "removing which single node disconnects v from the source", flow-graph dominators.
// Usage: Dominator_Tree d(n); d.add_edge(u, v); vector<int> idom = d.build(root);
//        d.dominates(a, b);  // every root -> b path passes a (a == b counts)
//        d.tree[u] : children of u in the dominator tree;  d.reachable(v)
// Handles: unreachable nodes (idom = -1), multi-edges, self loops, idom[root] = root.
// Time: O((n + m) log n)
// Indexing: 1-based nodes 1..n
// Note: iterative DFS and DSU (safe for n = 2e5 chains). Call build once.

#include <bits/stdc++.h>
using namespace std;

struct Dominator_Tree {
    int n;
    vector<vector<int>> g, tree;
    vector<int> idom, tin, tout;

    Dominator_Tree(int n) : n(n), g(n + 1) {}

    void add_edge(int u, int v) { g[u].push_back(v); }

    vector<int> build(int root = 1) {
        // number nodes 0..T-1 in DFS preorder
        vector<int> id(n + 1, -1), rev, par_, it(n + 1, 0);
        vector<int> stk{root};
        id[root] = 0, rev.push_back(root), par_.push_back(-1);
        while (!stk.empty()) {
            int u = stk.back();
            if (it[u] < (int)g[u].size()) {
                int v = g[u][it[u]++];
                if (id[v] == -1) {
                    id[v] = rev.size(), rev.push_back(v), par_.push_back(id[u]);
                    stk.push_back(v);
                }
            } else stk.pop_back();
        }
        int T = rev.size();
        vector<vector<int>> rg(T), bucket(T);
        for (int i = 0; i < T; i++)
            for (int v : g[rev[i]]) rg[id[v]].push_back(i);
        vector<int> sdom(T), dsu(T), best(T), idm(T, 0), path;
        for (int i = 0; i < T; i++) sdom[i] = dsu[i] = best[i] = i;
        auto eval = [&](int x) {
            path.clear();
            int r = x;
            while (dsu[r] != r) path.push_back(r), r = dsu[r];
            for (int j = (int)path.size() - 1; j >= 0; j--) {
                int y = path[j], p = dsu[y];
                if (p != r && sdom[best[p]] < sdom[best[y]]) best[y] = best[p]; // r excluded
                dsu[y] = r;
            }
            return best[x];
        };
        for (int i = T - 1; i >= 0; i--) {
            for (int u : rg[i]) sdom[i] = min(sdom[i], sdom[eval(u)]);
            if (i > 0) bucket[sdom[i]].push_back(i);
            for (int w : bucket[i]) {
                int v = eval(w);
                idm[w] = sdom[v] == sdom[w] ? sdom[w] : v;
            }
            if (i > 0) dsu[i] = par_[i];
        }
        for (int i = 1; i < T; i++)
            if (idm[i] != sdom[i]) idm[i] = idm[idm[i]];
        idom.assign(n + 1, -1), tree.assign(n + 1, {});
        idom[root] = root;
        for (int i = 1; i < T; i++) idom[rev[i]] = rev[idm[i]], tree[rev[idm[i]]].push_back(rev[i]);
        // Euler times on the dominator tree for dominates()
        tin.assign(n + 1, -1), tout.assign(n + 1, -1);
        int timer = 0;
        vector<pair<int, int>> st{{root, 0}};
        tin[root] = timer++;
        while (!st.empty()) {
            auto &[u, k] = st.back();
            if (k < (int)tree[u].size()) {
                int v = tree[u][k++];
                tin[v] = timer++;
                st.push_back({v, 0});
            } else tout[u] = timer++, st.pop_back();
        }
        return idom;
    }

    bool reachable(int v) const { return idom[v] != -1; }
    bool dominates(int a, int b) const {
        if (!reachable(a) || !reachable(b)) return false;
        return tin[a] <= tin[b] && tout[b] <= tout[a];
    }
};
