// Example: Merge_Sort_Tree - Library Checker "Static Range Frequency" (https://judge.yosupo.jp/problem/static_range_frequency)
// Task: static array a; each query "l r x" asks how many of a[l], ..., a[r - 1] equal x.
// Uses: Merge_Sort_Tree st(n, a), st.query(l, r, k) = #{> k}; count == x is #{> x-1} - #{> x}.
// Verified: Library Checker static_range_frequency official data, all 11 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Merge_Sort_Tree.cpp"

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
    Merge_Sort_Tree st(n, a);
    while (q--) {
        int l, r, x;
        cin >> l >> r >> x;
        l++; // [l, r) 0-based -> [l + 1, r] 1-based; l > r (empty) gives 0
        cout << st.query(l, r, x - 1) - st.query(l, r, x) << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
