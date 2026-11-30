#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Johnson.cpp"
signed main() {
    mt19937 rng(6); int cases = 0, negc = 0;
    for (int it = 0; it < 20000; it++) {
        int n = rng() % 7 + 1, m = rng() % 14; bool big = it % 13 == 0;
        Johnson J(n); const int I = LLONG_MAX / 4;
        vector<vector<int>> F(n + 1, vector<int>(n + 1, I));
        for (int i = 1; i <= n; i++) F[i][i] = 0;
        for (int i = 0; i < m; i++) {
            int u = rng() % n + 1, v = rng() % n + 1, w = (int)(rng() % 12) - 3;
            if (big) w = (int)1e12 * ((int)(rng() % 7) - 1);
            J.add_edge(u, v, w); F[u][v] = min(F[u][v], w);
        }
        for (int k = 1; k <= n; k++) for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++)
            if (F[i][k] < I && F[k][j] < I) F[i][j] = min(F[i][j], F[i][k] + F[k][j]);
        bool neg = false; for (int i = 1; i <= n; i++) neg |= F[i][i] < 0;
        bool ok = J.build();
        assert(ok == !neg);
        if (neg) { negc++; assert(J.d.empty()); continue; }
        for (int i = 1; i <= n; i++) {
            auto fr = J.from(i);
            for (int j = 1; j <= n; j++) {
                int want = F[i][j];
                if (J.d[i][j] != want || fr[j] != want) { printf("bad it %lld\n", it); return 1; }
                assert(J.is_inf(J.d[i][j]) == (want == I));
            }
        }
        cases++;
    }
    printf("ok %lld (neg cycles %lld)\n", cases, negc);
}
