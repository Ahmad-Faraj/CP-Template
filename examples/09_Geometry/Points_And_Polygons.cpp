// Example: Points_And_Polygons - CSES 2192 "Point in Polygon" (https://cses.fi/problemset/task/2192)
// Task: for each query point say INSIDE, OUTSIDE or BOUNDARY of a simple polygon.
// Uses: Point<ll>, operator>>, Line(a, b), pointOnSegment(p, l), pointInPolygon(p, poly)
// Verified: CSES AC https://cses.fi/problemset/result/19399523/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../09_Geometry/Points_And_Polygons.cpp"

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
    int n, m;
    cin >> n >> m;
    vector<Point<int>> poly(n);
    for (auto &it : poly) cin >> it;
    while (m--) {
        Point<int> a;
        cin >> a;
        bool boundary = false;
        for (int i = 0; i < n && !boundary; i++)
            if (pointOnSegment(a, Line(poly[i], poly[(i + 1) % n]))) boundary = true;
        // pointInPolygon counts the boundary as inside, so test it first
        if (boundary) cout << "BOUNDARY" << endl;
        else cout << (pointInPolygon(a, poly) ? "INSIDE" : "OUTSIDE") << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
