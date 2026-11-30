// Use when: Dijkstra / Prim with decrease-key, "remove item x from the heap", "key of task i
//           changes"; merging heaps in O(1) (PB_Heap join).
// Usage: Indexed_Heap<ll> h(n); h.push(id, key);  // insert or change key · ids 0..n-1
//        PB_Heap<ll> q;  // MAX-heap by default; auto it = q.push(x); q.modify(it, y); q.join(q2)
// Note: top / pop on an empty heap is undefined.

#include <bits/stdc++.h>
#pragma push_macro("int") // pb_ds breaks under #define int long long
#undef int
#include <ext/pb_ds/priority_queue.hpp>
#pragma pop_macro("int")
using namespace std;
using ll = long long;

template <class T, class Cmp = less<T>> struct Indexed_Heap {
    vector<int> h, pos; // h = heap of ids; pos[id] = index in h, -1 if absent
    vector<T> k;
    Cmp cmp;            // cmp(a, b) true -> a goes closer to the top

    Indexed_Heap(int n) : pos(n, -1), k(n) {}

    bool empty() const { return h.empty(); }
    int size() const { return (int)h.size(); }
    bool contains(int id) const { return pos[id] != -1; }
    T key(int id) const { return k[id]; }
    int top() const { return h[0]; }
    T top_key() const { return k[h[0]]; }

    void push(int id, T key) {
        if (pos[id] == -1) {
            pos[id] = (int)h.size(), h.push_back(id), k[id] = key;
            up(pos[id]);
        } else {
            k[id] = key;
            up(pos[id]), down(pos[id]);
        }
    }
    void pop() { erase(h[0]); }
    void erase(int id) {
        int i = pos[id];
        if (i == -1) return;
        swap_at(i, (int)h.size() - 1);
        h.pop_back(), pos[id] = -1;
        if (i < (int)h.size()) up(i), down(i);
    }

  private:
    bool better(int i, int j) { return cmp(k[h[i]], k[h[j]]); }
    void swap_at(int i, int j) { swap(h[i], h[j]), pos[h[i]] = i, pos[h[j]] = j; }
    void up(int i) {
        while (i > 0 && better(i, (i - 1) / 2)) swap_at(i, (i - 1) / 2), i = (i - 1) / 2;
    }
    void down(int i) {
        int n = (int)h.size();
        while (true) {
            int b = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && better(l, b)) b = l;
            if (r < n && better(r, b)) b = r;
            if (b == i) return;
            swap_at(i, b), i = b;
        }
    }
};

template <class T, class Cmp = less<T>>
using PB_Heap = __gnu_pbds::priority_queue<T, Cmp, __gnu_pbds::pairing_heap_tag>;
