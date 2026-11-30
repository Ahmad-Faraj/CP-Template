// Use when: dp[l][r] = min_{l<m<r} dp[l][m] + dp[m][r] + C(l, r), C(a,c) + C(b,d) <= C(a,d) +
// C(b,c) and C(b,c) <= C(a,d) for a <= b <= c <= d (stick cutting UVA 10003, merging piles).
// Usage: ll best = knuth(n, C);   // dp[0][n] over points 0..n, dp[l][l+1] = 0
// Time: O(n^2), memory O(n^2)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class F> ll knuth(int n, F cost) {
    vector<vector<ll>> dp(n + 1, vector<ll>(n + 1, 0));
    vector<vector<int>> opt(n + 1, vector<int>(n + 1));
    for (int l = 0; l < n; l++) opt[l][l + 1] = l + 1;
    for (int s = 2; s <= n; s++)
        for (int l = 0; l + s <= n; l++) {
            int r = l + s;
            dp[l][r] = LLONG_MAX;
            for (int m = max(l + 1, opt[l][r - 1]); m <= min(r - 1, opt[l + 1][r]); m++) {
                ll cur = dp[l][m] + dp[m][r] + cost(l, r);
                if (cur < dp[l][r]) dp[l][r] = cur, opt[l][r] = m;
            }
        }
    return dp[0][n];
}
