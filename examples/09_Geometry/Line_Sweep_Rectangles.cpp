// Example: Line_Sweep_Rectangles - Library Checker "Area of Union of Rectangles" (https://judge.yosupo.jp/problem/area_of_union_of_rectangles)
// Task: N axis-aligned rectangles [l, r] x [d, u]; print the area of their union.
// Uses: Rectangle(x1, y1, x2, y2), Rect_Union ru, ru.area(rects)
// Verified: Library Checker area_of_union_of_rectangles official data, all 21 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../09_Geometry/Line_Sweep_Rectangles.cpp"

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
    vector<Rectangle> rects(n);
    for (auto &it : rects) {
        int l, d, r, u;
        cin >> l >> d >> r >> u;
        it = Rectangle(l, d, r, u); // lower-left (l, d), upper-right (r, u)
    }
    Rect_Union ru;
    cout << ru.area(rects) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
