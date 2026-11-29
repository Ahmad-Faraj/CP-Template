// Circles: circle-line / circle-circle intersection, tangents, circumcircle, incircle, minimum
// enclosing circle and the area of two circles' overlap.
// Use when: "where does the line cut the circle", "do the circles meet", tangent lines / belts
//           around two pulleys, "smallest circle covering all points", "area covered by both".
// Usage: Circle o(pt(x, y), r); point_in_circle(o, p);            // 0 out, 1 on rim, 2 inside
//        circle_line(o, a, b); circle_segment(o, a, b);           // vector<pt>, 0..2 points
//        bool same; circle_circle(o1, o2, same);                  // same: identical circles
//        circle_circle_area(o1, o2); tangents_from_point(o, q);   // touch points on o
//        tangents(o1, o2, inner);   // vector<pair<pt, pt>>: (touch on o1, touch on o2) per line
//        circumcircle(a, b, c); incircle(a, b, c); min_enclosing_circle(pts);
// Handles: tangency (1 point), nested / far circles (0), identical circles (same = true), q on
//          the circle (1 tangent), collinear circumcircle (radius 0), duplicate points in MEC.
// Time: O(1) each | min_enclosing_circle O(n) expected
// Indexing: none
// Note: EPS = 1e-9 is absolute, so keep coordinates within ~1e4. Angles are radians.
//       tangents: outer (inner = false) gives 2 lines (1 if internally tangent, 0 if nested);
//       inner gives 2 (1 if externally tangent, 0 if overlapping). Equal circles: none.

#include <bits/stdc++.h>
using namespace std;

using pt = complex<double>;

struct Circle {
    pt c;
    double r;
    Circle(pt c = pt(0, 0), double r = 0) : c(c), r(r) {}
};

namespace circles_detail {
const double EPS = 1e-9, PI = acos(-1.0);
double dot(pt a, pt b) { return (conj(a) * b).real(); }
double cross(pt a, pt b) { return (conj(a) * b).imag(); }
} // namespace circles_detail

int point_in_circle(const Circle &o, pt p) {
    double d = abs(p - o.c);
    if (fabs(d - o.r) < circles_detail::EPS) return 1;
    return d < o.r ? 2 : 0;
}

// the infinite line through a and b
vector<pt> circle_line(const Circle &o, pt a, pt b) {
    using namespace circles_detail;
    pt d = b - a;
    double A = dot(d, d), B = dot(d, a - o.c), C = dot(a - o.c, a - o.c) - o.r * o.r;
    if (A < EPS) return point_in_circle(o, a) == 1 ? vector<pt>{a} : vector<pt>{};
    double det = B * B - A * C;
    if (det < -EPS) return {};
    if (det < EPS) return {a + d * (-B / A)};
    det = sqrt(det);
    return {a + d * ((-B - det) / A), a + d * ((-B + det) / A)};
}

vector<pt> circle_segment(const Circle &o, pt a, pt b) {
    using namespace circles_detail;
    vector<pt> out;
    double L = dot(b - a, b - a);
    for (pt p : circle_line(o, a, b)) {
        double t = L < EPS ? 0 : dot(p - a, b - a) / L;
        if (t >= -EPS && t <= 1 + EPS) out.push_back(p);
    }
    return out;
}

vector<pt> circle_circle(const Circle &o1, const Circle &o2, bool &same) {
    using namespace circles_detail;
    same = false;
    double d = abs(o2.c - o1.c);
    if (d < EPS && fabs(o1.r - o2.r) < EPS) {
        if (o1.r < EPS) return {o1.c};
        same = true;
        return {};
    }
    if (d < EPS) return {};
    if (d > o1.r + o2.r + EPS || d < fabs(o1.r - o2.r) - EPS) return {};
    double a = (d * d + o1.r * o1.r - o2.r * o2.r) / (2 * d);
    double h2 = o1.r * o1.r - a * a;
    pt dir = (o2.c - o1.c) / d, mid = o1.c + dir * a;
    if (h2 < EPS) return {mid};
    pt off = pt(-dir.imag(), dir.real()) * sqrt(h2);
    return {mid - off, mid + off};
}

