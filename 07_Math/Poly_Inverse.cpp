// Use when: first n terms of 1 / a(x) modulo 998244353 (dividing generating functions).
// Usage: poly_inverse(a, n) -> b with a * b == 1 (mod x^n);  {} if a[0] % MOD == 0
// Note: paste NTT.cpp first and drop the #include line below.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#include "NTT.cpp" // delete when pasting: NTT.cpp must already be above

vector<ll> poly_inverse(const vector<ll> &a, int n) {
    const ll MOD = NTT::MOD;
    if (n <= 0) return {};
    if (a.empty() || (a[0] % MOD + MOD) % MOD == 0) return {};
    vector<ll> b{NTT::mod_pow((a[0] % MOD + MOD) % MOD, MOD - 2, MOD)};
    for (int k = 1; k < n; k *= 2) {
        vector<ll> ak(a.begin(), a.begin() + min<size_t>(a.size(), 2 * k));
        vector<ll> c = NTT::multiply(ak, b);
        c.resize(2 * k);
        for (ll &x : c) x = x ? MOD - x : 0;
        c[0] = (c[0] + 2) % MOD;
        b = NTT::multiply(b, c);
        b.resize(2 * k);
    }
    b.resize(n);
    return b;
}
