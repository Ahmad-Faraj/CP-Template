#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/K_Shortest_Paths.cpp"
const int LM = 40;
signed main() {
    mt19937 rng(7); int cases = 0;
    for (int it = 0; it < 8000; it++) {
        int n = rng() % 5 + 1, m = rng() % 9, k = rng() % 6 + 1; bool zero = rng() % 3 == 0;
        K_Shortest_Paths<ll> g(n); vector<array<int,3>> E;
        for (int i = 0; i < m; i++) {
            int u = rng() % n + 1, v = rng() % n + 1, w = rng() % 4 + (zero ? 0 : 1);
            bool bi = rng() % 2;
            g.add_edge(u, v, w, bi); E.push_back({u, v, w}); if (bi) E.push_back({v, u, w});
        }
        int s = rng() % n + 1, t = rng() % n + 1;
        // cnt[L][v] capped at k
        vector<vector<int>> c(LM + 1, vector<int>(n + 1, 0));
        c[0][s] = 1;
        for (int L = 0; L <= LM; L++) {
            for (int rep = 0; rep < n * k + 2; rep++) { // zero-weight closure
                vector<int> nc(n + 1, 0);
                for (int v = 1; v <= n; v++) nc[v] = (L == 0 && v == s);
                for (auto [u, v, w] : E) if (w <= L) nc[v] += c[L - w][u];
                for (auto &x : nc) x = min(x, k);
                c[L] = nc;
            }
        }
        auto lst = [&](int v) { vector<int> B; for (int L = 0; L <= LM; L++) for (int j = 0; j < c[L][v] && (int)B.size() < k; j++) B.push_back(L); return B; };
        auto cmp = [&](vector<ll> R, vector<int> B) {
            assert((int)R.size() <= k && is_sorted(R.begin(), R.end()));
            for (int i = 0; i < (int)B.size(); i++) if (i >= (int)R.size() || R[i] != B[i]) return false;
            for (int i = B.size(); i < (int)R.size(); i++) if (R[i] <= LM) return false;
            if ((int)B.size() < k && (int)R.size() > (int)B.size() && R[B.size()] <= LM) return false;
            return true;
        };
        if (!cmp(g.solve(s, t, k), lst(t))) { printf("solve bad it %lld\n", it); return 1; }
        auto all = g.solve_all(s, k);
        for (int v = 1; v <= n; v++) if (!cmp(all[v], lst(v))) { printf("all bad it %lld\n", it); return 1; }
        cases++;
    }
    printf("ok %lld\n", cases);
}
