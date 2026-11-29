// Example: Knuth_Optimization - CSES 2088 "Knuth Division" (https://cses.fi/problemset/task/2088)
// Task: split the array down to single elements; splitting a piece costs its sum; min total cost.
// Uses: knuth(n, cost) over points 0..n with cost(l, r) = x[l] + ... + x[r - 1].
// Verified: CSES AC https://cses.fi/problemset/result/19399497/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../05_DP/Knuth_Optimization.cpp"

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
    vector<int> p(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        p[i] = p[i - 1] + x;
    }
    cout << knuth(n, [&](int l, int r) -> ll { return p[r] - p[l]; }) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
