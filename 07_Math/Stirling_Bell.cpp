// Use when:
//   - "n distinct items into k non-empty unlabelled groups": s2[n][k] (Stirling 2nd kind)
//   - "permutations of n with exactly k cycles": s1[n][k];  "all ways to group n items": bell[n]
//   - "no item stays in its place": derange[n]
//   - votes a for A, b for B, A strictly ahead the whole count: ballot_strict(a, b)
//   - n opens, m closes, every prefix #open >= #close: ballot_weak(n, m)
// Note: tables are 2 (N+1)^2 ints: N = 5000 is ~200 MB, keep N <= ~3000 or with_tables = false.
//       mod PRIME > 2N. stirling2_single(n, k) works for huge n, k <= 2N.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Stirling_Bell {
    ll N, mod;
    vector<vector<int32_t>> s1, s2;
    vector<ll> bell, derange, fact, inv_fact;

    ll power(ll b, ll e) const { // b^e mod mod
        ll r = 1;
        b %= mod;
        if (b < 0) b += mod;
        for (; e; e >>= 1, b = b * b % mod)
            if (e & 1) r = r * b % mod;
        return r;
    }

    Stirling_Bell(ll N_, ll mod_ = 1000000007, bool with_tables = true) : N(N_), mod(mod_) {
        ll F = 2 * N + 2;
        fact.assign(F + 1, 1), inv_fact.assign(F + 1, 1);
        for (ll i = 1; i <= F; i++) fact[i] = fact[i - 1] * i % mod;
        inv_fact[F] = power(fact[F], mod - 2);
        for (ll i = F; i > 0; i--) inv_fact[i - 1] = inv_fact[i] * i % mod;

        derange.assign(N + 1, 0);
        derange[0] = 1;
        for (ll i = 2; i <= N; i++)
            derange[i] = (i - 1) * ((derange[i - 1] + derange[i - 2]) % mod) % mod;

        bell.assign(N + 1, 0); // Bell triangle: row[0] = last of previous row
        bell[0] = 1;
        vector<ll> row = {1};
        for (ll i = 1; i <= N; i++) {
            vector<ll> nxt(i + 1);
            nxt[0] = row.back();
            for (ll j = 1; j <= i; j++) nxt[j] = (nxt[j - 1] + row[j - 1]) % mod;
            bell[i] = nxt[0];
            row.swap(nxt);
        }

        if (!with_tables) return;
        s1.assign(N + 1, vector<int32_t>(N + 1, 0));
        s2.assign(N + 1, vector<int32_t>(N + 1, 0));
        s1[0][0] = s2[0][0] = 1;
        for (ll n = 1; n <= N; n++)
            for (ll k = 1; k <= n; k++) {
                s1[n][k] = (int32_t)((s1[n - 1][k - 1] + (n - 1) * s1[n - 1][k]) % mod);
                s2[n][k] = (int32_t)((s2[n - 1][k - 1] + k * s2[n - 1][k]) % mod);
            }
    }

    ll ncr(ll n, ll r) const { // C(n, r) mod mod, n <= 2N + 2
        if (r < 0 || r > n || n < 0) return 0;
        return fact[n] * inv_fact[r] % mod * inv_fact[n - r] % mod;
    }

    // C(2n, n) / (n + 1)
    ll catalan(ll n) const { return ncr(2 * n, n) * power(n + 1, mod - 2) % mod; }

    ll ballot_strict(ll a, ll b) const { // orders of a A-votes, b B-votes with A always ahead
        if (a <= b) return (a == 0 && b == 0) ? 1 : 0;
        return (a - b) % mod * power(a + b, mod - 2) % mod * ncr(a + b, a) % mod;
    }

    ll ballot_weak(ll n, ll m) const { // sequences of n "(" and m ")" with no prefix #) > #(
        if (m > n) return 0;
        return ((ncr(n + m, m) - ncr(n + m, m - 1)) % mod + mod) % mod;
    }

    ll stirling2_single(ll n, ll k) const { // S2(n, k) for one huge n, O(k log n)
        if (k < 0 || k > n) return 0;
        ll res = 0;
        for (ll j = 0; j <= k; j++) {
            ll t = ncr(k, j) * power(j, n) % mod;
            res = ((k - j) & 1) ? (res - t + mod) % mod : (res + t) % mod;
        }
        return res * inv_fact[k] % mod;
    }
};
