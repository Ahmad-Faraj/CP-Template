// Use when: count numbers in [l, r] (up to 1e18) with a digit property; here digit sum % k == 0.
// Usage: digit_dp(l, r, k), 0 <= l <= r < 1e19, k <= 90. Other property: edit state + base case.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll dp[20][2][2][90], k;
string L, R;

ll rec(int idx = 0, bool not_smaller = true, bool not_greater = true, int sum = 0) {
    if (idx == (int)L.size()) return !sum;
    ll &ret = dp[idx][not_smaller][not_greater][sum];
    if (~ret) return ret;
    int low = (not_smaller ? L[idx] - '0' : 0), high = (not_greater ? R[idx] - '0' : 9);
    ret = 0;
    for (int d = low; d <= high; d++)
        ret += rec(idx + 1, not_smaller & (d == L[idx] - '0'),
                   not_greater & (d == R[idx] - '0'), (sum + d) % k);
    return ret;
}

ll digit_dp(ll l, ll r, ll K) {
    k = K;
    memset(dp, -1, sizeof(dp));
    L = to_string(l), R = to_string(r);
    if (L.size() < R.size()) L = string(R.size() - L.size(), '0') + L;
    return rec();
}
