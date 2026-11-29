// Modular AP Tools: questions about the sequence (a*i + b) mod m: the first x with a*x mod m in
// [l, r], how many i < n land in [l, r], and the sum of the residues, all in O(log m).
// Use when: "smallest x >= 0 with l <= a*x mod m <= r", "first time a*x mod m falls in a
//           window", "count i in [0, n) with (a*i + b) mod m in [l, r]", "sum of (a*i+b) mod m",
//           recover a fraction p/q from p * q^-1 mod M (min_x with l = 1, r = bound).
// Usage: using MA = Modular_AP_Tools;
//        MA::min_x(a, m, l, r);             // smallest x >= 0, or -1 if none
//        MA::count_in_range(n, m, a, b, l, r);  // #i in [0, n) with l <= (a*i+b) mod m <= r
//        MA::sum_mod(n, m, a, b);           // sum_{i<n} (a*i + b) mod m
//        MA::floor_sum_ap(n, m, a, b);      // sum_{i<n} floor((a*i + b) / m)
// Handles: negative a and b (reduced mod m), l < 0 or r >= m (clamped), l > r (0 / -1), n = 0.
// Time: O(log m) each
// Indexing: i and x start at 0
// Note: m >= 1. min_x needs m <= ~4e18 (uses __int128 inside). count / sum need n, m < 2^32
//       like Floor_Sum.cpp; sum_mod's answer is < n * m, keep it under 9e18.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Modular_AP_Tools {
    using i128 = __int128;
    static ll norm(ll a, ll m) { return (a % m + m) % m; }

    static ll min_x_rec(ll p, ll a, ll l, ll r) { // 0 <= a < p, 0 <= l <= r < p
        if (l == 0) return 0;
        if (a == 0) return -1;
        ll c = (ll)(((i128)l + a - 1) / a);
        if ((i128)a * c <= r) return c;
        ll b = p % a;
        ll y = min_x_rec(a, b, a - r % a, a - l % a);
        if (y == -1) return -1;
        return (ll)(((i128)l + (i128)b * y + a - 1) / a + (i128)(p / a) * y);
    }
    static ll min_x(ll a, ll m, ll l, ll r) {
        a = norm(a, m), l = max(l, 0LL), r = min(r, m - 1);
        if (l > r) return -1;
        return min_x_rec(m, a, l, r);
    }

    static unsigned long long fs_unsigned(unsigned long long n, unsigned long long m,
                                          unsigned long long a, unsigned long long b) {
        unsigned long long ans = 0;
        while (true) {
            if (a >= m) ans += n * (n - 1) / 2 * (a / m), a %= m;
            if (b >= m) ans += n * (b / m), b %= m;
            unsigned long long y_max = a * n + b;
            if (y_max < m) break;
            n = y_max / m, b = y_max % m;
            swap(m, a);
        }
        return ans;
    }
    static ll floor_sum_ap(ll n, ll m, ll a, ll b) {
        unsigned long long ans = 0;
        if (a < 0) {
            unsigned long long a2 = norm(a, m);
            ans -= 1ULL * n * (n - 1) / 2 * ((a2 - a) / m);
            a = a2;
        }
        if (b < 0) {
            unsigned long long b2 = norm(b, m);
            ans -= 1ULL * n * ((b2 - b) / m);
            b = b2;
        }
        return (ll)(ans + fs_unsigned(n, m, a, b));
    }
    static ll count_at_least(ll n, ll m, ll a, ll b, ll c) { // 0 <= c <= m
        return floor_sum_ap(n, m, a, b + m - c) - floor_sum_ap(n, m, a, b);
    }
    static ll count_in_range(ll n, ll m, ll a, ll b, ll l, ll r) {
        a = norm(a, m), b = norm(b, m), l = max(l, 0LL), r = min(r, m - 1);
        if (l > r || n <= 0) return 0;
        return count_at_least(n, m, a, b, l) - count_at_least(n, m, a, b, r + 1);
    }
    static ll sum_mod(ll n, ll m, ll a, ll b) {
        a = norm(a, m), b = norm(b, m);
        i128 s = (i128)a * n * (n - 1) / 2 + (i128)b * n - (i128)m * floor_sum_ap(n, m, a, b);
        return (ll)s;
    }
};
