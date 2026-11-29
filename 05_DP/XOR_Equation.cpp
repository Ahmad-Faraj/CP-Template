// XOR Equation: bitwise counting with XOR constraints.
//   (1) all x with lo <= (x xor a) <= hi as O(log) disjoint x-intervals, and their count in [L, R];
//   (2) number of tuples 0 <= x_i <= A_i with x_0 xor x_1 xor ... xor x_{n-1} = X (mod m).
// Use when: "count x in [L, R] with (x ^ a) <= b", "x ^ a lies in [l, r]", "how many arrays with
//           0 <= x_i <= a_i have XOR equal to X", Nim positions bounded by piles with xor 0.
// Usage: auto iv = XOR_Equation::ranges(a, lo, hi);           // vector<pair<ll,ll>> [first, last]
//        ll c = XOR_Equation::count(L, R, a, lo, hi);         // x in [L, R], lo <= x^a <= hi
//        ll c = XOR_Equation::count(L, R, a, 0, b);           // (x ^ a) <= b
//        ll t = XOR_Equation::count_tuples(A, X, 1000000007); // tuples, mod m
// Handles: lo > hi / empty ranges (0), L > R, A_i = 0, all A zero (answer [X == 0]), n = 0.
// Time: ranges / count O(62); count_tuples O(62 * n)
// Indexing: values are non-negative, bit 0 = least significant
// Note: every value (a, lo, hi, L, R, A_i, X) must be in [0, 2^62).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct XOR_Equation {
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

    static ll count(ll L, ll R, ll a, ll lo, ll hi) {
        ll c = 0;
        for (auto [s, e] : ranges(a, lo, hi)) c += max(0LL, min(e, R) - max(s, L) + 1);
        return c;
    }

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
