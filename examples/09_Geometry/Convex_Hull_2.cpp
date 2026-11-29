// Example: Convex_Hull_2 - Library Checker "Static Convex Hull" (https://judge.yosupo.jp/problem/static_convex_hull)
// Task: T sets of integer points (|x|, |y| <= 1e9); print the hull vertices counter-clockwise.
// Uses: Point(x, y), convexHull(pts)
// Verified: Library Checker static_convex_hull official data, all 25 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../09_Geometry/Convex_Hull_2.cpp"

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
    vector<Point> pts(n);
    for (auto &it : pts) cin >> it.x >> it.y;
    // drops duplicates and points inside hull edges, as the problem wants
    auto h = convexHull(pts);
    cout << h.size() << endl;
    for (auto &it : h) cout << it.x << ' ' << it.y << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
