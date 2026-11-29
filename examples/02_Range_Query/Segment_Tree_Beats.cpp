// Example: Segment_Tree_Beats - Library Checker "Range Chmin Chmax Add Range Sum" (https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum)
// Task: on [l, r): "0" a[i] = min(a[i], b), "1" a[i] = max(a[i], b), "2" a[i] += b, "3" print sum.
// Uses: SGTBeats t(a), t.update_min / update_max / add_val (l, r, b), t.query_sum(l, r).
// Verified: Library Checker range_chmin_chmax_add_range_sum official data, all 33 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Segment_Tree_Beats.cpp"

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
    SGTBeats t(a); // ranges are half-open [l, r), same as the input
    while (q--) {
        int type, l, r, b;
        cin >> type >> l >> r;
        if (type == 3) {
            cout << t.query_sum(l, r) << endl;
            continue;
        }
        cin >> b;
        if (type == 0) t.update_min(l, r, b);
        else if (type == 1) t.update_max(l, r, b);
        else t.add_val(l, r, b);
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
