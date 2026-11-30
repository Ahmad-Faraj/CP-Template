// Use when:
//   - "find integers with x^2 - D y^2 = 1" (Pell's equation), D not a perfect square
//   - "n(n+1)/2 = m^2": becomes x^2 - 8 y^2 = 1 with x = 2n + 1, y = m
// Usage: auto [ok, x, y] = Pell::fundamental(D);  // u128; ok false: no solution or overflow
//        Pell::next(x, y, x1, y1, D) = (x + y sqrt D)(x1 + y1 sqrt D)
// Note: x can be huge (D = 991: x ~ 3.8e29); past 2^127 needs Big_Int (10_Misc).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Pell {
    using u128 = unsigned __int128;
    static ll isq(ll n) { // floor(sqrt(n))
        ll r = (ll)sqrtl((long double)n);
        while (r > 0 && r * r > n) r--;
        while ((r + 1) * (r + 1) <= n) r++;
        return r;
    }
    static ll period(ll D) { // continued fraction period of sqrt(D), 0 if D is a square
        ll a0 = isq(D);
        if (a0 * a0 == D) return 0;
        ll m = 0, d = 1, a = a0, len = 0;
        while (a != 2 * a0) {
            m = d * a - m, d = (D - m * m) / d, a = (a0 + m) / d;
            len++;
        }
        return len;
    }
    // walks the CF, returning the convergent h/k at index `idx` (0-based)
    static tuple<bool, u128, u128> convergent(ll D, ll idx) {
        const u128 LIM = (u128)1 << 126;
        ll a0 = isq(D);
        ll m = 0, d = 1, a = a0;
        u128 h1 = 1, h = a0, k1 = 0, k = 1; // h_{-1}, h_0, k_{-1}, k_0
        for (ll i = 1; i <= idx; i++) {
            m = d * a - m, d = (D - m * m) / d, a = (a0 + m) / d;
            if (h > LIM / (u128)(a + 1) || k > LIM / (u128)(a + 1)) return {false, 0, 0};
            u128 nh = (u128)a * h + h1, nk = (u128)a * k + k1;
            h1 = h, h = nh, k1 = k, k = nk;
        }
        return {true, h, k};
    }
    static tuple<bool, u128, u128> fundamental(ll D) { // smallest x^2 - D y^2 = 1
        if (D <= 0) return {false, 0, 0};
        ll r = period(D);
        if (r == 0) return {false, 0, 0};
        return convergent(D, r % 2 == 0 ? r - 1 : 2 * r - 1);
    }
    // smallest x^2 - D y^2 = -1; ok false if none exists
    static tuple<bool, u128, u128> fundamental_neg(ll D) {
        if (D <= 0) return {false, 0, 0};
        ll r = period(D);
        if (r == 0 || r % 2 == 0) return {false, 0, 0};
        return convergent(D, r - 1);
    }
    static pair<u128, u128> next(u128 x, u128 y, u128 x1, u128 y1, ll D) {
        return {x * x1 + (u128)D * y * y1, x * y1 + y * x1};
    }
    static string to_string(u128 v) { // decimal, for printing
        if (v == 0) return "0";
        string s;
        while (v) s += (char)('0' + (int)(v % 10)), v /= 10;
        reverse(s.begin(), s.end());
        return s;
    }
};
