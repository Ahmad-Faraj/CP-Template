// Use when:
//   - longest increasing subsequence (CSES 1145), n up to 2e5
//   - fewest elements to remove so the rest is sorted: n - lis_length(a, false)
//   - number of longest increasing subsequences mod p
// Note: strict = false: non-decreasing. Indices 0-based. Decreasing: negate the array.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// returns e[i] = length of the longest one ending at a[i]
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

// returns the LIS length
template <class T> int lis_length(const vector<T>& a, bool strict = true) {
    auto e = lis_ending_at(a, strict);
    return e.empty() ? 0 : *max_element(e.begin(), e.end());
}

// returns the indices of one LIS, increasing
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

// returns the number of longest ones (as index sets) mod mod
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
