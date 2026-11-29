// Disjoint Sparse Table: O(1) range query on a static array for ANY associative operation
// (sum, product mod p, matrix product, xor, gcd, ...), no identity element needed.
// Use when: "f(a[l..r]) for many queries, no updates" and f is not idempotent (so the plain sparse
//           table's overlap trick fails): range product mod p, range sum mod m, composition of
//           functions / matrices, string hash of a range under a non-commutative merge.
// Usage: Disjoint_Sparse_Table<ll> st(a, [](ll x, ll y) { return x * y % MOD; });
//        st.query(l, r);   // op(a[l], a[l+1], ..., a[r]) in left-to-right order
// Handles: non-commutative ops (order is preserved), n = 1, l == r, any n (not only powers of 2).
// Time: build O(n log n) op calls | query O(1) (at most one op call)
// Indexing: 0-based, inclusive [l, r]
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
