#include "pre.h"
#include "../../../02_Range_Query/Higher_Order_Difference.cpp"
#include "post.h"
ll C_(ll a, ll b, ll M) { if (b < 0 || a < b) return 0; ll r = 1 % M; vector<vector<ll>> c(a + 1, vector<ll>(b + 1, 0)); for (int i = 0; i <= a; i++) { c[i][0] = 1 % M; for (int j = 1; j <= min(i, b); j++) c[i][j] = (c[i-1][j-1] + (j <= i - 1 ? c[i-1][j] : 0)) % M; } (void)r; return c[a][b]; }
void test(ll MOD) {
    for (int it = 0; it < 1500; it++, cs_++) {
        int n = rnd(1, 9), K = rnd(0, 4); Higher_Order_Difference h(n, K, MOD); vector<ll> a(n + 1, 0);
        for (int q = 0; q < 6; q++) {
            int l = rnd(1, n), r = rnd(l, n); if (rnd(0, 9) == 0) r = l - 1; int op = rnd(0, 2);
            if (op == 0) { int k = rnd(0, K); ll c = rnd(-5, 5); h.add_binom(l, r, k, c); for (int i = l; i <= r; i++) a[i] = ((a[i] + c % MOD * C_(i - l + k, k, MOD)) % MOD + MOD) % MOD; }
            else if (op == 1) { int d = rnd(0, K); vector<ll> P(d + 1); for (auto &x : P) x = rnd(-5, 5); h.add_poly(l, r, P);
                for (int i = l; i <= r; i++) { ll s = 0, xp = 1; for (int j = 0; j <= d; j++) s = ((s + P[j] % MOD * xp) % MOD + MOD) % MOD, xp = xp * (i - l) % MOD; a[i] = (a[i] + s) % MOD; } }
            else { int d = rnd(0, K); vector<ll> v(d + 1); for (auto &x : v) x = rnd(-5, 5); h.add_values(l, r, v);
                // Lagrange via brute: Q(j) for j = i - l, evaluate by Newton forward differences directly
                vector<ll> dv = v; vector<ll> diffs; for (int j = 0; j <= d; j++) { diffs.push_back(((dv[0] % MOD) + MOD) % MOD); for (int t = 0; t + 1 < (int)dv.size(); t++) dv[t] = dv[t + 1] - dv[t]; dv.pop_back(); }
                for (int i = l; i <= r; i++) { ll s = 0; for (int j = 0; j <= d; j++) s = (s + diffs[j] * C_(i - l, j, MOD)) % MOD; a[i] = (a[i] + s) % MOD; } }
        }
        auto b = h.build(); CHECK((int)b.size() == n + 1);
        for (int i = 1; i <= n; i++) CHECK(b[i] == a[i]);
    }
}
signed main() { test(1000000007); test(998244353); test(10007); test(31); puts("OK"); }
