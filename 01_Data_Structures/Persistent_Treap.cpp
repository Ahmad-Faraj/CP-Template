// Use when:
//   - "version k of the text", "undo"
//   - "copy [l, r) and paste it at p", even when the text grows exponentially
// Note: 0-based [l, r); root 0 = empty. Nodes are never freed: past ~1e7 nodes, copy
//       to_vector(root) into a NEW Persistent_Treap (rebuild() stays in the same pool).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <typename T = ll> struct Persistent_Treap {
    struct Node {
        int l, r, sz;
        T val, sum;
    };
    vector<Node> t{Node{0, 0, 0, T(), T()}};
    mt19937_64 rng{20261130};

    int size(int x) { return t[x].sz; } // returns the length of version x
    int new_node(T v) { // internal
        t.push_back({0, 0, 1, v, v});
        return (int)t.size() - 1;
    }
    int clone(int x) { // internal
        Node c = t[x]; // copy first: push_back may reallocate
        t.push_back(c);
        return (int)t.size() - 1;
    }
    void pull(int x) { // internal
        Node &n = t[x];
        n.sz = t[n.l].sz + 1 + t[n.r].sz;
        n.sum = t[n.l].sum + n.val + t[n.r].sum;
    }

    pair<int, int> split(int x, int k) { // (first k elements, rest), new roots
        if (!x) return {0, 0};
        int y = clone(x);
        if (k <= t[t[y].l].sz) {
            auto [a, b] = split(t[y].l, k);
            t[y].l = b, pull(y);
            return {a, y};
        }
        auto [a, b] = split(t[y].r, k - t[t[y].l].sz - 1);
        t[y].r = a, pull(y);
        return {y, b};
    }
    int merge(int a, int b) { // a's elements before b's, new root
        if (!a || !b) return a ? a : b;
        if (rng() % (unsigned long long)(t[a].sz + t[b].sz) < (unsigned long long)t[a].sz) {
            int y = clone(a);
            int m = merge(t[y].r, b);
            t[y].r = m, pull(y);
            return y;
        }
        int y = clone(b);
        int m = merge(a, t[y].l);
        t[y].l = m, pull(y);
        return y;
    }

    int build(const vector<T> &a, int lo, int hi) { // perfectly balanced, [lo, hi)
        if (lo >= hi) return 0;
        int mid = (lo + hi) / 2;
        int x = new_node(a[mid]);
        int l = build(a, lo, mid), r = build(a, mid + 1, hi);
        t[x].l = l, t[x].r = r, pull(x);
        return x;
    }
    // returns the root of an array equal to a
    int build(const vector<T> &a) { return build(a, 0, (int)a.size()); }

    int insert(int root, int pos, T x) { // returns a new root: x inserted before pos
        auto [a, b] = split(root, pos);
        return merge(merge(a, new_node(x)), b);
    }
    int erase(int root, int l, int r) { // drop [l, r)
        auto [a, bc] = split(root, l);
        auto [b, c] = split(bc, r - l);
        return merge(a, c);
    }
    int paste(int root, int l, int r, int pos) { // insert copy of [l, r) before pos
        auto [a, bc] = split(root, l);
        int piece = split(bc, r - l).first;
        auto [x, y] = split(root, pos);
        return merge(merge(x, piece), y);
    }
    T sum_rec(int u, int lo, int hi, int l, int r) { // u covers positions [lo, hi)
        if (!u || r <= lo || hi <= l) return T();
        if (l <= lo && hi <= r) return t[u].sum;
        int m = lo + t[t[u].l].sz;
        T res = sum_rec(t[u].l, lo, m, l, r);
        if (l <= m && m < r) res = res + t[u].val;
        return res + sum_rec(t[u].r, m + 1, hi, l, r);
    }
    T sum(int root, int l, int r) { return sum_rec(root, 0, t[root].sz, l, r); } // [l, r)
    T get(int root, int i) { // returns element i of version root
        int x = root;
        while (true) {
            int ls = t[t[x].l].sz;
            if (i < ls) x = t[x].l;
            else if (i == ls) return t[x].val;
            else i -= ls + 1, x = t[x].r;
        }
    }
    vector<T> to_vector(int root) { // returns the whole array of version root
        vector<T> out;
        vector<int> st;
        int x = root;
        while (x || !st.empty()) {
            while (x) st.push_back(x), x = t[x].l;
            x = st.back(), st.pop_back();
            out.push_back(t[x].val);
            x = t[x].r;
        }
        return out;
    }
    // returns a fresh copy of root (to drop dead nodes)
    int rebuild(int root) { return build(to_vector(root)); }
};
