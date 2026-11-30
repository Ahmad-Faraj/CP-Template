// Use when:
//   - "print the expected value / probability as P * Q^-1 modulo 1e9+7"
//   - repeat until success with probability p: expected tries = 1 / p
//   - collect all n coupons, each draw uniform: expected draws = n (1 + 1/2 + ... + 1/n)
//   - sums 1 + r + ... + r^(n-1) (geo_sum, n up to 1e18) or 1 + r + r^2 + ... (geo_inf)
// Note: mod must be PRIME; the inverse of 0 returns 0.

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
};
