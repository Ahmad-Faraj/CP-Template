// Example: Extended_GCD - Codeforces 7C "Line" (https://codeforces.com/problemset/problem/7/C)
// Task: any integer point (x, y) on the line A*x + B*y + C = 0, or -1.
// Uses: find_any_solution(A, B, -C, x, y, g).
// Verified: Codeforces AC https://codeforces.com/problemset/submission/7/399193367
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Extended_GCD.cpp"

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
    int A, B, C, x, y, g;
    cin >> A >> B >> C;
    if (!find_any_solution(A, B, -C, x, y, g)) cout << -1 << endl;
    else cout << x << ' ' << y << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
