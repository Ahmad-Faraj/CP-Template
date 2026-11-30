// Use when: dp[i][j] = min_{t<j} dp[i-1][t] + cost(t+1, j) and the best t never moves left as j
// grows, e.g. split 1..n into k groups, cost = (group sum)^2 (CF 321E).
// Usage: dnc_dp(n, k, [&](int l, int r) -> ll {...}) · 1-based 1 <= l <= r <= n · max: -cost
// Time: O(k n log n) calls of cost, so cost must be O(1). k > n gives LLONG_MAX / 4.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class F> ll dnc_dp(int n, int k, F cost) {
    const ll INF = LLONG_MAX / 4;
    vector<ll> prv(n + 1, INF), cur(n + 1);
    for (int j = 1; j <= n; j++) prv[j] = cost(1, j);
    auto rec = [&](auto &&self, int l, int r, int optl, int optr) -> void {
        if (l > r) return;
        int mid = (l + r) / 2, opt = -1;
        cur[mid] = INF;
        for (int t = optl; t <= min(mid - 1, optr); t++) {
            if (prv[t] >= INF) continue;
            ll c = prv[t] + cost(t + 1, mid);
            if (c < cur[mid]) cur[mid] = c, opt = t;
        }
        if (opt == -1) {
            for (int j = l; j < mid; j++) cur[j] = INF;
            self(self, mid + 1, r, optl, optr);
            return;
        }
        self(self, l, mid - 1, optl, opt);
        self(self, mid + 1, r, opt, optr);
    };
    for (int i = 2; i <= k; i++) {
        rec(rec, 1, n, 1, n);
        swap(prv, cur);
    }
    return k >= 1 && k <= n ? prv[n] : INF;
}
