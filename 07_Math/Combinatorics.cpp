// Use when: "how many ways to choose / arrange" mod a prime: nCr, nPr, Catalan, balls in boxes.
// Usage: CountLib C(N), N = largest factorial index used (catalan(n): 2n, stars_bars: n + k - 1)
//        C.stars_bars(n, k) = C(n + k - 1, k - 1): n equal balls into k boxes
// Note: mod must be PRIME and > N; asking past N reads out of bounds. r < 0 or r > n gives 0.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct CountLib {
  private:
    ll MOD;
    vector<ll> fact, inv_fact, inv;

  public:
    CountLib(int n, ll mod = 1e9 + 7) : MOD(mod) {
        if (n < 1) n = 1;
        fact = inv_fact = inv = vector<ll>(n + 1);
        fact[0] = 1;
        for (int i = 1; i <= n; i++) fact[i] = (fact[i - 1] * i) % MOD;
        inv[1] = 1;
        for (int i = 2; i <= n; i++) inv[i] = MOD - (MOD / i) * inv[MOD % i] % MOD;
        inv_fact[0] = 1;
        for (int i = 1; i <= n; i++) inv_fact[i] = (inv_fact[i - 1] * inv[i]) % MOD;
    }

    ll nCr(int n, int r) {
        if (r < 0 || r > n) return 0;
        return (fact[n] * inv_fact[r] % MOD) * inv_fact[n - r] % MOD;
    }

    ll nPr(int n, int r) {
        if (r < 0 || r > n) return 0;
        return (fact[n] * inv_fact[n - r]) % MOD;
    }

    ll catalan(int n) { return nCr(2 * n, n) * inv[n + 1] % MOD; }

    // n indistinguishable balls into k distinguishable boxes (empty boxes allowed)
    ll stars_bars(int n, int k) { return k == 0 ? (n == 0) : nCr(n + k - 1, k - 1); }
};
