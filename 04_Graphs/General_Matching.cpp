// Use when:
//   - "pair up people who are friends, as many pairs as possible", graph has odd cycles
//   - max matching when the graph is not bipartite (else use Hopcroft_Karp)
// Note: 1-based; match[v] = 0 means v is unmatched.
// Time: O(n^3) worst, fine for n <= ~2000

#include <bits/stdc++.h>
using namespace std;

struct General_Matching {
    int n, t = 0;
    vector<vector<int>> g;
    vector<int> vis, par, orig, match, aux;
    queue<int> Q;

    General_Matching(int n)
        : n(n), g(n + 1), vis(n + 1), par(n + 1), orig(n + 1), match(n + 1), aux(n + 1) {}

    void add_edge(int u, int v) { // undirected
        if (u == v) return;
        g[u].push_back(v), g[v].push_back(u);
    }

    void augment(int u, int v) { // internal
        int pv, nv;
        do {
            pv = par[v], nv = match[pv];
            match[v] = pv, match[pv] = v;
            v = nv;
        } while (u != pv);
    }
    int lca(int v, int w) { // internal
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
    void blossom(int v, int w, int a) { // internal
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

    int solve() { // returns the number of pairs, fills match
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

    vector<pair<int, int>> pairs() const { // returns the pairs (u, v), u < v
        vector<pair<int, int>> r;
        for (int v = 1; v <= n; v++)
            if (match[v] > v) r.push_back({v, match[v]});
        return r;
    }
};
