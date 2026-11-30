// Use when:
//   - $\sum_{i=1}^{n} i^k$ for all k <= K at once (K up to ~5000), n up to 1e18
//   - $\sum_{i=1}^{n} P(i)$ for a polynomial P with coefficients P[j] (of i^j)
//   - Bernoulli numbers mod p: fh.B[j] (B_1 = -1/2)
// Example: poly(1) = 0 1/2 1/2 (n/2 + n^2/2), printed 0 500000004 500000004
// Note: mod PRIME > K + 1. Build O(K^2).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Faulhaber {
    int K;
    ll mod;
    vector<ll> fact, ifact, inv, B;

    ll power(ll b, ll e) const { // b^e mod mod
        ll r = 1 % mod;
        b %= mod;
        if (b < 0) b += mod;
        for (; e > 0; e >>= 1, b = b * b % mod)
            if (e & 1) r = r * b % mod;
        return r;
    }
    ll C(int n, int r) const { // C(n, r) mod mod, n <= K + 2
        if (r < 0 || r > n) return 0;
        return fact[n] * ifact[r] % mod * ifact[n - r] % mod;
    }
    Faulhaber(int K, ll mod = 1000000007) : K(K), mod(mod) {
        int M = K + 2;
        fact.assign(M + 1, 1), ifact.assign(M + 1, 1), inv.assign(M + 1, 1);
        for (int i = 1; i <= M; i++) fact[i] = fact[i - 1] * i % mod;
        ifact[M] = power(fact[M], mod - 2);
        for (int i = M; i > 0; i--) ifact[i - 1] = ifact[i] * i % mod;
        for (int i = 1; i <= M; i++) inv[i] = ifact[i] * fact[i - 1] % mod;
        B.assign(K + 1, 0);
        B[0] = 1 % mod;
        for (int m = 1; m <= K; m++) { // sum_{j=0..m} C(m+1, j) B_j = 0
            ll s = 0;
            for (int j = 0; j < m; j++) s = (s + C(m + 1, j) * B[j]) % mod;
            B[m] = (mod - s) % mod * inv[m + 1] % mod;
        }
    }
    // [j] = coefficient of n^j in 1^k + ... + n^k
    vector<ll> poly(int k) const {
        vector<ll> c(k + 2, 0);
        for (int j = 0; j <= k; j++) {
            ll b = B[j];
            if (j == 1) b = (mod - b) % mod;
            c[k + 1 - j] = C(k + 1, j) * b % mod * inv[k + 1] % mod;
        }
        return c;
    }
    ll power_sum(ll n, int k) const { // 1^k + ... + n^k mod mod, O(k)
        vector<ll> c = poly(k);
        ll x = (n % mod + mod) % mod, r = 0;
        for (int j = k + 1; j >= 0; j--) r = (r * x + c[j]) % mod;
        return r;
    }
    vector<ll> all_power_sums(ll n) const { // [k] = 1^k + ... + n^k for k = 0..K
        ll x = (n % mod + mod) % mod;
        vector<ll> xp(K + 2, 1);
        for (int i = 1; i <= K + 1; i++) xp[i] = xp[i - 1] * x % mod;
        vector<ll> s(K + 1, 0);
        for (int k = 0; k <= K; k++) {
            ll r = 0;
            for (int j = 0; j <= k; j++) {
                ll b = j == 1 ? (mod - B[1]) % mod : B[j];
                r = (r + C(k + 1, j) * b % mod * xp[k + 1 - j]) % mod;
            }
            s[k] = r * inv[k + 1] % mod;
        }
        return s;
    }
    ll poly_sum(const vector<ll> &P, ll n) const { // sum_{i=1..n} P(i)
        vector<ll> s = all_power_sums(n);
        ll r = 0;
        for (int j = 0; j < (int)P.size() && j <= K; j++)
            r = (r + (P[j] % mod + mod) % mod * s[j]) % mod;
        return r;
    }
};
