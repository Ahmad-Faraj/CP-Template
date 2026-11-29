// Example: Li_Chao_Persistent - CSES 2085 "Monster Game II" (https://cses.fi/problemset/task/2085)
// Task: kill monsters in order; monster i costs s[i] * (skill), skill becomes f[i]; start skill x.
// Uses: Li_Chao_Persistent(L, R), t.t.reserve, latest(), add_line(ver, {m, c}), query(ver, x).
// Verified: CSES AC https://cses.fi/problemset/result/19399439/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../05_DP/Li_Chao_Persistent.cpp"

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
    int n, x;
    cin >> n >> x;
    vector<int> s(n), f(n);
    for (auto &it : s) cin >> it;
    for (auto &it : f) cin >> it;
    Li_Chao_Persistent t(1, 1000000);
    t.t.reserve(25 * (n + 1));
    // dp[i] = min over j < i of dp[j] + f[j] * s[i]: line {f[j], dp[j]} asked at x = s[i]
    int v = t.add_line(t.latest(), {x, 0});
    int dp = 0;
    for (int i = 0; i < n; i++) {
        dp = t.query(v, s[i]);
        v = t.add_line(v, {f[i], dp});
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
