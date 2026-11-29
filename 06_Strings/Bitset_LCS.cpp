// Bitset LCS: length of the longest common subsequence of two strings in O(n m / 64).
// Use when: "longest common subsequence" with n, m up to ~5e4 (plain O(nm) DP is too slow),
// LCS of t's prefixes against all of s, LCS of integer sequences.
// Usage: int len = bitset_lcs(s, t);                 // strings, any chars
//        int len = bitset_lcs(vector<int> a, b);      // any comparable values
//        bitset_lcs(s, t, [&](int i, int len) {...});  // len = LCS(s, t[0..i]) for each i
// Handles: empty inputs (0), any alphabet (values are compressed), repeated values.
// Time: O(n m / 64 + (n + m) log) | memory O(distinct values of s * n / 64)
// Indexing: 0-based i in t
// Note: only the LENGTH. To print the subsequence use the O(nm) DP (or Hirschberg).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class T, class F> int bitset_lcs(const vector<T> &s, const vector<T> &t, F on_prefix) {
    int n = s.size(), W = (n + 63) / 64;
    vector<T> vals(s.begin(), s.end());
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    vector<vector<uint64_t>> match(vals.size(), vector<uint64_t>(W, 0));
    for (int i = 0; i < n; i++) {
        int c = lower_bound(vals.begin(), vals.end(), s[i]) - vals.begin();
        match[c][i >> 6] |= 1ULL << (i & 63);
    }
    vector<uint64_t> row(W, 0), zero(W, 0);
    int res = 0;
    for (int i = 0; i < (int)t.size(); i++) {
        auto it = lower_bound(vals.begin(), vals.end(), t[i]);
        bool has = it != vals.end() && *it == t[i];
        const vector<uint64_t> &M = has ? match[it - vals.begin()] : zero;
        uint64_t shift_carry = 1, borrow = 0; // row = x & ~(x - ((row << 1) | 1)), x = row | M
        for (int j = 0; j < W; j++) {
            uint64_t x = row[j] | M[j];
            uint64_t y = (row[j] << 1) | shift_carry;
            shift_carry = row[j] >> 63;
            uint64_t d = x - y - borrow;
            borrow = (x < y) || (x - y < borrow);
            row[j] = x & ~d;
        }
        if (n % 64) row[W - 1] &= (1ULL << (n % 64)) - 1;
        res = 0;
        for (int j = 0; j < W; j++) res += __builtin_popcountll(row[j]);
        on_prefix(i, res);
    }
    return res;
}
template <class T> int bitset_lcs(const vector<T> &s, const vector<T> &t) {
    return bitset_lcs(s, t, [](int, int) {});
}
template <class F> int bitset_lcs(const string &s, const string &t, F on_prefix) {
    vector<char> a(s.begin(), s.end()), b(t.begin(), t.end());
    return bitset_lcs(a, b, on_prefix);
}
int bitset_lcs(const string &s, const string &t) {
    return bitset_lcs(s, t, [](int, int) {});
}
