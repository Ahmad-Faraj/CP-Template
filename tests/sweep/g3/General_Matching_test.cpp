#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/General_Matching.cpp"
signed main() {
    mt19937 rng(3); int cases = 0;
    for (int it = 0; it < 30000; it++) {
        int n = rng() % 11 + (it < 100 ? 0 : 1);
        int m = n ? rng() % (n * n / 2 + 2) : 0;
        vector<vector<int>> A(n + 1, vector<int>(n + 1, 0));
        General_Matching M(n);
        for (int i = 0; i < m; i++) {
            int u = rng() % n + 1, v = rng() % n + 1;
            M.add_edge(u, v); if (u != v) A[u][v] = A[v][u] = 1;
        }
        int k = M.solve();
        // brute: dp over masks
        vector<int> dp(1 << n, 0);
        for (int mask = 1; mask < (1 << n); mask++) {
            int i = __builtin_ctzll(mask); int rest = mask & ~(1LL << i);
            dp[mask] = dp[rest];
            for (int j = i + 1; j < n; j++) if ((rest >> j & 1) && A[i + 1][j + 1])
                dp[mask] = max(dp[mask], 1 + dp[rest & ~(1LL << j)]);
        }
        int want = n ? dp[(1 << n) - 1] : 0;
        if (k != want) { printf("bad n=%lld k=%lld want=%lld\n", n, k, want); return 1; }
        auto P = M.pairs(); assert((int)P.size() == k);
        set<int> used;
        for (auto [u, v] : P) { assert(u < v && A[u][v] && M.match[u] == v && M.match[v] == u); assert(used.insert(u).second && used.insert(v).second); }
        for (int v = 1; v <= n; v++) if (!used.count(v)) assert(M.match[v] == 0);
        cases++;
    }
    printf("ok %lld\n", cases);
}
