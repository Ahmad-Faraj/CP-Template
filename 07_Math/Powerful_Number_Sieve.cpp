// Use when: sum_{i<=n} f(i), n up to 1e12, f(ab) = f(a) f(b) for coprime a, b, given an easy g
//           of the same kind with g(p) = f(p) on primes and a fast G(x) = sum_{i<=x} g(i).
// Usage: Powerful_Number_Sieve ps(n, mod, f(p, k, pk), g(p, k, pk), G(x));  ps.run()
//        f, g take prime powers pk = p^k (k >= 1), reduced mod; e.g. g(n) = n, G = x(x+1)/2
// Note: f(p) MUST equal g(p) for every prime p. mod < 2^62. G should be O(1) or memoised.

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
