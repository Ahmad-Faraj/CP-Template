// Persistent Heap: randomized meldable min-heap; push / pop / meld return NEW heaps and every
//                  old heap stays valid.
// Use when: "merge two heaps" many times, k shortest paths / k-th best (Eppstein style: each
//           node's heap = parent's heap + its own sidetracks), heaps per version or per tree node.
// Usage: Persistent_Heap<ll> ph;  int h = 0;                 // heap id 0 = empty heap
//        h = ph.push(h, x);  T v = ph.top(h);  int h2 = ph.pop(h);
//        int h3 = ph.meld(h, h2);  ph.size(h);  ph.empty(h);
//        Persistent_Heap<pair<ll, int>> for (key, payload); push -x for a max-heap.
// Handles: meld with empty heaps, duplicate keys, melding a heap with itself or an ancestor.
// Time: push, pop, meld O(log n) expected; each allocates O(log n) nodes | top, size O(1)
// Indexing: heap ids are ints, 0 = empty
// Note: top / pop on an empty heap is undefined - check empty(h). Nodes are never freed.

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
