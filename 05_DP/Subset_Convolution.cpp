// Subset Convolution: h[S] = sum over disjoint A, B with A | B = S of f[A] * g[B], mod a prime.
// Use when: "split the set S into two disjoint parts", "sum over submasks T of S of f[T] *
// g[S ^ T]" for every S at once, partition a set into groups (apply convolve repeatedly).
// Usage: Subset_Convolution sc(998244353);
//        vector<ll> h = sc.convolve(f, g);    // f.size() == g.size() == 2^B
// Handles: B = 0 (size 1), negative or unreduced inputs (taken mod first).
// Time: O(B^2 * 2^B): B = 20 about 1 s
// Indexing: 0-based masks; result[S] for S in [0, 2^B)
// Note: mod must be < 2^30. Memory 2 * (B + 1) * 2^B uint32: B = 20 is about 200 MB in total.
//       For A | B = S with A, B allowed to overlap (OR convolution) use FWHT or SOS instead.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Subset_Convolution {
    uint32_t mod;
    Subset_Convolution(ll mod_ = 998244353) : mod((uint32_t)mod_) {}

    // a[mask * (B + 1) + k] = f[mask] if popcount(mask) == k, then zeta over each rank k
    vector<uint32_t> ranked_zeta(const vector<ll> &f, int B) const {
        size_t n = (size_t)1 << B, R = B + 1;
        vector<uint32_t> a(n * R, 0);
        for (size_t m = 0; m < n; m++)
            a[m * R + __builtin_popcountll(m)] = (uint32_t)(((f[m] % (ll)mod) + mod) % mod);
        for (size_t bit = 1; bit < n; bit <<= 1)
            for (size_t m = 0; m < n; m++)
                if (m & bit) {
                    uint32_t *x = &a[m * R], *y = &a[(m ^ bit) * R];
                    for (size_t k = 0; k < R; k++) {
                        x[k] += y[k];
                        if (x[k] >= mod) x[k] -= mod;
                    }
                }
        return a;
    }

    vector<ll> convolve(const vector<ll> &f, const vector<ll> &g) const {
        size_t n = f.size();
        assert(n == g.size() && n > 0 && (n & (n - 1)) == 0);
        int B = __builtin_ctzll(n);
        size_t R = B + 1;
        vector<uint32_t> a = ranked_zeta(f, B), b = ranked_zeta(g, B);
        vector<unsigned long long> acc(R);
        for (size_t m = 0; m < n; m++) {
            uint32_t *x = &a[m * R], *y = &b[m * R];
            for (size_t k = 0; k < R; k++) {
                unsigned long long s = 0;
                for (size_t i = 0; i <= k; i++) {
                    s += (unsigned long long)x[i] * y[k - i];
                    if ((i & 7) == 7) s %= mod;
                }
                acc[k] = s % mod;
            }
            for (size_t k = 0; k < R; k++) x[k] = (uint32_t)acc[k];
        }
        for (size_t bit = 1; bit < n; bit <<= 1)
            for (size_t m = 0; m < n; m++)
                if (m & bit) {
                    uint32_t *x = &a[m * R], *y = &a[(m ^ bit) * R];
                    for (size_t k = 0; k < R; k++) {
                        x[k] += mod - y[k];
                        if (x[k] >= mod) x[k] -= mod;
                    }
                }
        vector<ll> h(n);
        for (size_t m = 0; m < n; m++) h[m] = a[m * R + __builtin_popcountll(m)];
        return h;
    }
};
