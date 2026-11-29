// Closest Pair: the two nearest points among n (exact, integer coordinates), with their indices.
// Use when: "minimum distance between any two points", nearest pair of towns/stars, duplicates.
// Usage: auto [d2, i, j] = closest_pair(pts);   // pts: vector<PT>; d2 = squared distance
//        printf("%.6Lf", sqrtl(d2));
// Handles: duplicate points (d2 = 0), collinear input, negative coordinates, n < 2 (i = j = -1).
// Time: O(n log n)
// Indexing: 0-based, i < j are indices into the ORIGINAL vector
// Note: |coordinates| <= 1e9 keeps d2 inside long long. The answer is SQUARED: sqrt it to print.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#ifndef CP_PT_LL // shared exact point (same block in the other 09 integer files)
#define CP_PT_LL
struct PT {
    ll x = 0, y = 0;
    PT() {}
    PT(ll x, ll y) : x(x), y(y) {}
    PT operator+(const PT &o) const { return PT(x + o.x, y + o.y); }
    PT operator-(const PT &o) const { return PT(x - o.x, y - o.y); }
    PT operator*(ll k) const { return PT(x * k, y * k); }
    bool operator==(const PT &o) const { return x == o.x && y == o.y; }
    bool operator<(const PT &o) const { return x < o.x || (x == o.x && y < o.y); }
};
ll dot(PT a, PT b) { return a.x * b.x + a.y * b.y; }
ll cross(PT a, PT b) { return a.x * b.y - a.y * b.x; }
ll cross(PT o, PT a, PT b) { return cross(a - o, b - o); } // > 0: o -> a -> b turns left
ll norm2(PT a) { return dot(a, a); }
#endif

struct Closest_Pair_Result {
    ll d2;
    int i, j;
};

Closest_Pair_Result closest_pair(const vector<PT> &pts) {
    int n = pts.size();
    if (n < 2) return {LLONG_MAX, -1, -1};
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b) { return pts[a] < pts[b]; });
    Closest_Pair_Result best{norm2(pts[ord[0]] - pts[ord[1]]), ord[0], ord[1]};
    set<pair<ll, int>> window; // (y, index), alive points within best distance in x
    int left = 0;
    for (int t = 0; t < n; t++) {
        const PT &p = pts[ord[t]];
        while (left < t) {
            ll dx = p.x - pts[ord[left]].x;
            if (dx * dx <= best.d2) break;
            window.erase({pts[ord[left]].y, ord[left]});
            left++;
        }
        ll reach = (ll)sqrtl((long double)best.d2) + 1;
        auto it = window.lower_bound({p.y - reach, INT_MIN});
        for (; it != window.end() && it->first <= p.y + reach; ++it) {
            ll d = norm2(pts[it->second] - p);
            if (d < best.d2) best = {d, it->second, ord[t]};
        }
        window.insert({p.y, ord[t]});
    }
    if (best.i > best.j) swap(best.i, best.j);
    return best;
}
