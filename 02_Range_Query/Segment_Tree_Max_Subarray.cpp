// Segment Tree Max Subarray: max subarray sum inside a[l..r], plus best prefix / suffix sums,
//                            with point updates.
// Use when: "maximum sum of a contiguous segment inside [l, r]", "set a[i] = v then ask the best
//           subarray" (SPOJ GSS1 / GSS3, CSES Subarray Sum Queries), "max prefix sum of a[l..r]".
// Usage: Segment_Tree_Max_Subarray st(a);   (a 0-based vector)   or st(n) (all zeros)
//        st.set(i, v);  st.max_subarray(l, r);  st.max_prefix(l, r);  st.max_suffix(l, r);
//        st.sum(l, r);  auto nd = st.query(l, r);   // nd.sum, nd.pre, nd.suf, nd.best
// Handles: all-negative arrays (answers are over NON-empty pieces: the largest element);
//          for "empty subarray allowed" take max(0, answer).
// Time: build O(n) | set O(log n) | query O(log n)
// Indexing: 0-based, inclusive [l, r], needs l <= r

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

    void set(int i, ll v) {
        for (t[i += n] = leaf(v), i >>= 1; i >= 1; i >>= 1) t[i] = merge(t[2 * i], t[2 * i + 1]);
    }
    Node query(int l, int r) { // left-to-right order is kept
        Node L, R;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) L = merge(L, t[l++]);
            if (r & 1) R = merge(t[--r], R);
        }
        return merge(L, R);
    }
    ll max_subarray(int l, int r) { return query(l, r).best; }
    ll max_prefix(int l, int r) { return query(l, r).pre; }
    ll max_suffix(int l, int r) { return query(l, r).suf; }
    ll sum(int l, int r) { return query(l, r).sum; }
};
