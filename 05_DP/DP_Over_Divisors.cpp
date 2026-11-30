// Use when: f[n] = sum_{d | n} f[d] (or over multiples), its inverse, h[k] = sum_{gcd(i,j)=k}
// f[i] g[j] (or lcm), values 1..N: "pairs with gcd exactly k", "subsets with gcd 1".
// Usage: DP_Over_Divisors D(N, mod) (mod = 0: no reduction); vectors size N + 1, [0] unused
//        divisor_zeta: f[n] = sum_{d|n} f[d]; multiple_zeta: f[d] = sum_{d|n} f[n]; *_mobius undo
//        gcd_convolution(f, g), lcm_convolution(f, g) (drops lcm > N)
//        pairs gcd == k: cnt[a[i]]++; multiple_zeta; c[d] = C(cnt[d], 2); multiple_mobius(c)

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
