// Example: Knuth_Optimization_Stick_Cutting - CSES 2088 "Knuth Division" (https://cses.fi/problemset/task/2088)
// Task: split the array down to single elements; splitting a piece costs its sum; min total cost.
// Uses: stick_cutting(len, cuts): a stick of length sum(x) cut at every inner prefix sum.
// Verified: CSES AC https://cses.fi/problemset/result/19400266/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../05_DP/Knuth_Optimization_Stick_Cutting.cpp"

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
    vector<ll> cuts(p.begin() + 1, p.begin() + n); // x_i >= 1, so the cuts are distinct
    cout << stick_cutting(p[n], cuts) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
