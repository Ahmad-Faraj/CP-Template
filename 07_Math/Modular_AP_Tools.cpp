// Use when:
//   - "after how many steps of +a on a circle of length m do you first land in [l, r]": min_x
//   - count i < n with (a*i + b) mod m in [l, r], n and m up to 4e9
//   - sum of (a*i + b) mod m over i < n
// Note: min_x = -1 if never. count / sum need n, m < 2^32; min_x needs m <= ~4e18.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Modular_AP_Tools {
    using i128 = __int128;
    static ll norm(ll a, ll m) { return (a % m + m) % m; } // a mod m in [0, m)

    static ll min_x_rec(ll p, ll a, ll l, ll r) { // min_x core: 0 <= a < p, 0 <= l <= r < p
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

    // fs_unsigned / floor_sum_ap: sum of floor((a*i + b) / m) over i < n (see Floor_Sum.cpp)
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
    // #i < n with (a*i + b) mod m >= c, 0 <= c <= m
    static ll count_at_least(ll n, ll m, ll a, ll b, ll c) {
        return floor_sum_ap(n, m, a, b + m - c) - floor_sum_ap(n, m, a, b);
    }
    static ll count_in_range(ll n, ll m, ll a, ll b, ll l, ll r) {
        a = norm(a, m), b = norm(b, m), l = max(l, 0LL), r = min(r, m - 1);
        if (l > r || n <= 0) return 0;
        return count_at_least(n, m, a, b, l) - count_at_least(n, m, a, b, r + 1);
    }
    static ll sum_mod(ll n, ll m, ll a, ll b) { // sum of (a*i + b) mod m over i < n
        a = norm(a, m), b = norm(b, m);
        i128 s = (i128)a * n * (n - 1) / 2 + (i128)b * n - (i128)m * floor_sum_ap(n, m, a, b);
        return (ll)s;
    }
};
