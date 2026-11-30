// Use when:
//   - sum on [l, r] with point updates
//   - counting inversions (count earlier values greater than a[i])
//   - k-th smallest of a multiset of small values: cnt[v]++, then lower_bound(k)
// Note: 1-based (FenwickTree<false>: 0-based). After update_range() read a point with sum(idx);
//       never call sum(l, r).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <bool one_based = true> struct FenwickTree {
    vector<ll> bit;
    int n;

    FenwickTree(int m = 0) : bit(m + 1, 0), n(m + 1) {}

    FenwickTree(const vector<ll> &a) : FenwickTree((int)a.size()) {
        for (int i = 0; i < (int)a.size(); i++) add(i + one_based, a[i]);
    }

    void add(int idx, ll delta) { // a[idx] += delta
        for (idx += !one_based; idx < n; idx += idx & -idx) bit[idx] += delta;
    }

    ll sum(int idx) { // a[first .. idx]
        ll ret = 0;
        for (idx += !one_based; idx > 0; idx -= idx & -idx) ret += bit[idx];
        return ret;
    }

    ll sum(int l, int r) { return sum(r) - (l - 1 >= 0 ? sum(l - 1) : 0); } // a[l .. r]

    ll get(int idx) { return sum(idx) - sum(idx - 1); } // a[idx]

    void set(int idx, ll val) { add(idx, val - get(idx)); } // a[idx] = val

    // a[l .. r] += val, read via sum(idx)
    void update_range(int l, int r, ll val) { add(l, val), add(r + 1, -val); }

    int lower_bound(ll x) { // smallest idx whose prefix sum is >= x; values must be non-negative
        int idx = 0, mask = 1;
        while (mask < n) mask <<= 1;
        for (mask >>= 1; mask > 0; mask >>= 1)
            if (idx + mask < n && bit[idx + mask] < x) x -= bit[idx + mask], idx += mask;
        return idx + one_based;
    }

    int upper_bound(ll x) { // smallest idx whose prefix sum is > x; values must be non-negative
        int idx = 0, mask = 1;
        while (mask < n) mask <<= 1;
        for (mask >>= 1; mask > 0; mask >>= 1)
            if (idx + mask < n && bit[idx + mask] <= x) x -= bit[idx + mask], idx += mask;
        return idx + one_based;
    }
};
