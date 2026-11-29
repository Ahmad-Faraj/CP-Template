// Example: Weighted_Job_Scheduling - CSES 1140 "Projects" (https://cses.fi/problemset/task/1140)
// Task: n projects [a, b] with reward p; max total reward of pairwise non-overlapping projects.
// Uses: max_profit(jobs) with jobs[i] = {start, end, reward} (closed intervals).
// Verified: CSES AC https://cses.fi/problemset/result/19399166/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../05_DP/Weighted_Job_Scheduling.cpp"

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
    vector<array<ll, 3>> jobs(n);
    for (auto &it : jobs) cin >> it[0] >> it[1] >> it[2];
    cout << max_profit(jobs) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
