// FWHT: XOR / AND / OR transforms and convolutions, mod a prime or exact over ll.
// Use when: "count pairs with a[i] XOR a[j] = k", "number of ways the OR / AND of chosen items
// equals x", subset sums (OR transform = sum over submasks), superset sums (AND transform).
// Usage: vector<ll> c = fwht_convolution(a, b, '^', mod);  // c[k] = sum a[i]*b[j], i ^ j = k
//        fwht_convolution(a, b, '|');  fwht_convolution(a, b, '&', mod);  // mod 0 = exact ll
//        fwht(a, '^', false, mod);  ... pointwise ...  fwht(a, '^', true, mod);  // manual use
//        // k-fold XOR power: transform, raise each entry to k (mod), inverse transform
// Handles: different lengths (both padded to the next power of two), empty input, negative
//          values, op '|' = OR subset-sum zeta, '&' = AND superset-sum zeta.
// Time: O(n log n), n = padded length
// Indexing: 0-based; fwht itself needs a.size() to be a power of two
// Note: with mod, XOR inverse divides by n: mod must be ODD (prime). Exact mode: values must
//       stay in ll (XOR transform grows by n * max|a|, product by n * max|a| * max|b|).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void fwht(vector<ll> &a, char op, bool inverse, ll mod = 0) {
    size_t n = a.size();
    auto fix = [&](ll x) { return mod ? ((x % mod) + mod) % mod : x; };
    for (size_t len = 1; len < n; len <<= 1)
        for (size_t i = 0; i < n; i += len << 1)
            for (size_t j = i; j < i + len; j++) {
                ll u = a[j], v = a[j + len];
                if (op == '^') a[j] = fix(u + v), a[j + len] = fix(u - v);
                else if (op == '|') a[j + len] = inverse ? fix(v - u) : fix(u + v);
                else a[j] = inverse ? fix(u - v) : fix(u + v); // '&'
            }
    if (op == '^' && inverse && n) {
        if (mod) {
            ll inv = 1, b = (ll)(n % mod), e = mod - 2;
            for (; e; e >>= 1, b = (ll)((__int128)b * b % mod))
                if (e & 1) inv = (ll)((__int128)inv * b % mod);
            for (ll &x : a) x = (ll)((__int128)x * inv % mod);
        } else {
            for (ll &x : a) x /= (ll)n;
        }
    }
}

vector<ll> fwht_convolution(vector<ll> a, vector<ll> b, char op, ll mod = 0) {
    size_t n = 1;
    while (n < max(a.size(), b.size())) n <<= 1;
    a.resize(n, 0), b.resize(n, 0);
    if (mod) {
        for (ll &x : a) x = ((x % mod) + mod) % mod;
        for (ll &x : b) x = ((x % mod) + mod) % mod;
    }
    fwht(a, op, false, mod), fwht(b, op, false, mod);
    for (size_t i = 0; i < n; i++) a[i] = mod ? (ll)((__int128)a[i] * b[i] % mod) : a[i] * b[i];
    fwht(a, op, true, mod);
    return a;
}
