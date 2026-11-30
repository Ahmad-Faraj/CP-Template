// Berlekamp Massey: finds the shortest linear recurrence of a sequence mod a prime, and its k-th
// term for k up to 1e18 (Kitamasa: x^k mod the characteristic polynomial).
// Use when: "n up to 1e18" and a DP / count whose transition is linear (matrix power would work
// but is too slow or unknown): brute force the first ~2L terms, then ask for term k.
// Usage: Berlekamp_Massey bm(mod);             // mod prime, default 1e9+7
//        vector<ll> c = bm.find(s);            // s[i] = sum c[j] * s[i-1-j], j < c.size()
//        bm.kth(s, k);                         // s[k] (0-based) from the first terms s
//        bm.kth_with(s, c, k);                 // same with a known recurrence c, |s| >= |c|
// Handles: all-zero sequence (empty recurrence, kth = 0), k < |s| (returned directly), negatives.
// Time: find O(|s|^2) | kth O(L^2 log k), L = recurrence length
// Indexing: 0-based terms
// Note: give at least 2L terms (more is safer: 2L + 10). mod must be PRIME.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Berlekamp_Massey {
    ll mod;
    Berlekamp_Massey(ll m = 1000000007) : mod(m) {}

    ll power(ll b, ll e) const {
        ll r = 1;
        b %= mod;
        if (b < 0) b += mod;
        for (; e; e >>= 1, b = (ll)((__int128)b * b % mod))
            if (e & 1) r = (ll)((__int128)r * b % mod);
        return r;
    }

    vector<ll> find(vector<ll> s) const {
        for (ll &x : s) x = ((x % mod) + mod) % mod;
        int n = (int)s.size(), L = 0, m = 0;
        vector<ll> C(n + 1), B(n + 1), T;
        C[0] = B[0] = 1;
        ll b = 1;
        for (int i = 0; i < n; i++) {
            ++m;
            ll d = s[i];
            for (int j = 1; j <= L; j++) d = (ll)((d + (__int128)C[j] * s[i - j]) % mod);
            if (!d) continue;
            T = C;
            ll coef = (ll)((__int128)d * power(b, mod - 2) % mod);
            for (int j = m; j <= n; j++)
                C[j] = (ll)(((C[j] - (__int128)coef * B[j - m]) % mod + mod) % mod);
            if (2 * L > i) continue;
            L = i + 1 - L, B = T, b = d, m = 0;
        }
        C.resize(L + 1), C.erase(C.begin());
        for (ll &x : C) x = (mod - x) % mod;
        return C;
    }

    ll kth_with(vector<ll> s, vector<ll> c, ll k) const {
        for (ll &x : s) x = ((x % mod) + mod) % mod;
        for (ll &x : c) x = ((x % mod) + mod) % mod;
        if (k < (ll)s.size()) return s[k];
        int n = (int)c.size();
        if (n == 0) return 0;
        auto combine = [&](const vector<ll> &a, const vector<ll> &b) { // a * b mod char poly
            vector<ll> res(2 * n + 1);
            for (int i = 0; i <= n; i++)
                if (a[i])
                    for (int j = 0; j <= n; j++)
                        res[i + j] = (ll)((res[i + j] + (__int128)a[i] * b[j]) % mod);
            for (int i = 2 * n; i > n; i--)
                if (res[i])
                    for (int j = 0; j < n; j++)
                        res[i - 1 - j] = (ll)((res[i - 1 - j] + (__int128)res[i] * c[j]) % mod);
            res.resize(n + 1);
            return res;
        };
        vector<ll> pol(n + 1), e(n + 1);
        pol[0] = e[1] = 1;
        for (ll kk = k + 1; kk; kk /= 2) {
            if (kk % 2) pol = combine(pol, e);
            e = combine(e, e);
        }
        ll res = 0;
        for (int i = 0; i < n; i++) res = (ll)((res + (__int128)pol[i + 1] * s[i]) % mod);
        return res;
    }

    ll kth(const vector<ll> &s, ll k) const { return kth_with(s, find(s), k); }
};
