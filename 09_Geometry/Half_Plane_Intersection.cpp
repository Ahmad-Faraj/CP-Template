// Half Plane Intersection: the convex polygon common to n half-planes "left of the line a -> b".
// Use when: "region satisfying all constraints a*x + b*y <= c", kernel of a polygon (where a guard
//           sees every wall), feasible area / largest region, "is the intersection empty".
// Usage: Half_Plane_Intersection H; H.add(a, b);            // keep the LEFT side of a -> b
//        H.add_abc(A, B, C);                               // keep A*x + B*y <= C
//        vector<Half_Plane_Intersection::P> poly = H.solve(); long double s = H.area(poly);
// Handles: parallel and duplicate half-planes, empty intersection (empty vector), unbounded input
//          (a box |x|, |y| <= INF is always added), points on the border count as inside.
// Time: O(n log n)
// Indexing: result polygon is counter-clockwise, no repeated first vertex
// Note: EPS = 1e-9 is absolute and INF = 1e9 bounds the box: keep coordinates around <= 1e6.
//       A zero-area answer (a segment or point) may come back with repeated vertices, or empty.
//       Kernel of a polygon: add(p[i], p[i + 1]) for every edge of a counter-clockwise polygon.

#include <bits/stdc++.h>
using namespace std;

struct Half_Plane_Intersection {
    using T = long double;
    static constexpr T EPS = 1e-9, INF = 1e9;
    struct P {
        T x = 0, y = 0;
        P() {}
        P(T x, T y) : x(x), y(y) {}
        P operator+(const P &o) const { return P(x + o.x, y + o.y); }
        P operator-(const P &o) const { return P(x - o.x, y - o.y); }
        P operator*(T k) const { return P(x * k, y * k); }
    };
    static T cross(P a, P b) { return a.x * b.y - a.y * b.x; }
    static T dot(P a, P b) { return a.x * b.x + a.y * b.y; }

    struct HP { // points p with cross(pq, p - s) >= 0
        P s, pq;
        T ang;
        HP() {}
        HP(P a, P b) : s(a), pq(b - a), ang(atan2l(pq.y, pq.x)) {}
        bool out(P r) const { return cross(pq, r - s) < -EPS; }
        bool operator<(const HP &o) const { return ang < o.ang; }
    };
    vector<HP> h;

    void add(P a, P b) { h.push_back(HP(a, b)); }
    void add_abc(T A, T B, T C) { // A*x + B*y <= C, needs (A, B) != (0, 0)
        P p = fabsl(A) > fabsl(B) ? P(C / A, 0) : P(0, C / B);
        add(p, p + P(-B, A));
    }

    static P inter(const HP &a, const HP &b) {
        T alpha = cross(b.s - a.s, b.pq) / cross(a.pq, b.pq);
        return a.s + a.pq * alpha;
    }

    vector<P> solve() {
        vector<HP> H = h;
        P box[4] = {P(INF, INF), P(-INF, INF), P(-INF, -INF), P(INF, -INF)};
        for (int i = 0; i < 4; i++) H.push_back(HP(box[i], box[(i + 1) % 4]));
        sort(H.begin(), H.end());
        deque<HP> dq;
        for (auto &cur : H) {
            while (dq.size() > 1 && cur.out(inter(dq.back(), dq[dq.size() - 2]))) dq.pop_back();
            while (dq.size() > 1 && cur.out(inter(dq[0], dq[1]))) dq.pop_front();
            if (!dq.empty() && fabsl(cross(cur.pq, dq.back().pq)) < EPS) {
                if (dot(cur.pq, dq.back().pq) < 0) return {};
                if (cur.out(dq.back().s)) dq.pop_back();
                else continue;
            }
            dq.push_back(cur);
        }
        while (dq.size() > 2 && dq[0].out(inter(dq.back(), dq[dq.size() - 2]))) dq.pop_back();
        while (dq.size() > 2 && dq.back().out(inter(dq[0], dq[1]))) dq.pop_front();
        if (dq.size() < 3) return {};
        vector<P> res(dq.size());
        for (size_t i = 0; i + 1 < dq.size(); i++) res[i] = inter(dq[i], dq[i + 1]);
        res.back() = inter(dq.back(), dq[0]);
        return res;
    }

    static T area(const vector<P> &poly) {
        T s = 0;
        for (size_t i = 0; i < poly.size(); i++) s += cross(poly[i], poly[(i + 1) % poly.size()]);
        return fabsl(s) / 2;
    }
};
