// Subset Sum Count: for every s in [0, S], the number of subsets with sum exactly s, mod 998244353.
// Use when: "count subsets with sum s for each s up to S", #P subset sum, ways to pick distinct
//           items (each used at most once) reaching every total, n and S up to ~5e5.
// Usage: vector<ll> f = Subset_Sum_Count::count(a, S);       // f[s], log/exp, O(S log S)
//        vector<ll> g = Subset_Sum_Count::count_slow(a, S);  // same answer, O(n S), any mod
//        Subset_Sum_Count::count_slow(a, S, 1000000007);
// Handles: values > S (ignored), equal values, zeros (each zero doubles every count), S = 0,
//          empty input (f = {1, 0, ...}); f[0] counts the empty subset.
// Time: count O(S log S + n), count_slow O(n S)
// Indexing: 0-based, f has size S + 1
// Note: count is mod 998244353 only (NTT). Values must be >= 0.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Subset_Sum_Count {
    using poly = vector<ll>;
    static constexpr ll MOD = 998244353;

    static ll power(ll b, ll e) {
        ll r = 1;
        for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
            if (e & 1) r = r * b % MOD;
        return r;
    }

    static void ntt(poly &a, bool invert) { // |a| power of two, values in [0, MOD)
        int n = a.size();
        if (n <= 1) return;
        static poly rt(2, 1), irt(2, 1);
        for (static int k = 2, s = 2; k < n; k *= 2, s++) {
            rt.resize(2 * k), irt.resize(2 * k);
            ll z = power(3, MOD >> s), iz = power(z, MOD - 2);
            for (int i = k; i < 2 * k; i++) {
                rt[i] = i & 1 ? rt[i / 2] * z % MOD : rt[i / 2];
                irt[i] = i & 1 ? irt[i / 2] * iz % MOD : irt[i / 2];
            }
        }
        using ull = unsigned long long;
        const ull M = MOD;
        if (!invert) {
            for (int k = n / 2; k >= 1; k /= 2)
                for (int i = 0; i < n; i += 2 * k)
                    for (int j = 0; j < k; j++) {
                        ull u = a[i + j], v = a[i + j + k];
                        a[i + j] = u + v >= M ? u + v - M : u + v;
                        a[i + j + k] = (u + M - v) * (ull)rt[k + j] % M;
                    }
        } else {
            for (int k = 1; k < n; k *= 2)
                for (int i = 0; i < n; i += 2 * k)
                    for (int j = 0; j < k; j++) {
                        ull u = a[i + j], v = (ull)a[i + j + k] * (ull)irt[k + j] % M;
                        a[i + j] = u + v >= M ? u + v - M : u + v;
                        a[i + j + k] = u >= v ? u - v : u + M - v;
                    }
            ull in = power(n, MOD - 2);
            for (ll &x : a) x = (ull)x * in % M;
        }
    }

    static poly multiply(poly a, poly b, int keep) { // (a * b) mod x^keep
        if (a.empty() || b.empty()) return poly(keep, 0);
        int need = a.size() + b.size() - 1, n = 1;
        while (n < need) n <<= 1;
        a.resize(n), b.resize(n);
        ntt(a, false), ntt(b, false);
        for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % MOD;
        ntt(a, true);
        a.resize(keep, 0);
        return a;
    }

    static poly inverse(const poly &a, int n) { // 1 / a mod x^n, a[0] != 0
        poly b{power(a[0], MOD - 2)};
        for (int k = 1; k < n; k *= 2) {
            poly fa(a.begin(), a.begin() + min((int)a.size(), 2 * k)), fb = b;
            fa.resize(4 * k), fb.resize(4 * k);
            ntt(fa, false), ntt(fb, false);
            for (int i = 0; i < 4 * k; i++)
                fa[i] = fb[i] * ((2 - fa[i] * fb[i] % MOD + MOD) % MOD) % MOD;
            ntt(fa, true);
            fa.resize(2 * k);
            b = fa;
        }
        b.resize(n);
        return b;
    }

    static poly log(const poly &a, int n) { // ln a mod x^n, a[0] == 1
        poly d(n, 0);
        for (int i = 1; i < min((int)a.size(), n + 1); i++) d[i - 1] = a[i] * i % MOD;
        d = multiply(d, inverse(a, n), n);
        poly r(n, 0);
        for (int i = n - 1; i >= 1; i--) r[i] = d[i - 1] * power(i, MOD - 2) % MOD;
        return r;
    }

    static poly exp(const poly &a, int n) { // e^a mod x^n, a[0] == 0
        poly g{1};
        for (int m = 1; m < n; m *= 2) {
            poly t = log(g, 2 * m);
            for (int i = 0; i < 2 * m; i++)
                t[i] = ((i < (int)a.size() ? a[i] : 0) - t[i] + MOD) % MOD;
            t[0] = (t[0] + 1) % MOD;
            g = multiply(g, t, 2 * m);
        }
        g.resize(n);
        return g;
    }

    // ---------------- public API ----------------
    static poly count(const vector<ll> &a, int S) {
        vector<ll> cnt(S + 1, 0), inv(S + 1, 1);
        ll zeros = 0;
        for (ll x : a) {
            if (x == 0) zeros++;
            else if (x <= S) cnt[x]++;
        }
        for (int i = 2; i <= S; i++) inv[i] = (MOD - MOD / i) * inv[MOD % i] % MOD;
        poly p(S + 1, 0); // log prod (1 + x^v) = sum_v cnt[v] sum_j (-1)^(j+1) x^(v j) / j
        for (int v = 1; v <= S; v++) {
            if (!cnt[v]) continue;
            for (int j = 1; (ll)v * j <= S; j++) {
                ll t = cnt[v] % MOD * inv[j] % MOD;
                p[v * j] = (p[v * j] + (j & 1 ? t : MOD - t)) % MOD;
            }
        }
        poly f = exp(p, S + 1);
        ll z = power(2, zeros);
        for (ll &x : f) x = x * z % MOD;
        return f;
    }

    static poly count_slow(const vector<ll> &a, int S, ll mod = MOD) {
        poly f(S + 1, 0);
        f[0] = 1 % mod;
        for (ll x : a) {
            if (x > S) continue;
            for (int s = S; s >= x; s--) f[s] = (f[s] + f[s - x]) % mod;
        }
        return f;
    }
};
