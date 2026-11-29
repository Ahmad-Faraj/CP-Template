// Bounded Knapsack: items with value v[i], weight w[i] and at most c[i] copies; best total value
// for every capacity 0..W.
// Use when: "each item type has a limited count / stock", "at most c_i coins of type i",
// count-limited knapsack with n * W around 1e7..1e8 (CSES 1159 Book Shop II).
// Usage: vector<ll> dp = bounded_knapsack(v, w, c, W);          // monotone queue, O(n W)
//        vector<ll> dp = bounded_knapsack_split(v, w, c, W);    // binary splitting, simpler
//        exact = false (default): dp[j] = best value with total weight <= j
//        exact = true: dp[j] = best value with weight exactly j, or BK_NEG if impossible
// Handles: huge counts c[i] (1e9), c[i] = 0, items heavier than W.
// Time: bounded_knapsack O(n W) | bounded_knapsack_split O(W * sum log c[i])
// Indexing: 0-based items
// Note: needs w[i] >= 1 and v[i] >= 0. Feasibility only (can weight j be made?): exact = true and
//       v = 0, then dp[j] != BK_NEG. For a bounded total sum see Subset_Sum_Bitset.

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
