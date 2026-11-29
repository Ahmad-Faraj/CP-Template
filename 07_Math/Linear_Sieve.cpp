// Linear Sieve: primes, smallest prime factor, phi and mu for every i <= n in O(n), plus any
// multiplicative function (d(i), sigma(i), ...) from its value on prime powers.
// Use when: "for every i up to 1e7" you need phi / mu / number of divisors / sum of divisors /
// smallest prime factor, Mobius inversion tables, factorizing many numbers <= n.
// Usage: Linear_Sieve s(n);  s.primes;  s.spf[i];  s.phi[i];  s.mu[i];  s.is_prime(i);
//        s.factorize(x);                 // vector of {p, e}, x <= n
//        vector<ll> d = s.divisor_count(), sg = s.divisor_sum();
//        vector<ll> f = s.multiplicative([](ll p, ll e, ll pe) { return e + 1; }); // f(p^e)
//        s.multiplicative(g, mod);       // same, every product reduced mod mod
// Handles: n = 0 and 1 (phi[1] = mu[1] = 1, spf[1] = 1), f(1) = 1 for multiplicative.
// Time: build O(n) | multiplicative O(n) | factorize O(log x)
// Indexing: tables of length n + 1, index i is the number i; index 0 holds 0
// Note: memory 9 bytes per i for the tables, multiplicative needs 24 more per i while it runs:
//       n = 1e7 is fine. Without mod, f values must fit ll (d and sigma always do).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Linear_Sieve {
    int32_t n;
    vector<int32_t> spf, phi, primes;
    vector<int8_t> mu;

    Linear_Sieve(int32_t n_) : n(max<int32_t>(n_, 1)), spf(n + 1, 0), phi(n + 1, 0), mu(n + 1, 0) {
        spf[1] = phi[1] = mu[1] = 1;
        for (int32_t i = 2; i <= n; i++) {
            if (!spf[i]) spf[i] = i, phi[i] = i - 1, mu[i] = -1, primes.push_back(i);
            for (int32_t p : primes) {
                ll ip = (ll)i * p;
                if (p > spf[i] || ip > n) break;
                spf[ip] = p;
                if (p == spf[i]) {
                    phi[ip] = phi[i] * p, mu[ip] = 0;
                } else {
                    phi[ip] = phi[i] * (p - 1), mu[ip] = (int8_t)-mu[i];
                }
            }
        }
    }

    bool is_prime(ll x) const { return x >= 2 && x <= n && spf[x] == x; }

    vector<pair<ll, ll>> factorize(ll x) const {
        vector<pair<ll, ll>> f;
        while (x > 1) {
            ll p = spf[x], e = 0;
            while (x % p == 0) x /= p, e++;
            f.push_back({p, e});
        }
        return f;
    }

    // f(i) for every i <= n, with f multiplicative and f(p^e) = g(p, e, p^e)
    template <class G> vector<ll> multiplicative(G g, ll mod = 0) const {
        vector<ll> f(n + 1, 0), pe(n + 1, 0), ex(n + 1, 0);
        f[1] = 1;
        for (ll i = 2; i <= n; i++) {
            ll p = spf[i], j = i / p;
            if (j % p == 0) pe[i] = pe[j] * p, ex[i] = ex[j] + 1;
            else pe[i] = p, ex[i] = 1;
            ll rest = i / pe[i];
            if (rest == 1) {
                f[i] = (ll)g(p, ex[i], pe[i]);
                if (mod) f[i] = ((f[i] % mod) + mod) % mod;
            } else {
                f[i] = mod ? (ll)((__int128)f[rest] * f[pe[i]] % mod) : f[rest] * f[pe[i]];
            }
        }
        return f;
    }

    vector<ll> divisor_count() const {
        return multiplicative([](ll, ll e, ll) { return e + 1; });
    }

    vector<ll> divisor_sum() const {
        return multiplicative([](ll p, ll, ll pe) { return (pe * p - 1) / (p - 1); });
    }
};
