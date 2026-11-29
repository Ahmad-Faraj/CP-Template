// Example: Segment_Tree_Iterative - Library Checker "Point Add Range Sum" (https://judge.yosupo.jp/problem/point_add_range_sum)
// Task: array a; queries "0 p x": a[p] += x, "1 l r": print a[l] + ... + a[r - 1].
// Uses: SegTree st(n), st.build(a), st.update(i, v) (assign), st.query(l, r).
// Verified: Library Checker point_add_range_sum official data, all 21 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Segment_Tree_Iterative.cpp"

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
    vector<int> a(n);
    for (auto &it : a) cin >> it;
    SegTree st(n);
    st.build(a);
    while (q--) {
        int type, x, y;
        cin >> type >> x >> y;
        if (type == 0) {
            a[x] += y; // update() assigns, so keep the current values in a
            st.update(x, a[x]);
        } else
            cout << st.query(x, y - 1) << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
