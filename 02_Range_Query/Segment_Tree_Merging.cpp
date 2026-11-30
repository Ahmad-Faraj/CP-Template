// Use when:
//   - for every vertex, the most frequent colour in its subtree (CF 600E)
//   - for every vertex, the k-th smallest / number of distinct values / count in [x, y] in its
//     subtree
// Usage: Segment_Tree_Merging st(V, 20 * n); root[v] = 0 is an empty bag, values in 1..V
// Note: merge destroys the second bag: answer each vertex right after merging its children
//       (post-order), before the parent absorbs it.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Segment_Tree_Merging {
    struct Node {
        int l = 0, r = 0;
        int cnt = 0, best = 0, distinct = 0; // best = largest count at one value
        ll best_sum = 0;                     // sum of the values whose count == best
    };
    int V;
    vector<Node> t;

    Segment_Tree_Merging(int V, int reserve_nodes = 0) : V(V) {
        t.reserve(reserve_nodes + 1);
        t.push_back(Node()); // node 0 = empty tree, never modified
    }

    void leaf(int x, int value) {
        t[x].best = t[x].cnt;
        t[x].best_sum = t[x].cnt > 0 ? value : 0;
        t[x].distinct = t[x].cnt > 0;
    }
    void pull(int x) {
        const Node &a = t[t[x].l], &b = t[t[x].r];
        t[x].cnt = a.cnt + b.cnt;
        t[x].distinct = a.distinct + b.distinct;
        if (a.best == b.best) t[x].best = a.best, t[x].best_sum = a.best_sum + b.best_sum;
        else if (a.best > b.best) t[x].best = a.best, t[x].best_sum = a.best_sum;
        else t[x].best = b.best, t[x].best_sum = b.best_sum;
    }

    // returns the new root of bag x after cnt[value] += delta
    int update(int x, int value, int delta) { return upd(x, value, delta, 1, V); }
    int merge(int a, int b) { return mrg(a, b, 1, V); }         // returns root of a + b, b dies
    int count(int x, int l, int r) { return cnt(x, l, r, 1, V); } // returns # values in [l, r]

    int kth(int x, int k) { // k-th smallest value (1-based), -1 if k > size
        if (k < 1 || k > t[x].cnt) return -1;
        int b = 1, e = V;
        while (b < e) {
            int m = b + (e - b) / 2, lc = t[t[x].l].cnt;
            if (k <= lc) x = t[x].l, e = m;
            else k -= lc, x = t[x].r, b = m + 1;
        }
        return b;
    }
    int size(int x) { return t[x].cnt; }               // returns # values in the bag
    int distinct(int x) { return t[x].distinct; }      // returns # different values
    int max_frequency(int x) { return t[x].best; }     // returns the largest count
    ll frequent_sum(int x) { return t[x].best_sum; }   // returns sum of the most frequent

  private:
    int new_node() {
        t.push_back(Node());
        return (int)(t.size()) - 1;
    }
    int upd(int x, int value, int delta, int b, int e) {
        if (!x) x = new_node();
        if (b == e) {
            t[x].cnt += delta;
            leaf(x, b);
            return x;
        }
        int m = b + (e - b) / 2;
        if (value <= m) {
            int c = upd(t[x].l, value, delta, b, m); // call first: the pool may reallocate
            t[x].l = c;
        } else {
            int c = upd(t[x].r, value, delta, m + 1, e);
            t[x].r = c;
        }
        pull(x);
        return x;
    }
    int mrg(int a, int b, int lo, int hi) {
        if (!a || !b) return a | b;
        if (lo == hi) {
            t[a].cnt += t[b].cnt;
            leaf(a, lo);
            return a;
        }
        int m = lo + (hi - lo) / 2;
        int L = mrg(t[a].l, t[b].l, lo, m), R = mrg(t[a].r, t[b].r, m + 1, hi);
        t[a].l = L, t[a].r = R;
        pull(a);
        return a;
    }
    int cnt(int x, int l, int r, int b, int e) {
        if (!x || r < b || e < l) return 0;
        if (l <= b && e <= r) return t[x].cnt;
        int m = b + (e - b) / 2;
        return cnt(t[x].l, l, r, b, m) + cnt(t[x].r, l, r, m + 1, e);
    }
};
