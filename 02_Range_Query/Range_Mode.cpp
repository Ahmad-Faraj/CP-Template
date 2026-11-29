// Range Mode: the most frequent value in a[l..r] and how often it occurs, online (sqrt blocks:
//             mode of every block range precomputed, partial ends checked by occurrence lists).
// Use when: "most frequent element in [l, r]", "maximum frequency in a range", queries forced
//           online; ties go to the SMALLEST value.
// Usage: Range_Mode rm(a);              (a 0-based vector of any values, positions 1..n)
//        auto [val, freq] = rm.query(l, r);
// Handles: any values (compressed inside), negatives, all-equal arrays, single elements.
// Time: build O(n sqrt n) | query O(sqrt n) | memory (n / B)^2 ints, B = sqrt(n)
// Indexing: 1-based inclusive [l, r], needs l <= r
// Note: static array only. Offline / with a custom statistic see MO.cpp, MO_Online.cpp.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Range_Mode {
    int n, B, nb;
    vector<ll> vals;            // compressed id -> value (sorted, so smaller id = smaller value)
    vector<int> a, at;          // a[i] = id of position i (0-based), at[i] = index in occ[a[i]]
    vector<vector<int>> occ;    // occ[v] = sorted positions of v
    vector<int> bm, bf;         // mode id / freq of blocks i..j, stored at i * nb + j

    Range_Mode(const vector<ll> &in) : n((int)in.size()), a(in.size()), at(in.size()) {
        vals = in;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        occ.resize(vals.size());
        for (int i = 0; i < n; i++) {
            a[i] = (int)(lower_bound(vals.begin(), vals.end(), in[i]) - vals.begin());
            at[i] = (int)occ[a[i]].size();
            occ[a[i]].push_back(i);
        }
        B = (int)sqrt((double)n);
        if (B < 1) B = 1;
        nb = (n + B - 1) / B;
        bm.assign((size_t)nb * nb, 0), bf.assign((size_t)nb * nb, 0);
        vector<int> cnt(vals.size(), 0);
        for (int i = 0; i < nb; i++) {
            int best = 0, f = 0;
            for (int p = i * B; p < n; p++) {
                int v = a[p];
                if (++cnt[v] > f || (cnt[v] == f && v < best)) best = v, f = cnt[v];
                if (p % B == B - 1 || p == n - 1) bm[i * nb + p / B] = best, bf[i * nb + p / B] = f;
            }
            for (int p = i * B; p < n; p++) cnt[a[p]] = 0;
        }
    }

    pair<ll, int> query(int l, int r) {
        l--, r--;
        int bl = l / B, br = r / B, best = INT_MAX, f = 0;
        auto check = [&](int p) { // p in [l, r]; count of a[p] in [l, r] >= its count from p
            int v = a[p], k = at[p];
            const vector<int> &o = occ[v];
            if (f > 0 && v < best && k + f - 1 < (int)o.size() && o[k + f - 1] <= r) best = v;
            while (k + f < (int)o.size() && o[k + f] <= r) f++, best = v;
        };
        auto check_back = [&](int p) { // count of a[p] in [l, p] grows backwards
            int v = a[p], k = at[p];
            const vector<int> &o = occ[v];
            if (f > 0 && v < best && k - f + 1 >= 0 && o[k - f + 1] >= l) best = v;
            while (k - f >= 0 && o[k - f] >= l) f++, best = v;
        };
        if (br - bl <= 1) {
            for (int p = l; p <= r; p++) check(p);
        } else {
            best = bm[(bl + 1) * nb + br - 1], f = bf[(bl + 1) * nb + br - 1];
            for (int p = l; p < (bl + 1) * B; p++) check(p);
            for (int p = br * B; p <= r; p++) check_back(p);
        }
        return {vals[best], f};
    }
};
