// Example: DnC_Optimization - CSES 2086 "Subarray Squares" (https://cses.fi/problemset/task/2086)
// Task: split the array into k subarrays minimising the sum of the squares of their sums.
// Uses: dnc_dp(n, k, cost) with cost(l, r) = (sum of x[l..r])^2 from prefix sums, 1-based.
// Verified: CSES AC https://cses.fi/problemset/result/19399463/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../05_DP/DnC_Optimization.cpp"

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
    vector<int> p(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        p[i] = p[i - 1] + x;
    }
    cout << dnc_dp(n, k, [&](int l, int r) -> ll {
        ll s = p[r] - p[l - 1];
        return s * s;
    }) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
