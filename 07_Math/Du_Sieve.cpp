// What: phi(1) + ... + phi(n) or mu(1) + ... + mu(n) for n up to 1e10, and the same for other
//       prefix sums S(n) = f(1) + ... + f(n) if you supply helpers.
// Use when:
//   - $\sum_{i \le n} \varphi(i)$: reduced fractions x / y with 1 <= x <= y <= n, n up to 1e10
//   - $\sum_{i \le n} \mu(i)$ (Mertens), e.g. inside $\sum_d \mu(d) \lfloor n/d \rfloor^2$
// Note: mod = 0 wraps mod 2^64; the phi sum of 1e10 overflows ll: pass a mod. Other f: the
//       generic constructor (see the comment above it; phi_sum / mu_sum show how to call it).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Du_Sieve {
    using ull = unsigned long long;
    ll n, L, mod;
    vector<ll> small;
    function<ll(ll)> G, H;
    vector<ull> big; // big[n / x] = S(x) for x > L
    vector<char> done;

    // red / add / sub / mul: arithmetic mod mod (or mod 2^64 when mod = 0)
    ull red(ll v) const { return mod ? (ull)(((v % mod) + mod) % mod) : (ull)v; }
    ull add(ull a, ull b) const { return mod ? (a + b) % mod : a + b; }
    ull sub(ull a, ull b) const { return mod ? (a + mod - b) % mod : a - b; }
    ull mul(ull a, ull b) const { return mod ? (ull)((unsigned __int128)a * b % mod) : a * b; }

    // generic S(x) = f(1) + ... + f(x): small[i] = S(i) for i <= ~n^(2/3), get(x) only for
    // x = n / i. Only works if you know g with prefix sums G and h(n) = sum over d | n of
    // f(d) g(n / d) with prefix sums H (phi: g = 1, h(n) = n;  mu: g = 1, h(n) = [n == 1]).
    Du_Sieve(ll n_, vector<ll> small_, function<ll(ll)> G_, function<ll(ll)> H_, ll mod_ = 0)
        : n(n_), L((ll)small_.size() - 1), mod(mod_), small(move(small_)), G(G_), H(H_) {
        ll m = L >= 1 ? n / (L + 1) + 2 : n + 2;
        big.assign(m, 0), done.assign(m, 0);
    }

    ull calc(ll x) { // S(x), memoized
        if (x <= L) return red(small[x]);
        ll k = n / x;
        if (done[k]) return big[k];
        ull r = red(H(x));
        for (ll l = 2, rr; l <= x; l = rr + 1) {
            rr = x / (x / l);
            r = sub(r, mul(sub(red(G(rr)), red(G(l - 1))), calc(x / l)));
        }
        done[k] = 1;
        return big[k] = r;
    }
    ll get(ll x) { return (ll)calc(x); } // S(x), x = n / i only

    // sieve bound n^(2/3)
    static ll limit(ll n) { return max(1LL, (ll)pow((long double)n, 2.0L / 3)); }

    static ll phi_sum(ll n, ll mod = 0) { // phi(1) + ... + phi(n)
        ll L = min(n, limit(n));
        vector<ll> phi(L + 1);
        iota(phi.begin(), phi.end(), 0);
        for (ll i = 2; i <= L; i++)
            if (phi[i] == i)
                for (ll j = i; j <= L; j += i) phi[j] -= phi[j] / i;
        for (ll i = 1; i <= L; i++) {
            phi[i] += phi[i - 1];
            if (mod) phi[i] %= mod;
        }
        auto G = [mod](ll x) { return mod ? x % mod : x; };
        auto H = [mod](ll x) -> ll {
            __int128 v = (__int128)x * (x + 1) / 2;
            return mod ? (ll)(v % mod) : (ll)(unsigned long long)v;
        };
        Du_Sieve d(n, phi, G, H, mod);
        return d.get(n);
    }

    static ll mu_sum(ll n, ll mod = 0) { // mu(1) + ... + mu(n)
        ll L = min(n, limit(n));
        vector<ll> mu(L + 1, 1);
        vector<char> comp(L + 1, 0);
        mu[0] = 0;
        for (ll i = 2; i <= L; i++)
            if (!comp[i]) {
                for (ll j = i; j <= L; j += i) comp[j] = 1, mu[j] = -mu[j];
                for (ll j = i * i; j <= L; j += i * i) mu[j] = 0;
            }
        for (ll i = 1; i <= L; i++) mu[i] = mu[i - 1] + mu[i];
        auto G = [mod](ll x) { return mod ? x % mod : x; };
        auto H = [](ll x) -> ll { return x >= 1 ? 1 : 0; };
        Du_Sieve d(n, mu, G, H, mod);
        return d.get(n);
    }
};
