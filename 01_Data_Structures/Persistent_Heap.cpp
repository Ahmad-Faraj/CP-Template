// Use when: merge heaps many times keeping the old ones, k shortest paths / k-th best (each
//           node's heap = parent's heap + its own items).
// Usage: Persistent_Heap<ll> ph; int h = 0;  h = ph.push(h, x); ph.meld(h, h2);  // 0 = empty
// Note: min-heap; top / pop on an empty heap is undefined.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <typename T = ll> struct Persistent_Heap {
    struct Node {
        int l, r, sz;
        T val;
    };
    vector<Node> t{Node{0, 0, 0, T()}};
    mt19937 rng{20261130};

    int meld(int a, int b) {
        if (!a || !b) return a ? a : b;
        if (t[b].val < t[a].val) swap(a, b);
        Node c = t[a]; // copy first: push_back may reallocate
        if (rng() & 1) c.l = meld(c.l, b);
        else c.r = meld(c.r, b);
        c.sz = t[c.l].sz + 1 + t[c.r].sz;
        t.push_back(c);
        return (int)t.size() - 1;
    }
    int push(int h, T x) {
        t.push_back({0, 0, 1, x});
        return meld(h, (int)t.size() - 1);
    }
    int pop(int h) { return meld(t[h].l, t[h].r); }
    T top(int h) { return t[h].val; }
    int size(int h) { return t[h].sz; }
    bool empty(int h) { return h == 0; }
};
