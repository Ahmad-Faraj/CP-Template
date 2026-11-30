// Use when: dp[i][j] = a[i] + max(dp[i-k..i-1][j-1]), every k in a row has a pick (CF 1077F2).
// Usage: max_pick_every_k(a, k, x) = best sum with exactly x picks, -1 if impossible (a[i] >= 0)
// Time: O(n x)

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
