// Use when:
//   - insert / erase in the middle, "reverse a[l..r]", cut a block and paste it (split / merge)
//   - range add / assign + range sum on an array that also changes shape
// Note: 0-based [l, r). Add x = update(l, r, 1, x); assign x = update(l, r, 0, x).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <typename T = ll> struct Treap_Implicit {
    struct Node {
        T val, sum, mul, add;
        int l, r, sz;
        unsigned pri;
        bool rev, tag;
    };
    vector<Node> t{Node{}};
    int root = 0;
    mt19937 rng{20260};

    Treap_Implicit(const vector<T> &a = {}) {
        for (auto &x : a) root = merge(root, new_node(x));
    }

    int new_node(T v) { // internal
        t.push_back({v, v, T(1), T(0), 0, 0, 1, (unsigned)rng(), false, false});
        return (int)t.size() - 1;
    }
    void apply(int x, T b, T c) { // internal
        if (!x) return;
        Node &n = t[x];
        n.val = b * n.val + c, n.sum = b * n.sum + c * T(n.sz);
        n.mul = b * n.mul, n.add = b * n.add + c, n.tag = 1;
    }
    void flip(int x) { // internal
        if (x) swap(t[x].l, t[x].r), t[x].rev ^= 1;
    }
    void push(int x) { // internal
        Node &n = t[x];
        if (n.rev) flip(n.l), flip(n.r), n.rev = 0;
        if (!n.tag) return;
        apply(n.l, n.mul, n.add), apply(n.r, n.mul, n.add);
        n.mul = T(1), n.add = T(0), n.tag = 0;
    }
    void pull(int x) { // internal
        Node &n = t[x];
        n.sz = t[n.l].sz + 1 + t[n.r].sz;
        n.sum = t[n.l].sum + n.val + t[n.r].sum;
    }

    pair<int, int> split(int x, int k) { // (first k elements, the rest)
        if (!x) return {0, 0};
        push(x);
        if (k <= t[t[x].l].sz) {
            auto [a, b] = split(t[x].l, k);
            t[x].l = b, pull(x);
            return {a, x};
        }
        auto [a, b] = split(t[x].r, k - t[t[x].l].sz - 1);
        t[x].r = a, pull(x);
        return {x, b};
    }
    int merge(int a, int b) { // every element of a goes before every element of b
        if (!a || !b) return a ? a : b;
        if (t[a].pri > t[b].pri) {
            push(a), t[a].r = merge(t[a].r, b), pull(a);
            return a;
        }
        push(b), t[b].l = merge(a, t[b].l), pull(b);
        return b;
    }

    template <class F> void range(int l, int r, F f) { // f(subtree holding [l, r))
        auto [a, bc] = split(root, l);
        auto [b, c] = split(bc, r - l);
        f(b);
        root = merge(a, merge(b, c));
    }

    void insert(int i, T v) { // inserts v before a[i] (i = size() appends)
        auto [a, b] = split(root, i);
        int m = new_node(v);
        root = merge(merge(a, m), b);
    }
    void erase(int i) { // removes a[i]
        auto [a, bc] = split(root, i);
        root = merge(a, split(bc, 1).second);
    }
    void reverse(int l, int r) { range(l, r, [&](int x) { flip(x); }); } // reverses a[l..r)
    // a[i] = b * a[i] + c for i in [l, r)
    void update(int l, int r, T b, T c) { range(l, r, [&](int x) { apply(x, b, c); }); }
    T query(int l, int r) { // sum of [l, r)
        T s = T(0);
        range(l, r, [&](int x) { s = t[x].sum; });
        return s;
    }
    T get(int i) { return query(i, i + 1); } // returns a[i]
    int size() { return t[root].sz; } // returns the array length
};
