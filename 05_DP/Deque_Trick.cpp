// What: the max sum of exactly x picked elements such that every k consecutive elements contain
//       at least one pick (-1 if impossible).
// Use when:
//   - "repost x pictures, every k in a row has a repost, max beauty" (CF 1077F2)
//   - $dp_{i,j} = a_i + \max(dp_{i-k..i-1, j-1})$
// Note: needs a[i] >= 0.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll max_pick_every_k(const vector<ll> &a, int k, int x) {
    int n = a.size();
    if (x > n) return -1;
    const ll NEG = LLONG_MIN / 4;
    vector<ll> prv(n + 1, NEG), cur(n + 1);
    prv[0] = 0;
    for (int j = 1; j <= x; j++) {
        fill(cur.begin(), cur.end(), NEG);
        deque<array<ll, 2>> dq;
        dq.push_back({j - 1, prv[j - 1]});
        for (int i = j; i <= n; i++) {
            while (dq.size() && dq.front()[0] < i - k) dq.pop_front();
            if (dq.size() && dq.front()[1] > NEG) cur[i] = dq.front()[1] + a[i - 1];
            while (dq.size() && prv[i] >= dq.back()[1]) dq.pop_back();
            dq.push_back({i, prv[i]});
        }
        swap(prv, cur);
    }
    ll ans = -1;
    for (int i = n; i >= 0 && i > n - k; i--) ans = max(ans, prv[i]);
    return ans;
}
