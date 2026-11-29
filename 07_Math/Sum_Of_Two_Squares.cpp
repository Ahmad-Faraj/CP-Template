// Sum Of Two Squares: count and construct n = a^2 + b^2, plus the three-square test (Legendre)
// and an explicit four-square decomposition (Lagrange).
// Use when: "write n as a sum of two squares", "how many lattice points on the circle x^2+y^2=n",
//           "is p = a^2 + b^2", "minimum number of squares summing to n" (1, 2, 3 or 4),
//           "find four squares with sum n".
// Usage: using S = Sum_Of_Two_Squares;
//        S::r2(n);                 // #(a, b) in Z^2 with a^2 + b^2 = n, signs and order count
//        S::prime_two_squares(p);  // {a, b}, a >= b >= 0, p = 2 or p % 4 == 1 prime; else {-1,-1}
//        S::two_squares(n);        // any {a, b} with a >= b >= 0, or {-1, -1} if impossible
//        S::all_two_squares(n);    // every {a, b}, a >= b >= 0, O(sqrt n)
//        S::three_squares_possible(n);   // false iff n = 4^a (8b + 7)
//        S::min_squares(n);        // 0..4 squares needed
//        S::four_squares(n);       // array<ll,4> with sum of squares n (always exists)
// Handles: n = 0 (r2 = 1, {0, 0}), n = 1, 2, perfect squares, primes = 3 mod 4.
// Time: r2, two_squares, min_squares O(sqrt n) trial division | prime_two_squares O(log^2 p)
//       | four_squares ~ a few dozen Miller-Rabin tests
// Indexing: none
// Note: n up to 1e18 for prime_two_squares / four_squares / three_squares_possible;
//       r2 / two_squares / min_squares factor by trial division (n <= ~1e13).
//       r2 counts ordered signed pairs: r2(5) = 8, r2(25) = 12.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Sum_Of_Two_Squares {
    static ll mulm(ll a, ll b, ll m) { return (ll)((__int128)a * b % m); }
    static ll powm(ll b, ll e, ll m) {
        ll r = 1 % m;
        b %= m;
        for (; e > 0; e >>= 1, b = mulm(b, b, m))
            if (e & 1) r = mulm(r, b, m);
        return r;
    }
    static ll isq(ll n) { // floor sqrt
        ll r = (ll)sqrtl((long double)n);
        while (r > 0 && (__int128)r * r > n) r--;
        while ((__int128)(r + 1) * (r + 1) <= n) r++;
        return r;
    }
    static bool prime(ll n) { // deterministic Miller-Rabin for 64-bit
        if (n < 2) return false;
        for (ll p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37})
            if (n % p == 0) return n == p;
        ll d = n - 1;
        int s = 0;
        while (!(d & 1)) d >>= 1, s++;
        for (ll a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
            ll x = powm(a % n, d, n);
            if (x == 0 || x == 1 || x == n - 1) continue;
            bool comp = true;
            for (int i = 1; i < s && comp; i++) {
                x = mulm(x, x, n);
                if (x == n - 1) comp = false;
            }
            if (comp) return false;
        }
        return true;
    }
    static vector<pair<ll, int>> factor(ll n) {
        vector<pair<ll, int>> f;
        for (ll p = 2; p * p <= n; p += (p == 2 ? 1 : 2))
            if (n % p == 0) {
                int e = 0;
                while (n % p == 0) n /= p, e++;
                f.push_back({p, e});
            }
        if (n > 1) f.push_back({n, 1});
        return f;
    }

    static ll r2(ll n) {
        if (n == 0) return 1;
        ll res = 4;
        for (auto [p, e] : factor(n)) {
            if (p % 4 == 1) res *= e + 1;
            else if (p % 4 == 3 && (e & 1)) return 0;
        }
        return res;
    }
    static pair<ll, ll> prime_two_squares(ll p) {
        if (p == 2) return {1, 1};
        if (p % 4 != 1) return {-1, -1};
        ll x = 0;
        for (ll c = 2;; c++)
            if (powm(c, (p - 1) / 2, p) == p - 1) {
                x = powm(c, (p - 1) / 4, p); // x^2 = -1 mod p
                break;
            }
        ll a = p, b = x, lim = isq(p);
        while (b > lim) a %= b, swap(a, b);
        ll c = isq(p - b * b);
        return {max(b, c), min(b, c)};
    }
    static pair<ll, ll> two_squares(ll n) {
        if (n == 0) return {0, 0};
        ll a = 1, b = 0; // a + bi
        auto mul = [&](ll c, ll d) {
            ll na = a * c - b * d, nb = a * d + b * c;
            a = na, b = nb;
        };
        for (auto [p, e] : factor(n)) {
            if (p % 4 == 3) {
                if (e & 1) return {-1, -1};
                for (int i = 0; i < e / 2; i++) a *= p, b *= p;
            } else {
                auto [c, d] = prime_two_squares(p);
                for (int i = 0; i < e; i++) mul(c, d);
            }
        }
        a = llabs(a), b = llabs(b);
        return {max(a, b), min(a, b)};
    }
    static vector<pair<ll, ll>> all_two_squares(ll n) {
        vector<pair<ll, ll>> res;
        for (ll b = 0; 2 * b * b <= n; b++) {
            ll a = isq(n - b * b);
            if (a * a == n - b * b) res.push_back({a, b});
        }
        return res;
    }
    static bool three_squares_possible(ll n) {
        if (n == 0) return true;
        while (n % 4 == 0) n /= 4;
        return n % 8 != 7;
    }
    static int min_squares(ll n) {
        if (n == 0) return 0;
        ll r = isq(n);
        if (r * r == n) return 1;
        if (r2(n) > 0) return 2;
        return three_squares_possible(n) ? 3 : 4;
    }
    static array<ll, 4> four_squares(ll n) {
        if (n == 0) return {0, 0, 0, 0};
        ll scale = 1;
        while (n % 4 == 0) n /= 4, scale *= 2;
        auto two_fast = [&](ll m, ll &x, ll &y) -> bool { // m = x^2 + y^2 cheaply, or false
            ll r = isq(m);
            if (r * r == m) return x = r, y = 0, true;
            if (m < 1000000) {
                auto v = all_two_squares(m);
                if (v.empty()) return false;
                return x = v[0].first, y = v[0].second, true;
            }
            if (m % 4 == 1 && prime(m)) {
                auto [c, d] = prime_two_squares(m);
                return x = c, y = d, true;
            }
            if (m % 8 == 2 && prime(m / 2)) { // 2p = (c+d)^2 + (c-d)^2
                auto [c, d] = prime_two_squares(m / 2);
                return x = c + d, y = c - d, true;
            }
            return false;
        };
        for (ll a = isq(n); a >= 0; a--)
            for (ll b = isq(n - a * a), tries = 0; b >= 0 && tries < 64; b--, tries++) {
                ll m = n - a * a - b * b, x, y;
                if (two_fast(m, x, y)) return {a * scale, b * scale, x * scale, y * scale};
            }
        return {-1, -1, -1, -1}; // unreachable
    }
};
