// Use when:
//   - how many x in [1, n] are coprime to m: count_coprime(n, m)
//   - how many x <= n are divisible by none / some of a1..ak (k <= ~20)
//   - ordered pairs x <= A, y <= B with gcd(x, y) = d, A, B up to 1e7: Gcd_Pairs
//   - for every g: pairs i < j in an array with gcd(a_i, a_j) = g: exact_gcd_pairs
// Usage: pie_none(k, f) / pie_any(k, f), f(mask) = #items having EVERY property in mask (f(0) =
//        all)
// Note: Gcd_Pairs needs maxV >= min(A, B) / d.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll count_coprime(ll n, ll m) { // #x in [1, n] with gcd(x, m) = 1
    if (n <= 0) return 0;
    vector<ll> pr;
    for (ll p = 2; p * p <= m; p++)
        if (m % p == 0) {
            pr.push_back(p);
            while (m % p == 0) m /= p;
        }
    if (m > 1) pr.push_back(m);
    int w = (int)pr.size();
    ll res = 0;
    for (ll mask = 0; mask < (1LL << w); mask++) {
        ll prod = 1;
        int bits = 0;
        for (int i = 0; i < w; i++)
            if (mask >> i & 1) prod *= pr[i], bits++;
        res += (bits & 1) ? -(n / prod) : n / prod;
    }
    return res;
}

// #items with none of the k properties
template <class F> ll pie_none(int k, F f) {
    ll res = 0;
    for (ll mask = 0; mask < (1LL << k); mask++)
        res += (__builtin_popcountll(mask) & 1) ? -(ll)f(mask) : (ll)f(mask);
    return res;
}

// #items with at least one property
template <class F> ll pie_any(int k, F f) { return (ll)f(0) - pie_none(k, f); }

struct Gcd_Pairs {
    vector<ll> mu_pre; // prefix sums of mu
    Gcd_Pairs(ll maxV) {
        ll n = max(maxV, 1LL);
        vector<int32_t> mu(n + 1, 0), primes;
        vector<char> comp(n + 1, 0);
        mu[1] = 1;
        for (ll i = 2; i <= n; i++) {
            if (!comp[i]) primes.push_back((int32_t)i), mu[i] = -1;
            for (int32_t p : primes) {
                if (i * p > n) break;
                comp[i * p] = 1;
                if (i % p == 0) break;
                mu[i * p] = -mu[i];
            }
        }
        mu_pre.assign(n + 1, 0);
        for (ll i = 1; i <= n; i++) mu_pre[i] = mu_pre[i - 1] + mu[i];
    }

    ll count(ll A, ll B, ll d) const { // #ordered (x, y), x <= A, y <= B, gcd = d
        if (d <= 0 || A <= 0 || B <= 0) return 0;
        A /= d, B /= d;
        ll res = 0;
        for (ll l = 1, r; l <= min(A, B); l = r + 1) {
            r = min(A / (A / l), B / (B / l));
            res += (mu_pre[r] - mu_pre[l - 1]) * (A / l) * (B / l);
        }
        return res;
    }
};

// [g] = #pairs i < j with gcd(a_i, a_j) = g, values in [1, maxV]
vector<ll> exact_gcd_pairs(const vector<ll> &a, ll maxV) {
    vector<ll> cnt(maxV + 1, 0), e(maxV + 1, 0);
    for (ll x : a)
        if (x > 0 && x <= maxV) cnt[x]++;
    for (ll g = maxV; g >= 1; g--) {
        ll m = 0; // how many values are multiples of g
        for (ll k = g; k <= maxV; k += g) m += cnt[k];
        e[g] = m * (m - 1) / 2;
        for (ll k = 2 * g; k <= maxV; k += g) e[g] -= e[k];
    }
    return e;
}
