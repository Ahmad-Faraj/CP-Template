// What: the min total cost to cut 0..n into unit pieces, one cut at a time, when cutting a
//       piece [l, r] costs C(l, r).
// Use when:
//   - cut a stick at given points, each cut costs the current piece length (UVA 10003)
//   - merge adjacent piles into one, each merge costs the merged size
//   - $dp_{l,r} = \min_{l<m<r} dp_{l,m} + dp_{m,r} + C(l, r)$ with n up to ~4000
// Usage: ll best = knuth(n, C);   // C(l, r) for 0 <= l < r <= n; pieces [l, l+1] cost 0
// Example: stick 10 cut at 2, 4, 7: p = {0, 2, 4, 7, 10}, C = p[r] - p[l] -> knuth(4, C) = 20
// Note: memory (n+1)^2 ll + int: n = 4000 ~190 MB.
// Note: only works if C is "sum-like": the sum or length of the piece [l, r] is fine. Check:
//       for a <= b <= c <= d, C(a,c) + C(b,d) <= C(a,d) + C(b,c) and C(b,c) <= C(a,d).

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
