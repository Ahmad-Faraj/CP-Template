// Use when:
//   - list / loop over all right triangles with integer sides and hypotenuse <= N
//   - count them for N up to 1e10 (count_all) without listing
//   - "primitive" = gcd(a, b, c) = 1: for_each_primitive / count_primitive
// Note: a may be > b (15, 8, 17); each unordered {a, b} once. count_all O(N^(3/4)), ~2 s at 1e10.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Pythagorean_Triples {
    // f(a, b, c) for every triple with gcd 1 and c <= N
    template <class F> static void for_each_primitive(ll N, F f) {
        for (ll m = 2; m * m + 1 <= N; m++)
            for (ll n = 1 + (m & 1); n < m && m * m + n * n <= N; n += 2)
                if (__gcd(m, n) == 1) f(m * m - n * n, 2 * m * n, m * m + n * n);
    }
    // f(a, b, c) for every triple with c <= N (multiples included)
    template <class F> static void for_each_triple(ll N, F f) {
        for_each_primitive(N, [&](ll a, ll b, ll c) {
            for (ll k = 1; k * c <= N; k++) f(k * a, k * b, k * c);
        });
    }
    static ll isq(ll n) { // floor(sqrt(n))
        ll r = (ll)sqrtl((long double)n);
        while (r > 0 && r * r > n) r--;
        while ((r + 1) * (r + 1) <= n) r++;
        return r;
    }
    static ll count_primitive(ll N) { // #primitive triples with c <= N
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
    static ll count_all(ll N) { // #all triples with c <= N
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
