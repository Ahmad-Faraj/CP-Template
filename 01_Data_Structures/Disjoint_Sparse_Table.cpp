// Use when: f(a[l..r]) in O(1), no updates, f with (x*y)*z = x*(y*z) but f(x, x) != x:
//           range product mod p, product of matrices / functions, hash of a range.
// Usage: Disjoint_Sparse_Table<ll> st(a, [](ll x, ll y) { return x * y % MOD; });
// Indexing: 0-based [l, r]
// Note: memory n * ceil(log2 n) values. For min / max / gcd, Sparse_Table.cpp is enough.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <typename T, typename Op = function<T(T, T)>> struct Disjoint_Sparse_Table {
    int n, LOG;
    vector<T> a;
    vector<vector<T>> t;
    Op op;

    Disjoint_Sparse_Table(const vector<T> &v, Op op) : n((int)(v.size())), a(v), op(op) {
        LOG = 1;
        while ((1 << LOG) < n) LOG++;
        t.assign(LOG, vector<T>(a.begin(), a.end()));
        for (int h = 1; h < LOG; h++) { // level h: blocks of 2^(h+1) split at their middle c
            int half = 1 << h;
            for (int c = half; c < n; c += 2 * half) {
                t[h][c - 1] = a[c - 1];
                for (int i = c - 2; i >= c - half; i--) t[h][i] = op(a[i], t[h][i + 1]);
                t[h][c] = a[c];
                for (int i = c + 1; i < min(c + half, n); i++) t[h][i] = op(t[h][i - 1], a[i]);
            }
        }
    }

    T query(int l, int r) {
        if (l == r) return a[l];
        int h = __lg(l ^ r);
        if (h == 0) return op(a[l], a[r]);
        return op(t[h][l], t[h][r]);
    }
};
