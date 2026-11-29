// Faulhaber: Bernoulli numbers B_0..B_K mod p and power sums S_k(n) = sum_{i=1..n} i^k for EVERY
// k <= K at once, plus the polynomial coefficients of S_k.
// Use when: "sum of i^k for all k from 0 to K" at one huge n, "sum_{i<=n} P(i) for a polynomial
//           P of degree K" (combine S_k), Bernoulli numbers mod p, the closed form of S_k(n).
//           For ONE k, Lagrange_Interpolation.cpp power_sum(n, k) is simpler.
// Usage: Faulhaber fh(K, mod);            // Bernoulli numbers up to K, mod prime > K + 1
//        fh.B[j];                         // B_j with B_1 = -1/2
//        fh.power_sum(n, k);              // sum_{i=1..n} i^k, k <= K, O(k)
//        vector<ll> s = fh.all_power_sums(n);  // s[k] for k = 0..K, O(K^2)
//        vector<ll> c = fh.poly(k);       // S_k(n) = sum_j c[j] n^j, j = 0..k+1
//        fh.poly_sum(P, n);               // sum_{i=1..n} P(i), P[j] = coeff of i^j, deg <= K
// Handles: n = 0 (0), n huge (reduced mod p), k = 0 (S_0(n) = n).
// Time: build O(K^2) | power_sum O(k) | all_power_sums O(K^2) | poly O(k) | poly_sum O(K^2)
// Indexing: k from 0
// Note: mod must be PRIME and > K + 1. Build is K^2 / 2 mults: K <= ~5000.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Faulhaber {
    int K;
    ll mod;
    vector<ll> fact, ifact, inv, B;

    ll power(ll b, ll e) const {
        ll r = 1 % mod;
        b %= mod;
        if (b < 0) b += mod;
        for (; e > 0; e >>= 1, b = b * b % mod)
            if (e & 1) r = r * b % mod;
        return r;
    }
    ll C(int n, int r) const {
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
    // S_k(n) = 1/(k+1) sum_{j=0..k} C(k+1, j) B+_j n^(k+1-j), B+_1 = +1/2
    vector<ll> poly(int k) const {
        vector<ll> c(k + 2, 0);
        for (int j = 0; j <= k; j++) {
            ll b = B[j];
            if (j == 1) b = (mod - b) % mod;
            c[k + 1 - j] = C(k + 1, j) * b % mod * inv[k + 1] % mod;
        }
        return c;
    }
    ll power_sum(ll n, int k) const {
        vector<ll> c = poly(k);
        ll x = (n % mod + mod) % mod, r = 0;
        for (int j = k + 1; j >= 0; j--) r = (r * x + c[j]) % mod;
        return r;
    }
    vector<ll> all_power_sums(ll n) const {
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
