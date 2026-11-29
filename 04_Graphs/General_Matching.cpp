// General Matching: maximum matching in any undirected graph (not only bipartite), Edmonds'
//                   blossom algorithm.
// Use when: "pair up people / cells, each at most once, maximize pairs" and the graph can have
//           odd cycles; "can everyone be paired" (perfect matching); 2 x k dominoes on a graph.
// Usage: General_Matching M(n); M.add_edge(u, v); int k = M.solve();
//        M.match[v] : partner of v, 0 if unmatched;  M.pairs() : list of matched (u, v), u < v
// Handles: multi-edges, self loops (ignored), isolated nodes, disconnected graphs.
// Time: O(n * m) per augmentation round, O(n^3) worst; fine for n <= ~2000
// Indexing: 1-based nodes 1..n (0 means "none")
// Note: bipartite graphs: Hopcroft_Karp.cpp is faster. Weighted general matching is NOT this.

#include <bits/stdc++.h>
using namespace std;

struct General_Matching {
    int n, t = 0;
    vector<vector<int>> g;
    vector<int> vis, par, orig, match, aux;
    queue<int> Q;

    General_Matching(int n)
        : n(n), g(n + 1), vis(n + 1), par(n + 1), orig(n + 1), match(n + 1), aux(n + 1) {}

    void add_edge(int u, int v) {
        if (u == v) return;
        g[u].push_back(v), g[v].push_back(u);
    }

    void augment(int u, int v) {
        int pv, nv;
        do {
            pv = par[v], nv = match[pv];
            match[v] = pv, match[pv] = v;
            v = nv;
        } while (u != pv);
    }
    int lca(int v, int w) {
        ++t;
        while (true) {
            if (v) {
                if (aux[v] == t) return v;
                aux[v] = t;
                v = orig[par[match[v]]];
            }
            swap(v, w);
        }
    }
    void blossom(int v, int w, int a) {
        while (orig[v] != a) {
            par[v] = w, w = match[v];
            if (vis[w] == 1) Q.push(w), vis[w] = 0;
            orig[v] = orig[w] = a;
            v = par[w];
        }
    }
    bool bfs(int u) { // augmenting path from the free node u
        fill(vis.begin(), vis.end(), -1);
        iota(orig.begin(), orig.end(), 0);
        Q = queue<int>();
        Q.push(u), vis[u] = 0;
        while (!Q.empty()) {
            int v = Q.front();
            Q.pop();
            for (int x : g[v]) {
                if (vis[x] == -1) {
                    par[x] = v, vis[x] = 1;
                    if (!match[x]) return augment(u, x), true;
                    Q.push(match[x]), vis[match[x]] = 0;
                } else if (vis[x] == 0 && orig[v] != orig[x]) {
                    int a = lca(orig[v], orig[x]);
                    blossom(x, v, a), blossom(v, x, a);
                }
            }
        }
        return false;
    }

    int solve() {
        mt19937 rnd(712367);
        int ans = 0;
        vector<int> p(n);
        iota(p.begin(), p.end(), 1);
        shuffle(p.begin(), p.end(), rnd);
        for (int i = 1; i <= n; i++) shuffle(g[i].begin(), g[i].end(), rnd);
        for (int u : p) // greedy start
            if (!match[u])
                for (int v : g[u])
                    if (!match[v]) {
                        match[u] = v, match[v] = u, ++ans;
                        break;
                    }
        for (int i = 1; i <= n; i++)
            if (!match[i] && bfs(i)) ++ans;
        return ans;
    }

    vector<pair<int, int>> pairs() const {
        vector<pair<int, int>> r;
        for (int v = 1; v <= n; v++)
            if (match[v] > v) r.push_back({v, match[v]});
        return r;
    }
};
