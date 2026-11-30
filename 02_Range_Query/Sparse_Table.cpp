// Use when:
//   - many "min / max / gcd of a[l..r]" questions, the array never changes
//   - LCA via min over an Euler tour, RMQ inside a binary search
// Note: 0-based [l, r]. query() is only right when merge(x, x) = x (min, max, gcd, and, or);
//       for sum / xor / product use query_any(), O(log n).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <typename T> struct SparseTable {
    int n, k;
    vector<vector<T>> table;

    T none = numeric_limits<T>::max();
    T merge(T a, T b) { return min(a, b); }

    SparseTable(const vector<T> &a) {
        n = (int)a.size();
        k = n ? 32 - __builtin_clz(n) : 1;
        table.assign(k, vector<T>(n));
        for (int i = 0; i < n; i++) table[0][i] = a[i];
        for (int j = 1; j < k; j++)
            for (int i = 0; i + (1 << j) <= n; i++)
                table[j][i] = merge(table[j - 1][i], table[j - 1][i + (1 << (j - 1))]);
    }

    T query(int l, int r) { // merge over a[l .. r], idempotent merges only
        int j = 31 - __builtin_clz(r - l + 1);
        return merge(table[j][l], table[j][r - (1 << j) + 1]);
    }

    T query_any(int l, int r) { // merge over a[l .. r] for any associative merge
        T ret = none;
        for (int j = k - 1; j >= 0; j--)
            if (l + (1 << j) - 1 <= r) ret = merge(ret, table[j][l]), l += 1 << j;
        return ret;
    }
};
