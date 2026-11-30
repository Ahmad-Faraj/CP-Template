// Use when: integer points inside / on a lattice polygon, A = I + B/2 - 1 (CSES 2193)
// Usage: area2(poly) = 2 * area (>= 0); boundary_points(poly); interior_points(poly)
//        lattice_on_segment(a, b) counts both ends · simple polygon, last != first
// Note: |coordinates| <= 1e9.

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
