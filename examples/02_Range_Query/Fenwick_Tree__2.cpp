// Example: Fenwick_Tree - CSES 1749 "List Removals" (https://cses.fi/problemset/task/1749)
// Task: list x; repeatedly remove the element at current position p and print it.
// Uses: FenwickTree<> ft(ones) (1 = still in the list), ft.lower_bound(p) (p-th alive), ft.add.
// Verified: PENDING cses 1749
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Fenwick_Tree.cpp"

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
    vector<int> x(n + 1);
    for (int i = 1; i <= n; i++) cin >> x[i];
    FenwickTree<> ft(vector<int>(n, 1)); // 1-based, every position alive
    for (int i = 0; i < n; i++) {
        int p;
        cin >> p;
        int idx = ft.lower_bound(p); // first index whose prefix count reaches p
        cout << x[idx] << " \n"[i == n - 1];
        ft.add(idx, -1);
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
