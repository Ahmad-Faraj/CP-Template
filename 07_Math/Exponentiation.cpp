// Use when:
//   - a^n mod m with n up to 1e18: pow_mod(a, n, m)
//   - division mod a prime p: mod_inv(a, p)
//   - "the same shuffle is done k times, where does each item end up": permute_k_times
// Note: bin_pow has no modulus and overflows past 2^63. mod_inv needs PRIME p and a % p != 0.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// returns x^n, no modulus
ll bin_pow(ll x, ll n) {
    ll res = 1;
    while (n) {
        if (n & 1) res = res * x;
        n >>= 1;
        if (n) x = x * x;
    }
    return res;
}

ll pow_mod(ll x, ll n, ll mod) {
    ll res = 1 % mod;
    x %= mod;
    if (x < 0) x += mod;
    while (n) {
        if (n & 1) res = (__int128)res * x % mod;
        x = (__int128)x * x % mod;
        n >>= 1;
    }
    return res;
}

// returns 1 / x mod a PRIME mod
ll mod_inv(ll x, ll mod) { return pow_mod(x, mod - 2, mod); }

// returns res with res[i] = a[p[i]] (one shuffle)
vector<int> apply_permutation(vector<int> a, vector<int> p) {
    int n = (int)a.size();
    vector<int> res(n);
    for (int i = 0; i < n; i++) res[i] = a[p[i]];
    return res;
}

vector<int> permute_k_times(vector<int> a, vector<int> p, ll k) {
    while (k > 0) {
        if (k & 1) a = apply_permutation(a, p);
        p = apply_permutation(p, p);
        k >>= 1;
    }
    return a;
}
