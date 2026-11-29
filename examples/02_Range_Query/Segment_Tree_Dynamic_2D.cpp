// Example: Segment_Tree_Dynamic_2D - Library Checker "Point Add Rectangle Sum" (https://judge.yosupo.jp/problem/point_add_rectangle_sum)
// Task: weighted points in [0, 1e9]^2; "0 x y w" adds a point, "1 l d r u" sums the weights with
//       l <= x < r, d <= y < u. Online, no compression.
// Uses: SegTree2D st(0, 1e9, 0, 1e9), st.update(x, y, v) (assign; a map keeps each cell's total),
//       st.query(x1, y1, x2, y2).
// Verified: Library Checker point_add_rectangle_sum official data, all 18 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Segment_Tree_Dynamic_2D.cpp"

void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}

SegTree2D st(0, 1e9, 0, 1e9);
map<pair<int, int>, int> cell; // current weight per cell: update() assigns, not adds

void add(int x, int y, int w) {
    int &c = cell[{x, y}];
    c += w;
    st.update(x, y, c);
}

void solve() {
    int n, q;
    cin >> n >> q;
    for (int i = 0; i < n; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        add(x, y, w);
    }
    while (q--) {
        int type;
        cin >> type;
        if (type == 0) {
            int x, y, w;
            cin >> x >> y >> w;
            add(x, y, w);
        } else {
            int l, d, r, u;
            cin >> l >> d >> r >> u;
            cout << st.query(l, d, r - 1, u - 1) << endl;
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
