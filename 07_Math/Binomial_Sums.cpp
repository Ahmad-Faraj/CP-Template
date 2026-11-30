// Use when:
//   - "subsets of n items whose size is divisible by k" (or = r mod k), n up to 1e18
//   - $\sum_{i \le k} \binom{n}{i}$ mod p for one n: pick at most k of n
//   - $\sum_{i \le k} (-1)^i \binom{n}{i}$: alt_prefix
// Note: by_residue: any mod, k <= ~1000 (O(k^2 log n)). prefix / row / alt_prefix: p PRIME, k < p.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Binomial_Sums {
    // a * b as polynomials with x^k = 1 (indices wrap mod k)
    static vector<ll> cyc_mul(const vector<ll> &a, const vector<ll> &b, ll k, ll mod) {
        vector<ll> c(k, 0);
        for (ll i = 0; i < k; i++)
            if (a[i])
                for (ll j = 0; j < k; j++) {
                    ll t = i + j;
                    if (t >= k) t -= k;
                    c[t] = (c[t] + a[i] * b[j]) % mod;
                }
        return c;
    }
    static vector<ll> by_residue(ll n, ll k, ll mod) { // [r] = sum of C(n, i) with i % k == r
        vector<ll> res(k, 0), base(k, 0);
        res[0] = 1 % mod;
        base[0] = 1 % mod;
        base[1 % k] = (base[1 % k] + 1) % mod;
        for (; n > 0; n >>= 1) {
            if (n & 1) res = cyc_mul(res, base, k, mod);
            base = cyc_mul(base, base, k, mod);
        }
        return res;
    }

    static ll power(ll b, ll e, ll p) { // b^e mod p
        ll r = 1 % p;
        for (b %= p; e > 0; e >>= 1, b = b * b % p)
            if (e & 1) r = r * b % p;
        return r;
    }
    static vector<ll> row(ll n, ll k, ll p) { // C(n, 0..k) mod p
        k = max(-1LL, k);
        vector<ll> c(k + 1, 0), inv(k + 2, 1);
        for (ll i = 2; i <= k; i++) inv[i] = (p - (p / i) * inv[p % i] % p) % p;
        if (k >= 0) c[0] = 1 % p;
        for (ll i = 1; i <= k; i++) c[i] = c[i - 1] * (((n - i + 1) % p + p) % p) % p * inv[i] % p;
        return c;
    }
    static ll prefix(ll n, ll k, ll p) { // C(n, 0) + ... + C(n, k) mod p
        if (k < 0) return 0;
        if (k >= n) return power(2, n, p);
        ll s = 0;
        for (ll x : row(n, k, p)) s = (s + x) % p;
        return s;
    }
    static ll alt_prefix(ll n, ll k, ll p) { // C(n, 0) - C(n, 1) + ... +- C(n, k) mod p
        if (k < 0) return 0;
        if (n == 0) return 1 % p;
        ll c = row(n - 1, k, p)[k];
        return (k & 1) ? (p - c) % p : c;
    }
};
