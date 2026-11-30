// What: the min total cost to split positions 1..n into exactly k consecutive groups, given
//       cost(l, r) of one group [l, r].
// Use when:
//   - split an array into k segments, minimise the sum of segment costs (CF 321E)
//   - $dp_{i,j} = \min_{t<j} dp_{i-1,t} + cost(t+1, j)$ and n k is too big for O(n^2 k)
// Usage: dnc_dp(n, k, [&](int l, int r) -> ll {...})   // 1-based 1 <= l <= r <= n
// Note: cost must be O(1): O(k n log n) calls. k > n gives LLONG_MAX / 4. Max: use -cost.
//       Only works if the best split point t never moves left as j grows ((group sum)^2 is fine).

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
