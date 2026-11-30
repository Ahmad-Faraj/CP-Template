// What: how many integer pairs (x, y) satisfy a*x + b*y = c with x and y inside given ranges.
// Use when:
//   - "how many ways to pay exactly c with x coins of a and y coins of b", 0 <= x, y <= limits
//   - count lattice points on a line inside a box
// Note: bounds inclusive. Safe while |a|, |b|, |c|, bounds <= 1e9. a = b = c = 0: the box area.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// returns g = gcd(a, b) and sets a*x + b*y = g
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

// one solution of a * x0 + b * y0 = c; false if none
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

// move to the cnt-th next solution
void shift_solution(ll &x, ll &y, ll a, ll b, ll cnt) {
    x += cnt * b;
    y -= cnt * a;
}

ll find_all_solutions(ll a, ll b, ll c, ll minx, ll maxx, ll miny, ll maxy) {
    if (minx > maxx || miny > maxy) return 0;
    if (a == 0 && b == 0) return c == 0 ? (maxx - minx + 1) * (maxy - miny + 1) : 0;
    if (a == 0) return (c % b == 0 && miny <= c / b && c / b <= maxy) ? maxx - minx + 1 : 0;
    if (b == 0) return (c % a == 0 && minx <= c / a && c / a <= maxx) ? maxy - miny + 1 : 0;
    ll x, y, g;
    if (!find_any_solution(a, b, c, x, y, g)) return 0;
    a /= g;
    b /= g;

    ll sign_a = a > 0 ? +1 : -1;
    ll sign_b = b > 0 ? +1 : -1;

    shift_solution(x, y, a, b, (minx - x) / b);
    if (x < minx) shift_solution(x, y, a, b, sign_b);
    if (x > maxx) return 0;
    ll lx1 = x;

    shift_solution(x, y, a, b, (maxx - x) / b);
    if (x > maxx) shift_solution(x, y, a, b, -sign_b);
    ll rx1 = x;

    shift_solution(x, y, a, b, -(miny - y) / a);
    if (y < miny) shift_solution(x, y, a, b, -sign_a);
    if (y > maxy) return 0;
    ll lx2 = x;

    shift_solution(x, y, a, b, -(maxy - y) / a);
    if (y > maxy) shift_solution(x, y, a, b, sign_a);
    ll rx2 = x;

    if (lx2 > rx2) swap(lx2, rx2);
    ll lx = max(lx1, lx2);
    ll rx = min(rx1, rx2);

    if (lx > rx) return 0;
    return (rx - lx) / abs(b) + 1;
}
