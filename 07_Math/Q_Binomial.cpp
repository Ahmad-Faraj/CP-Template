// Q Binomial: Gaussian binomial [n choose r]_q mod a prime (number of r-dim subspaces of F_q^n),
// q-factorials, and the standard counts of independent vectors / matrices of given rank.
// Use when: "number of k-dimensional subspaces", "count sequences of n vectors in [0, 2^k) whose
//           XOR basis has size r" (q = 2), "linearly independent vectors", "matrices of rank r
//           over GF(q)", q-analogue of C(n, r).
// Usage: Q_Binomial qb(N, q, mod);       // tables for 0 <= n <= N
//        qb.binom(n, r);                  // [n choose r]_q
//        qb.perm(n, r);                   // [n]_q! / [n-r]_q!
//        qb.independent(n, k);            // ordered k-tuples of independent vectors in F_q^n
//                                         //   = prod_{i<k} (q^n - q^i)
//        qb.rank_count(n, k, r);          // n vectors in F_q^k spanning exactly rank r
//                                         //   (= n x k matrices of rank r)
// Handles: r < 0 or r > n (0), q = 1 mod p (ordinary binomial), q = 0 mod p.
// Time: build O(N + log mod) | queries O(1) (independent / rank_count O(log mod))
// Indexing: n, r = dimensions
// Note: mod PRIME. If q^i = 1 (mod p) for some 1 <= i <= N with q != 1 mod p, then [i]_q = 0 and
//       the inverse tables break: pick N < ord_p(q) (true for q = 2, p = 1e9+7 / 998244353
//       when N < ~5e8).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Q_Binomial {
    int N;
    ll q, mod;
    vector<ll> qpw, fac, ifac; // qpw[i] = q^i, fac[i] = [i]_q!

    ll power(ll b, ll e) const {
        ll r = 1 % mod;
        b %= mod;
        if (b < 0) b += mod;
        for (; e > 0; e >>= 1, b = b * b % mod)
            if (e & 1) r = r * b % mod;
        return r;
    }
    Q_Binomial(int N, ll q = 2, ll mod = 1000000007) : N(N), q((q % mod + mod) % mod), mod(mod) {
        qpw.assign(N + 1, 1), fac.assign(N + 1, 1), ifac.assign(N + 1, 1);
        vector<ll> qn(N + 1, 0); // qn[i] = [i]_q = 1 + q + ... + q^(i-1)
        for (int i = 1; i <= N; i++) {
            qpw[i] = qpw[i - 1] * this->q % mod;
            qn[i] = (qn[i - 1] + qpw[i - 1]) % mod;
            fac[i] = fac[i - 1] * qn[i] % mod;
        }
        ifac[N] = power(fac[N], mod - 2);
        for (int i = N; i > 0; i--) ifac[i - 1] = ifac[i] * qn[i] % mod;
    }
    ll binom(ll n, ll r) const {
        if (r < 0 || r > n || n < 0) return 0;
        return fac[n] * ifac[r] % mod * ifac[n - r] % mod;
    }
    ll perm(ll n, ll r) const {
        if (r < 0 || r > n || n < 0) return 0;
        return fac[n] * ifac[n - r] % mod;
    }
    ll independent(ll n, ll k) const { // prod_{i<k} (q^n - q^i) = perm * q^C(k,2) * (q-1)^k
        if (k < 0 || k > n) return 0;
        return perm(n, k) * power(q, k * (k - 1) / 2) % mod * power(q - 1, k) % mod;
    }
    ll rank_count(ll n, ll k, ll r) const { // n vectors of F_q^k with span of dimension r
        if (r < 0 || r > min(n, k)) return 0;
        return binom(n, r) * independent(k, r) % mod;
    }
};
