// Use when: choose non-overlapping jobs {start, end, profit} with max total profit.
// Usage: ll best = max_profit(jobs);
// Note: CLOSED intervals: ending at t and starting at t overlap. Half-open: `j[1] < s` -> `<=`.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll max_profit(vector<array<ll, 3>> jobs) {
    sort(jobs.begin(), jobs.end(), [](auto &a, auto &b) { return a[1] < b[1]; });
    int n = jobs.size();
    vector<ll> dp(n + 1, 0);
    for (int i = 0; i < n; i++) {
        ll s = jobs[i][0];
        auto before = [&](auto &j) { return j[1] < s; };
        int k = partition_point(jobs.begin(), jobs.begin() + i, before) - jobs.begin();
        dp[i + 1] = max(dp[i], dp[k] + jobs[i][2]);
    }
    return dp[n];
}
