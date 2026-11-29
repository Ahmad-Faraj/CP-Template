// Example: CHT - Codeforces 319C "Kalila and Dimna in the Logging Industry" (https://codeforces.com/problemset/problem/319/C)
// Task: cut n trees (a increasing, b decreasing, b[n-1] = 0); min total cost of charging the saw.
// Uses: CHT add(m, b) with decreasing slopes b[j], query(x) with increasing x = a[i].
// Verified: Codeforces AC https://codeforces.com/problemset/submission/319/399160876
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../05_DP/CHT.cpp"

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
    vector<int> a(n), b(n);
    for (auto &it : a) cin >> it;
    for (auto &it : b) cin >> it;
    // dp[i] = min over j < i of dp[j] + b[j] * a[i], answer dp[n - 1]
    CHT c;
    int dp = 0;
    c.add(b[0], 0);
    for (int i = 1; i < n; i++) {
        dp = c.query(a[i]);
        c.add(b[i], dp);
    }
    cout << dp << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
