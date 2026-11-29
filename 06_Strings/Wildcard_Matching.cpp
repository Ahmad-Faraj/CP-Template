// Wildcard Matching: every position where pattern p matches text t when '?' (in p, t or both)
// matches any single character, via three NTT convolutions.
// Use when: "pattern with wildcards / don't-care characters", "?" matches anything, |p|, |t| up
// to ~5e5 so O(n m) is too slow (CF 1334G-like, LOJ "fuzzy matching").
// Usage: vector<int> pos = wildcard_match(t, p);          // wildcard '?' in either string
//        vector<int> pos = wildcard_match(t, p, '*');     // other wildcard character
// Handles: wildcards in pattern and text, |p| > |t| (empty result), empty p (every 0..|t|).
// Time: O((n + m) log(n + m)), 7 NTTs of size >= n + m
// Indexing: returns 0-based starts i with t[i..i+m) matching p, increasing
// Note: randomised (random letter values mod 998244353); a false match has probability about
//       1 / 998244353 per position. Self-contained NTT inside.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

namespace wildcard_ntt {
const ll MOD = 998244353, G = 3;
ll power(ll b, ll e) {
    ll r = 1;
    b %= MOD;
    for (; e; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}
void ntt(vector<ll>& a, bool invert) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        ll w = power(G, (MOD - 1) / len);
        if (invert) w = power(w, MOD - 2);
        for (int i = 0; i < n; i += len) {
            ll wn = 1;
            for (int j = 0; j < len / 2; j++) {
                ll u = a[i + j], v = a[i + j + len / 2] * wn % MOD;
                a[i + j] = u + v < MOD ? u + v : u + v - MOD;
                a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + MOD;
                wn = wn * w % MOD;
            }
        }
    }
    if (invert) {
        ll inv = power(n, MOD - 2);
        for (ll& x : a) x = x * inv % MOD;
    }
}
}   // namespace wildcard_ntt

vector<int> wildcard_match(const string& t, const string& p, char wild = '?') {
    using namespace wildcard_ntt;
    int n = t.size(), m = p.size();
    vector<int> res;
    if (m > n) return res;
    if (m == 0) {
        for (int i = 0; i <= n; i++) res.push_back(i);
        return res;
    }
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    array<ll, 256> val;
    for (ll& x : val) x = rng() % (MOD - 1) + 1;
    val[(unsigned char)wild] = 0;
    int sz = 1;
    while (sz < n + m) sz <<= 1;
    // sum_j P_j T_{i+j} (P_j - T_{i+j})^2 = sum P^3 T - 2 P^2 T^2 + P T^3, P reversed
    vector<ll> p1(sz, 0), p2(sz, 0), p3(sz, 0), t1(sz, 0), t2(sz, 0), t3(sz, 0);
    for (int j = 0; j < m; j++) {
        ll x = val[(unsigned char)p[m - 1 - j]];
        p1[j] = x, p2[j] = x * x % MOD, p3[j] = p2[j] * x % MOD;
    }
    for (int i = 0; i < n; i++) {
        ll x = val[(unsigned char)t[i]];
        t1[i] = x, t2[i] = x * x % MOD, t3[i] = t2[i] * x % MOD;
    }
    for (auto* v : {&p1, &p2, &p3, &t1, &t2, &t3}) ntt(*v, false);
    vector<ll> r(sz);
    for (int i = 0; i < sz; i++)
        r[i] = ((p3[i] * t1[i] - 2 * p2[i] % MOD * t2[i] + p1[i] * t3[i]) % MOD + MOD) % MOD;
    ntt(r, true);
    for (int i = 0; i + m <= n; i++)
        if (r[i + m - 1] == 0) res.push_back(i);
    return res;
}
