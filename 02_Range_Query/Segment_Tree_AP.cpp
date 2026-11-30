// Use when:
//   - "add 1, 2, 3, ... to a[l..r]", or a[i] += A + (i - l) * D for i in [l, r]
//   - plain range add + range sum (D = 0)
// Note: 1-based [l, r].

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Segment_Tree_AP {
    int n;
    vector<ll> s, la, ld; // sum; lazy "add la + (i - node_start) * ld"

    Segment_Tree_AP(int n) : n(n), s(4 * n + 4, 0), la(4 * n + 4, 0), ld(4 * n + 4, 0) {}
    Segment_Tree_AP(const vector<ll> &a) : Segment_Tree_AP((int)(a.size())) {
        if (n) build(1, 1, n, a);
    }

    void add(int l, int r, ll A, ll D = 0) { // a[l] += A, a[l + 1] += A + D, ...
        if (l <= r) upd(1, 1, n, l, r, A, D);
    }
    ll sum(int l, int r) { return l > r ? 0 : qry(1, 1, n, l, r); } // returns a[l] + ... + a[r]
    ll get(int i) { return sum(i, i); }                             // returns a[i]

  private:
    void build(int x, int b, int e, const vector<ll> &a) {
        if (b == e) { s[x] = a[b - 1]; return; }
        int m = (b + e) / 2;
        build(2 * x, b, m, a), build(2 * x + 1, m + 1, e, a);
        s[x] = s[2 * x] + s[2 * x + 1];
    }
    void apply(int x, int b, int e, ll A, ll D) { // add A, A + D, ... on [b, e]
        ll len = e - b + 1;
        s[x] += A * len + D * (len * (len - 1) / 2);
        la[x] += A, ld[x] += D;
    }
    void push(int x, int b, int e) {
        if (!la[x] && !ld[x]) return;
        int m = (b + e) / 2;
        apply(2 * x, b, m, la[x], ld[x]);
        apply(2 * x + 1, m + 1, e, la[x] + ld[x] * (m + 1 - b), ld[x]);
        la[x] = ld[x] = 0;
    }
    void upd(int x, int b, int e, int l, int r, ll A, ll D) { // A is the value added at l
        if (r < b || e < l) return;
        if (l <= b && e <= r) { apply(x, b, e, A + D * (b - l), D); return; }
        push(x, b, e);
        int m = (b + e) / 2;
        upd(2 * x, b, m, l, r, A, D), upd(2 * x + 1, m + 1, e, l, r, A, D);
        s[x] = s[2 * x] + s[2 * x + 1];
    }
    ll qry(int x, int b, int e, int l, int r) {
        if (r < b || e < l) return 0;
        if (l <= b && e <= r) return s[x];
        push(x, b, e);
        int m = (b + e) / 2;
        return qry(2 * x, b, m, l, r) + qry(2 * x + 1, m + 1, e, l, r);
    }
};
