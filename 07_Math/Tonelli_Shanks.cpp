// Tonelli Shanks: a square root of a modulo a prime p, i.e. x with x^2 = a (mod p).
// Use when: "x^2 = a mod p", quadratic residue test, solving a quadratic mod p (sqrt of the
// discriminant), "is a a perfect square modulo p".
// Usage: sqrt_mod(a, p);   // one root r in [0, p), the other is (p - r) % p; -1 if none
//        is_quadratic_residue(a, p);
// Handles: a = 0 (root 0), p = 2, negative or huge a, p up to 9e18.
// Time: O(log^2 p)
// Indexing: none
// Note: p must be PRIME. For a composite modulus, solve per prime (Hensel lift powers) and CRT.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll sqrt_mod_pow(ll b, ll e, ll p) {
    ll r = 1 % p;
    b %= p;
    if (b < 0) b += p;
    for (; e; e >>= 1, b = (ll)((__int128)b * b % p))
        if (e & 1) r = (ll)((__int128)r * b % p);
    return r;
}

bool is_quadratic_residue(ll a, ll p) {
    a %= p;
    if (a < 0) a += p;
    if (a == 0 || p == 2) return true;
    return sqrt_mod_pow(a, (p - 1) / 2, p) == 1;
}

ll sqrt_mod(ll a, ll p) {
    a %= p;
    if (a < 0) a += p;
    if (a == 0 || p == 2) return a;
    if (sqrt_mod_pow(a, (p - 1) / 2, p) != 1) return -1;
    if (p % 4 == 3) return sqrt_mod_pow(a, (p + 1) / 4, p);
    ll s = p - 1, e = 0;
    while (s % 2 == 0) s /= 2, e++;
    ll z = 2; // any non-residue
    while (sqrt_mod_pow(z, (p - 1) / 2, p) != p - 1) z++;
    ll x = sqrt_mod_pow(a, (s + 1) / 2, p), b = sqrt_mod_pow(a, s, p), g = sqrt_mod_pow(z, s, p);
    ll r = e;
    while (true) {
        ll t = b, m = 0;
        for (; m < r && t != 1; m++) t = (ll)((__int128)t * t % p);
        if (m == 0) return x;
        ll gs = sqrt_mod_pow(g, 1LL << (r - m - 1), p);
        g = (ll)((__int128)gs * gs % p);
        x = (ll)((__int128)x * gs % p);
        b = (ll)((__int128)b * g % p);
        r = m;
    }
}
