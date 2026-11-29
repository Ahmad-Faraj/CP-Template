// Discrete Log: smallest x with a^x = b (mod m) by baby-step giant-step, for ANY modulus m.
// Use when: "find the smallest k with a^k = b mod m", "after how many steps of x -> a*x mod m",
// order of a mod m, modular logarithm, m not prime or gcd(a, m) > 1.
// Usage: discrete_log(a, b, m);           // smallest x >= 0, or -1
//        discrete_log_positive(a, b, m);  // smallest x >= 1, or -1 (order of a: (a, 1, m))
//        discrete_log_with_k(a, b, m, k); // smallest x >= 0 with k * a^x = b (mod m), or -1
// Handles: gcd(a, m) > 1, a = 0, b = 0, m = 1 (answer 0), negative or huge a, b; m up to ~1e12.
// Time: O(sqrt(m)) hash operations
// Indexing: none
// Note: 0^0 = 1 here. With gcd(a, m) > 1 the solutions are x0 + t * period only once
//       x0 >= log2(m); use discrete_log_positive(a, 1, m) as the period when gcd(a, m) = 1.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll discrete_log_with_k(ll a, ll b, ll m, ll k) {
    a %= m, b %= m, k %= m;
    if (a < 0) a += m;
    if (b < 0) b += m;
    if (k < 0) k += m;
    ll add = 0, g;
    while ((g = __gcd(a, m)) > 1) { // peel off common factors until gcd(a, m) = 1
        if (b == k) return add;
        if (b % g) return -1;
        b /= g, m /= g, add++;
        k = (ll)((__int128)k * (a / g) % m);
        a %= m, b %= m;
    }
    if (m == 1) return add;
    auto mul = [&](ll x, ll y) { return (ll)((__int128)x * y % m); };
    ll n = (ll)sqrtl((long double)m) + 1, an = 1;
    for (ll i = 0; i < n; i++) an = mul(an, a);
    unordered_map<ll, ll> vals; // b * a^q -> largest q
    vals.reserve(2 * n + 1);
    for (ll q = 0, cur = b; q <= n; q++) vals[cur] = q, cur = mul(cur, a);
    for (ll p = 1, cur = k; p <= n; p++) {
        cur = mul(cur, an);
        auto it = vals.find(cur);
        if (it != vals.end()) return add + n * p - it->second;
    }
    return -1;
}

ll discrete_log(ll a, ll b, ll m) {
    if (m == 1) return 0;
    return discrete_log_with_k(a, b, m, 1);
}

ll discrete_log_positive(ll a, ll b, ll m) {
    if (m == 1) return 1;
    ll y = discrete_log_with_k(a, b, m, a % m); // a * a^y = b, so x = y + 1
    return y < 0 ? -1 : y + 1;
}
