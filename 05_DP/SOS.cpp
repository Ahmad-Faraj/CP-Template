// Use when: f[x] = sum of f[y] over submasks y of x (or supermasks), "count y with y & x == y".
// Usage: vector<ll> f(1 << B); f[a[i]]++; sum_over_subsets(f);   // also sum_over_supersets
//        CSES 1654: x|y == x -> sub[x]; x&y == x -> sup[x]; x&y != 0 -> n - sub[~x & (2^B - 1)]
// Time: O(B 2^B)

#include <bits/stdc++.h>
using namespace std;

template <class T> void sum_over_subsets(vector<T> &f) {
    int n = f.size();
    for (int bit = 1; bit < n; bit <<= 1)
        for (int mask = 0; mask < n; mask++)
            if (mask & bit) f[mask] += f[mask ^ bit];
}

template <class T> void sum_over_supersets(vector<T> &f) {
    int n = f.size();
    for (int bit = 1; bit < n; bit <<= 1)
        for (int mask = n - 1; mask >= 0; mask--)
            if (!(mask & bit)) f[mask] += f[mask ^ bit];
}
