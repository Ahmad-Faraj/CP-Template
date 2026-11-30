// Use when:
//   - count x in [L, R] with (x xor a) in [lo, hi], or list them as intervals
//   - count arrays with 0 <= x_i <= A_i and xor of all x_i equal to X, mod p
// Note: every value in [0, 2^62).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct XOR_Equation {
    // returns sorted x-intervals [first, last] with lo <= (x ^ a) <= hi
    static vector<pair<ll, ll>> ranges(ll a, ll lo, ll hi) {
        vector<pair<ll, ll>> res;
        lo = max(lo, 0LL);
        while (lo <= hi) { // aligned block [lo, lo + 2^k) of y maps to an aligned block of x
            int k = 0;
            while (k < 62 && lo % (1LL << (k + 1)) == 0 && lo + (1LL << (k + 1)) - 1 <= hi) k++;
            ll len = 1LL << k, start = (lo ^ a) & ~(len - 1);
            res.push_back({start, start + len - 1});
            lo += len;
        }
        sort(res.begin(), res.end());
        return res;
    }

    // returns #x in [L, R] with lo <= (x ^ a) <= hi
    static ll count(ll L, ll R, ll a, ll lo, ll hi) {
        ll c = 0;
        for (auto [s, e] : ranges(a, lo, hi)) c += max(0LL, min(e, R) - max(s, L) + 1);
        return c;
    }

    // returns #tuples 0 <= x_i <= A_i with xor X, mod mod
    static ll count_tuples(vector<ll> A, ll X, ll mod) {
        ll ans = 0;
        int n = A.size();
        for (int k = 61; k >= 0; k--) {
            bool allzero = true;
            for (ll v : A) allzero &= v == 0;
            if (allzero) return (ans + (X == 0)) % mod;
            int Z = X >> k & 1, cnt = 0;
            // dp[par][f]: par = parity of k-bits kept on, f = some x_i already dropped bit k
            ll dp[2][2] = {{1 % mod, 0}, {0, 0}};
            ll pw = (1LL << k) % mod;
            for (int i = 0; i < n; i++) {
                ll nd[2][2] = {{0, 0}, {0, 0}};
                bool on = A[i] >> k & 1;
                cnt += on;
                for (int p = 0; p < 2; p++)
                    for (int f = 0; f < 2; f++) {
                        ll cur = dp[p][f];
                        if (!cur) continue;
                        if (on) {
                            ll keep = (A[i] - (1LL << k) + 1) % mod;
                            nd[p ^ 1][f] = (nd[p ^ 1][f] + cur * keep) % mod;
                            nd[p][1] = (nd[p][1] + cur * (f ? pw : 1)) % mod; // lower bits free
                        } else {
                            nd[p][f] = (nd[p][f] + cur * ((A[i] + 1) % mod)) % mod;
                        }
                    }
                memcpy(dp, nd, sizeof dp);
            }
            ans = (ans + dp[Z][1]) % mod;
            if (cnt % 2 != Z) return ans;
            for (ll &v : A) v &= ~(1LL << k);
            X &= ~(1LL << k);
        }
        return (ans + (X == 0)) % mod;
    }
};