double circle_circle_area(const Circle &o1, const Circle &o2) {
    using namespace circles_detail;
    double d = abs(o2.c - o1.c);
    if (d >= o1.r + o2.r - EPS) return 0;
    if (d <= fabs(o1.r - o2.r) + EPS) {
        double m = min(o1.r, o2.r);
        return PI * m * m;
    }
    double c1 = clamp((d * d + o1.r * o1.r - o2.r * o2.r) / (2 * d * o1.r), -1.0, 1.0);
    double c2 = clamp((d * d + o2.r * o2.r - o1.r * o1.r) / (2 * d * o2.r), -1.0, 1.0);
    double al = 2 * acos(c1), be = 2 * acos(c2);
    return 0.5 * o1.r * o1.r * (al - sin(al)) + 0.5 * o2.r * o2.r * (be - sin(be));
}

// points on o where the tangent lines from q touch it: 0 (q inside), 1 (q on o), 2
vector<pt> tangents_from_point(const Circle &o, pt q) {
    using namespace circles_detail;
    pt v = q - o.c;
    double d2 = norm(v), r2 = o.r * o.r;
    if (d2 < r2 - EPS) return {};
    if (d2 < r2 + EPS) return {q};
    double l = r2 / d2, h = sqrt(max(0.0, r2 * (d2 - r2))) / d2;
    pt base = o.c + v * l, perp = pt(-v.imag(), v.real()) * h;
    return {base + perp, base - perp};
}

// common tangent lines as (touch point on o1, touch point on o2)
vector<pair<pt, pt>> tangents(const Circle &o1, const Circle &o2, bool inner) {
    using namespace circles_detail;
    double r1 = o1.r, r2 = inner ? -o2.r : o2.r;
    pt d = o2.c - o1.c;
    double dr = r1 - r2, d2 = norm(d), h2 = d2 - dr * dr;
    if (d2 < EPS || h2 < -EPS) return {};
    h2 = max(0.0, h2);
    vector<pair<pt, pt>> out;
    for (double s : {-1.0, 1.0}) {
        pt v = (d * dr + pt(-d.imag(), d.real()) * sqrt(h2) * s) / d2;
        out.push_back({o1.c + v * r1, o2.c + v * r2});
    }
    if (h2 < EPS) out.pop_back();
    return out;
}

// circle through a, b, c; Circle(a, 0) when they are collinear
Circle circumcircle(pt a, pt b, pt c) {
    using namespace circles_detail;
    pt ba = b - a, ca = c - a;
    double d = 2 * cross(ba, ca);
    if (fabs(d) < EPS) return Circle(a, 0);
    pt cen = a + pt(norm(ba) * ca.imag() - norm(ca) * ba.imag(),
                    norm(ca) * ba.real() - norm(ba) * ca.real()) / d;
    return Circle(cen, abs(cen - a));
}

// largest circle inside triangle a, b, c
Circle incircle(pt a, pt b, pt c) {
    using namespace circles_detail;
    double la = abs(b - c), lb = abs(c - a), lc = abs(a - b), s = la + lb + lc;
    if (s < EPS) return Circle(a, 0);
    pt cen = (a * la + b * lb + c * lc) / s;
    return Circle(cen, fabs(cross(b - a, c - a)) / s);
}

Circle min_enclosing_circle(vector<pt> p) {
    static mt19937 rng(20260817);
    shuffle(p.begin(), p.end(), rng);
    int n = p.size();
    if (n == 0) return Circle();
    auto has = [](const Circle &o, pt q) { return abs(q - o.c) <= o.r + 1e-7; };
    Circle o(p[0], 0);
    for (int i = 1; i < n; i++) {
        if (has(o, p[i])) continue;
        o = Circle(p[i], 0);
        for (int j = 0; j < i; j++) {
            if (has(o, p[j])) continue;
            o = Circle((p[i] + p[j]) / 2.0, abs(p[i] - p[j]) / 2);
            for (int k = 0; k < j; k++)
                if (!has(o, p[k])) o = circumcircle(p[i], p[j], p[k]);
        }
    }
    return o;
}
