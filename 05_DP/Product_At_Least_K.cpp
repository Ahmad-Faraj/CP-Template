// Use when:
//   - count subsets with product at most M / at least K (M, K up to ~1e13), every a_i >= 1
//   - "ways to pick items so the product stays under a limit"
// Note: the empty subset counts (product 1). Needs every a_i >= 1.
// Time: O(n sqrt M)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Product_At_Least_K {
    // returns #subsets with product <= M, mod mod
    static ll at_most(const vector<ll> &a, ll M, ll mod) {
        if (M < 1) return 0;
        ll sq = sqrtl((long double)M);
        while (sq * sq > M) sq--;
        while ((sq + 1) * (sq + 1) <= M) sq++;
        // states v = floor(M / product): small v <= sq indexed by v, big v by M / v
        vector<ll> vals;
        for (ll v = 1; v <= sq; v++) vals.push_back(v);
        for (ll d = M / (sq + 1); d >= 1; d--) vals.push_back(M / d);
        vals.erase(unique(vals.begin(), vals.end()), vals.end()); // ascending
        int S = vals.size();
        vector<int> small_id(sq + 2, -1), big_id(sq + 2, -1);
        for (int i = 0; i < S; i++) {
            if (vals[i] <= sq) small_id[vals[i]] = i;
            else big_id[M / vals[i]] = i;
        }
        auto id = [&](ll v) { return v <= sq ? small_id[v] : big_id[M / v]; };
        vector<ll> dp(S, 0);
        dp[id(M)] = 1 % mod;
        ll ones = 1 % mod;
        for (ll x : a) {
            if (x == 1) {
                ones = ones * 2 % mod;
                continue;
            }
            for (int i = 0; i < S; i++) { // ascending: targets v / x are below i, already done
                if (!dp[i] || vals[i] / x == 0) continue;
                int j = id(vals[i] / x);
                dp[j] = (dp[j] + dp[i]) % mod;
            }
        }
        ll r = 0;
        for (ll v : dp) r = (r + v) % mod;
        return r * ones % mod;
    }

    // returns #subsets with product >= K, mod mod
    static ll at_least(const vector<ll> &a, ll K, ll mod) {
        ll total = 1 % mod;
        for (size_t i = 0; i < a.size(); i++) total = total * 2 % mod;
        return ((total - at_most(a, K - 1, mod)) % mod + mod) % mod;
    }
};
