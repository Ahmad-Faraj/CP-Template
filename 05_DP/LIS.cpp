// LIS: longest increasing (or non-decreasing) subsequence in O(n log n): length, one optimal
// subsequence, the LIS length ending at each index, and the number of LIS mod p.
// Use when: "longest increasing subsequence" (CSES 1145), "longest non-decreasing", "minimum
// number of removals to make it sorted" (= n - LIS), "how many longest increasing subsequences".
// Usage: vector<int> idx = lis(a);              // indices of one LIS, increasing; size = length
//        vector<int> idx = lis(a, false);       // non-decreasing (LNDS)
//        int len = lis_length(a, strict);
//        vector<int> e = lis_ending_at(a, strict);   // e[i] = longest one that ends at i
//        ll ways = count_lis(a, mod, strict);   // number of index sets forming a longest one
// Handles: empty input (length 0; count_lis returns 1, the empty sequence), duplicates (strict
// vs non-strict), negative values, any T with operator<.
// Time: O(n log n) everything
// Indexing: 0-based indices
// Note: LDS (decreasing): run on the negated array (or reversed comparator). Counts are mod `mod`.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class T> vector<int> lis_ending_at(const vector<T>& a, bool strict = true) {
    vector<T> tails;
    vector<int> e(a.size());
    for (size_t i = 0; i < a.size(); i++) {
        auto it = strict ? lower_bound(tails.begin(), tails.end(), a[i])
                         : upper_bound(tails.begin(), tails.end(), a[i]);
        e[i] = it - tails.begin() + 1;
        if (it == tails.end()) tails.push_back(a[i]);
        else *it = a[i];
    }
    return e;
}

template <class T> int lis_length(const vector<T>& a, bool strict = true) {
    auto e = lis_ending_at(a, strict);
    return e.empty() ? 0 : *max_element(e.begin(), e.end());
}

template <class T> vector<int> lis(const vector<T>& a, bool strict = true) {
    int n = a.size();
    vector<int> tail_idx, par(n, -1);   // tail_idx[l] = index of the smallest tail of length l+1
    for (int i = 0; i < n; i++) {
        auto cmp = [&](int j, const T& x) { return strict ? a[j] < x : !(x < a[j]); };
        int l = lower_bound(tail_idx.begin(), tail_idx.end(), a[i], cmp) - tail_idx.begin();
        if (l > 0) par[i] = tail_idx[l - 1];
        if (l == (int)tail_idx.size()) tail_idx.push_back(i);
        else tail_idx[l] = i;
    }
    vector<int> res;
    for (int i = tail_idx.empty() ? -1 : tail_idx.back(); i != -1; i = par[i]) res.push_back(i);
    reverse(res.begin(), res.end());
    return res;
}

template <class T> ll count_lis(const vector<T>& a, ll mod = 1000000007, bool strict = true) {
    int n = a.size();
    vector<T> vals(a.begin(), a.end());
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int k = vals.size();
    vector<pair<int, ll>> bit(k + 1, {0, 0});   // Fenwick of (best length, ways)
    auto merge = [&](pair<int, ll>& x, const pair<int, ll>& y) {
        if (y.first > x.first) x = y;
        else if (y.first == x.first) x.second = (x.second + y.second) % mod;
    };
    pair<int, ll> best = {0, 1 % mod};
    for (int i = 0; i < n; i++) {
        int r = lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin();   // 0-based rank
        int upto = strict ? r : r + 1;                                         // ranks [0, upto)
        pair<int, ll> q = {0, 1 % mod};
        for (int x = upto; x > 0; x -= x & -x) {
            if (bit[x].first > q.first) q = bit[x];
            else if (bit[x].first == q.first && q.first > 0)
                q.second = (q.second + bit[x].second) % mod;
        }
        pair<int, ll> cur = {q.first + 1, q.second};
        for (int x = r + 1; x <= k; x += x & -x) merge(bit[x], cur);
        if (cur.first > best.first) best = cur;
        else if (cur.first == best.first) best.second = (best.second + cur.second) % mod;
    }
    return best.second;
}
