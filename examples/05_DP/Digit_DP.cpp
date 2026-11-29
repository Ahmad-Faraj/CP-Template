// Example: Digit_DP - local task "Digit Sum Divisible" (no CSES/CF/AtCoder task has this state)
// Task: t queries l r k (0 <= l <= r <= 1e18, k <= 90): count x in [l, r] whose digit sum % k == 0.
// Uses: digit_dp(l, r, k) (one call per query, it resets its own memo).
// Verified: local only: 600 random queries (r <= 3000) vs brute, 500 k = 1/3/9 to 1e18 vs formula
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../05_DP/Digit_DP.cpp"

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
    int l, r, K;
    cin >> l >> r >> K;
    cout << digit_dp(l, r, K) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
