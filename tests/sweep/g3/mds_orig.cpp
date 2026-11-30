// Max Density Subgraph: the node set S maximizing (edge weight inside S) / |S|, exact as a
//                       fraction, via Goldberg's min cut + Dinkelbach iteration.
// Use when: "choose a group of people maximizing friendships per person", "densest subgraph",
//           "maximize average (edges / nodes)" (UVa 1389 Hard Life).
// Usage: Max_Density_Subgraph g(n); g.add_edge(u, v, w = 1); auto [num, den] = g.solve();
//        g.nodes (the chosen set S, sorted)
// Handles: no edges (density 0, S = {1}), multi-edges (weights add up), isolated nodes, edge
//          weights. Self loops count once inside S if their node is chosen.
// Time: a few (usually < 10) max flows of O(V^2 E), V = n + 2, E = n + m
// Indexing: 1-based nodes 1..n
// Note: weights >= 0 integers. n * total weight * n must fit in long long. The returned S is a
//       smallest-cut optimal set; other optimal sets may exist.

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Max_Density_Subgraph {
    struct Dinic { // self-contained, integer capacities
        struct E {
            int to;
            ll cap;
        };
        int n;
        vector<E> e;
        vector<vector<int>> g;
        vector<int> lvl, it;
        Dinic(int n) : n(n), g(n), lvl(n), it(n) {}
        void add(int u, int v, ll c, ll rc = 0) {
            g[u].push_back((int)e.size()), e.push_back({v, c});
            g[v].push_back((int)e.size()), e.push_back({u, rc});
        }
        bool bfs(int s, int t) {
            fill(lvl.begin(), lvl.end(), -1);
            queue<int> q;
            lvl[s] = 0, q.push(s);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int id : g[u]) {
                    int v = e[id].to;
                    if (e[id].cap > 0 && lvl[v] < 0) lvl[v] = lvl[u] + 1, q.push(v);
                }
            }
            return lvl[t] >= 0;
        }
        ll dfs(int u, int t, ll f) {
            if (u == t) return f;
            for (int &i = it[u]; i < (int)g[u].size(); i++) {
                int id = g[u][i], v = e[id].to;
                if (e[id].cap > 0 && lvl[v] == lvl[u] + 1) {
                    ll d = dfs(v, t, min(f, e[id].cap));
                    if (d > 0) {
                        e[id].cap -= d, e[id ^ 1].cap += d;
                        return d;
                    }
                }
            }
            return 0;
        }
        ll max_flow(int s, int t) {
            ll flow = 0;
            while (bfs(s, t)) {
                fill(it.begin(), it.end(), 0);
                while (ll f = dfs(s, t, numeric_limits<ll>::max())) flow += f;
            }
            return flow;
        }
    };

    int n;
    vector<array<ll, 3>> edges; // {u, v, w}
    vector<int> nodes;

    Max_Density_Subgraph(int n) : n(n) {}

    void add_edge(int u, int v, ll w = 1) { edges.push_back({u, v, w}); }

    // best S for density p / q: maximizes q * w(S) - p * |S|; returns S (empty if max is 0)
    vector<int> best_set(ll p, ll q) {
        int s = 0, t = n + 1;
        Dinic F(n + 2);
        vector<ll> deg(n + 1, 0);
        ll m = 0;
        for (auto &e : edges) {
            m += e[2];
            if (e[0] == e[1]) deg[e[0]] += 2 * e[2];
            else {
                deg[e[0]] += e[2], deg[e[1]] += e[2];
                F.add((int)e[0], (int)e[1], q * e[2], q * e[2]);
            }
        }
        for (int i = 1; i <= n; i++) {
            F.add(s, i, m * q);
            F.add(i, t, m * q + 2 * p - deg[i] * q);
        }
        ll cut = F.max_flow(s, t); // = n*m*q + 2 * min over S of (p|S| - q w(S))
        vector<int> S;
        if (cut >= (ll)n * m * q) return S;
        for (int i = 1; i <= n; i++)
            if (F.lvl[i] >= 0) S.push_back(i); // reachable from s after the last bfs
        return S;
    }

    pair<ll, ll> solve() {
        ll p = 0, q = 1;
        nodes = {1};
        while (true) {
            vector<int> S = best_set(p, q);
            if (S.empty()) break;
            vector<char> in(n + 1, 0);
            for (int v : S) in[v] = 1;
            ll w = 0;
            for (auto &e : edges)
                if (in[e[0]] && in[e[1]]) w += e[2];
            ll g = __gcd(w, (ll)S.size());
            p = w / g, q = (ll)S.size() / g;
            nodes = S;
        }
        return {p, q};
    }
};
