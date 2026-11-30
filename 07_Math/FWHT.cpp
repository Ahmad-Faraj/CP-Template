// Use when:
//   - count pairs (x, y) from two lists with x ^ y = k, for every k: a, b = value counts
//   - $c_k = \sum_{i \oplus j = k} a_i b_j$, or the same with i | j = k, i & j = k
//   - XOR of values chosen from several groups: multiply the count arrays one by one
// Usage: fwht_convolution(a, b, '^', mod);   // or '|', '&'; mod 0 = exact ll
// Note: XOR with mod divides by n: mod must be ODD. Exact mode grows by n * max|a| * max|b|.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// in-place transform (inverse = true undoes it); fwht_convolution is all you normally need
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
