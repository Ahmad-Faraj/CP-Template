// Example: Coordinate_Compression - Codeforces 1000C "Covered Points Count" (https://codeforces.com/problemset/problem/1000/C)
// Task: for every k in 1..n, how many integer points are covered by exactly k of the n segments?
// Uses: add(x), build(), size(), rank(x), value_at(r) on the endpoints l and r + 1.
// Verified: Codeforces AC https://codeforces.com/problemset/submission/1000/399156710
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../10_Misc/Coordinate_Compression.cpp"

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
    vector<int> l(n), r(n);
    Coordinate_Compression<int> cc;
    for (int i = 0; i < n; i++) {
        cin >> l[i] >> r[i];
        cc.add(l[i]), cc.add(r[i] + 1); // segment covers [l, r + 1)
    }
    cc.build();
    int m = cc.size();
    vector<int> diff(m + 1);
    for (int i = 0; i < n; i++) diff[cc.rank(l[i])]++, diff[cc.rank(r[i] + 1)]--;
    vector<int> cnt(n + 1);
    int cur = 0;
    for (int i = 0; i + 1 < m; i++) {
        cur += diff[i]; // coverage is constant on [value_at(i), value_at(i + 1))
        cnt[cur] += cc.value_at(i + 1) - cc.value_at(i);
    }
    for (int k = 1; k <= n; k++) cout << cnt[k] << " \n"[k == n];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
