// Example: Segment_Tree_2D - CSES 1739 "Forest Queries II" (https://cses.fi/problemset/task/1739)
// Task: n x n grid of '.'/'*'; "1 y x" toggles a cell, "2 y1 x1 y2 x2" counts trees in the rectangle.
// Uses: SegTree2D st(n, n, a), st.update(y, x, v) (assign), st.query(y1, y2, x1, x2).
// Verified: CSES AC https://cses.fi/problemset/result/19399408/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Segment_Tree_2D.cpp"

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
    int n, q;
    cin >> n >> q;
    vector<vector<int>> a(n, vector<int>(n));
    for (auto &row : a) {
        string s;
        cin >> s;
        for (int j = 0; j < n; j++) row[j] = s[j] == '*';
    }
    SegTree2D st(n, n, a);
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int y, x;
            cin >> y >> x;
            a[y - 1][x - 1] ^= 1;
            st.update(y, x, a[y - 1][x - 1]);
        } else {
            int y1, x1, y2, x2;
            cin >> y1 >> x1 >> y2 >> x2;
            cout << st.query(y1, y2, x1, x2) << endl; // (row lo, row hi, col lo, col hi)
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
