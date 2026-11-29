// Example: Convex_Hull - Library Checker "Static Convex Hull" (https://judge.yosupo.jp/problem/static_convex_hull)
// Task: T sets of points; print the hull vertices counter-clockwise.
// Uses: pt (complex<double>), CH ch, ch.hull_points(pts)
// Verified: Library Checker static_convex_hull official data, all 25 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../09_Geometry/Convex_Hull.cpp"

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
    int n;
    cin >> n;
    vector<pt> pts(n);
    for (auto &it : pts) {
        int x, y;
        cin >> x >> y;
        it = pt(x, y);
    }
    CH ch;
    auto h = ch.hull_points(pts);
    cout << h.size() << endl;
    for (auto &it : h) cout << llround(it.real()) << ' ' << llround(it.imag()) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
