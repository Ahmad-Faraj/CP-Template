// Fenwick Tree Range: range add + range sum in 1D (two BITs), point add + rectangle sum in 2D,
// and rectangle add + rectangle sum in 2D (four BITs).
// Use when: "add x to a[l..r]" AND "sum of a[l..r]" together (plain Fenwick_Tree.cpp only does
//           one of them ranged); "add v to cell / sum of a rectangle"; "add v to every cell of a
//           rectangle, sum of a rectangle" on a grid that fits in memory.
// Usage: Fenwick_Tree_Range b(n);  or b(a) (a 0-based -> positions 1..n)
//        b.add(l, r, x); b.add(i, x); b.sum(l, r); b.get(i); b.set(i, v);
//        Fenwick_Tree_2D g(n, m);   g.add(x, y, v); g.sum(x1, y1, x2, y2); g.get(x, y);
//        Fenwick_Tree_2D_Range h(n, m);  h.add(x1, y1, x2, y2, v); h.sum(x1, y1, x2, y2);
// Handles: empty ranges (l > r or x1 > x2: sum 0, add no-op), negative values, n != m.
// Time: 1D O(log n) per op | 2D O(log n log m) per op | memory 2D: n*m (x4 for _Range)
// Indexing: 1-based inclusive on every axis
// Note: values are ll; the 2D range version multiplies v by coordinates (~v * n * m), so keep
//       |v| * n * m * (#updates) under 9e18.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Fenwick_Tree_Range {
    int n;
    vector<ll> b1, b2; // prefix(i) = sum(b1, i) * i - sum(b2, i)

    Fenwick_Tree_Range(int n = 0) : n(n), b1(n + 2, 0), b2(n + 2, 0) {}
    Fenwick_Tree_Range(const vector<ll> &a) : Fenwick_Tree_Range((int)(a.size())) {
        for (int i = 0; i < n; i++) add(i + 1, i + 1, a[i]);
    }

    void upd(vector<ll> &t, int i, ll d) {
        for (; i <= n; i += i & -i) t[i] += d;
    }
    ll qry(const vector<ll> &t, int i) const {
        ll s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }

    void add(int l, int r, ll x) { // a[l..r] += x
        if (l > r) return;
        upd(b1, l, x), upd(b1, r + 1, -x);
        upd(b2, l, x * (l - 1)), upd(b2, r + 1, -x * r);
    }
    void add(int i, ll x) { add(i, i, x); }
    ll prefix(int i) const { return i <= 0 ? 0 : qry(b1, i) * i - qry(b2, i); }
    ll sum(int l, int r) const { return l > r ? 0 : prefix(r) - prefix(l - 1); }
    ll get(int i) const { return sum(i, i); }
    void set(int i, ll v) { add(i, i, v - get(i)); }
};

struct Fenwick_Tree_2D { // point add, rectangle sum
    int n, m;
    vector<vector<ll>> t;

    Fenwick_Tree_2D(int n, int m) : n(n), m(m), t(n + 1, vector<ll>(m + 1, 0)) {}

    void add(int x, int y, ll v) {
        for (int i = x; i <= n; i += i & -i)
            for (int j = y; j <= m; j += j & -j) t[i][j] += v;
    }
    ll prefix(int x, int y) const {
        ll s = 0;
        for (int i = x; i > 0; i -= i & -i)
            for (int j = y; j > 0; j -= j & -j) s += t[i][j];
        return s;
    }
    ll sum(int x1, int y1, int x2, int y2) const {
        if (x1 > x2 || y1 > y2) return 0;
        return prefix(x2, y2) - prefix(x1 - 1, y2) - prefix(x2, y1 - 1) + prefix(x1 - 1, y1 - 1);
    }
    ll get(int x, int y) const { return sum(x, y, x, y); }
    void set(int x, int y, ll v) { add(x, y, v - get(x, y)); }
};

struct Fenwick_Tree_2D_Range { // rectangle add, rectangle sum
    int n, m;
    vector<vector<array<ll, 4>>> t;

    Fenwick_Tree_2D_Range(int n, int m) : n(n), m(m), t(n + 2, vector<array<ll, 4>>(m + 2)) {}

    void upd(int x, int y, ll v) { // difference-array point (x, y) += v
        array<ll, 4> d = {v, v * (x - 1), v * (y - 1), v * (x - 1) * (y - 1)};
        for (int i = x; i <= n; i += i & -i)
            for (int j = y; j <= m; j += j & -j)
                for (int k = 0; k < 4; k++) t[i][j][k] += d[k];
    }
    ll prefix(int x, int y) const { // sum over a[1..x][1..y]
        array<ll, 4> s{};
        for (int i = x; i > 0; i -= i & -i)
            for (int j = y; j > 0; j -= j & -j)
                for (int k = 0; k < 4; k++) s[k] += t[i][j][k];
        return s[0] * x * y - s[1] * y - s[2] * x + s[3];
    }
    void add(int x1, int y1, int x2, int y2, ll v) {
        if (x1 > x2 || y1 > y2) return;
        upd(x1, y1, v), upd(x1, y2 + 1, -v), upd(x2 + 1, y1, -v), upd(x2 + 1, y2 + 1, v);
    }
    ll sum(int x1, int y1, int x2, int y2) const {
        if (x1 > x2 || y1 > y2) return 0;
        return prefix(x2, y2) - prefix(x1 - 1, y2) - prefix(x2, y1 - 1) + prefix(x1 - 1, y1 - 1);
    }
};
