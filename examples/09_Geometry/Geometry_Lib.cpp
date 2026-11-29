// Example: Geometry_Lib - Codeforces 1C "Ancient Berland Circus" (https://codeforces.com/problemset/problem/1/C)
// Task: three vertices of a regular polygon (n <= 100) are given; print its smallest area.
// Uses: geo_lib::pt, radius_circumcircle(a, b, c), oriented_angle(a, b, c), PI
// Verified: Codeforces AC https://codeforces.com/problemset/submission/1/399159604
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../09_Geometry/Geometry_Lib.cpp"
using namespace geo_lib;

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
    vector<pt> p(3);
    for (auto &it : p) {
        double x, y;
        cin >> x >> y;
        it = pt(x, y);
    }
    double R = radius_circumcircle(p[0], p[1], p[2]);
    auto inner = [](pt a, pt b, pt c) { // interior angle at a of triangle abc
        double t = oriented_angle(a, b, c);
        return min(t, 2 * PI - t);
    };
    // central angle = 2 * inscribed angle; each must be a multiple of 2 pi / n
    double ang[3] = {2 * inner(p[0], p[1], p[2]), 2 * inner(p[1], p[2], p[0]),
                     2 * inner(p[2], p[0], p[1])};
    for (int n = 3; n <= 100; n++) {
        bool ok = true;
        for (auto &t : ang) {
            double k = t * n / (2 * PI);
            if (fabs(k - round(k)) > 1e-3) ok = false;
        }
        if (ok) {
            cout << fixed << setprecision(8) << n / 2.0 * R * R * sin(2 * PI / n) << endl;
            return;
        }
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
