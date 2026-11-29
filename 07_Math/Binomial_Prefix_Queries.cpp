// Binomial Prefix Queries: answers many offline queries S(n, k) = sum_{i=0..k} C(n, i) mod p
// with Mo's algorithm on the point (n, k).
// Use when: "q queries: sum of C(n, i) for i <= k", "number of subsets of size at most k" for
//           many (n, k), n, k, q up to ~1e5..2e5 (HDU 6333).
// Usage: Binomial_Prefix_Queries bq(N, mod);   // N >= every n in the queries
//        bq.add_query(n, k);  ...              // in input order
//        vector<ll> ans = bq.solve();          // ans[j] for the j-th added query
//        bq.ncr(n, r);                         // plain C(n, r) from the same tables
// Handles: k >= n (2^n), k < 0 (0), n = 0, duplicate queries.
// Time: O(N + q log q + (N + q) sqrt q)
// Indexing: queries 0-based in insertion order
// Note: mod must be PRIME and > N. Moving n uses S(n+1, k) = 2 S(n, k) - C(n, k).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Binomial_Prefix_Queries {
    int N;
    ll mod;
    vector<ll> fact, ifact;
    vector<array<ll, 3>> qs; // n, k, id

    ll power(ll b, ll e) const {
        ll r = 1 % mod;
        for (b %= mod; e > 0; e >>= 1, b = b * b % mod)
            if (e & 1) r = r * b % mod;
        return r;
    }
    Binomial_Prefix_Queries(int N, ll mod = 1000000007) : N(N), mod(mod) {
        fact.assign(N + 2, 1), ifact.assign(N + 2, 1);
        for (int i = 1; i <= N + 1; i++) fact[i] = fact[i - 1] * i % mod;
        ifact[N + 1] = power(fact[N + 1], mod - 2);
        for (int i = N + 1; i > 0; i--) ifact[i - 1] = ifact[i] * i % mod;
    }
    ll ncr(ll n, ll r) const {
        if (r < 0 || r > n || n < 0) return 0;
        return fact[n] * ifact[r] % mod * ifact[n - r] % mod;
    }
    void add_query(ll n, ll k) { qs.push_back({n, k, (ll)qs.size()}); }

    vector<ll> solve() {
        int q = (int)qs.size();
        vector<ll> ans(q, 0);
        if (q == 0) return ans;
        ll B = max(1LL, (ll)(N / max(1.0, sqrt((double)q))));
        vector<array<ll, 3>> v;
        for (auto &x : qs) {
            if (x[1] < 0) continue; // answer 0
            v.push_back({x[0], min(x[1], x[0]), x[2]});
        }
        sort(v.begin(), v.end(), [&](const array<ll, 3> &a, const array<ll, 3> &b) {
            ll ba = a[0] / B, bb = b[0] / B;
            if (ba != bb) return ba < bb;
            return (ba & 1) ? a[1] > b[1] : a[1] < b[1];
        });
        ll n = 0, k = 0, s = 1 % mod, inv2 = (mod + 1) / 2;
        for (auto &x : v) {
            while (n < x[0]) s = (2 * s - ncr(n, k) + mod) % mod, n++;
            while (k < x[1]) k++, s = (s + ncr(n, k)) % mod;
            while (n > x[0]) n--, s = (s + ncr(n, k)) % mod * inv2 % mod;
            while (k > x[1]) s = (s - ncr(n, k) + mod) % mod, k--;
            ans[x[2]] = s;
        }
        return ans;
    }
};
