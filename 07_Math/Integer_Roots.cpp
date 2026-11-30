// Use when:
//   - floor(sqrt(n)) for n near 1e18: (ll)sqrt(n) can be off by one
//   - "is n a perfect square / cube / power", count k-th powers <= n (= root_floor(n, k))
//   - write n = a^b with b as large as possible
// Note: arguments are unsigned long long; pass non-negative values only.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Integer_Roots {
    using ull = unsigned long long;
    // r^k, saturating at UINT64_MAX
    static ull pow_sat(ull r, ll k) {
        ull res = 1;
        for (ll i = 0; i < k; i++) {
            if (r != 0 && res > ULLONG_MAX / r) return ULLONG_MAX;
            res *= r;
        }
        return res;
    }
    static bool pow_le(ull r, ll k, ull n) { // r^k <= n, exact
        ull res = 1;
        for (ll i = 0; i < k; i++) {
            if (r != 0 && res > n / r) return false;
            res *= r;
        }
        return res <= n;
    }
    static ull root_floor(ull n, ll k) {
        if (k <= 0) return 0;
        if (k == 1 || n <= 1) return n;
        if (k >= 64) return 1;
        ull r = (ull)powl((long double)n, 1.0L / (long double)k);
        while (r > 0 && !pow_le(r, k, n)) r--;
        while (pow_le(r + 1, k, n)) r++;
        return r;
    }
    static ull root_ceil(ull n, ll k) { // smallest r with r^k >= n
        ull r = root_floor(n, k);
        return pow_sat(r, k) == n ? r : r + 1;
    }
    static ull sqrt_floor(ull n) { // floor(sqrt(n)), exact
        ull r = (ull)sqrtl((long double)n);
        while (r > 0 && (r > 4294967295ULL || r * r > n)) r--;
        while (r + 1 <= 4294967295ULL && (r + 1) * (r + 1) <= n) r++;
        return r;
    }
    // is_kth_power / is_square / is_cube: n == r^k for some integer r
    static ull cbrt_floor(ull n) { return root_floor(n, 3); }
    static bool is_kth_power(ull n, ll k) {
        ull r = root_floor(n, k);
        return pow_sat(r, k) == n;
    }
    static bool is_square(ull n) {
        ull r = sqrt_floor(n);
        return r * r == n;
    }
    static bool is_cube(ull n) { return is_kth_power(n, 3); }
    static pair<ull, ll> perfect_power(ull n) { // {a, b}, b maximal; n <= 1 gives {n, 1}
        if (n <= 1) return {n, 1};
        for (ll b = 63; b >= 2; b--) {
            ull a = root_floor(n, b);
            if (a >= 2 && pow_sat(a, b) == n) return {a, b};
        }
        return {n, 1};
    }
};
