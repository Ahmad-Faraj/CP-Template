// Higher Order Difference: offline "add a polynomial in (i - l) to every a[i], i in [l, r]",
//                          via difference arrays of order k; read the array once at the end.
// Use when: "add C(i - l + k, k) to a[i] for i in [l, r]" (CF 407C Curious Array), "add 1, 2,
//           3, ... / 1, 4, 9, ... / triangular numbers on [l, r]", many range polynomial adds
//           and only the final array (or prefix sums of it) is asked.
// Usage: Higher_Order_Difference h(n, K, MOD);      // K = max degree used, MOD prime
//        h.add_binom(l, r, k, c);   // a[i] += c * C(i - l + k, k), k <= K
//        h.add_poly(l, r, P);       // a[i] += P(i - l), P[j] = coeff of x^j, deg <= K
//        h.add_values(l, r, v);     // a[i] += Q(i - l), Q = the poly with Q(j) = v[j], deg <= K
//        vector<ll> a = h.build();  // a[1..n] mod MOD (a[0] unused)
// Handles: k = 0 (plain range add), l == r, ranges ending at n, negative coefficients.
// Time: add_binom O(k) | add_poly / add_values O(K^2) | build O(n K) | memory O(n K)
// Indexing: 1-based inclusive [l, r]
// Note: answers are mod a PRIME MOD (binomials need inverses). Add the original array yourself.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Higher_Order_Difference {
    int n, K;
    ll MOD;
    vector<vector<ll>> d;    // d[j][i]: unit at level j means C(x + j, j) from i onward
    vector<ll> fact, ifact;

    Higher_Order_Difference(int n, int K, ll MOD = 1000000007)
        : n(n), K(K), MOD(MOD), d(K + 1, vector<ll>(n + 2, 0)) {
        int m = n + K + 2;
        fact.assign(m + 1, 1), ifact.assign(m + 1, 1);
        for (int i = 1; i <= m; i++) fact[i] = fact[i - 1] * i % MOD;
        ifact[m] = power(fact[m], MOD - 2);
        for (int i = m; i > 0; i--) ifact[i - 1] = ifact[i] * i % MOD;
    }

    ll C(ll a, ll b) {
        if (b < 0 || a < b || a < 0) return 0;
        return fact[a] * ifact[b] % MOD * ifact[a - b] % MOD;
    }

    void add_binom(int l, int r, int k, ll c) {
        if (l > r) return;
        c = (c % MOD + MOD) % MOD;
        d[k][l] = (d[k][l] + c) % MOD;
        for (int j = 0; j <= k; j++) // cancel every level after r
            d[j][r + 1] = (d[j][r + 1] - c * C(r - l + k - j, k - j) % MOD + MOD) % MOD;
    }

    // Q(j) = v[j] for j = 0..deg; Q(x) = sum_j (Delta^j Q)(0) * C(x, j)
    void add_values(int l, int r, vector<ll> v) {
        int deg = (int)v.size() - 1;
        for (auto &x : v) x = (x % MOD + MOD) % MOD;
        for (int j = 0; j <= deg; j++) {
            // v[0] is now Delta^j Q (0); C(i - l, j) = C(i - (l + j) + j, j), zero for i < l + j
            if (l + j <= r) add_binom(l + j, r, j, v[0]);
            for (int t = 0; t + 1 < (int)v.size(); t++) v[t] = (v[t + 1] - v[t] + MOD) % MOD;
            v.pop_back();
        }
    }
    void add_poly(int l, int r, const vector<ll> &P) {
        vector<ll> v(P.size());
        for (int x = 0; x < (int)P.size(); x++) {
            ll s = 0;
            for (int j = (int)P.size() - 1; j >= 0; j--) s = (s * x + P[j] % MOD + MOD) % MOD;
            v[x] = s;
        }
        add_values(l, r, v);
    }

    vector<ll> build() { // level j = prefix sums of (d[j] + level j+1)
        vector<ll> cur(n + 2, 0);
        for (int j = K; j >= 0; j--) {
            vector<ll> nxt(n + 2, 0);
            for (int i = 1; i <= n; i++) nxt[i] = (nxt[i - 1] + d[j][i] + cur[i]) % MOD;
            cur = nxt;
        }
        cur.resize(n + 1);
        return cur;
    }

  private:
    ll power(ll b, ll e) {
        ll r = 1;
        for (b %= MOD; e; e >>= 1, b = b * b % MOD)
            if (e & 1) r = r * b % MOD;
        return r;
    }
};
