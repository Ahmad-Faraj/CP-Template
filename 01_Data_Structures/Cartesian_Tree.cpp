// What: a binary tree on positions 1..n: the root is the position of the maximum, its left /
//       right subtrees are the same tree built on the parts left / right of it.
// Use when:
//   - for each a[i], the widest range where a[i] is the maximum
//   - sum of max over all subarrays
//   - largest rectangle in a histogram (min version)
//   - recursion "split at the maximum" in O(n)
// Usage: ct.root, ct.l[v], ct.r[v], ct.parent[v] (0 = none), node v = a[v - 1]; ct(a, false): min
// Example: a = {3, 1, 4, 2} -> root = 3 (the 4), l[3] = 1, r[3] = 4, r[1] = 2
// Note: equal values: the earlier one is the ancestor.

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
