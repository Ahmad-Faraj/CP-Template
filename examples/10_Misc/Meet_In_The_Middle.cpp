// Example: Meet_In_The_Middle - Codeforces 888E "Maximum Subsequence" (https://codeforces.com/problemset/problem/888/E)
// Task: n <= 35 numbers; pick a subset maximizing (sum of the subset) mod m.
// Uses: subset_sums(a, l, r) on each half, then sort + binary search to pair the halves.
// Verified: Codeforces AC https://codeforces.com/problemset/submission/888/399163476
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../10_Misc/Meet_In_The_Middle.cpp"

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
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (auto &it : a) cin >> it;
    vector<int> L = subset_sums(a, 0, n / 2 - 1), R = subset_sums(a, n / 2, n - 1);
    for (auto &it : L) it %= m;
    for (auto &it : R) it %= m;
    sort(all(R));
    int best = 0;
    for (auto x : L) {
        best = max(best, (x + R.back()) % m); // wraps around: take the largest
        auto it = lower_bound(all(R), m - x); // largest y with x + y < m
        if (it != R.begin()) best = max(best, x + *prev(it));
    }
    cout << best << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
