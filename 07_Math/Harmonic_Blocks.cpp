// Harmonic Blocks: walks the O(sqrt n) blocks [l, r] where n / i is constant, plus the classic
// sums built on it: sum of n mod i, sum of d(i), sum of sigma(i), sum of f(i) * (n / i).
// Use when: "sum over i = 1..n of floor(n / i)" with n up to 1e12, "sum of n mod i", "sum of the
// number / sum of divisors of every i <= n", Mobius sums sum mu(d) * (n/d) * (m/d).
// Usage: for_each_block(n, [&](ll l, ll r, ll q) { ... });          // n / i = q for i in [l, r]
//        for_each_block2(n, m, [&](ll l, ll r, ll qn, ll qm) { ... }); // n/i and m/i both fixed
//        sum_floor(n);            // sum n / i = sum_{i<=n} d(i), exact
//        sum_mod_i(n, mod);       // sum_{i=1..n} (n mod i), mod mod
//        sum_sigma(n, mod);       // sum_{i<=n} sigma(i) = sum i * (n / i), mod mod
//        // sum over i <= n of f(i) * g(n / i): inside the block add (F(r) - F(l - 1)) * g(q)
// Handles: n = 0 (no blocks), n up to 1e18 for the walk, m != n in for_each_block2.
// Time: O(sqrt n) blocks (for_each_block2: O(sqrt n + sqrt m))
// Indexing: i runs over 1..n
// Note: sum_floor is exact (fits for n <= ~4e17). Other sums are taken mod mod (any mod >= 1).
//       For the divisors-of-d pattern sum_{d | x} use a sieve (Linear_Sieve), not blocks.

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

template <class F> void for_each_block2(ll n, ll m, F f) {
    for (ll l = 1, r; l <= min(n, m); l = r + 1) {
        r = min(n / (n / l), m / (m / l));
        f(l, r, n / l, m / l);
    }
}

ll sum_floor(ll n) {
    ll s = 0;
    for_each_block(n, [&](ll l, ll r, ll q) { s += (r - l + 1) * q; });
    return s;
}

// sum of i for i in [l, r], mod md
ll harmonic_range_sum(ll l, ll r, ll md) {
    __int128 s = (__int128)(l + r) * (r - l + 1) / 2;
    return (ll)(s % md);
}

ll sum_sigma(ll n, ll md) {
    ll s = 0;
    for_each_block(n, [&](ll l, ll r, ll q) {
        s = (ll)((s + (__int128)harmonic_range_sum(l, r, md) * (q % md)) % md);
    });
    return s;
}

ll sum_mod_i(ll n, ll md) { // n mod i = n - i * (n / i)
    ll total = (ll)((__int128)(n % md) * (n % md) % md);
    return ((total - sum_sigma(n, md)) % md + md) % md;
}
