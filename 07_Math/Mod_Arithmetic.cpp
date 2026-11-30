// Use when:
//   - "print the answer modulo 1e9+7" and the formula has a division or a^b
//   - n is given as a string of 1e5 digits and you need n mod m
// Note: mod_inv needs a PRIME m and a % m != 0. Big_Mod takes digits only (no sign, no spaces).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll MOD = 1e9 + 7;

// add_mod / sub_mod / mul_mod: (a + b), (a - b), (a * b) mod m, always in [0, m)
ll add_mod(ll a, ll b, ll m = MOD) { return ((__int128)(a % m) + b % m + 2 * (__int128)m) % m; }
ll sub_mod(ll a, ll b, ll m = MOD) { return ((__int128)(a % m) - b % m + 2 * (__int128)m) % m; }
ll mul_mod(ll a, ll b, ll m = MOD) {
    __int128 r = (__int128)(a % m) * (b % m) % m;
    return r < 0 ? r + m : r;
}

ll Big_Mod(string s, ll mod) {
    ll res = 0;
    for (auto &c : s) res = ((__int128)res * 10 + (c - '0')) % mod;
    return res;
}

ll mod_pow(ll a, ll b, ll m = MOD) {
    ll res = 1 % m;
    a %= m;
    if (a < 0) a += m;
    while (b) {
        if (b & 1) res = (__int128)res * a % m;
        a = (__int128)a * a % m;
        b >>= 1;
    }
    return res;
}

ll mod_inv(ll a, ll m = MOD) {
    return mod_pow(a, m - 2, m);
}
