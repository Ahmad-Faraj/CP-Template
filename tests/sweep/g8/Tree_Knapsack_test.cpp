#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "05_DP/Tree_Knapsack.cpp"
mt19937 rng(7);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    for (int it = 0; it < 20000; it++) {
        int n = rnd(1, 9), K = rnd(0, 10), root = rnd(1, n);
        Tree_Knapsack T(n, K);
        vector<pair<int, int>> E;
        for (int v = 2; v <= n; v++) E.push_back({rnd(1, v - 1), v});
        for (auto [u, v] : E) T.add_edge(u, v);
        for (int v = 1; v <= n; v++) T.val[v] = rnd(-5, 5);
        auto d = T.solve(root);
        vector<vector<int>> g(n + 1);
        for (auto [u, v] : E) g[u].push_back(v), g[v].push_back(u);
        vector<int> par(n + 1, 0), st = {root}, vis(n + 1, 0);
        vis[root] = 1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int v : g[u])
                if (!vis[v]) vis[v] = 1, par[v] = u, st.push_back(v);
        }
        vector<ll> b(K + 1, Tree_Knapsack::NEG);
        b[0] = 0;
        for (int m = 1; m < (1 << n); m++) {
            bool ok = true;
            ll s = 0;
            int c = 0;
            for (int v = 1; v <= n; v++)
                if (m >> (v - 1) & 1) {
                    c++, s += T.val[v];
                    if (v != root && !(m >> (par[v] - 1) & 1)) ok = false;
                }
            if (ok && c <= K) b[c] = max(b[c], s);
        }
        assert((int)d.size() == K + 1);
        for (int j = 0; j <= K; j++) assert(d[j] == b[j]);
    }
    int n = 200000; // path: no stack overflow
    Tree_Knapsack T(n, 3);
    for (int v = 2; v <= n; v++) T.add_edge(v - 1, v), T.val[v] = 1;
    auto d = T.solve(1);
    assert(d[3] == 2);
    puts("Tree_Knapsack OK");
}
