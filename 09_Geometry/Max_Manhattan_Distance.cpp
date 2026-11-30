// Use when:
//   - max Manhattan distance over all pairs, k <= ~5 dimensions
//   - farthest point (Manhattan) from a query point, with inserts / erases between queries
// Note: farthest(q) = -1 when empty. erase(p) needs p to be stored (removes one copy).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Max_Manhattan_Distance {
    int k, masks;
    vector<multiset<ll>> ms; // one multiset of signed sums per sign pattern (first sign fixed +)

    Max_Manhattan_Distance(int k) : k(k), masks(1 << (k - 1)), ms(1 << (k - 1)) {}

    static ll signed_sum(const vector<ll> &p, int mask) { // internal
        ll s = p[0];
        for (int j = 1; j < (int)p.size(); j++) s += (mask >> (j - 1) & 1) ? -p[j] : p[j];
        return s;
    }
    void insert(const vector<ll> &p) {
        for (int m = 0; m < masks; m++) ms[m].insert(signed_sum(p, m));
    }
    void erase(const vector<ll> &p) { // removes one stored copy of p
        for (int m = 0; m < masks; m++) ms[m].erase(ms[m].find(signed_sum(p, m)));
    }
    ll max_pair() const { // returns the max distance over all pairs (0 if < 2 points)
        ll best = 0;
        for (int m = 0; m < masks; m++)
            if (!ms[m].empty()) best = max(best, *ms[m].rbegin() - *ms[m].begin());
        return best;
    }
    ll farthest(const vector<ll> &q) const { // returns the max distance from q, -1 if empty
        if (ms[0].empty()) return -1;
        ll best = 0;
        for (int m = 0; m < masks; m++) {
            ll s = signed_sum(q, m);
            best = max({best, *ms[m].rbegin() - s, s - *ms[m].begin()});
        }
        return best;
    }
    static ll static_max(const vector<vector<ll>> &pts) { // returns max_pair for a fixed set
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
