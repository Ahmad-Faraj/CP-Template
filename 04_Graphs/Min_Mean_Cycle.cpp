// Use when: min over directed cycles of (sum of w) / (length), "least average cost per step"
// Usage: auto [num, den] = g.solve(); g.has_cycle; g.cycle = c0 -> c1 -> ... (c0 not repeated)
//        1-based; max mean: negate weights, then negate num
// Time: O(n m), memory O(n^2) (n <= ~2000)
// Note: |w| * n must fit in long long.

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Min_Mean_Cycle {
    static constexpr ll INF = numeric_limits<ll>::max() / 4;

    int n;
    vector<array<ll, 3>> edges; // {u, v, w}
    bool has_cycle = false;
    vector<int> cycle;

    Min_Mean_Cycle(int n) : n(n) {}

    void add_edge(int u, int v, ll w) { edges.push_back({u, v, w}); }

    pair<ll, ll> solve() {
        // dp[k][v] = min weight of a walk with exactly k edges ending at v (starting anywhere)
        vector<vector<ll>> dp(n + 1, vector<ll>(n + 1, INF));
        vector<vector<int>> pre(n + 1, vector<int>(n + 1, 0));
        for (int v = 1; v <= n; v++) dp[0][v] = 0;
        for (int k = 1; k <= n; k++)
            for (auto &e : edges) {
                int u = (int)e[0], v = (int)e[1];
                if (dp[k - 1][u] != INF && dp[k - 1][u] + e[2] < dp[k][v])
                    dp[k][v] = dp[k - 1][u] + e[2], pre[k][v] = u;
            }
        has_cycle = false;
        cycle.clear();
        ll bn = 0, bd = 1;
        int bv = -1;
        for (int v = 1; v <= n; v++) {
            if (dp[n][v] == INF) continue;
            ll wn = 0, wd = 0; // max over k of (dp[n][v] - dp[k][v]) / (n - k)
            for (int k = 0; k < n; k++) {
                if (dp[k][v] == INF) continue;
                ll a = dp[n][v] - dp[k][v], b = n - k;
                if (wd == 0 || (__int128)a * wd > (__int128)wn * b) wn = a, wd = b;
            }
            if (bv == -1 || (__int128)wn * bd < (__int128)bn * wd) bn = wn, bd = wd, bv = v;
        }
        if (bv == -1) return {0, 1};
        has_cycle = true;
        ll g = __gcd(llabs(bn), bd);
        bn /= g, bd /= g;
        // every cycle of the n-edge walk ending at bv has the minimum mean: take the first one
        vector<int> walk(n + 1);
        walk[n] = bv;
        for (int k = n; k >= 1; k--) walk[k - 1] = pre[k][walk[k]];
        vector<int> seen(n + 1, -1);
        for (int k = 0; k <= n; k++) {
            int v = walk[k];
            if (seen[v] != -1) {
                cycle.assign(walk.begin() + seen[v], walk.begin() + k);
                break;
            }
            seen[v] = k;
        }
        return {bn, bd};
    }
};
