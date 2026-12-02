// Use when:
//   - "print the expected value / probability as P * Q^-1 modulo 1e9+7"
//   - repeat until success with probability p: expected tries = 1 / p
//   - collect all n coupons, each draw uniform: expected draws = n (1 + 1/2 + ... + 1/n)
//   - sums 1 + r + ... + r^(n-1) (geo_sum, n up to 1e18) or 1 + r + r^2 + ... (geo_inf)
//   - random walk on a line, n up to 1e6: E[i] = 1 + p E[i-1] + q E[i+1] (Gauss is O(n^3))
//     -> a[i] E[i-1] + b[i] E[i] + c[i] E[i+1] = d[i]: tridiag (mod p) or tridiag_real
// Note: mod must be PRIME; the inverse of 0 returns 0.
// Note: tridiag: all of size n, a[0] and c[n-1] ignored; {} if a pivot is 0 (use Gaussian).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Expected_Value {
    ll mod;
    Expected_Value(ll m = 1000000007) : mod(m) {}

    // helpers: a mod p in [0, p), a * b, b^e, 1 / a
    ll norm(ll a) const { return ((a % mod) + mod) % mod; }
    ll mul(ll a, ll b) const { return (ll)((__int128)norm(a) * norm(b) % mod); }
    ll power(ll b, ll e) const {
        ll r = 1 % mod;
        b = norm(b);
        for (; e; e >>= 1, b = mul(b, b))
            if (e & 1) r = mul(r, b);
        return r;
    }
    ll inv(ll a) const { return power(a, mod - 2); }
    ll frac(ll p, ll q) const { return mul(p, inv(q)); } // p / q

    ll geo_sum(ll r, ll n) const { // 1 + r + ... + r^(n-1), r = 1 ok
        r = norm(r);
        ll sum = 0, cur_pow = 1 % mod; // answer so far and r^(terms so far)
        ll block_sum = 1 % mod, block_pow = r; // S(2^i) and r^(2^i)
        for (; n > 0; n >>= 1) {
            if (n & 1) {
                sum = (sum + mul(cur_pow, block_sum)) % mod;
                cur_pow = mul(cur_pow, block_pow);
            }
            block_sum = mul(block_sum, 1 + block_pow);
            block_pow = mul(block_pow, block_pow);
        }
        return sum;
    }

    // 1 + r + r^2 + ... = 1 / (1 - r);  tries(p): expected tries until a success of prob p
    ll geo_inf(ll r) const { return inv(1 - norm(r) + mod); }
    ll tries(ll p) const { return inv(p); }

    ll coupon(ll n) const { // expected draws to see all n coupons, O(n log mod)
        ll h = 0;
        for (ll i = 1; i <= n; i++) h = (h + inv(i)) % mod;
        return mul(n, h);
    }

    // a[i] x[i-1] + b[i] x[i] + c[i] x[i+1] = d[i] for i in [0, n), mod p, O(n log p)
    vector<ll> tridiag(vector<ll> a, vector<ll> b, vector<ll> c, vector<ll> d) const {
        int n = b.size();
        if (n == 0) return {};
        for (int i = 0; i < n; i++)
            a[i] = norm(a[i]), b[i] = norm(b[i]), c[i] = norm(c[i]), d[i] = norm(d[i]);
        a[0] = c[n - 1] = 0;
        for (int i = 1; i < n; i++) { // eliminate a[i] with row i - 1
            if (!b[i - 1]) return {};
            ll m = mul(a[i], inv(b[i - 1]));
            b[i] = norm(b[i] - mul(m, c[i - 1])), d[i] = norm(d[i] - mul(m, d[i - 1]));
        }
        if (!b[n - 1]) return {};
        vector<ll> x(n);
        for (int i = n - 1; i >= 0; i--)
            x[i] = mul(d[i] - (i + 1 < n ? mul(c[i], x[i + 1]) : 0), inv(b[i]));
        return x;
    }
};

// same system over reals; stable when |b[i]| >= |a[i]| + |c[i]| (true for random walks)
vector<long double> tridiag_real(vector<long double> a, vector<long double> b,
                                 vector<long double> c, vector<long double> d) {
    int n = b.size();
    if (n == 0) return {};
    a[0] = c[n - 1] = 0;
    for (int i = 1; i < n; i++) {
        if (fabsl(b[i - 1]) < 1e-18L) return {};
        long double m = a[i] / b[i - 1];
        b[i] -= m * c[i - 1], d[i] -= m * d[i - 1];
    }
    if (fabsl(b[n - 1]) < 1e-18L) return {};
    vector<long double> x(n);
    for (int i = n - 1; i >= 0; i--) x[i] = (d[i] - (i + 1 < n ? c[i] * x[i + 1] : 0)) / b[i];
    return x;
}
