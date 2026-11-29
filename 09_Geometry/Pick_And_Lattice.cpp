// Pick And Lattice: exact twice-area, lattice points on the boundary / inside a lattice polygon.
// Use when: "how many integer points lie strictly inside / on the polygon", grid points on a
//           segment, polygon area with integer vertices (exact, print area2 / 2).
// Usage: ll A2 = area2(poly);          // twice the area, always >= 0
//        ll B = boundary_points(poly); ll I = interior_points(poly); // Pick: A = I + B/2 - 1
//        ll k = lattice_on_segment(a, b);   // includes both endpoints
// Handles: either orientation, collinear vertices, degenerate segment a == b (k = 1).
// Time: O(n log C)
// Indexing: poly = vertices of a SIMPLE polygon in order, last != first
// Note: |coordinates| <= 1e9 keeps area2 inside long long. Area = area2 / 2 (".5" when odd).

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

ll area2(const vector<PT> &p) {
    ll s = 0;
    for (size_t i = 0; i < p.size(); i++) s += cross(p[i], p[(i + 1) % p.size()]);
    return llabs(s);
}

ll lattice_on_segment(PT a, PT b) { return gcd(llabs(a.x - b.x), llabs(a.y - b.y)) + 1; }

ll boundary_points(const vector<PT> &p) {
    ll b = 0;
    for (size_t i = 0; i < p.size(); i++) b += lattice_on_segment(p[i], p[(i + 1) % p.size()]) - 1;
    return b;
}

ll interior_points(const vector<PT> &p) { return (area2(p) - boundary_points(p) + 2) / 2; }
