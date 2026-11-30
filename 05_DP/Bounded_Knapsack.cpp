// Use when: knapsack where item i has at most c[i] copies (CSES 1159 Book Shop II), n W <= ~1e8.
// Usage: bounded_knapsack(v, w, c, W) O(n W) (bounded_knapsack_split: simpler, slower)
//        dp[j] = best value with weight <= j; exact = true: weight == j, BK_NEG if impossible
// Note: needs w[i] >= 1, v[i] >= 0. Counts c[i] up to 1e9 are fine.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll BK_NEG = LLONG_MIN / 4;

vector<ll> bounded_knapsack(const vector<ll>& v, const vector<ll>& w, const vector<ll>& c,
                            ll W, bool exact = false) {
    vector<ll> dp(W + 1, exact ? BK_NEG : 0);
    dp[0] = 0;
    for (size_t i = 0; i < v.size(); i++) {
        if (w[i] > W || c[i] == 0) continue;
        for (ll r = 0; r < w[i]; r++) {
            deque<pair<ll, ll>> dq;   // (t, dp[r + t w] - t v), values decreasing
            for (ll t = 0, j = r; j <= W; t++, j += w[i]) {
                if (dp[j] != BK_NEG) {
                    ll val = dp[j] - t * v[i];
                    while (!dq.empty() && dq.back().second <= val) dq.pop_back();
                    dq.push_back({t, val});
                }
                while (!dq.empty() && dq.front().first < t - c[i]) dq.pop_front();
                if (!dq.empty()) dp[j] = max(dp[j], dq.front().second + t * v[i]);
            }
        }
    }
    return dp;
}

vector<ll> bounded_knapsack_split(const vector<ll>& v, const vector<ll>& w, const vector<ll>& c,
                                  ll W, bool exact = false) {
    vector<ll> dp(W + 1, exact ? BK_NEG : 0);
    dp[0] = 0;
    for (size_t i = 0; i < v.size(); i++) {
        ll left = c[i];
        for (ll k = 1; left > 0; k <<= 1) {
            ll take = min(k, left);
            left -= take;
            ll ww = take * w[i], vv = take * v[i];
            if (ww > W) break;
            for (ll j = W; j >= ww; j--)
                if (dp[j - ww] != BK_NEG) dp[j] = max(dp[j], dp[j - ww] + vv);
        }
    }
    return dp;
}
