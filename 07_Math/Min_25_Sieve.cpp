// Min 25 Sieve: sum of f(i) for i = 1..n for a multiplicative f whose value at a prime p is a
// polynomial in p (degree <= 3), plus prime power sums sum over primes p <= v of p^k.
// Use when: "sum of f(i) for i <= n" with n up to 1e10 - 1e11 and f multiplicative (phi, sigma,
// d(i), mu^2, f(p^e) = p xor e ...), "number of primes <= n", "sum of primes <= n".
// Usage: Min_25_Sieve s(n, K, mod);       // K = highest power of p needed (0..3); mod = 0: exact
//        s.pi(v);  s.prime_pow_sum(k, v); // v must be n / i for some i (v = n always works)
//        s.multiplicative_sum({c0, c1, ..}, [&](ll p, ll e, ll pe) -> ll { return f(p^e); });
//        // f(p) = c0 + c1 p + c2 p^2 + ...; the lambda returns f(p^e) mod mod (pe = p^e)
//        // phi: coef {-1, 1} (f(p) = p - 1), lambda pe / p * (p - 1); sigma_0: {2}, e + 1
// Handles: n = 1 (sum = f(1) = 1), n < 4, negative coefficients.
// Time: O(n^(3/4) / log n): n = 1e10 about 0.5 s, n = 1e11 about 1.5 s (K = 1)
// Indexing: f(1) = 1 is included in multiplicative_sum
// Note: mod = 0 means arithmetic mod 2^64: exact only while true answers fit (pi(n) always does,
//       sum of primes up to ~4e9). The lambda must agree with the polynomial at e = 1.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Min_25_Sieve {
    using ull = unsigned long long;
    ll n, sq, mod;
    int K, P = 0;
    vector<ll> pr;            // pr[1..P] = primes <= sqrt(n), pr[0] = 1
    vector<vector<ull>> pre;  // pre[k][j] = sum of pr[i]^k for i <= j
    vector<ll> vals;          // distinct n / i, decreasing
    vector<vector<ull>> g;    // g[k][id] = sum of p^k over primes p <= vals[id]
    vector<int32_t> id1, id2;

    ull red(__int128 v) const { return mod ? (ull)(v % mod) : (ull)v; }
    ull add(ull a, ull b) const { return mod ? (a + b) % mod : a + b; }
    ull sub(ull a, ull b) const { return mod ? (a + mod - b) % mod : a - b; }
    ull mul(ull a, ull b) const { return mod ? (ull)((unsigned __int128)a * b % mod) : a * b; }
    int idx(ll v) const { return v <= sq ? id1[v] : id2[n / v]; }

    ull power_prefix(ll x, int k) const { // sum of i^k for 2 <= i <= x
        __int128 X = x;
        if (k == 0) return red(X - 1);
        if (k == 1) return sub(red(X * (X + 1) / 2), 1);
        if (k == 2) return sub(red(X * (X + 1) / 2 * (2 * X + 1) / 3), 1);
        ull t = red(X * (X + 1) / 2);
        return sub(mul(t, t), 1);
    }

    Min_25_Sieve(ll n_, int K_ = 1, ll mod_ = 0) : n(n_), mod(mod_), K(K_) {
        assert(0 <= K && K <= 3 && n >= 1);
        sq = (ll)sqrtl((long double)n);
        while (sq * sq > n) sq--;
        while ((sq + 1) * (sq + 1) <= n) sq++;
        vector<char> comp(sq + 2, 0);
        pr.push_back(1);
        for (ll i = 2; i <= sq; i++) {
            if (comp[i]) continue;
            pr.push_back(i);
            for (ll j = i * i; j <= sq; j += i) comp[j] = 1;
        }
        P = (int)pr.size() - 1;
        pre.assign(K + 1, vector<ull>(P + 1, 0));
        for (int j = 1; j <= P; j++) {
            ull pk = 1;
            for (int k = 0; k <= K; k++) {
                pre[k][j] = add(pre[k][j - 1], pk);
                pk = mul(pk, red(pr[j]));
            }
        }
        id1.assign(sq + 2, 0), id2.assign(sq + 2, 0);
        for (ll i = 1; i <= n;) {
            ll v = n / i;
            if (v <= sq) id1[v] = (int32_t)vals.size();
            else id2[n / v] = (int32_t)vals.size();
            vals.push_back(v);
            i = n / v + 1;
        }
        int T = (int)vals.size();
        g.assign(K + 1, vector<ull>(T));
        for (int k = 0; k <= K; k++)
            for (int t = 0; t < T; t++) g[k][t] = power_prefix(vals[t], k);
        for (int i = 1; i <= P; i++) {
            ll p = pr[i];
            ull rp = red(p);
            for (int t = 0; t < T && p * p <= vals[t]; t++) {
                int id = idx(vals[t] / p);
                ull pk = 1;
                for (int k = 0; k <= K; k++) {
                    g[k][t] = sub(g[k][t], mul(pk, sub(g[k][id], pre[k][i - 1])));
                    pk = mul(pk, rp);
                }
            }
        }
    }

    ll prime_pow_sum(int k, ll v) const { return v < 2 ? 0 : (ll)g[k][idx(v)]; }
    ll pi(ll v) const { return prime_pow_sum(0, v); }

    template <class F> ll multiplicative_sum(vector<ll> coef, F f) const {
        vector<ull> c(K + 1, 0);
        assert((int)coef.size() <= K + 1);
        for (int k = 0; k < (int)coef.size(); k++)
            c[k] = mod ? (ull)(((coef[k] % mod) + mod) % mod) : (ull)coef[k];
        auto fv = [&](ll p, ll e, ll pe) -> ull {
            ll r = f(p, e, pe);
            return mod ? (ull)(((r % mod) + mod) % mod) : (ull)r;
        };
        // S(x, j) = sum of f(m) over 2 <= m <= x whose smallest prime factor is > pr[j]
        auto S = [&](auto &&self, ll x, int j) -> ull {
            if (x < 2 || (j >= 1 && pr[j] >= x)) return 0;
            int id = idx(x);
            ull ans = 0;
            for (int k = 0; k <= K; k++) ans = add(ans, mul(c[k], sub(g[k][id], pre[k][j])));
            for (int i = j + 1; i <= P && pr[i] * pr[i] <= x; i++) {
                ll p = pr[i], pe = p;
                for (ll e = 1; pe * p <= x; e++, pe *= p)
                    ans = add(ans, add(mul(fv(p, e, pe), self(self, x / pe, i)),
                                       fv(p, e + 1, pe * p)));
            }
            return ans;
        };
        return (ll)add(S(S, n, 0), mod ? 1 % mod : 1);
    }
};
