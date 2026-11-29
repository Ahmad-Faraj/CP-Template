// Example: Sparse_Table - Library Checker "Static RMQ" (https://judge.yosupo.jp/problem/staticrmq)
// Task: static array a; each query "l r" asks for min(a[l], ..., a[r - 1]).
// Uses: SparseTable<int> sp(a), sp.query(l, r) (O(1), min is idempotent).
// Verified: Library Checker staticrmq official data, all 27 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Sparse_Table.cpp"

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
    SparseTable<int> sp(a);
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << sp.query(l, r - 1) << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
