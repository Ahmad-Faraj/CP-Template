// Expected Value: modular helpers for probabilities and expectations printed as p * q^-1 mod M.
// Use when: "print the expected value as P * Q^-1 modulo 998244353 / 1e9+7", probability p/q,
// "expected number of steps / tries", geometric series of probabilities, repeat-until-success.
// Usage: Expected_Value E(mod);              // mod prime, default 1e9+7
//        E.frac(p, q);       // p / q mod M       E.inv(a);  E.power(a, e);  E.mul(a, b)
//        E.geo_sum(r, n);    // 1 + r + ... + r^(n-1), works even when r = 1 (no inverse used)
//        E.geo_inf(r);       // 1 / (1 - r): sum of r^i over i >= 0, needs r != 1
//        E.tries(p);         // expected tries until first success with probability p: 1 / p
//        E.coupon(n);        // expected draws to see all n coupons: n * (1 + 1/2 + ... + 1/n)
//        // Linearity: E[X] = sum of E[indicator_i] = sum of P(event_i), even if dependent.
//        //   expected fixed points of a random permutation = n * (1/n) = 1
//        //   expected #distinct values in k draws from n = n * (1 - ((n-1)/n)^k)
//        // Steps DP: E[v] = 1 + sum P(v -> u) * E[u], solved backwards (or Gauss if cyclic).
//        // E[X] = sum_{t >= 1} P(X >= t) for X a nonnegative integer.
//        // Self-loop: E = 1 + p_stay * E  =>  E = 1 / (1 - p_stay).
// Handles: negative numerators, huge p and q (reduced first), r = 1 in geo_sum, n = 0.
// Time: O(log M) per inverse | geo_sum O(log n) | coupon O(n log M)
// Indexing: none
// Note: mod must be PRIME and q, 1 - r, p must not be 0 mod M (inverse of 0 returns 0).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Expected_Value {
    ll mod;
    Expected_Value(ll m = 1000000007) : mod(m) {}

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
    ll frac(ll p, ll q) const { return mul(p, inv(q)); }

    ll geo_sum(ll r, ll n) const { // divide and conquer: S(2k) = S(k) * (1 + r^k)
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

    ll geo_inf(ll r) const { return inv(1 - norm(r) + mod); }
    ll tries(ll p) const { return inv(p); }

    ll coupon(ll n) const {
        ll h = 0;
        for (ll i = 1; i <= n; i++) h = (h + inv(i)) % mod;
        return mul(n, h);
    }
};
