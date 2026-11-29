// Persistent Array: an array where every set() makes a new version and old versions stay readable.
// Use when: "undo to version k", "operation applies to the array as it was after query v",
//           branching histories, building persistent stacks / queues / DSU on top of an array.
// Usage: Persistent_Array<ll> pa(a);          // version 0 = a  (or pa(n, init))
//        ll x = pa.get(ver, i);
//        int nv = pa.set(ver, i, x);            // new version = ver with a[i] = x, returns its id
//        int nv = pa.copy(ver);                 // new version id that equals ver (O(1))
//        pa.versions();
// Handles: set on any old version (branching), many versions sharing nodes, n = 1.
// Time: build O(n) | get, set O(log n); every set allocates O(log n) nodes
// Indexing: positions 0-based; versions 0, 1, 2, ... in creation order
// Note: memory ~ (2n + q log n) * (sizeof(T) + 8) bytes; reserve() if q log n is ~1e7.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <typename T = ll> struct Persistent_Array {
    int n;
    vector<int32_t> L, R;
    vector<T> val;
    vector<int> roots;

    int build(int lo, int hi, const vector<T> &a) {
        int u = (int)val.size();
        L.push_back(-1), R.push_back(-1), val.push_back(lo == hi ? a[lo] : T());
        if (lo < hi) {
            int mid = (lo + hi) / 2;
            int l = build(lo, mid, a), r = build(mid + 1, hi, a);
            L[u] = (int32_t)l, R[u] = (int32_t)r;
        }
        return u;
    }

    Persistent_Array(const vector<T> &a) : n((int)a.size()) {
        assert(n > 0);
        roots.push_back(build(0, n - 1, a));
    }
    Persistent_Array(int n, T init = T()) : Persistent_Array(vector<T>(n, init)) {}

    int versions() { return (int)roots.size(); }

    T get(int ver, int i) {
        int u = roots[ver], lo = 0, hi = n - 1;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (i <= mid) u = L[u], hi = mid;
            else u = R[u], lo = mid + 1;
        }
        return val[u];
    }

    int set(int ver, int i, T x) {
        vector<int> path;
        int u = roots[ver], lo = 0, hi = n - 1;
        vector<bool> went_left;
        while (lo < hi) {
            path.push_back(u);
            int mid = (lo + hi) / 2;
            if (i <= mid) u = L[u], hi = mid, went_left.push_back(true);
            else u = R[u], lo = mid + 1, went_left.push_back(false);
        }
        int cur = (int)val.size();
        L.push_back(-1), R.push_back(-1), val.push_back(x);
        for (int k = (int)path.size() - 1; k >= 0; k--) {
            int old = path[k], nu = (int)val.size();
            int32_t l = L[old], r = R[old]; // copy first: push_back may reallocate
            if (went_left[k]) l = (int32_t)cur;
            else r = (int32_t)cur;
            L.push_back(l), R.push_back(r), val.push_back(T());
            cur = nu;
        }
        roots.push_back(cur);
        return (int)roots.size() - 1;
    }

    int copy(int ver) {
        roots.push_back(roots[ver]);
        return (int)roots.size() - 1;
    }

    void reserve(size_t nodes) { L.reserve(nodes), R.reserve(nodes), val.reserve(nodes); }
};
