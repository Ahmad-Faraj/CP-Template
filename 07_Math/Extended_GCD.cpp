// Use when:
//   - "a*x + b*y = c in integers": jars of a and b liters, jumps of a and b steps
//   - inverse of a mod m when m is NOT prime: extended_gcd(a, m, x, y) == 1 -> x mod m
//   - all solutions: x0 + k*(b/g), y0 - k*(a/g) for any integer k
// Note: overflows once |b*c| / g^2 > 9e18.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// returns g = gcd(a, b) and sets a*x + b*y = g; needs a, b >= 0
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
