// Gomory Hu: a tree on the same nodes where min cut(u, v) of the undirected graph = the smallest
//            edge on the tree path u..v; built with n - 1 max flows (Gusfield).
// Use when: "min cut between every pair", "sum over all pairs of max flow", many s-t min cut
//           queries on one undirected graph, "pair with the smallest / largest min cut".
// Usage: Gomory_Hu G(n); G.add_edge(u, v, cap);           // undirected
//        auto tree = G.build();      // vector of {u, par, cut}: tree edge u - par of weight cut
//        G.min_cut(u, v);            // after build: O(n) walk on the tree
//        G.all_pairs();              // after build: n+1 x n+1 matrix of min cuts, O(n^2)
// Handles: disconnected graphs (cut 0), multi-edges, self loops (ignored), n = 1.
// Time: build (n - 1) * Dinic = O(n * V^2 * E) worst, fast in practice for n <= ~3000
// Indexing: 1-based nodes 1..n
// Note: undirected only. Dinic's dfs recurses up to V deep.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Gomory_Hu {
    struct edge {
        int to, rev;
        ll flow, cap;
    };
    static constexpr ll inf = 1LL << 61;
    int n, s, t;
    vector<vector<edge>> g;
    vector<int> d, done, par;
    vector<ll> up; // up[v] = cut weight of the tree edge v - par[v]

    Gomory_Hu(int n) : n(n), g(n + 1) {}

    void add_edge(int u, int v, ll c) {
        if (u == v) return;
        int a = g[u].size(), b = g[v].size();
        g[u].push_back({v, b, 0, c});
        g[v].push_back({u, a, 0, c});
    }

    bool bfs() {
        d.assign(n + 1, -1);
        d[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (auto &e : g[u])
                if (d[e.to] == -1 && e.flow < e.cap) d[e.to] = d[u] + 1, q.push(e.to);
        }
        return d[t] != -1;
    }
    ll dfs(int u, ll f) {
        if (u == t) return f;
        for (int &i = done[u]; i < (int)g[u].size(); i++) {
            edge &e = g[u][i];
            if (e.cap <= e.flow || d[e.to] != d[u] + 1) continue;
            ll nw = dfs(e.to, min(f, e.cap - e.flow));
            if (nw > 0) {
                e.flow += nw, g[e.to][e.rev].flow -= nw;
                return nw;
            }
        }
        return 0;
    }
    ll flow(int _s, int _t) {
        for (auto &v : g)
            for (auto &e : v) e.flow = 0;
        s = _s, t = _t;
        ll f = 0;
        while (bfs()) {
            done.assign(n + 1, 0);
            while (ll nw = dfs(s, inf)) f += nw;
        }
        return f; // afterwards d[v] != -1 <=> v is on s's side of the min cut
    }

    vector<array<ll, 3>> build() {
        par.assign(n + 1, 1), up.assign(n + 1, 0);
        vector<array<ll, 3>> tree;
        for (int i = 2; i <= n; i++) {
            up[i] = flow(i, par[i]);
            tree.push_back({i, par[i], up[i]});
            for (int j = i + 1; j <= n; j++)
                if (par[j] == par[i] && d[j] != -1) par[j] = i;
        }
        par[1] = 0;
        return tree;
    }

    ll min_cut(int u, int v) { // smallest edge on the tree path u..v
        if (u == v) return inf;
        vector<int> dep(n + 1, -1);
        dep[1] = 0;
        auto fill = [&](int x) { // depth via parents, no recursion
            vector<int> stk;
            while (dep[x] == -1) stk.push_back(x), x = par[x];
            while (!stk.empty()) dep[stk.back()] = dep[par[stk.back()]] + 1, stk.pop_back();
        };
        fill(u), fill(v);
        ll best = inf;
        while (u != v) {
            if (dep[u] < dep[v]) swap(u, v);
            best = min(best, up[u]), u = par[u];
        }
        return best;
    }

    vector<vector<ll>> all_pairs() {
        vector<vector<ll>> res(n + 1, vector<ll>(n + 1, inf));
        vector<vector<pair<int, ll>>> adj(n + 1);
        for (int v = 2; v <= n; v++)
            adj[v].push_back({par[v], up[v]}), adj[par[v]].push_back({v, up[v]});
        for (int s0 = 1; s0 <= n; s0++) { // BFS keeping the min edge so far
            vector<int> q{s0};
            vector<char> seen(n + 1, 0);
            seen[s0] = 1;
            for (size_t i = 0; i < q.size(); i++)
                for (auto [v, w] : adj[q[i]])
                    if (!seen[v]) seen[v] = 1, res[s0][v] = min(res[s0][q[i]], w), q.push_back(v);
        }
        return res;
    }
};
