// Use when: "do any two of n segments cross or touch", self-intersecting polyline, n up to 2e5
// Usage: auto [i, j] = any_intersection(segs); // {-1, -1} if none; segments_intersect(a, b, c, d)
// Note: finds one pair, not all. Polygon: neighbouring edges always touch, skip them yourself.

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

bool segments_intersect(PT a, PT b, PT c, PT d) {
    auto inter1d = [](ll l1, ll r1, ll l2, ll r2) {
        if (l1 > r1) swap(l1, r1);
        if (l2 > r2) swap(l2, r2);
        return max(l1, l2) <= min(r1, r2);
    };
    auto sg = [](ll v) { return (v > 0) - (v < 0); };
    return inter1d(a.x, b.x, c.x, d.x) && inter1d(a.y, b.y, c.y, d.y) &&
           sg(cross(a, b, c)) * sg(cross(a, b, d)) <= 0 &&
           sg(cross(c, d, a)) * sg(cross(c, d, b)) <= 0;
}

pair<int, int> any_intersection(const vector<pair<PT, PT>> &segs) {
    int n = segs.size();
    vector<PT> P(n), Q(n); // P = left (then lower) end
    for (int i = 0; i < n; i++) {
        P[i] = segs[i].first, Q[i] = segs[i].second;
        if (Q[i] < P[i]) swap(P[i], Q[i]);
    }
    auto y_at = [&](int i, ll x) -> pair<__int128, __int128> { // y = num / den, den > 0
        if (P[i].x == Q[i].x) return {P[i].y, 1};
        __int128 den = Q[i].x - P[i].x;
        return {(__int128)P[i].y * den + (__int128)(Q[i].y - P[i].y) * (x - P[i].x), den};
    };
    auto less_seg = [&](int a, int b) {
        ll x = max(P[a].x, P[b].x);
        auto [na, da] = y_at(a, x);
        auto [nb, db] = y_at(b, x);
        return na * db < nb * da;
    };
    set<int, decltype(less_seg)> s(less_seg);
    vector<set<int, decltype(less_seg)>::iterator> where(n);
    vector<array<ll, 3>> ev; // (x, 0 = insert / 1 = erase, id)
    for (int i = 0; i < n; i++) ev.push_back({P[i].x, 0, i}), ev.push_back({Q[i].x, 1, i});
    sort(ev.begin(), ev.end());
    auto hit = [&](int a, int b) { return segments_intersect(P[a], Q[a], P[b], Q[b]); };
    for (auto &e : ev) {
        int id = e[2];
        if (e[1] == 0) {
            auto nxt = s.lower_bound(id);
            if (nxt != s.end() && hit(*nxt, id)) return {*nxt, id};
            if (nxt != s.begin() && hit(*prev(nxt), id)) return {*prev(nxt), id};
            where[id] = s.insert(nxt, id);
        } else {
            auto it = where[id], nxt = next(it);
            if (it != s.begin() && nxt != s.end() && hit(*prev(it), *nxt)) return {*prev(it), *nxt};
            s.erase(it);
        }
    }
    return {-1, -1};
}
