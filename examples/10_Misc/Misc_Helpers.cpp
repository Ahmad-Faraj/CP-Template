// Example: Misc_Helpers - CSES 1083 "Missing Number" (https://cses.fi/problemset/task/1083)
// Task: all numbers 1..n except one are given; print the missing one.
// Uses: sumall(n) = 1 + 2 + ... + n, minus the sum of the given numbers.
// Verified: PENDING cses 1083
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../10_Misc/Misc_Helpers.cpp"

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
    int ans = sumall(n);
    for (int i = 0; i < n - 1; i++) {
        int x;
        cin >> x;
        ans -= x;
    }
    cout << ans << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
