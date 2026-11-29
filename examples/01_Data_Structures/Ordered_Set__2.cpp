// Example: Ordered_Set - CSES 1076 "Sliding Window Median" (https://cses.fi/problemset/task/1076)
// Task: the median (the lower one when k is even) of every window of k consecutive values.
// Uses: ordered_multiset<int> m; m.insert(x); *m.find_by_order((k - 1) / 2); multiset_erase(m, x).
// Verified: PENDING cses 1076
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../01_Data_Structures/Ordered_Set.cpp"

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
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (auto &it : a) cin >> it;
    ordered_multiset<int> m; // values repeat, so the multiset version
    for (int i = 0; i < n; i++) {
        m.insert(a[i]);
        if (i >= k) multiset_erase(m, a[i - k]); // never m.erase(value) on a multiset
        if (i >= k - 1) cout << *m.find_by_order((k - 1) / 2) << " \n"[i == n - 1];
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
