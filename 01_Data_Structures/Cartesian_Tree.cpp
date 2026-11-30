// Use when: lca(i, j) = position of max(a[i..j]), divide and conquer on the max / min,
//           "sum over all subarrays of their max".
// Usage: Cartesian_Tree<int> ct(a); ct.root, ct.l[i], ct.r[i]; min version: ct(a, false)
// Indexing: node i is a[i - 1], nodes 1..n; l, r, parent, root are 0 when absent
// Handles: duplicates (the earlier equal element is the ancestor).

#include <bits/stdc++.h>
using namespace std;

template <typename T = int> struct Cartesian_Tree {
    int n, root = 0;
    vector<int> l, r, parent;

    Cartesian_Tree(const vector<T> &a, bool max_heap = true)
        : n((int)a.size()), l(n + 1, 0), r(n + 1, 0), parent(n + 1, 0) {
        auto beats = [&](int i, int j) {
            return max_heap ? a[j - 1] < a[i - 1] : a[i - 1] < a[j - 1];
        };
        vector<int> st(n + 1);
        int tot = 0;
        for (int i = 1; i <= n; i++) {
            int k = tot;
            while (k > 0 && beats(i, st[k - 1])) k--;
            if (k) r[st[k - 1]] = i;
            if (k < tot) l[i] = st[k];
            st[k++] = i;
            tot = k;
        }
        for (int i = 1; i <= n; i++) {
            if (l[i]) parent[l[i]] = i;
            if (r[i]) parent[r[i]] = i;
        }
        root = n ? st[0] : 0;
    }
};
