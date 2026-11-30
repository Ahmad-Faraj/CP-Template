// Use when:
//   - $\sum_{i=1}^{n} f(i)\, g(\lfloor n/i \rfloor)$ with n up to 1e12
//   - sum of n / i, sum of n mod i, sum of divisor counts / divisor sums up to n
//   - $\sum_d \mu(d) \lfloor n/d \rfloor \lfloor m/d \rfloor$ (two bounds: for_each_block2)
// Usage: for_each_block(n, [&](ll l, ll r, ll q) {...});   // n / i = q for every i in [l, r]

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class F> void for_each_block(ll n, F f) {
    for (ll l = 1, r; l <= n; l = r + 1) {
        ll q = n / l;
        r = n / q;
        f(l, r, q);
    }
}

// same with two bounds: n / i = qn and m / i = qm for every i in [l, r], i <= min(n, m)
template <class F> void for_each_block2(ll n, ll m, F f) {
    for (ll l = 1, r; l <= min(n, m); l = r + 1) {
        r = min(n / (n / l), m / (m / l));
        f(l, r, n / l, m / l);
    }
}

ll sum_floor(ll n) { // sum of n / i over i = 1..n, exact
    ll s = 0;
    for_each_block(n, [&](ll l, ll r, ll q) { s += (r - l + 1) * q; });
    return s;
}

// sum of i for i in [l, r], mod md
ll harmonic_range_sum(ll l, ll r, ll md) {
    __int128 s = (__int128)(l + r) * (r - l + 1) / 2;
    return (ll)(s % md);
}

ll sum_sigma(ll n, ll md) { // sum of sigma(i) (divisor sums) over i = 1..n, mod md
    ll s = 0;
    for_each_block(n, [&](ll l, ll r, ll q) {
        s = (ll)((s + (__int128)harmonic_range_sum(l, r, md) * (q % md)) % md);
    });
    return s;
}

ll sum_mod_i(ll n, ll md) { // sum of n mod i over i = 1..n, mod md
    ll total = (ll)((__int128)(n % md) * (n % md) % md);
    return ((total - sum_sigma(n, md)) % md + md) % md;
}
