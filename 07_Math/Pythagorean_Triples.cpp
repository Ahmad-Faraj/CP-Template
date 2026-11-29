// Pythagorean Triples: generate primitive / all triples a^2 + b^2 = c^2 with c <= N, and count
// them for large N without listing.
// Use when: "right triangles with integer sides", "a^2 + b^2 = c^2 with c <= N", "how many
//           primitive Pythagorean triples with hypotenuse <= 1e12", list legs for each c.
// Usage: using PT = Pythagorean_Triples;
//        PT::for_each_primitive(N, [&](ll a, ll b, ll c) { ... });  // gcd = 1, a odd, b even
//        PT::for_each_triple(N, [&](ll a, ll b, ll c) { ... });     // every multiple too
//        PT::count_primitive(N);   // #primitive triples with c <= N ({a, b} unordered)
//        PT::count_all(N);         // #all triples with c <= N ({a, b} unordered)
// Handles: N < 5 (none), each unordered triple exactly once (a, b not both swapped).
// Time: for_each_primitive O(sqrt(N)^2 / 2) pairs | for_each_triple O(#triples ~ N log N / (2 pi))
//       | count_primitive O(sqrt N * 2^omega) | count_all O(N^(3/4)), ~2 s at 1e10
// Indexing: none
// Note: a = m^2 - n^2 is odd and b = 2mn is even, so a may be > b. count_primitive(N) ~ N / (2 pi).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Pythagorean_Triples {
    template <class F> static void for_each_primitive(ll N, F f) {
        for (ll m = 2; m * m + 1 <= N; m++)
            for (ll n = 1 + (m & 1); n < m && m * m + n * n <= N; n += 2)
                if (__gcd(m, n) == 1) f(m * m - n * n, 2 * m * n, m * m + n * n);
    }
    template <class F> static void for_each_triple(ll N, F f) {
        for_each_primitive(N, [&](ll a, ll b, ll c) {
            for (ll k = 1; k * c <= N; k++) f(k * a, k * b, k * c);
        });
    }
    static ll isq(ll n) {
        ll r = (ll)sqrtl((long double)n);
        while (r > 0 && r * r > n) r--;
        while ((r + 1) * (r + 1) <= n) r++;
        return r;
    }
    static ll count_primitive(ll N) {
        if (N < 5) return 0;
        ll M = isq(N);
        vector<int> spf(M + 1, 0);
        for (ll i = 2; i <= M; i++)
            if (!spf[i])
                for (ll j = i; j <= M; j += i)
                    if (!spf[j]) spf[j] = (int)i;
        ll total = 0;
        vector<ll> odd_primes;
        for (ll m = 2; m * m + 1 <= N; m++) {
            ll L = min(m - 1, isq(N - m * m)); // n in [1, L]
            if (L <= 0) continue;
            odd_primes.clear();
            for (ll x = m; x > 1;) {
                ll p = spf[x];
                if (p != 2) odd_primes.push_back(p);
                while (x % p == 0) x /= p;
            }
            ll want = (m & 1) ? 0 : 1; // parity of n
            int k = (int)odd_primes.size();
            for (int mask = 0; mask < (1 << k); mask++) {
                ll d = 1;
                for (int i = 0; i < k; i++)
                    if (mask >> i & 1) d *= odd_primes[i];
                ll T = L / d, c = want ? (T + 1) / 2 : T / 2; // t <= T with t = want mod 2
                total += (__builtin_popcount(mask) & 1) ? -c : c;
            }
        }
        return total;
    }
    static ll count_all(ll N) { // sum over k of count_primitive(N / k), grouped by N / k
        ll total = 0;
        for (ll k = 1; k <= N;) {
            ll v = N / k, k2 = N / v;
            if (v < 5) break;
            total += (k2 - k + 1) * count_primitive(v);
            k = k2 + 1;
        }
        return total;
    }
};
