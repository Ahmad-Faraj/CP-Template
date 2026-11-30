// Use when:
//   - range product mod p, no updates
//   - product of matrices / composition of functions on a range, range hash
// Note: 0-based. Memory n * ceil(log2 n) values.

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

    T query(int l, int r) { // returns op over a[l..r], inclusive
        if (l == r) return a[l];
        int h = __lg(l ^ r);
        if (h == 0) return op(a[l], a[r]);
        return op(t[h][l], t[h][r]);
    }
};
