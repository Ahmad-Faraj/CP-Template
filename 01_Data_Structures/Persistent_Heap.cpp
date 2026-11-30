// Use when:
//   - k shortest paths / k-th best: each node's heap = its parent's heap + its own items
//   - many heaps that share a common part, each extended separately
// Note: MIN-heap; heap 0 = empty.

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

    int meld(int a, int b) { // returns a new heap with the items of a and b
        if (!a || !b) return a ? a : b;
        if (t[b].val < t[a].val) swap(a, b);
        Node c = t[a]; // copy first: push_back may reallocate
        if (rng() & 1) c.l = meld(c.l, b);
        else c.r = meld(c.r, b);
        c.sz = t[c.l].sz + 1 + t[c.r].sz;
        t.push_back(c);
        return (int)t.size() - 1;
    }
    int push(int h, T x) { // returns a new heap: h plus x
        t.push_back({0, 0, 1, x});
        return meld(h, (int)t.size() - 1);
    }
    int pop(int h) { return meld(t[h].l, t[h].r); } // returns a new heap: h without its min
    T top(int h) { return t[h].val; } // returns the min of h
    int size(int h) { return t[h].sz; } // returns the number of items in h
    bool empty(int h) { return h == 0; } // returns whether h is empty
};
