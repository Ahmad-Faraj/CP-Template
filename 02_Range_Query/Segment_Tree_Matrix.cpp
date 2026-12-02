// Use when:
//   - each position is a small transition (DP step / linear map), "change step i, then
//     answer the DP over steps l..r": product M[l] * M[l+1] * ... * M[r]
//   - "flip a cell then count paths through columns l..r", Fibonacci-like ranges with updates
//   - min-plus / max-plus steps: EDIT mul() (replace + by min and * by +)
// Usage: Segment_Tree_Matrix<K> T(n, mod); T.set(i, M); auto P = T.query(l, r);
//        start row vector v: answer = v * P (left to right order is kept).
// Note: 1-based, l <= r. Cost K^3 per merge: K <= ~4 for 2e5 updates + queries.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <int K> struct Segment_Tree_Matrix {
    using Mat = array<array<ll, K>, K>;
    int size;
    ll mod;
    vector<Mat> t;

    static Mat identity() {
        Mat I{};
        for (int i = 0; i < K; i++) I[i][i] = 1;
        return I;
    }
    Mat mul(const Mat &a, const Mat &b) const {
        Mat c{};
        for (int i = 0; i < K; i++)
            for (int k = 0; k < K; k++)
                if (a[i][k])
                    for (int j = 0; j < K; j++) c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % mod;
        return c;
    }
    Segment_Tree_Matrix(int n, ll mod) : mod(mod) {
        size = 1;
        while (size < n) size *= 2;
        t.assign(2 * size, identity());
    }
    void set(int i, const Mat &m) { // position i (1-based) := m
        int p = i - 1 + size;
        t[p] = m;
        for (p /= 2; p; p /= 2) t[p] = mul(t[2 * p], t[2 * p + 1]);
    }
    Mat query(int l, int r) const { // M[l] * ... * M[r]
        Mat L = identity(), R = identity();
        for (l += size - 1, r += size; l < r; l /= 2, r /= 2) {
            if (l & 1) L = mul(L, t[l++]);
            if (r & 1) R = mul(t[--r], R);
        }
        return mul(L, R);
    }
};
