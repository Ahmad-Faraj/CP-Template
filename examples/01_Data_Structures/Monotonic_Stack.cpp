// Example: Monotonic_Stack - CSES 1142 "Advertisement" (https://cses.fi/problemset/task/1142)
// Task: largest rectangle in a histogram of n boards with heights k_i.
// Uses: prev_smaller(a), next_smaller(a): board i spans (L[i], R[i]) at height a[i].
// Verified: CSES AC https://cses.fi/problemset/result/19526360/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../01_Data_Structures/Monotonic_Stack.cpp"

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
    vector<int> a(n);
    for (auto &it : a) cin >> it;
    vector<int> L = prev_smaller(a), R = next_smaller(a);
    int ans = 0;
    for (int i = 0; i < n; i++) ans = max(ans, a[i] * (R[i] - L[i] - 1));
    cout << ans << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
