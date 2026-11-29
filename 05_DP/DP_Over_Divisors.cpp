// DP Over Divisors: zeta / Mobius transforms over divisors and over multiples for arrays indexed
// 1..N, and gcd / lcm convolutions built on them.
// Use when: "for every d count the a[i] divisible by d", "number of pairs with gcd exactly k",
// "sum over pairs with lcm = k", subsets with gcd 1, Mobius inversion over values <= N.
// Usage: DP_Over_Divisors D(N, mod);      // mod = 0: plain long long, no reduction
//        D.divisor_zeta(f);    // f[n] = sum over d | n of f[d]
//        D.divisor_mobius(f);  // inverse of divisor_zeta
//        D.multiple_zeta(f);   // f[d] = sum over multiples n of d (n <= N) of f[n]
//        D.multiple_mobius(f); // inverse of multiple_zeta
//        auto h = D.gcd_convolution(f, g); // h[k] = sum over gcd(i, j) = k of f[i] * g[j]
//        auto h = D.lcm_convolution(f, g); // h[k] = sum over lcm(i, j) = k of f[i] * g[j]
//        // unordered pairs i < j with gcd(a[i], a[j]) == k: cnt[a[i]]++; multiple_zeta(cnt);
//        // c[d] = cnt[d] * (cnt[d] - 1) / 2; multiple_mobius(c); answer c[k]
// Handles: N = 1, f.size() == N + 1 (index 0 ignored and left untouched).
// Time: each transform O(N log log N); convolutions O(N log log N)
// Indexing: 1-based values, vectors of size N + 1
// Note: lcm_convolution drops pairs with lcm > N. With mod = 0 values must fit in long long.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct DP_Over_Divisors {
    ll N, mod;
    vector<ll> primes;

    DP_Over_Divisors(ll N_, ll mod_ = 0) : N(N_), mod(mod_) {
        vector<char> comp(N + 1, 0);
        for (ll i = 2; i <= N; i++) {
            if (comp[i]) continue;
            primes.push_back(i);
            for (ll j = i * i; j <= N; j += i) comp[j] = 1;
        }
    }

    ll add(ll a, ll b) const { return mod ? (a + b) % mod : a + b; }
    ll sub(ll a, ll b) const { return mod ? ((a - b) % mod + mod) % mod : a - b; }
    ll mul(ll a, ll b) const { return mod ? (ll)((__int128)a * b % mod) : a * b; }

    void divisor_zeta(vector<ll> &f) const {
        for (ll p : primes)
            for (ll i = 1; i * p <= N; i++) f[i * p] = add(f[i * p], f[i]);
    }
    void divisor_mobius(vector<ll> &f) const {
        for (ll p : primes)
            for (ll i = N / p; i >= 1; i--) f[i * p] = sub(f[i * p], f[i]);
    }
    void multiple_zeta(vector<ll> &f) const {
        for (ll p : primes)
            for (ll i = N / p; i >= 1; i--) f[i] = add(f[i], f[i * p]);
    }
    void multiple_mobius(vector<ll> &f) const {
        for (ll p : primes)
            for (ll i = 1; i * p <= N; i++) f[i] = sub(f[i], f[i * p]);
    }

    vector<ll> gcd_convolution(vector<ll> f, vector<ll> g) const {
        f.resize(N + 1), g.resize(N + 1);
        multiple_zeta(f), multiple_zeta(g);
        for (ll i = 1; i <= N; i++) f[i] = mul(f[i], g[i]);
        multiple_mobius(f);
        return f;
    }
    vector<ll> lcm_convolution(vector<ll> f, vector<ll> g) const {
        f.resize(N + 1), g.resize(N + 1);
        divisor_zeta(f), divisor_zeta(g);
        for (ll i = 1; i <= N; i++) f[i] = mul(f[i], g[i]);
        divisor_mobius(f);
        return f;
    }
};
