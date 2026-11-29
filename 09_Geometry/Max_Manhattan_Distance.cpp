// Max Manhattan Distance: largest |x1-x2| + |y1-y2| + ... over pairs of points in k dimensions,
//           with insert / erase, and the farthest stored point from a query point.
// Use when: "maximum Manhattan (L1 / taxicab) distance between two points", points added and
//           removed online, "farthest point from q in L1", k up to ~5 dimensions.
// Usage: Max_Manhattan_Distance d(k);  d.insert(p);  d.erase(p);  // p: vector<ll> of size k
//        d.max_pair();       // max distance between two stored points (0 if fewer than 2)
//        d.farthest(q);      // max distance from q to a stored point (-1 if empty)
//        Max_Manhattan_Distance::static_max(pts);   // one-shot, no multisets, O(n 2^(k-1))
// Handles: duplicates (multiset), negative coordinates, k = 1, erase of one copy only.
// Time: insert / erase O(2^(k-1) log n); max_pair / farthest O(2^(k-1))
// Indexing: coordinates 0..k-1
// Note: |coordinate| * k must stay below ~4e18. erase(p) needs p to be stored.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Max_Manhattan_Distance {
    int k, masks;
    vector<multiset<ll>> ms; // one multiset of signed sums per sign pattern (first sign fixed +)

    Max_Manhattan_Distance(int k) : k(k), masks(1 << (k - 1)), ms(1 << (k - 1)) {}

    static ll signed_sum(const vector<ll> &p, int mask) {
        ll s = p[0];
        for (int j = 1; j < (int)p.size(); j++) s += (mask >> (j - 1) & 1) ? -p[j] : p[j];
        return s;
    }
    void insert(const vector<ll> &p) {
        for (int m = 0; m < masks; m++) ms[m].insert(signed_sum(p, m));
    }
    void erase(const vector<ll> &p) {
        for (int m = 0; m < masks; m++) ms[m].erase(ms[m].find(signed_sum(p, m)));
    }
    ll max_pair() const {
        ll best = 0;
        for (int m = 0; m < masks; m++)
            if (!ms[m].empty()) best = max(best, *ms[m].rbegin() - *ms[m].begin());
        return best;
    }
    ll farthest(const vector<ll> &q) const {
        if (ms[0].empty()) return -1;
        ll best = 0;
        for (int m = 0; m < masks; m++) {
            ll s = signed_sum(q, m);
            best = max({best, *ms[m].rbegin() - s, s - *ms[m].begin()});
        }
        return best;
    }
    static ll static_max(const vector<vector<ll>> &pts) {
        if (pts.size() < 2) return 0;
        int k = pts[0].size();
        ll best = 0;
        for (int m = 0; m < (1 << (k - 1)); m++) {
            ll mn = LLONG_MAX, mx = LLONG_MIN;
            for (auto &p : pts) {
                ll s = signed_sum(p, m);
                mn = min(mn, s), mx = max(mx, s);
            }
            best = max(best, mx - mn);
        }
        return best;
    }
};
