// Use when: check A * B == C (n up to ~2000) in O(n^2) per round instead of O(n^3).
// Usage: Freivalds::check(A, B, C [, p [, rounds = 3]]);  // no p: exact, entries of A*B < 2^61
// Note: "false" is always right; "true" is wrong with prob <= (1/p)^rounds.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Freivalds {
    using M = vector<vector<ll>>;

    static vector<ll> mul(const M &a, const vector<ll> &v, ll p) {
        vector<ll> r(a.size(), 0);
        for (int i = 0; i < (int)a.size(); i++) {
            __int128 s = 0;
            for (int j = 0; j < (int)v.size(); j++)
                s = (s + (__int128)((a[i][j] % p + p) % p) * v[j]) % p;
            r[i] = (ll)s;
        }
        return r;
    }

    static bool check(const M &A, const M &B, const M &C, ll p = (1LL << 61) - 1, int rounds = 3) {
        int n = A.size(), k = B.size(), m = C.empty() ? 0 : C[0].size();
        if ((int)C.size() != n) return false;
        for (auto &r : A)
            if ((int)r.size() != k) return false;
        for (auto &r : B)
            if ((int)r.size() != m) return false;
        for (auto &r : C)
            if ((int)r.size() != m) return false;
        static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
        while (rounds--) {
            vector<ll> r(m);
            for (ll &x : r) x = rng() % p;
            if (mul(A, mul(B, r, p), p) != mul(C, r, p)) return false;
        }
        return true;
    }
};
