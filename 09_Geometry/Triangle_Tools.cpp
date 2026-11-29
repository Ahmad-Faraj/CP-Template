// Triangle Tools: everything about one triangle: validity, side / angle type, area (cross, Heron),
//           angles from sides, centroid, circumcenter, incenter, orthocenter, third vertex.
// Use when: "is it a valid / right / obtuse / isosceles triangle", "area from three sides",
//           "find the point at distance a from P and b from Q", triangle centres and radii.
// Usage: using T = Triangle_Tools;  using P = T::P;   // P = complex<long double>
//        T::valid(a, b, c);  T::side_type(a, b, c);   // 0 scalene, 1 isosceles, 2 equilateral
//        T::angle_type(a2, b2, c2);  // squared sides, exact: 0 acute, 1 right, 2 obtuse
//        T::heron(a, b, c);  T::area(A, B, C);  T::angle_from_sides(a, b, c);  // angle opposite a
//        T::side_from_angle(b, c, A);                 // law of cosines, A in radians
//        T::centroid(A, B, C);  T::circumcenter(A, B, C);  T::circumradius(A, B, C);
//        T::incenter(A, B, C);  T::inradius(A, B, C);  T::orthocenter(A, B, C);
//        T::third_vertex(Pp, a, Q, b);  // points X with |XP| = a, |XQ| = b (0, 1 or 2 of them)
// Handles: degenerate triangles (valid() false, heron 0), tangent case in third_vertex, sides in
//          any order, integer sides for the exact classifiers.
// Time: O(1) each
// Indexing: side a is opposite vertex A (a = |BC|), b = |CA|, c = |AB|
// Note: circumcenter / orthocenter divide by the doubled area: check collinear points first.
//       EPS = 1e-12 (relative to values of size ~1). Exact classifiers take long long.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Triangle_Tools {
    using ld = long double;
    using P = complex<ld>;
    static constexpr ld EPS = 1e-12L;

    // ---- from side lengths ----
    template <class T> static bool valid(T a, T b, T c) { // strict: non-degenerate
        return a > 0 && b > 0 && c > 0 && a + b > c && b + c > a && a + c > b;
    }
    static int side_type(ll a, ll b, ll c) {
        if (a == b && b == c) return 2;
        return (a == b || b == c || a == c) ? 1 : 0;
    }
    static int angle_type(ll a2, ll b2, ll c2) { // squared sides
        ll mx = max({a2, b2, c2}), rest = a2 + b2 + c2 - mx;
        return mx < rest ? 0 : mx == rest ? 1 : 2;
    }
    static ld heron(ld a, ld b, ld c) { // stable form
        array<ld, 3> s = {a, b, c};
        sort(s.rbegin(), s.rend());
        a = s[0], b = s[1], c = s[2];
        ld v = (a + (b + c)) * (c - (a - b)) * (c + (a - b)) * (a + (b - c));
        return v <= 0 ? 0 : sqrtl(v) / 4;
    }
    static ld angle_from_sides(ld a, ld b, ld c) { // angle opposite a, radians
        ld v = (b * b + c * c - a * a) / (2 * b * c);
        return acosl(max((ld)-1, min((ld)1, v)));
    }
    static ld side_from_angle(ld b, ld c, ld A) { // side opposite angle A between b and c
        return sqrtl(b * b + c * c - 2 * b * c * cosl(A));
    }

    // ---- from vertices ----
    static ld cross(P a, P b) { return (conj(a) * b).imag(); }
    static ld area(P A, P B, P C) { return fabsl(cross(B - A, C - A)) / 2; }
    static P centroid(P A, P B, P C) { return (A + B + C) / (ld)3; }
    static P circumcenter(P A, P B, P C) {
        P b = B - A, c = C - A;
        return A + (b * norm(c) - c * norm(b)) / (b * conj(c) - conj(b) * c);
    }
    static ld circumradius(P A, P B, P C) { return abs(circumcenter(A, B, C) - A); }
    static P incenter(P A, P B, P C) {
        ld a = abs(B - C), b = abs(C - A), c = abs(A - B);
        return (A * a + B * b + C * c) / (a + b + c);
    }
    static ld inradius(P A, P B, P C) {
        return 2 * area(A, B, C) / (abs(B - C) + abs(C - A) + abs(A - B));
    }
    static P orthocenter(P A, P B, P C) { return A + B + C - (ld)2 * circumcenter(A, B, C); }

    static vector<P> third_vertex(P p, ld a, P q, ld b) {
        ld d = abs(q - p);
        if (d < EPS) return {};                  // same centre: none or infinitely many
        if (a + b < d - EPS || fabsl(a - b) > d + EPS) return {};
        ld x = (a * a - b * b + d * d) / (2 * d), h2 = a * a - x * x;
        P u = (q - p) / d, base = p + u * x;
        if (h2 <= EPS * max((ld)1, a * a)) return {base};
        ld h = sqrtl(h2);
        P perp = u * P(0, 1);
        return {base + perp * h, base - perp * h};
    }
};
