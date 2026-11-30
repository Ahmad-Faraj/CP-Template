// What: counts permutations with a rule about neighbours (zigzag, sum of |p_i - p_{i+1}|).
// Use when:
//   - count permutations where each p[i] is bigger / smaller than both neighbours, fixed ends
//     (CEOI 2016 Kangaroo: kangaroo(n, s, t, mod))
//   - count permutations with sum |p[i] - p[i+1]| <= L, n <= ~2000
// Usage: Connected_Component_DP cc(n, X, mod); cc.step(F) once per value; answer cc.get(1, x)
//        dp[j][x] = ways with j blocks so far and extra state x in [0, X) (e.g. a running sum)
// Note: F(j, x, go) is called per state; go(j2, x2, w) adds dp[j][x] * w to dp[j2][x2].
//       Value as a new block: go(j+1, x, j+1); stuck to a block end: go(j, x, 2j);
//       joining two blocks: go(j-1, x, j-1).
//       Fixed first / last element: fewer free ends, see kangaroo.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Connected_Component_DP {
    ll n, X, mod;
    vector<vector<ll>> dp; // dp[j][x]

    Connected_Component_DP(ll n_, ll X_ = 1, ll mod_ = 1000000007)
        : n(n_), X(X_), mod(mod_), dp(n_ + 2, vector<ll>(X_, 0)) {
        dp[0][0] = 1 % mod;
    }

    // moves to the next value: trans(j, x, go) is called for every non-zero dp[j][x]
    template <class F> void step(F trans) {
        vector<vector<ll>> nd(n + 2, vector<ll>(X, 0));
        for (ll j = 0; j <= n; j++)
            for (ll x = 0; x < X; x++) {
                ll cur = dp[j][x];
                if (!cur) continue;
                auto go = [&](ll nj, ll nx, ll ways) {
                    if (nj < 0 || nj > n || nx < 0 || nx >= X) return;
                    ways %= mod;
                    if (ways < 0) ways += mod;
                    if (!ways) return;
                    nd[nj][nx] = (nd[nj][nx] + cur * ways) % mod;
                };
                trans(j, x, go);
            }
        dp.swap(nd);
    }

    // returns dp[j][x] (0 if out of range)
    ll get(ll j, ll x = 0) const { return (j < 0 || j > n || x < 0 || x >= X) ? 0 : dp[j][x]; }

    // permutations of 1..n with p[1] = s, p[n] = t, every inner p[i] a local max or local min
    static ll kangaroo(ll n, ll s, ll t, ll mod = 1000000007) {
        Connected_Component_DP cc(n, 1, mod);
        for (ll i = 1; i <= n; i++) {
            ll fixed = (i > s) + (i > t); // ends already taken by s or t
            cc.step([&](ll j, ll x, auto go) {
                if (i == s || i == t) {
                    go(j + 1, x, 1); // own block at the fixed end
                    go(j, x, j > 0); // glue onto the block at that end
                } else {
                    go(j + 1, x, j + 1 - fixed); // new block (smaller than both future neighbours)
                    go(j - 1, x, j - 1);         // join two blocks (bigger than both neighbours)
                }
            });
        }
        return cc.get(1);
    }
};
