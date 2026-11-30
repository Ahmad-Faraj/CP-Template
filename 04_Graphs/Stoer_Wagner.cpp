// Use when:
//   - "remove edges of least total weight so the graph falls apart", no s / t given
//   - fewest edges to delete to disconnect the graph (all weights 1)
// Note: 1-based. n >= 2. Weights >= 0. side = the nodes of one part.
// Time: O(n^3), n <= ~500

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
