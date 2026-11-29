// Connected Component DP: count arrangements (permutations) by inserting values in sorted order
// while tracking how many separate blocks ("components") the partial arrangement has.
// Use when: "count permutations where each element is bigger/smaller than both neighbours",
// zigzag with fixed first and last, "sum of |p[i] - p[i+1]| <= L" (skyscrapers), n <= ~2000.
// Usage: Connected_Component_DP cc(n, X, mod);   // j = 0..n components, extra state x in [0, X)
//        cc.step([&](ll j, ll x, auto go) {     // called for every reachable (j, x)
//            go(j + 1, x, j + 1);   // new block, any of the j + 1 gaps
//            go(j, x, 2 * j);       // glue to the left or right end of a block
//            go(j - 1, x, j - 1);   // merge two neighbouring blocks
//        });                        // go(new_j, new_x, ways) adds dp[j][x] * ways
//        cc.get(1, x);              // one block = a full arrangement
//        Connected_Component_DP::kangaroo(n, s, t, mod); // CEOI 2016 Kangaroo, worked example
// Handles: go with new_j or new_x out of range is ignored, ways may be 0 or negative.
// Time: O(n * (n + 1) * X * transitions) for n steps
// Indexing: dp starts as dp[0][0] = 1; j = number of blocks, 0..n
// Note: when the first / last position is fixed by an element already placed, blocks cannot go
//       left of it / right of it: subtract those gaps from the counts (see kangaroo).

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
