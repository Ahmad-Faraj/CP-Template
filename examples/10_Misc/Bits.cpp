// Example: Bits - Codeforces 550B "Preparing Olympiad" (https://codeforces.com/problemset/problem/550/B)
// Task: count subsets of >= 2 problems with total difficulty in [l, r] and max - min >= x.
// Uses: check_bit(mask, i) to read the subset, count_bits(mask) for its size.
// Verified: PENDING cf 550B
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../10_Misc/Bits.cpp"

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
    int n, l, r, x;
    cin >> n >> l >> r >> x;
    vector<int> c(n);
    for (auto &it : c) cin >> it;
    int ans = 0;
    for (int mask = 0; mask < (1LL << n); mask++) {
        if (count_bits(mask) < 2) continue;
        int sum = 0, mn = LLONG_MAX, mx = LLONG_MIN;
        for (int i = 0; i < n; i++)
            if (check_bit(mask, i)) sum += c[i], mn = min(mn, c[i]), mx = max(mx, c[i]);
        if (l <= sum && sum <= r && mx - mn >= x) ans++;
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
