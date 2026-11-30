// Use when:
//   - "how many ways to choose r of n" / "arrange r of n in order" mod 1e9+7
//   - n equal balls into k boxes (empty allowed): stars_bars(n, k) = C(n + k - 1, k - 1)
//   - balanced bracket sequences of length 2n, binary trees with n nodes: catalan(n)
// Note: CountLib C(N): N = largest n used (catalan(n): 2n); asking past N reads out of bounds.
//       mod must be PRIME and > N. r < 0 or r > n gives 0.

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

    // C(n, r), 0 if r < 0 or r > n
    ll nCr(int n, int r) {
        if (r < 0 || r > n) return 0;
        return (fact[n] * inv_fact[r] % MOD) * inv_fact[n - r] % MOD;
    }

    // ordered picks: n! / (n - r)!
    ll nPr(int n, int r) {
        if (r < 0 || r > n) return 0;
        return (fact[n] * inv_fact[n - r]) % MOD;
    }

    // C(2n, n) / (n + 1); needs N >= 2n
    ll catalan(int n) { return nCr(2 * n, n) * inv[n + 1] % MOD; }

    // n indistinguishable balls into k distinguishable boxes (empty boxes allowed)
    ll stars_bars(int n, int k) { return k == 0 ? (n == 0) : nCr(n + k - 1, k - 1); }
};
