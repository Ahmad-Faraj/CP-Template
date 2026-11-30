// Use when:
//   - the answer is a polynomial in n of degree d: brute force f(0..d), then evaluate at n
//   - $\sum_{i=1}^{n} i^k$ with n up to 1e18, k up to ~1e6: power_sum(n, k)
//   - the sum of a degree-d polynomial is degree d + 1: give d + 2 samples
// Usage: L.eval_consecutive(y, x), y[i] = P(i) for i = 0..d
// Note: mod PRIME > #points. eval (any xs) is O(n^2); eval_consecutive is O(n).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Lagrange_Interpolation {
    ll mod;
    Lagrange_Interpolation(ll m = 1000000007) : mod(m) {}

    // helpers: a mod p in [0, p), a * b, b^e
    ll norm(ll a) const { return ((a % mod) + mod) % mod; }
    ll mul(ll a, ll b) const { return (ll)((__int128)a * b % mod); }
    ll power(ll b, ll e) const {
        ll r = 1;
        b = norm(b);
        for (; e; e >>= 1, b = mul(b, b))
            if (e & 1) r = mul(r, b);
        return r;
    }

    ll eval_consecutive(const vector<ll> &y, ll x) const {
        int n = (int)y.size() - 1;
        if (n < 0) return 0;
        if (x >= 0 && x <= n) return norm(y[x]);
        x = norm(x);
        if (x <= n) return norm(y[x]);
        vector<ll> pre(n + 2, 1), suf(n + 2, 1);
        for (int i = 0; i <= n; i++) pre[i + 1] = mul(pre[i], norm(x - i));
        for (int i = n; i >= 0; i--) suf[i] = mul(suf[i + 1], norm(x - i));
        vector<ll> inv_fact(n + 1, 1);
        ll f = 1;
        for (int i = 1; i <= n; i++) f = mul(f, i);
        inv_fact[n] = power(f, mod - 2);
        for (int i = n; i > 0; i--) inv_fact[i - 1] = mul(inv_fact[i], i);
        ll res = 0;
        for (int i = 0; i <= n; i++) {
            ll term = mul(mul(norm(y[i]), mul(pre[i], suf[i + 1])),
                          mul(inv_fact[i], inv_fact[n - i]));
            res = ((n - i) & 1) ? norm(res - term) : (res + term) % mod;
        }
        return res;
    }

    // P(x) for the polynomial through (xs[i], ys[i]), xs distinct
    ll eval(const vector<ll> &xs, const vector<ll> &ys, ll x) const {
        int n = (int)xs.size();
        x = norm(x);
        for (int i = 0; i < n; i++)
            if (norm(xs[i]) == x) return norm(ys[i]);
        ll res = 0;
        for (int i = 0; i < n; i++) {
            ll num = 1, den = 1;
            for (int j = 0; j < n; j++) {
                if (i == j) continue;
                num = mul(num, norm(x - xs[j]));
                den = mul(den, norm(xs[i] - xs[j]));
            }
            res = (res + mul(mul(norm(ys[i]), num), power(den, mod - 2))) % mod;
        }
        return res;
    }

    ll power_sum(ll n, ll k) const { // sum of i^k for 1 <= i <= n (0^0 not included)
        if (n <= 0) return 0;
        vector<ll> y(k + 2, 0);
        for (ll i = 1; i <= k + 1; i++) y[i] = (y[i - 1] + power(i, k)) % mod;
        return eval_consecutive(y, n);
    }
};
