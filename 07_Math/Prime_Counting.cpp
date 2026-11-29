// Prime Counting: pi(x) and the sum of primes <= x for every x of the form n / k (Lucy Hedgehog),
// so pi(n) for n up to 1e11 (1e12 still fits in a few seconds).
// Use when: "how many primes are <= n" or "sum of primes <= n" with n far past sieve range, or
// a multiplicative-function prefix sum that needs prime counts at every n / k.
// Usage: Prime_Counting pc(n);            // counts only
//        Prime_Counting pc(n, true, mod); // also prime sums mod mod (default 1e9+7)
//        pc.pi(x);  pc.prime_sum(x);      // x must equal n / k for some k (any x <= sqrt n is)
// Handles: n < 2 (pi = 0), x = n, x <= sqrt(n).
// Time: O(n^(3/4) / log n): n = 1e11 about 0.3 s counts only, about 2x with sums
// Indexing: none
// Note: memory O(sqrt n). pi(x) for an x that is not some n / k returns a wrong value.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Prime_Counting {
    ll n, sq, mod;
    bool with_sum;
    vector<ll> vals, cnt, sum; // vals[k] = k-th distinct n / i (decreasing)
    vector<int32_t> id_small, id_large;

    int idx(ll v) const { return v <= sq ? id_small[v] : id_large[n / v]; }

    Prime_Counting(ll n_, bool with_sum_ = false, ll mod_ = 1000000007)
        : n(n_), mod(mod_), with_sum(with_sum_) {
        sq = (ll)sqrtl((long double)max(n, 0LL));
        while (sq * sq > n) sq--;
        while ((sq + 1) * (sq + 1) <= n) sq++;
        id_small.assign(sq + 2, 0), id_large.assign(sq + 2, 0);
        for (ll i = 1; i <= n; i = n / (n / i) + 1) {
            ll v = n / i;
            if (v <= sq) id_small[v] = (int32_t)vals.size();
            else id_large[n / v] = (int32_t)vals.size();
            vals.push_back(v);
        }
        int m = (int)vals.size();
        cnt.resize(m);
        if (with_sum) sum.resize(m);
        for (int k = 0; k < m; k++) { // start: every number in [2, v] counts as prime
            ll v = vals[k];
            cnt[k] = v - 1;
            if (with_sum) sum[k] = (ll)(((__int128)v * (v + 1) / 2 - 1) % mod);
        }
        for (ll p = 2; p <= sq; p++) {
            if (cnt[idx(p)] == cnt[idx(p - 1)]) continue; // p is not prime
            ll c = cnt[idx(p - 1)], s = with_sum ? sum[idx(p - 1)] : 0, p2 = p * p;
            for (int k = 0; k < m && vals[k] >= p2; k++) {
                int j = idx(vals[k] / p);
                cnt[k] -= cnt[j] - c;
                if (with_sum) {
                    ll t = (ll)((__int128)(p % mod) * ((sum[j] - s + mod) % mod) % mod);
                    sum[k] = (sum[k] - t + mod) % mod;
                }
            }
        }
    }

    ll pi(ll x) const { return x < 2 ? 0 : cnt[idx(x)]; }
    ll prime_sum(ll x) const { return x < 2 ? 0 : sum[idx(x)]; }
};
