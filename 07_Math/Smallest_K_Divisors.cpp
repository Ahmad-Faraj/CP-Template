// Smallest K Divisors: smallest number with exactly k divisors, the same answer mod p when it is
// astronomically large, and the most divisors any number <= N has (highly composite search).
// Use when: "smallest n with exactly k divisors" (CF 27E), "answer modulo 1e9+7" for k up to
//           1e12, "max number of divisors of a number <= 1e18", "smallest number with the most
//           divisors up to N".
// Usage: using SK = Smallest_K_Divisors;
//        SK::smallest_exact(k);            // exact value, or -1 if it exceeds limit (default 1e18)
//        SK::smallest_exact_mod(k, mod);   // the same number mod `mod`, any k <= ~1e12
//        auto [cnt, x] = SK::max_divisors(N);  // max d(x) over x <= N, smallest such x
// Handles: k = 1 (answer 1), k prime (2^(k-1)), N < 2 ({1, 1}).
// Time: smallest_exact / max_divisors well under 1 ms for 1e18 | smallest_exact_mod O(d(k)^2)
//       memoised states
// Indexing: none
// Note: smallest_exact_mod compares candidates by log (double): ties within 1e-9 relative may
//       pick either. max d(x) for x <= 1e18 is 103680.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Smallest_K_Divisors {
    static const vector<ll> &small_primes() {
        static vector<ll> ps;
        if (ps.empty())
            for (ll x = 2; ps.size() < 64; x++) {
                bool ok = true;
                for (ll p : ps)
                    if (x % p == 0) { ok = false; break; }
                if (ok) ps.push_back(x);
            }
        return ps;
    }

    static ll smallest_exact(ll k, ll limit = (ll)1e18) {
        const auto &P = small_primes();
        ll best = limit + 1;
        // i = prime index, rem = divisors still needed, cur = value, mx = max exponent allowed
        function<void(int, ll, ll, ll)> dfs = [&](int i, ll rem, ll cur, ll mx) {
            if (rem == 1) { best = min(best, cur); return; }
            if (i >= (int)P.size()) return;
            ll v = cur;
            for (ll e = 1; e <= mx; e++) {
                if (v > best / P[i]) break;
                v *= P[i];
                if (rem % (e + 1) == 0) dfs(i + 1, rem / (e + 1), v, e);
            }
        };
        dfs(0, k, 1, 64);
        return best > limit ? -1 : best;
    }

    static ll smallest_exact_mod(ll k, ll mod) {
        if (k == 1) return 1 % mod;
        vector<ll> dv; // divisors > 1 of k
        for (ll i = 1; i * i <= k; i++)
            if (k % i == 0) {
                if (i > 1) dv.push_back(i);
                if (i != k / i) dv.push_back(k / i);
            }
        sort(dv.begin(), dv.end());
        const auto &P = small_primes();
        auto pw = [&](ll b, ll e) {
            ll r = 1 % mod;
            b %= mod;
            for (; e > 0; e >>= 1, b = (ll)((__int128)b * b % mod))
                if (e & 1) r = (ll)((__int128)r * b % mod);
            return r;
        };
        // go(i, n) = min log of a number using primes P[i..] with exactly n divisors
        vector<map<ll, pair<double, ll>>> memo(64);
        function<pair<double, ll>(int, ll)> go = [&](int i, ll n) -> pair<double, ll> {
            if (n == 1) return {0.0, 1 % mod};
            if (i >= 63) return {1e300, 0};
            auto it = memo[i].find(n);
            if (it != memo[i].end()) return it->second;
            pair<double, ll> best = {1e300, 0};
            double lp = log((double)P[i]);
            for (ll x : dv) {
                if (x > n) break;
                if (n % x) continue;
                double z = lp * (double)(x - 1);
                if (z > best.first) break;
                auto cur = go(i + 1, n / x);
                cur.first += z;
                cur.second = (ll)((__int128)cur.second * pw(P[i], x - 1) % mod);
                if (cur.first < best.first) best = cur;
            }
            return memo[i][n] = best;
        };
        return go(0, k).second;
    }

    static pair<ll, ll> max_divisors(ll N) { // {max d(x), smallest x} over 1 <= x <= N
        const auto &P = small_primes();
        pair<ll, ll> best = {1, 1};
        function<void(int, ll, ll, ll)> dfs = [&](int i, ll cur, ll cnt, ll mx) {
            if (cnt > best.first || (cnt == best.first && cur < best.second)) best = {cnt, cur};
            if (i >= (int)P.size()) return;
            ll v = cur;
            for (ll e = 1; e <= mx; e++) {
                if (v > N / P[i]) break;
                v *= P[i];
                dfs(i + 1, v, cnt * (e + 1), e);
            }
        };
        if (N >= 1) dfs(0, 1, 1, 64);
        return best;
    }
};
