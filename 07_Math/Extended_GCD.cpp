// Use when: integer x, y with a*x + b*y = c, inverse mod a non-prime.
// Usage: g = extended_gcd(a, b, x, y) (a, b >= 0) | find_any_solution(a, b, c, x0, y0, g) -> bool
// Note: all solutions x0 + k*(b/g), y0 - k*(a/g). Overflows once |b*c| / g^2 > 9e18.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll extended_gcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll x1, y1;
    ll d = extended_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
}

bool find_any_solution(ll a, ll b, ll c, ll &x0, ll &y0, ll &g) {
    g = extended_gcd(abs(a), abs(b), x0, y0);
    if (g == 0) return x0 = y0 = 0, c == 0;
    if (c % g) return false;
    x0 *= c / g;
    y0 *= c / g;
    if (a < 0) x0 = -x0;
    if (b < 0) y0 = -y0;
    return true;
}
