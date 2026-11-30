// Use when:
//   - count pairs (or subsets) whose gcd is exactly k, for every k:
//     cnt[a[i]]++; multiple_zeta(cnt); c[d] = C(cnt[d], 2); multiple_mobius(c)
//   - $f_n = \sum_{d | n} g_d$ for all n <= N, or recover g from f
//   - $h_k = \sum_{\gcd(i,j)=k} f_i g_j$ (or lcm)
// Usage: DP_Over_Divisors D(N, mod) (mod = 0: no reduction); vectors size N + 1, [0] unused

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

    // a + b, a - b, a * b (mod if mod != 0)
    ll add(ll a, ll b) const { return mod ? (a + b) % mod : a + b; }
    ll sub(ll a, ll b) const { return mod ? ((a - b) % mod + mod) % mod : a - b; }
    ll mul(ll a, ll b) const { return mod ? (ll)((__int128)a * b % mod) : a * b; }

    void divisor_zeta(vector<ll> &f) const {   // f[n] = sum of f[d] over d | n
        for (ll p : primes)
            for (ll i = 1; i * p <= N; i++) f[i * p] = add(f[i * p], f[i]);
    }
    void divisor_mobius(vector<ll> &f) const {   // undoes divisor_zeta
        for (ll p : primes)
            for (ll i = N / p; i >= 1; i--) f[i * p] = sub(f[i * p], f[i]);
    }
    void multiple_zeta(vector<ll> &f) const {   // f[d] = sum of f[n] over multiples n of d
        for (ll p : primes)
            for (ll i = N / p; i >= 1; i--) f[i] = add(f[i], f[i * p]);
    }
    void multiple_mobius(vector<ll> &f) const {   // undoes multiple_zeta
        for (ll p : primes)
            for (ll i = 1; i * p <= N; i++) f[i] = sub(f[i], f[i * p]);
    }

    // returns h[k] = sum of f[i] g[j] over gcd(i, j) = k
    vector<ll> gcd_convolution(vector<ll> f, vector<ll> g) const {
        f.resize(N + 1), g.resize(N + 1);
        multiple_zeta(f), multiple_zeta(g);
        for (ll i = 1; i <= N; i++) f[i] = mul(f[i], g[i]);
        multiple_mobius(f);
        return f;
    }
    // returns h[k] = sum of f[i] g[j] over lcm(i, j) = k (lcm > N dropped)
    vector<ll> lcm_convolution(vector<ll> f, vector<ll> g) const {
        f.resize(N + 1), g.resize(N + 1);
        divisor_zeta(f), divisor_zeta(g);
        for (ll i = 1; i <= N; i++) f[i] = mul(f[i], g[i]);
        divisor_mobius(f);
        return f;
    }
};
