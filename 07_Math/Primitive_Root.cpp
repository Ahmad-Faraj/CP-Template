// Primitive Root: a generator g of (Z/mZ)*, element orders, and all k-th roots x^k = a (mod p).
// Use when: "generator modulo p", turning products into sums of exponents (NTT roots, x^k = a),
// "order of a modulo m", "all x with x^k = a mod p", counting k-th power residues.
// Usage: primitive_root(m);            // smallest generator, -1 if none (m not 1,2,4,p^k,2p^k)
//        is_primitive_root(g, m);  multiplicative_order(a, m);   // order -1 if gcd(a, m) > 1
//        kth_roots(k, a, p);           // sorted vector of every x in [0, p) with x^k = a mod p
// Handles: m = 1 and 2, prime powers, 2 * prime powers, a = 0 in kth_roots, k = 0, k > p.
// Time: primitive_root O(sqrt(m) + tries * divisors * log m) | multiplicative_order O(sqrt(m) +
//       log^2 m) | kth_roots O(sqrt(p) + answers)
// Indexing: none
// Note: kth_roots needs p PRIME (p up to ~1e12). m up to ~1e12 everywhere (trial division).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

namespace primitive_root_impl {
inline ll mul(ll a, ll b, ll m) { return (ll)((__int128)a * b % m); }
inline ll power(ll b, ll e, ll m) {
    ll r = 1 % m;
    b %= m;
    if (b < 0) b += m;
    for (; e; e >>= 1, b = mul(b, b, m))
        if (e & 1) r = mul(r, b, m);
    return r;
}
inline vector<ll> prime_factors(ll n) {
    vector<ll> f;
    for (ll p = 2; p * p <= n; p++)
        if (n % p == 0) {
            f.push_back(p);
            while (n % p == 0) n /= p;
        }
    if (n > 1) f.push_back(n);
    return f;
}
inline ll phi(ll n) {
    ll r = n;
    for (ll p : prime_factors(n)) r -= r / p;
    return r;
}
// smallest x >= 0 with a^x = b (mod m), gcd(a, m) = 1
inline ll bsgs(ll a, ll b, ll m) {
    ll n = (ll)sqrtl((long double)m) + 1, an = power(a, n, m);
    unordered_map<ll, ll> vals;
    vals.reserve(2 * n + 1);
    for (ll q = 0, cur = b % m; q <= n; q++) vals[cur] = q, cur = mul(cur, a, m);
    for (ll p = 1, cur = 1; p <= n; p++) {
        cur = mul(cur, an, m);
        auto it = vals.find(cur);
        if (it != vals.end()) return n * p - it->second;
    }
    return -1;
}
} // namespace primitive_root_impl

ll multiplicative_order(ll a, ll m) {
    using namespace primitive_root_impl;
    a %= m;
    if (a < 0) a += m;
    if (m == 1) return 1;
    if (__gcd(a, m) != 1) return -1;
    ll ord = phi(m);
    for (ll p : prime_factors(ord))
        while (ord % p == 0 && power(a, ord / p, m) == 1) ord /= p;
    return ord;
}

bool is_primitive_root(ll g, ll m) {
    using namespace primitive_root_impl;
    g %= m;
    if (g < 0) g += m;
    if (m == 1) return g == 0;
    if (__gcd(g, m) != 1) return false;
    ll ph = phi(m);
    for (ll p : prime_factors(ph))
        if (power(g, ph / p, m) == 1) return false;
    return true;
}

ll primitive_root(ll m) {
    using namespace primitive_root_impl;
    if (m == 1) return 0;
    if (m == 2) return 1;
    if (m == 4) return 3;
    ll t = (m % 2 == 0) ? m / 2 : m; // must be an odd prime power
    if (t % 2 == 0) return -1;
    vector<ll> pf = prime_factors(t);
    if (pf.size() != 1) return -1;
    ll ph = phi(m);
    vector<ll> qs = prime_factors(ph);
    for (ll g = 2; g < m; g++) {
        if (__gcd(g, m) != 1) continue;
        bool ok = true;
        for (ll q : qs)
            if (power(g, ph / q, m) == 1) {
                ok = false;
                break;
            }
        if (ok) return g;
    }
    return -1;
}

vector<ll> kth_roots(ll k, ll a, ll p) {
    using namespace primitive_root_impl;
    a %= p;
    if (a < 0) a += p;
    if (k == 0) {
        if (a != 1 % p) return {};
        vector<ll> all(p);
        iota(all.begin(), all.end(), 0); // 0^0 = 1 here
        return all;
    }
    if (a == 0) return {0};
    if (p == 2) return {1};
    ll g = primitive_root(p);
    ll y = bsgs(power(g, k, p), a, p); // (g^k)^y = a, so x = g^y
    if (y < 0) return {};
    ll d = __gcd(k, p - 1), step = power(g, (p - 1) / d, p);
    vector<ll> res;
    for (ll i = 0, x = power(g, y, p); i < d; i++, x = mul(x, step, p)) res.push_back(x);
    sort(res.begin(), res.end());
    return res;
}
