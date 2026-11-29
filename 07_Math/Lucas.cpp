// Lucas: nCr mod a small prime p (Lucas), and nCr mod ANY m (prime powers by Granville, then CRT).
// Use when: "C(n, k) mod p" with n up to 1e18 but p small, or "modulo m" where m is not prime
// (e.g. 1e6, 142857, 27), many queries under one modulus.
// Usage: Lucas L(p);  L.ncr(n, r);              // p prime, table of size p
//        Binom_Mod B(m);  B.ncr(n, r);          // any m >= 1, tables of size p^e per p^e | m
// Handles: r < 0 or r > n (0), n and r up to 1e18, m = 1 (0), m prime, prime power or composite.
// Time: Lucas build O(p), query O(log_p n) | Binom_Mod build O(sum of p^e) <= O(m), query
//       O(sum over p^e | m of log_p(n) * log n)
// Indexing: none
// Note: memory is O(p) / O(m): practical for p, m <= ~1e7. Lucas needs p PRIME.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Lucas {
    ll p;
    vector<ll> fact, inv_fact;

    Lucas(ll prime) : p(prime), fact(prime), inv_fact(prime) {
        fact[0] = 1 % p;
        for (ll i = 1; i < p; i++) fact[i] = fact[i - 1] * i % p;
        inv_fact[p - 1] = power(fact[p - 1], p - 2);
        for (ll i = p - 1; i > 0; i--) inv_fact[i - 1] = inv_fact[i] * i % p;
    }

    ll power(ll b, ll e) const {
        ll r = 1 % p;
        b %= p;
        for (; e; e >>= 1, b = b * b % p)
            if (e & 1) r = r * b % p;
        return r;
    }

    ll small(ll n, ll r) const { // n, r < p
        if (r < 0 || r > n) return 0;
        return fact[n] * inv_fact[r] % p * inv_fact[n - r] % p;
    }

    ll ncr(ll n, ll r) const {
        if (r < 0 || r > n) return 0;
        ll res = 1 % p;
        while (n || r) {
            res = res * small(n % p, r % p) % p;
            if (!res) return 0;
            n /= p, r /= p;
        }
        return res;
    }
};

struct Binom_Mod {
    struct Part {
        ll p, e, pe;
        vector<ll> f; // f[i] = product of 1..i skipping multiples of p, mod pe
    };
    ll m;
    vector<Part> parts;

    Binom_Mod(ll mod) : m(mod) {
        ll x = mod;
        for (ll p = 2; p * p <= x; p++) {
            if (x % p) continue;
            Part pt{p, 0, 1, {}};
            while (x % p == 0) x /= p, pt.e++, pt.pe *= p;
            parts.push_back(pt);
        }
        if (x > 1) parts.push_back({x, 1, x, {}});
        for (auto &pt : parts) {
            pt.f.assign(pt.pe + 1, 1 % pt.pe);
            for (ll i = 1; i <= pt.pe; i++)
                pt.f[i] = (i % pt.p) ? (ll)((__int128)pt.f[i - 1] * i % pt.pe) : pt.f[i - 1];
        }
    }

    static ll power(ll b, ll e, ll md) {
        ll r = 1 % md;
        b %= md;
        if (b < 0) b += md;
        for (; e; e >>= 1, b = (ll)((__int128)b * b % md))
            if (e & 1) r = (ll)((__int128)r * b % md);
        return r;
    }

    static ll inverse(ll a, ll md) { // a coprime to md
        ll g = md, x = 0, x1 = 1, a1 = ((a % md) + md) % md;
        while (a1) {
            ll q = g / a1, t = g - q * a1;
            g = a1, a1 = t;
            t = x - q * x1;
            x = x1, x1 = t;
        }
        return ((x % md) + md) % md;
    }

    static ll fact_no_p(ll n, const Part &pt) { // n! with every factor p removed, mod pe
        ll res = 1 % pt.pe;
        while (n > 0) {
            res = (ll)((__int128)res * pt.f[n % pt.pe] % pt.pe);
            res = (ll)((__int128)res * power(pt.f[pt.pe], n / pt.pe, pt.pe) % pt.pe);
            n /= pt.p;
        }
        return res;
    }

    static ll legendre(ll n, ll p) { // exponent of p in n!
        ll t = 0;
        while (n) n /= p, t += n;
        return t;
    }

    ll ncr_part(ll n, ll r, const Part &pt) const { // C(n, r) mod p^e
        ll t = legendre(n, pt.p) - legendre(r, pt.p) - legendre(n - r, pt.p);
        if (t >= pt.e) return 0;
        ll res = fact_no_p(n, pt);
        res = (ll)((__int128)res * inverse(fact_no_p(r, pt), pt.pe) % pt.pe);
        res = (ll)((__int128)res * inverse(fact_no_p(n - r, pt), pt.pe) % pt.pe);
        return (ll)((__int128)res * power(pt.p, t, pt.pe) % pt.pe);
    }

    ll ncr(ll n, ll r) const {
        if (r < 0 || r > n || m == 1) return 0;
        ll x = 0, md = 1; // CRT over coprime prime powers, x stays in [0, md)
        for (auto &pt : parts) {
            ll a = ncr_part(n, r, pt);
            ll diff = ((a - x) % pt.pe + pt.pe) % pt.pe;
            ll k = (ll)((__int128)diff * inverse(md % pt.pe, pt.pe) % pt.pe);
            x += md * k, md *= pt.pe;
        }
        return x % m;
    }
};
