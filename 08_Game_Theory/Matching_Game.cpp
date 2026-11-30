// Use when: token on s, move along an edge to an unvisited vertex, stuck loses: who wins?
// Usage: g.solve() once after edges; g.first_wins(s) = the player to move from s wins · 1-based
// Time: O(n^3) worst, n <= ~2000
// Note: undirected graphs only.

#include <bits/stdc++.h>
using namespace std;

struct Matching_Game {
    int n, t = 0, max_matching = 0;
    vector<vector<int>> g;
    vector<int> vis, par, orig, match, aux;
    vector<char> free_somewhere; // unmatched in some maximum matching
    queue<int> Q;

    Matching_Game(int n)
        : n(n), g(n + 1), vis(n + 1), par(n + 1), orig(n + 1), match(n + 1), aux(n + 1),
          free_somewhere(n + 1, 0) {}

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
    void blossom(int v, int w, int a, bool mark) {
        while (orig[v] != a) {
            par[v] = w, w = match[v];
            if (mark) free_somewhere[v] = 1;
            if (vis[w] == 1) Q.push(w), vis[w] = 0;
            orig[v] = orig[w] = a;
            v = par[w];
        }
    }
    bool bfs(int u, bool mark) {
        fill(vis.begin(), vis.end(), -1);
        iota(orig.begin(), orig.end(), 0);
        Q = queue<int>();
        Q.push(u), vis[u] = 0;
        while (!Q.empty()) {
            int v = Q.front();
            Q.pop();
            if (mark) free_somewhere[v] = 1;
            for (int x : g[v]) {
                if (vis[x] == -1) {
                    par[x] = v, vis[x] = 1;
                    if (!match[x]) return augment(u, x), true;
                    Q.push(match[x]), vis[match[x]] = 0;
                } else if (vis[x] == 0 && orig[v] != orig[x]) {
                    int a = lca(orig[v], orig[x]);
                    blossom(x, v, a, mark), blossom(v, x, a, mark);
                }
            }
        }
        return false;
    }

    void solve() {
        mt19937 rnd(712367);
        vector<int> p(n);
        iota(p.begin(), p.end(), 1);
        shuffle(p.begin(), p.end(), rnd);
        for (int u : p)
            if (!match[u])
                for (int v : g[u])
                    if (!match[v]) {
                        match[u] = v, match[v] = u, ++max_matching;
                        break;
                    }
        for (int i = 1; i <= n; i++)
            if (!match[i] && bfs(i, false)) ++max_matching;
        for (int i = 1; i <= n; i++) // matching is maximum: these searches only mark
            if (!match[i]) bfs(i, true);
    }

    bool first_wins(int s) const { return !free_somewhere[s]; }
};
