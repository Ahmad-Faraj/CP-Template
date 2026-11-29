// Example: Integration - Codeforces 600D "Area of Two Circles' Intersection" (https://codeforces.com/problemset/problem/600/D)
// Task: area of the intersection of two circles (|coordinates|, r <= 1e9), 1e-6 error.
// Uses: simpson_integration(height of the lens at t, 0, w) with the default 1e6 steps.
// Verified: PENDING cf 600D
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Integration.cpp"

void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}

void solve() {
    int x1, y1, r1, x2, y2, r2;
    cin >> x1 >> y1 >> r1 >> x2 >> y2 >> r2;
    int d2 = (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
    cout << fixed << setprecision(10);
    if (d2 >= (r1 + r2) * (r1 + r2)) {
        cout << 0.0 << endl;
        return;
    }
    if (d2 <= (r1 - r2) * (r1 - r2)) {
        cout << acosl(-1) * min(r1, r2) * min(r1, r2) << endl;
        return;
    }
    // centres at x = 0 and x = d; the lens spans x in [d - r2, r1], width w = r1 + r2 - d
    long double d = sqrtl(d2);
    long double w = (long double)((r1 + r2) * (r1 + r2) - d2) / (r1 + r2 + d);
    // t = x - (d - r2); both half-chords written as products so nothing cancels
    auto height = [&](double t) {
        long double h1 = sqrtl(max(0.0L, (w - t) * (2 * r1 - w + t)));
        long double h2 = sqrtl(max(0.0L, (2 * r2 - t) * (long double)t));
        return (double)(2 * min(h1, h2));
    };
    cout << simpson_integration(height, 0, (double)w) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
