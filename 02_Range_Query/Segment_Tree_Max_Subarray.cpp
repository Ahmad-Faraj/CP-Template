// Use when:
//   - "max subarray sum in a[l..r]" with point changes (SPOJ GSS1 / GSS3)
//   - "max subarray sum of the whole array after each update" (CSES 1190)
// Note: 0-based [l, r]. The run is NON-empty (all negative -> the largest element); if empty
//       is allowed take max(0, answer).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Segment_Tree_Max_Subarray {
    struct Node {
        ll sum = 0, pre = 0, suf = 0, best = 0;
        bool empty = true;
    };
    static Node leaf(ll v) { return {v, v, v, v, false}; }
    static Node merge(const Node &a, const Node &b) {
        if (a.empty) return b;
        if (b.empty) return a;
        Node r;
        r.empty = false;
        r.sum = a.sum + b.sum;
        r.pre = max(a.pre, a.sum + b.pre);
        r.suf = max(b.suf, b.sum + a.suf);
        r.best = max({a.best, b.best, a.suf + b.pre});
        return r;
    }

    int n;
    vector<Node> t;

    Segment_Tree_Max_Subarray(int n) : Segment_Tree_Max_Subarray(vector<ll>(n, 0)) {}
    Segment_Tree_Max_Subarray(const vector<ll> &a) : n((int)a.size()), t(2 * a.size()) {
        for (int i = 0; i < n; i++) t[n + i] = leaf(a[i]);
        for (int i = n - 1; i >= 1; i--) t[i] = merge(t[2 * i], t[2 * i + 1]);
    }

    void set(int i, ll v) { // a[i] = v
        for (t[i += n] = leaf(v), i >>= 1; i >= 1; i >>= 1) t[i] = merge(t[2 * i], t[2 * i + 1]);
    }
    Node query(int l, int r) { // returns {sum, pre, suf, best} of a[l..r]
        Node L, R;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) L = merge(L, t[l++]);
            if (r & 1) R = merge(t[--r], R);
        }
        return merge(L, R);
    }
    ll max_subarray(int l, int r) { return query(l, r).best; } // returns max run sum
    ll max_prefix(int l, int r) { return query(l, r).pre; }    // returns max a[l..x] sum
    ll max_suffix(int l, int r) { return query(l, r).suf; }    // returns max a[x..r] sum
    ll sum(int l, int r) { return query(l, r).sum; }           // returns a[l] + ... + a[r]
};
