// Subset Sum Bitset: every subset sum reachable from a multiset of non-negative integers, as a
// bitset, with the sqrt trick when the TOTAL sum is bounded.
// Use when: "can we split into two parts with sums ...", "which sums are reachable",
// sum of all a[i] <= ~1e6 (many equal values), or n * S / 64 fits (n, S <= ~1e5).
// Usage: // EDIT SS_MAX = 1 + the largest sum you care about (bitset size, compile-time)
//        bitset<SS_MAX> b = subset_sums(a);          // plain
//        bitset<SS_MAX> b = subset_sums_sqrt(a);     // when the total sum S is small
//        if (b[x]) ...                               // x reachable (b[0] is always 1)
// Handles: zeros, duplicates, values >= SS_MAX (ignored: they overflow the bitset).
// Time: subset_sums O(n * SS_MAX / 64) | subset_sums_sqrt O(sqrt(S) * SS_MAX / 64)
// Indexing: bit x = sum x
// Note: values must be >= 0. Each copy of a value is used at most once (multiset, not unbounded).
//       A bitset<SS_MAX> is SS_MAX / 8 bytes per copy; for SS_MAX > 1e7 keep it global.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

constexpr int SS_MAX = 1000001;   // EDIT

bitset<SS_MAX> subset_sums(const vector<ll>& a) {
    bitset<SS_MAX> b;
    b[0] = 1;
    for (ll x : a)
        if (x < SS_MAX) b |= b << x;
    return b;
}

bitset<SS_MAX> subset_sums_sqrt(const vector<ll>& a) {
    // value x with c > 2 copies: keep 1 or 2 copies, move the rest to 2x as pairs
    map<ll, ll> cnt;
    for (ll x : a)
        if (x > 0 && x < SS_MAX) cnt[x]++;
    bitset<SS_MAX> b;
    b[0] = 1;
    for (auto it = cnt.begin(); it != cnt.end(); ++it) {
        ll x = it->first, c = it->second;
        if (c > 2) {
            ll pairs = (c - 1) / 2;
            c -= 2 * pairs;
            if (2 * x < SS_MAX) cnt[2 * x] += pairs;
        }
        for (ll t = 0; t < c; t++) b |= b << x;
    }
    return b;
}
