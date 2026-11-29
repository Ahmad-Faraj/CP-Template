// Point Location: offline, for each query point find the face of a planar subdivision (or the
// polygon) containing it, or the segment it lies on, by one sweep line.
// Use when: "for each of q points, which region / country / polygon contains it", "which
// polygon does each point fall into" (Timus 1848), "the first wall below each point", with
// up to ~2e5 non-crossing segments and queries.
// Usage: Point_Location pl;
//        pl.add_polygon(poly, id);            // simple polygon, either orientation
//        pl.add_segment(a, b, above, below);  // or raw segments with the face id on each side
//        auto res = pl.locate(queries);       // vector<Point_Location::Result>, same order
//        res[i].face  // face / polygon id containing the point, -1 = outside everything
//        res[i].on_edge, res[i].seg  // on a segment: seg = its index (in insertion order of
//                                    //   distinct segments), face = that segment's 'above'
//        res[i].seg   // otherwise: the segment directly below the point (-1 if none)
// Handles: polygons sharing edges (merged into one segment with both faces), shared vertices,
//          vertical edges, points on edges and on vertices, points outside every polygon.
// Not: crossing or overlapping segments. Nested polygons via add_polygon (an inner polygon's
//      outside is reported as -1): give such edges explicit faces with add_segment.
// Time: O((n + q) log (n + q))
// Indexing: 0-based; face ids are yours (any int except -1, which means "outer face")
// Note: exact (__int128 inside), |coordinates| <= 1e9.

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

struct Point_Location {
    struct Seg {
        PT l, r; // l < r (by x, then y)
        int above, below;
    };
    struct Result {
        int face, seg;
        bool on_edge;
    };
    vector<Seg> segs;
    map<pair<PT, PT>, int> where;

    int add_segment(PT a, PT b, int above = -1, int below = -1) {
        if (b < a) swap(a, b);
        auto it = where.find({a, b});
        if (it != where.end()) {
            Seg &s = segs[it->second];
            if (above != -1) s.above = above;
            if (below != -1) s.below = below;
            return it->second;
        }
        where[{a, b}] = segs.size();
        segs.push_back({a, b, above, below});
        return segs.size() - 1;
    }
    void add_polygon(vector<PT> p, int id) {
        int n = p.size();
        __int128 ar = 0;
        for (int i = 0; i < n; i++) ar += cross(p[i], p[(i + 1) % n]);
        if (ar < 0) reverse(p.begin(), p.end()); // make it counter-clockwise: inside is on the left
        for (int i = 0; i < n; i++) {
            PT a = p[i], b = p[(i + 1) % n];
            if (a == b) continue;
            if (a.x < b.x) add_segment(a, b, id, -1);      // going right: inside is above
            else if (a.x > b.x) add_segment(a, b, -1, id); // going left: inside is below
            else add_segment(a, b);                         // vertical: faces not needed
        }
    }

    vector<Result> locate(const vector<PT> &qs) {
        vector<int> below = sweep(qs);
        vector<Result> res(qs.size());
        for (int i = 0; i < (int)qs.size(); i++) {
            int s = below[i];
            if (s == -1) {
                res[i] = {-1, -1, false};
                continue;
            }
            PT q = qs[i], l = segs[s].l, r = segs[s].r;
            bool on = cross(q, l, r) == 0 && dot(l - q, r - q) <= 0;
            res[i] = {segs[s].above, s, on};
        }
        return res;
    }

  private:
    static int sgn(PT o, PT a, PT b) {
        __int128 v = (__int128)(a.x - o.x) * (b.y - o.y) - (__int128)(a.y - o.y) * (b.x - o.x);
        return (v > 0) - (v < 0);
    }
    vector<int> sweep(const vector<PT> &qs) { // segment on or directly below each query, or -1
        int n = segs.size(), Q = n;
        vector<pair<PT, PT>> E(n + 1);
        for (int i = 0; i < n; i++) E[i] = {segs[i].l, segs[i].r};
        auto cmp = [&E](int i, int j) {
            PT a = E[i].first, b = E[i].second, c = E[j].first, d = E[j].second;
            int val = sgn(a, b, c) + sgn(a, b, d);
            if (val != 0) return val > 0;
            val = sgn(c, d, a) + sgn(c, d, b);
            return val < 0;
        };
        vector<ll> xs;
        for (auto &q : qs) xs.push_back(q.x);
        for (auto &s : segs) xs.push_back(s.l.x), xs.push_back(s.r.x);
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        auto id = [&](ll x) { return (int)(lower_bound(xs.begin(), xs.end(), x) - xs.begin()); };
        enum { VERT = 0, GET = 1, DEL = 2, ADD = 3 };
        vector<vector<pair<int, int>>> ev(xs.size()); // {type, index}
        for (int i = 0; i < (int)qs.size(); i++) ev[id(qs[i].x)].push_back({GET, i});
        for (int i = 0; i < n; i++) {
            int lx = id(segs[i].l.x), rx = id(segs[i].r.x);
            if (lx == rx) ev[lx].push_back({VERT, i});
            else ev[lx].push_back({ADD, i}), ev[rx].push_back({DEL, i});
        }
        set<int, decltype(cmp)> t(cmp);
        set<pair<ll, int>> vert;
        vector<int> ans(qs.size(), -1);
        auto highest_below = [&](int qi) {
            E[Q] = {qs[qi], qs[qi]};
            auto it = t.upper_bound(Q);
            return it == t.begin() ? -1 : *prev(it);
        };
        for (int x = 0; x < (int)xs.size(); x++) {
            sort(ev[x].begin(), ev[x].end());
            vert.clear();
            for (auto [type, i] : ev[x]) {
                if (type == DEL) t.erase(i);
                if (type == VERT) vert.insert({min(segs[i].l.y, segs[i].r.y), i});
                if (type == ADD) t.insert(i);
                if (type == GET) {
                    auto jt = vert.upper_bound({qs[i].y, INT_MAX});
                    if (jt != vert.begin()) {
                        int s = prev(jt)->second;
                        if (max(segs[s].l.y, segs[s].r.y) >= qs[i].y) {
                            ans[i] = s;
                            continue;
                        }
                    }
                    ans[i] = highest_below(i);
                }
            }
            for (auto [type, i] : ev[x]) { // re-check against segments that start/end at x
                if (type != GET) continue;
                if (ans[i] != -1 && segs[ans[i]].l.x == segs[ans[i]].r.x) continue;
                int e = highest_below(i);
                if (ans[i] == -1) {
                    ans[i] = e;
                    continue;
                }
                if (e == -1 || e == ans[i]) continue;
                if (id(segs[ans[i]].r.x) == x) {
                    if (id(segs[e].l.x) == x && segs[e].l.y > segs[ans[i]].r.y) ans[i] = e;
                } else ans[i] = e;
            }
        }
        return ans;
    }
};
