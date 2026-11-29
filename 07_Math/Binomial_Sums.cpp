// Binomial Sums: row sums of C(n, i) for huge n: over i = r (mod k), over i <= k, alternating,
// and a whole row of C(n, 0..k).
// Use when: "sum of C(n, i) over i divisible by k" / "i mod k = r" with n up to 1e18,
//           "sum_{i<=k} C(n, i) mod p" for one huge n, "subsets whose size is a multiple of 3".
// Usage: using BS = Binomial_Sums;
//        vector<ll> c = BS::by_residue(n, k, mod);  // c[r] = sum_{i = r mod k} C(n, i), any mod
//        BS::prefix(n, k, p);       // sum_{i=0..k} C(n, i) mod prime p, needs k < p
//        BS::row(n, k, p);          // {C(n,0), ..., C(n,k)} mod prime p, needs k < p
//        BS::alt_prefix(n, k, p);   // sum_{i=0..k} (-1)^i C(n, i) = (-1)^k C(n-1, k)
// Handles: n = 0, k > n (full row 2^n), n >= p (Lucas-consistent), k = 1 in by_residue.
// Time: by_residue O(k^2 log n) | prefix, row O(k + log p) | alt_prefix O(k)
// Indexing: i from 0
// Note: by_residue is naive cyclic convolution: k <= ~1000 (use NTT for larger k). Its mod can be
//       any value < 2^31 (no division). prefix / row / alt_prefix need p PRIME and k < p.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Binomial_Sums {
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
    static vector<ll> by_residue(ll n, ll k, ll mod) { // (1 + x)^n mod (x^k - 1)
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

    static ll power(ll b, ll e, ll p) {
        ll r = 1 % p;
        for (b %= p; e > 0; e >>= 1, b = b * b % p)
            if (e & 1) r = r * b % p;
        return r;
    }
    static vector<ll> row(ll n, ll k, ll p) { // C(n, i) = C(n, i-1) * (n-i+1) / i
        k = max(-1LL, k);
        vector<ll> c(k + 1, 0), inv(k + 2, 1);
        for (ll i = 2; i <= k; i++) inv[i] = (p - (p / i) * inv[p % i] % p) % p;
        if (k >= 0) c[0] = 1 % p;
        for (ll i = 1; i <= k; i++) c[i] = c[i - 1] * (((n - i + 1) % p + p) % p) % p * inv[i] % p;
        return c;
    }
    static ll prefix(ll n, ll k, ll p) {
        if (k < 0) return 0;
        if (k >= n) return power(2, n, p);
        ll s = 0;
        for (ll x : row(n, k, p)) s = (s + x) % p;
        return s;
    }
    static ll alt_prefix(ll n, ll k, ll p) {
        if (k < 0) return 0;
        if (n == 0) return 1 % p;
        ll c = row(n - 1, k, p)[k];
        return (k & 1) ? (p - c) % p : c;
    }
};
