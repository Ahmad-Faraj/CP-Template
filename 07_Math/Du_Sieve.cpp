// Du Sieve: prefix sum S(n) = f(1) + ... + f(n) of a multiplicative f in about O(n^(2/3)), when
// some g makes the prefix sums of g and of the Dirichlet product f * g easy (Dirichlet hyperbola).
// Use when: "sum of phi(i) for i <= n" / "Mertens function" / "sum of mu(i)" with n up to 1e10,
// count coprime pairs (x, y <= n), any f with known G = prefix of g and H = prefix of f * g.
// Usage: Du_Sieve::phi_sum(n, mod);   Du_Sieve::mu_sum(n, mod);   // mod = 0: arithmetic mod 2^64
//        // generic: small[i] = S(i) for i <= L (sieve f yourself, L ~ n^(2/3)), then
//        Du_Sieve d(n, small, [&](ll x) { return G(x); }, [&](ll x) { return H(x); }, mod);
//        d.get(x);   // S(x) for x = n / i (x = n always works)
//        // phi: g = 1, f * g = id, H(x) = x(x+1)/2.  mu: g = 1, f * g = [x == 1], H(x) = 1.
// Handles: n <= L (answered from small), n = 1, mu sums that go negative (returned as signed).
// Time: O(n^(2/3)) with L = n^(2/3): n = 1e10 about 1 s
// Indexing: S(0) = 0, f(1) is included
// Note: needs g(1) = 1. G and H must return values already reduced mod mod (any value if
//       mod = 0). mod = 0 is exact only while the true answer fits: sum phi(1e10) does NOT
//       fit in long long (~3e19), use a mod. Recursion depth is only O(log n).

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

    ull red(ll v) const { return mod ? (ull)(((v % mod) + mod) % mod) : (ull)v; }
    ull add(ull a, ull b) const { return mod ? (a + b) % mod : a + b; }
    ull sub(ull a, ull b) const { return mod ? (a + mod - b) % mod : a - b; }
    ull mul(ull a, ull b) const { return mod ? (ull)((unsigned __int128)a * b % mod) : a * b; }

    Du_Sieve(ll n_, vector<ll> small_, function<ll(ll)> G_, function<ll(ll)> H_, ll mod_ = 0)
        : n(n_), L((ll)small_.size() - 1), mod(mod_), small(move(small_)), G(G_), H(H_) {
        ll m = L >= 1 ? n / (L + 1) + 2 : n + 2;
        big.assign(m, 0), done.assign(m, 0);
    }

    ull calc(ll x) {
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
    ll get(ll x) { return (ll)calc(x); }

    static ll limit(ll n) { return max(1LL, (ll)pow((long double)n, 2.0L / 3)); }

    static ll phi_sum(ll n, ll mod = 0) {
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

    static ll mu_sum(ll n, ll mod = 0) {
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
