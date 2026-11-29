// Example: Wavelet_Tree - Library Checker "Range K-th Smallest" (https://judge.yosupo.jp/problem/range_kth_smallest)
// Task: static array a; each query "l r k" asks for the (k + 1)-th smallest of a[l], ..., a[r - 1].
// Uses: wavelet_tree t; t.init(from, to, lo, hi), t.kth(l, r, k) (1-based l, r, k).
// Verified: Library Checker range_kth_smallest official data, all 24 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Wavelet_Tree.cpp"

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
    wavelet_tree t;
    t.init(a.data(), a.data() + n, 0, 1e9); // reorders a
    while (q--) {
        int l, r, k;
        cin >> l >> r >> k;
        cout << t.kth(l + 1, r, k + 1) << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
