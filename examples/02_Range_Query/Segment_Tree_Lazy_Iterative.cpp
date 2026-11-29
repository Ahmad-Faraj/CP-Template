// Example: Segment_Tree_Lazy_Iterative - Codeforces 911G "Mass Change Queries" (https://codeforces.com/problemset/problem/911/G)
// Task: a[i] in [1, 100]; each query "l r x y" turns every a[i] == x with l <= i <= r into y.
//       Print the final array.
// Uses: LazyBinTreeUniversal t(a), t.modInit() (identity map), t.modify(l, r, m), t.query(i).
// Verified: PENDING cf 911G
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Segment_Tree_Lazy_Iterative.cpp"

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
    vector<int> a(n);
    for (auto &it : a) cin >> it;
    LazyBinTreeUniversal t(a);
    int q;
    cin >> q;
    while (q--) {
        int l, r, x, y;
        cin >> l >> r >> x >> y;
        auto m = t.modInit();
        m[x] = y;               // the map x -> y, every other value fixed
        t.modify(l - 1, r, m); // half-open [l - 1, r)
    }
    for (int i = 0; i < n; i++) cout << t.query(i) << " \n"[i == n - 1];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
