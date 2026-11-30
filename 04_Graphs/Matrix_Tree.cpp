// Use when:
//   - "number of ways to keep n - 1 roads so that everything stays connected", mod p
//   - number of directed trees where every node is reachable from r (or reaches r)
//   - sum over spanning trees of the product of edge weights
// Note: 1-based. mod must be prime. Directed edges go in with add_arc, not add_edge.
// Time: O(n^3), n <= ~500

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// returns det(a) mod a prime, O(n^3); a is 0-based
ll determinant(vector<vector<ll>> a, ll mod) {
    int n = a.size();
    auto pw = [&](ll b, ll e) {
        ll r = 1;
        for (b %= mod; e; e >>= 1, b = b * b % mod)
            if (e & 1) r = r * b % mod;
        return r;
    };
    ll det = 1;
    for (int c = 0; c < n; c++) {
        int p = c;
        while (p < n && a[p][c] == 0) p++;
        if (p == n) return 0;
        if (p != c) swap(a[p], a[c]), det = (mod - det) % mod;
        det = det * a[c][c] % mod;
        ll inv = pw(a[c][c], mod - 2);
        for (int r = c + 1; r < n; r++) {
            if (!a[r][c]) continue;
            ll f = a[r][c] * inv % mod;
            for (int j = c; j < n; j++) a[r][j] = ((a[r][j] - f * a[c][j]) % mod + mod) % mod;
        }
    }
    return det;
}

struct Matrix_Tree {
    int n;
    vector<array<ll, 3>> und, dir;

    Matrix_Tree(int n) : n(n) {}

    // undirected edge, for count_trees
    void add_edge(int u, int v, ll w = 1) { und.push_back({u, v, w}); }
    // directed u -> v, for count_out_trees / count_in_trees
    void add_arc(int u, int v, ll w = 1) { dir.push_back({u, v, w}); }

    // Laplacian without row / column `skip`
    static ll minor_det(vector<vector<ll>> L, int n, int skip, ll mod) {
        vector<vector<ll>> m;
        for (int i = 1; i <= n; i++) {
            if (i == skip) continue;
            vector<ll> row;
            for (int j = 1; j <= n; j++)
                if (j != skip) row.push_back((L[i][j] % mod + mod) % mod);
            m.push_back(row);
        }
        return determinant(m, mod);
    }

    ll count_trees(ll mod) { // returns the number of spanning trees (weighted) mod p
        if (n == 1) return 1 % mod;
        vector<vector<ll>> L(n + 1, vector<ll>(n + 1, 0));
        for (auto [u, v, w] : und) {
            if (u == v) continue;
            w %= mod;
            L[u][u] += w, L[v][v] += w, L[u][v] -= w, L[v][u] -= w;
            L[u][u] %= mod, L[v][v] %= mod, L[u][v] %= mod, L[v][u] %= mod;
        }
        return minor_det(L, n, n, mod);
    }

    ll count_directed(int root, ll mod, bool out) { // internal
        if (n == 1) return 1 % mod;
        vector<vector<ll>> L(n + 1, vector<ll>(n + 1, 0));
        for (auto [u, v, w] : dir) {
            if (u == v) continue;
            w %= mod;
            int d = out ? v : u; // out-tree: in-degree of v; in-tree: out-degree of u
            L[d][d] = (L[d][d] + w) % mod, L[u][v] = (L[u][v] - w) % mod;
        }
        return minor_det(L, n, root, mod);
    }
    // returns trees with every edge pointing away from root
    ll count_out_trees(int root, ll mod) { return count_directed(root, mod, true); }
    // returns trees with every edge pointing toward root
    ll count_in_trees(int root, ll mod) { return count_directed(root, mod, false); }
};
