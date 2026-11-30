// Use when:
//   - count subarrays with gcd exactly x, or gcd >= / <= x (sum the map)
//   - count subarrays whose AND / OR equals x, or the number of distinct ORs of subarrays
// Usage: auto cnt = subarray_counts(a, [](ll x, ll y) { return __gcd(x, y); }); cnt[x]
// Note: only works if the value changes O(log) times as the subarray grows (not sum, xor, max-min).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// returns map value -> number of subarrays whose op-fold equals it
template <typename T, typename Op> map<T, ll> subarray_counts(const vector<T> &a, Op op) {
    map<T, ll> ans;
    vector<pair<T, ll>> v;
    for (const T &x : a) {
        vector<pair<T, ll>> u;
        u.push_back({x, 1});
        for (auto [y, c] : v) {
            T g = op(y, x);
            if (g == u.back().first) u.back().second += c;
            else u.push_back({g, c});
        }
        v = u;
        for (auto [y, c] : v) ans[y] += c;
    }
    return ans;
}
