// Use when:
//   - for each x, count values y with y | x == x, or with y & x == x (CSES 1654)
//   - for each x, count values y with y & x != 0: n - sub[~x & (2^B - 1)]
//   - "sum over all subsets of S" for every S at once, B <= ~23
// Note: f.size() must be a power of 2.

#include <bits/stdc++.h>
using namespace std;

// f[x] becomes the sum of f[y] over submasks y of x
template <class T> void sum_over_subsets(vector<T> &f) {
    int n = f.size();
    for (int bit = 1; bit < n; bit <<= 1)
        for (int mask = 0; mask < n; mask++)
            if (mask & bit) f[mask] += f[mask ^ bit];
}

// f[x] becomes the sum of f[y] over supermasks y of x
template <class T> void sum_over_supersets(vector<T> &f) {
    int n = f.size();
    for (int bit = 1; bit < n; bit <<= 1)
        for (int mask = n - 1; mask >= 0; mask--)
            if (!(mask & bit)) f[mask] += f[mask ^ bit];
}
