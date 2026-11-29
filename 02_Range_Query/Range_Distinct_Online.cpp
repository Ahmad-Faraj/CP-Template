// Range Distinct Online: number of distinct values in a[l..r], answered online (persistent
//                        segment tree, one version per right end).
// Use when: "how many different values in [l, r]" and queries are forced online
//           ("l = (l' + last) mod n"); offline you can also sort by r + Fenwick.
// Usage: Range_Distinct_Online rd(a);   (a 0-based vector of any values, positions 1..n)
//        rd.count(l, r);                // distinct values among a[l..r]
// Handles: any values (compressed inside, negatives and 1e18 ok), l > r gives 0, duplicates.
// Time: build O(n log n) | count O(log n) | memory about 2 * n * (log2 n + 2) nodes
// Indexing: 1-based inclusive [l, r]
// Note: static array only (no updates). For distinct counts with updates use MO_With_Updates.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Range_Distinct_Online {
    int n;
    vector<int> L, R, c, root; // node 0 = empty tree

    Range_Distinct_Online(const vector<ll> &a) : n((int)a.size()), root(a.size() + 1, 0) {
        int lg = 1;
        while ((1 << lg) < n + 1) lg++;
        L.reserve(2 * (n + 1) * (lg + 2)), R.reserve(L.capacity()), c.reserve(L.capacity());
        L.push_back(0), R.push_back(0), c.push_back(0);
        map<ll, int> last; // version r: +1 at the last occurrence (<= r) of each value
        for (int i = 1; i <= n; i++) {
            int rt = root[i - 1];
            auto it = last.find(a[i - 1]);
            if (it != last.end()) rt = upd(rt, 1, n, it->second, -1);
            root[i] = upd(rt, 1, n, i, +1);
            last[a[i - 1]] = i;
        }
    }

    int count(int l, int r) {
        if (l > r) return 0;
        return qry(root[r], 1, n, l, r);
    }

  private:
    int upd(int x, int lo, int hi, int p, int d) { // returns the new root (path copy)
        int y = (int)L.size();
        L.push_back(L[x]), R.push_back(R[x]), c.push_back(c[x] + d);
        if (lo == hi) return y;
        int m = (lo + hi) / 2;
        if (p <= m) {
            int t = upd(L[x], lo, m, p, d);
            L[y] = t;
        } else {
            int t = upd(R[x], m + 1, hi, p, d);
            R[y] = t;
        }
        return y;
    }
    int qry(int x, int lo, int hi, int l, int r) {
        if (!x || r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return c[x];
        int m = (lo + hi) / 2;
        return qry(L[x], lo, m, l, r) + qry(R[x], m + 1, hi, l, r);
    }
};
