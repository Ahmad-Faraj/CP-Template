// Integer Roots: exact floor square / cube / k-th roots of 64-bit integers (no floating error),
// perfect square / cube / power tests.
// Use when: "floor(sqrt(n))" for n up to 1e18 (sqrt() is off by one there), "is n a perfect
//           square / cube", "how many perfect powers <= n", "write n = a^b with b maximal".
// Usage: using IR = Integer_Roots;
//        IR::sqrt_floor(n);  IR::cbrt_floor(n);  IR::root_floor(n, k);   // largest r, r^k <= n
//        IR::root_ceil(n, k);                     // smallest r, r^k >= n
//        IR::is_square(n);  IR::is_cube(n);  IR::is_kth_power(n, k);
//        auto [a, b] = IR::perfect_power(n);      // n = a^b with b as large as possible
// Handles: n = 0 and 1, n up to 2^64 - 1 (unsigned), k = 1, k >= 64 (root 1 for n >= 1).
// Time: O(1) for sqrt / cbrt | root_floor O(k) | perfect_power O(64 * 64)
// Indexing: none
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
    static ull root_ceil(ull n, ll k) {
        ull r = root_floor(n, k);
        return pow_sat(r, k) == n ? r : r + 1;
    }
    static ull sqrt_floor(ull n) {
        ull r = (ull)sqrtl((long double)n);
        while (r > 0 && (r > 4294967295ULL || r * r > n)) r--;
        while (r + 1 <= 4294967295ULL && (r + 1) * (r + 1) <= n) r++;
        return r;
    }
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
