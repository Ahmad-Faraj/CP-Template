// Powerful Number Sieve: sum_{i<=n} f(i) for a multiplicative f, when an easy multiplicative g
// agrees with f on primes (f(p) = g(p)) and sum_{i<=x} g(i) is fast.
// Use when: "sum of f(i) for i <= 1e12", f multiplicative and given on prime powers, f(p) is a
//           simple function of p (p, p - 1, 1, p^k ...), Min_25 feels too heavy.
// Usage: Powerful_Number_Sieve ps(n, mod,
//            [&](ll p, int k, ll pk) { return f(p^k) mod; },   // f on prime powers, k >= 1
//            [&](ll p, int k, ll pk) { return g(p^k) mod; },   // g on prime powers, k >= 1
//            [&](ll x) { return (sum_{i<=x} g(i)) mod; });      // G, called O(sqrt n) times
//        ll ans = ps.run();                                     // sum_{i<=n} f(i) mod `mod`
//        e.g. g(n) = n: g = pk % mod, G(x) = x(x+1)/2 mod; g(n) = phi(n): use Du_Sieve for G.
// Handles: n = 0 (0), n = 1, f(p^k) != g(p^k) for every k >= 2, any modulus (prime or not).
// Time: O(sqrt n) powerful numbers * cost(G) + sieve O(sqrt n) + h tables O(pi(sqrt n) log^2 n)
// Indexing: f(1) = g(1) = 1 (multiplicative)
// Note: you MUST have f(p) == g(p) for every prime p, or the answer is wrong. mod < 2^62.
//       G should be O(1) or memoised: it is called at every powerful m with x = n / m.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Powerful_Number_Sieve {
    ll n, mod;
    function<ll(ll, int, ll)> f, g;
    function<ll(ll)> G;
    vector<ll> primes;
    vector<vector<ll>> h; // h[i][k] = h(primes[i]^k), h = f / g (Dirichlet), h(p) = 0

    ll mul(ll a, ll b) const { return (ll)((__int128)a * b % mod); }

    Powerful_Number_Sieve(ll n, ll mod, function<ll(ll, int, ll)> f, function<ll(ll, int, ll)> g,
                          function<ll(ll)> G)
        : n(n), mod(mod), f(f), g(g), G(G) {
        ll r = (ll)sqrtl((long double)max(n, 0LL));
        while (r * r > n) r--;
        while ((r + 1) * (r + 1) <= n) r++;
        vector<char> comp(r + 1, 0);
        for (ll i = 2; i <= r; i++)
            if (!comp[i]) {
                primes.push_back(i);
                for (ll j = i * i; j <= r; j += i) comp[j] = 1;
            }
        for (ll p : primes) {
            vector<ll> fv = {1 % mod}, gv = {1 % mod};
            ll pk = 1;
            for (int k = 1; pk <= n / p; k++) {
                pk *= p;
                fv.push_back(norm(f(p, k, pk)));
                gv.push_back(norm(g(p, k, pk)));
            }
            int K = (int)fv.size() - 1;
            vector<ll> hv(K + 1, 0);
            hv[0] = 1 % mod;
            for (int k = 1; k <= K; k++) { // f(p^k) = sum_{i=0..k} g(p^(k-i)) h(p^i)
                ll s = fv[k];
                for (int i = 0; i < k; i++) s = (s - mul(gv[k - i], hv[i]) + mod) % mod;
                hv[k] = s;
            }
            h.push_back(hv);
        }
    }
    ll norm(ll x) const { return (x % mod + mod) % mod; }

    ll run() {
        if (n <= 0) return 0;
        ll ans = 0;
        // iterative DFS over powerful m: (next prime index, m, h(m))
        vector<tuple<int, ll, ll>> st = {{0, 1, 1 % mod}};
        while (!st.empty()) {
            auto [i, m, hm] = st.back();
            st.pop_back();
            ans = (ans + mul(hm, norm(G(n / m)))) % mod;
            ll lim = n / m;
            for (int j = i; j < (int)primes.size() && primes[j] * primes[j] <= lim; j++) {
                ll p = primes[j], pk = p * p;
                for (int k = 2; pk <= lim; k++) {
                    if (h[j][k] != 0) st.push_back({j + 1, m * pk, mul(hm, h[j][k])});
                    if (pk > lim / p) break;
                    pk *= p;
                }
            }
        }
        return ans;
    }
};
