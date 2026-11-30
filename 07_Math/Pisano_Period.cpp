// Use when:
//   - F(F(n)) mod m, or F(n) mod m with n given as a huge string: reduce n mod period(m)
//   - "which Fibonacci numbers are divisible by m": F(k) % m == 0 iff entry_point(m) | k
// Note: m up to 1e12; periods reach 6m.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Pisano_Period {
    // a * b mod m
    static ll mulm(ll a, ll b, ll m) { return (ll)((__int128)a * b % m); }

    static pair<ll, ll> fib_pair(ll n, ll m) { // (F(n), F(n + 1)) mod m, iterative doubling
        ll a = 0, b = 1 % m;
        for (int bit = 62; bit >= 0; bit--) {
            ll c = mulm(a, ((2 * b - a) % m + m) % m, m); // F(2k)
            ll d = (mulm(a, a, m) + mulm(b, b, m)) % m;   // F(2k + 1)
            a = c, b = d;
            if ((n >> bit) & 1) {
                ll t = (a + b) % m;
                a = b, b = t;
            }
        }
        return {a, b};
    }
    static ll fib(ll n, ll m) { return fib_pair(n, m).first; }

    static vector<pair<ll, int>> factor(ll x) { // {prime, exponent}
        vector<pair<ll, int>> f;
        for (ll p = 2; p * p <= x; p++)
            if (x % p == 0) {
                int e = 0;
                while (x % p == 0) x /= p, e++;
                f.push_back({p, e});
            }
        if (x > 1) f.push_back({x, 1});
        return f;
    }

    static ll period_prime(ll p) { // period for a prime p
        if (p == 2) return 3;
        if (p == 5) return 20;
        ll x = (p % 5 == 1 || p % 5 == 4) ? p - 1 : 2 * (p + 1); // pi(p) divides x
        for (auto [q, e] : factor(x))
            for (int i = 0; i < e && x % q == 0; i++) {
                auto [f0, f1] = fib_pair(x / q, p);
                if (f0 == 0 && f1 == 1) x /= q;
                else break;
            }
        return x;
    }

    static ll period(ll m) {
        ll ans = 1;
        for (auto [p, e] : factor(m)) {
            ll cur = period_prime(p);
            for (int i = 1; i < e; i++) cur *= p;
            ans = ans / __gcd(ans, cur) * cur;
        }
        return ans;
    }

    static ll entry_point(ll m) {
        if (m == 1) return 1;
        ll k = period(m);
        if (k % 4 == 0 && fib(k / 4, m) == 0) return k / 4;
        if (k % 2 == 0 && fib(k / 2, m) == 0) return k / 2;
        return k;
    }
};
