// Use when:
//   - split items into two groups with equal (or closest) sums
//   - which totals are reachable, total sum up to ~1e6 (n * S / 64 steps)
//   - many repeated values with a small total S: subset_sums_sqrt
// Usage: EDIT SS_MAX = 1 + largest sum needed
// Note: a[i] >= 0, each item used once, sums >= SS_MAX dropped. SS_MAX > 1e7: keep b global.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

constexpr int SS_MAX = 1000001;   // EDIT

// returns b, b[x] = 1 if some subset sums to x
bitset<SS_MAX> subset_sums(const vector<ll>& a) {
    bitset<SS_MAX> b;
    b[0] = 1;
    for (ll x : a)
        if (x < SS_MAX) b |= b << x;
    return b;
}

// returns the same b, O(sqrt(S) SS_MAX / 64) for total sum S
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
