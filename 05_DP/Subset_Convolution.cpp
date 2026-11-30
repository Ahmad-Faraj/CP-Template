// Use when:
//   - count pairs of disjoint sets (A, B) with A | B = S, weighted f(A) * g(B), B <= 20
//   - combine two "per subset" counts into "per union" counts
//   - $h_S = \sum_{T \subseteq S} f_T \, g_{S \setminus T}$
// Note: mod must be a prime < 2^30.
// Time: O(B^2 2^B): B = 20 ~1 s · memory ~200 MB at B = 20

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Subset_Convolution {
    uint32_t mod;
    Subset_Convolution(ll mod_ = 998244353) : mod((uint32_t)mod_) {}

    // internal: a[mask * (B + 1) + k] = f[mask] if popcount(mask) == k, then zeta over each rank k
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

    // returns h, f and g of equal size 2^B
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
