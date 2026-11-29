// Example: Segment_Tree - Library Checker "Point Add Range Sum" (https://judge.yosupo.jp/problem/point_add_range_sum)
// Task: array a; queries "0 p x": a[p] += x, "1 l r": print a[l] + ... + a[r - 1].
// Uses: SegTree st; st.init(n), st.build(a), st.update(i, v) (assign), st.query(l, r).
// Verified: Library Checker point_add_range_sum official data, all 21 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Segment_Tree.cpp"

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
    SegTree st;
    st.init(n);
    st.build(a); // a[0] goes to position 1
    while (q--) {
        int type, x, y;
        cin >> type >> x >> y;
        if (type == 0) {
            x++; // update() assigns, so add on top of the current value
            st.update(x, st.query(x, x) + y);
        } else
            cout << st.query(x + 1, y) << endl; // [l, r) 0-based -> [l + 1, r] 1-based
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
