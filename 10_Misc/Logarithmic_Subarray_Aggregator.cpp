// Use when: how many subarrays have gcd (or AND / OR) exactly x.
// Usage: auto cnt = subarray_counts(a, [](ll x, ll y) { return __gcd(x, y); }); cnt[x];
// Note: wrong for sum, max - min, xor: the value must change only O(log) times as l moves left.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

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
