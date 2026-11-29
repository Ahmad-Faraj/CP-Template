// Stoer Wagner: global minimum cut of an undirected weighted graph (no s / t given) and one side.
// Use when: "cut the network into two non-empty parts as cheaply as possible", "min edges to
//           remove to disconnect the graph" (edge connectivity), no source / sink fixed.
// Usage: Stoer_Wagner sw(n); sw.add_edge(u, v, w);
//        auto [cut, side] = sw.min_cut();   // side = nodes of one part (non-empty, not all)
// Handles: multi-edges (weights add), self loops (ignored), disconnected graph (cut 0).
// Time: O(n^3)
// Indexing: 1-based nodes 1..n
// Note: n >= 2. Adjacency matrix: n <= ~500. Weights >= 0, total < 1e18.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Stoer_Wagner {
    int n;
    vector<vector<ll>> mat;

    Stoer_Wagner(int n) : n(n), mat(n, vector<ll>(n, 0)) {}

    void add_edge(int u, int v, ll w) {
        if (u == v) return;
        mat[u - 1][v - 1] += w, mat[v - 1][u - 1] += w;
    }

    pair<ll, vector<int>> min_cut() {
        const ll NEG = LLONG_MIN / 4;
        vector<vector<ll>> m = mat;
        pair<ll, vector<int>> best = {LLONG_MAX, {}};
        vector<vector<int>> co(n);
        for (int i = 0; i < n; i++) co[i] = {i};
        for (int ph = 1; ph < n; ph++) {
            vector<ll> w = m[0];
            int s = 0, t = 0;
            for (int it = 0; it < n - ph; it++) { // maximum adjacency order
                w[t] = NEG;
                s = t, t = max_element(w.begin(), w.end()) - w.begin();
                for (int i = 0; i < n; i++) w[i] += m[t][i];
            }
            if (w[t] - m[t][t] < best.first) best = {w[t] - m[t][t], co[t]};
            co[s].insert(co[s].end(), co[t].begin(), co[t].end());
            for (int i = 0; i < n; i++) m[s][i] += m[t][i];
            for (int i = 0; i < n; i++) m[i][s] = m[s][i];
            m[0][t] = NEG;
        }
        for (int &x : best.second) x++;
        return best;
    }
};
