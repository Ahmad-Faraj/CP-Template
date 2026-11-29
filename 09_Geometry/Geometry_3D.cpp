// Geometry 3D: 3D points (dot, cross, triple product), planes, lines, distances, intersections,
// and the 3D convex hull (faces, volume, surface area).
// Use when: points/segments in space, "distance from a point to a plane / line", "where does the
// line hit the plane", "distance between two skew lines", "volume / surface area of the convex
// hull of n points in 3D", "is the point inside the polyhedron".
// Usage: P3 a(x, y, z); dot(a, b); cross(a, b); triple(a, b, c); norm(a); dist(a, b);
//        Plane pl(a, b, c);  pl.side(p); pl.dist(p); pl.proj(p);      // Plane(normal, point) too
//        Line3 ln(a, b);     ln.dist(p); ln.proj(p);
//        P3 x; bool ok = line_plane(ln, pl, x);   // false if parallel
//        line_line_dist(l1, l2); closest_on_first(l1, l2); seg_point_dist(a, b, p);
//        Hull_3D h(pts);  h.faces (each {a, b, c} indexes pts, CCW seen from OUTSIDE);
//        h.volume(); h.area(); h.contains(p)
// Handles: hull with duplicate / coplanar / collinear input points (coplanar faces come back
//          triangulated); fewer than 4 points or all coplanar -> no faces, volume 0, area 0.
// Time: everything O(1) except Hull_3D O(n^2)
// Indexing: 0-based indices into the input vector
// Note: doubles with EPS_3D = 1e-9 absolute: keep |coordinates| <= ~1e4 (or scale EPS).
//       Hull_3D uses an n x n int32_t table: n <= ~3000. Plane side() > 0 is the normal's side,
//       and Plane(a, b, c)'s normal is cross(b - a, c - a).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const double EPS_3D = 1e-9;

struct P3 {
    double x = 0, y = 0, z = 0;
    P3() {}
    P3(double x, double y, double z) : x(x), y(y), z(z) {}
    P3 operator+(const P3 &o) const { return P3(x + o.x, y + o.y, z + o.z); }
    P3 operator-(const P3 &o) const { return P3(x - o.x, y - o.y, z - o.z); }
    P3 operator*(double k) const { return P3(x * k, y * k, z * k); }
    P3 operator/(double k) const { return P3(x / k, y / k, z / k); }
};
double dot(P3 a, P3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
P3 cross(P3 a, P3 b) {
    return P3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
double triple(P3 a, P3 b, P3 c) { return dot(a, cross(b, c)); } // 6 * signed tetra volume (0,a,b,c)
double norm(P3 a) { return sqrt(dot(a, a)); }
double dist(P3 a, P3 b) { return norm(a - b); }
P3 unit(P3 a) { return a / norm(a); }
// > 0 if s is on the side cross(q - p, r - p) points to
double orient(P3 p, P3 q, P3 r, P3 s) { return triple(q - p, r - p, s - p); }

struct Plane {
    P3 n;     // normal (not necessarily unit)
    double d; // points x with dot(n, x) = d
    Plane(P3 n, double d) : n(n), d(d) {}
    Plane(P3 n, P3 p) : n(n), d(dot(n, p)) {}
    Plane(P3 a, P3 b, P3 c) : Plane(cross(b - a, c - a), a) {} // a, b, c not collinear
    double side(P3 p) const { return dot(n, p) - d; }
    double dist(P3 p) const { return fabs(side(p)) / norm(n); }
    P3 proj(P3 p) const { return p - n * (side(p) / dot(n, n)); }
    P3 refl(P3 p) const { return p - n * (2 * side(p) / dot(n, n)); }
};

struct Line3 {
    P3 o, d; // points o + t * d
    Line3(P3 a, P3 b) : o(a), d(b - a) {} // a != b
    double dist(P3 p) const { return norm(cross(d, p - o)) / norm(d); }
    P3 proj(P3 p) const { return o + d * (dot(d, p - o) / dot(d, d)); }
};

bool line_plane(const Line3 &l, const Plane &p, P3 &out) {
    double den = dot(l.d, p.n);
    if (fabs(den) < EPS_3D) return false; // parallel (or inside the plane)
    out = l.o - l.d * (p.side(l.o) / den);
    return true;
}
double line_line_dist(const Line3 &a, const Line3 &b) {
    P3 n = cross(a.d, b.d);
    if (norm(n) < EPS_3D) return a.dist(b.o); // parallel
    return fabs(dot(b.o - a.o, n)) / norm(n);
}
P3 closest_on_first(const Line3 &a, const Line3 &b) { // point of a closest to b (not parallel)
    P3 n2 = cross(b.d, cross(a.d, b.d));
    return a.o + a.d * (dot(b.o - a.o, n2) / dot(a.d, n2));
}
double seg_point_dist(P3 a, P3 b, P3 p) {
    P3 d = b - a;
    double L = dot(d, d);
    if (L < EPS_3D) return dist(a, p);
    double t = max(0.0, min(1.0, dot(p - a, d) / L));
    return dist(a + d * t, p);
}

struct Hull_3D {
    struct Face {
        int a, b, c;
    };
    vector<P3> P;
    vector<Face> faces;

    Hull_3D(const vector<P3> &pts) : P(pts) { build(); }

    double volume() const {
        double v = 0;
        for (auto &f : faces) v += triple(P[f.a], P[f.b], P[f.c]);
        return fabs(v) / 6;
    }
    double area() const {
        double s = 0;
        for (auto &f : faces) s += norm(cross(P[f.b] - P[f.a], P[f.c] - P[f.a]));
        return s / 2;
    }
    bool contains(P3 q) const { // inside or on the surface; false when there are no faces
        if (faces.empty()) return false;
        for (auto &f : faces)
            if (orient(P[f.a], P[f.b], P[f.c], q) > EPS_3D) return false;
        return true;
    }

  private:
    struct F {
        int a, b, c;
        bool ok;
    };
    vector<F> fs;
    vector<vector<int32_t>> g; // g[u][v] = face holding directed edge u -> v
    vector<P3> Q;              // working copy, Q[i] = P[id[i]]

    double vis(const P3 &p, const F &f) const { return orient(Q[f.a], Q[f.b], Q[f.c], p); }
    void deal(int p, int a, int b) {
        int f = g[a][b];
        if (!fs[f].ok) return;
        if (vis(Q[p], fs[f]) > EPS_3D) dfs(p, f);
        else {
            g[p][b] = g[a][p] = g[b][a] = fs.size();
            fs.push_back({b, a, p, true});
        }
    }
    void dfs(int p, int f) { // remove every face visible from Q[p]; recursion depth <= #faces
        fs[f].ok = false;
        F cur = fs[f];
        deal(p, cur.b, cur.a);
        deal(p, cur.c, cur.b);
        deal(p, cur.a, cur.c);
    }
    void build() {
        int n = P.size();
        if (n < 4) return;
        vector<int> id(n);
        iota(id.begin(), id.end(), 0);
        Q = P;
        auto sw = [&](int i, int j) { swap(Q[i], Q[j]), swap(id[i], id[j]); };
        int i;
        for (i = 1; i < n && dist(Q[0], Q[i]) <= EPS_3D; i++);
        if (i == n) return;
        sw(1, i);
        for (i = 2; i < n && norm(cross(Q[1] - Q[0], Q[i] - Q[0])) <= EPS_3D; i++);
        if (i == n) return;
        sw(2, i);
        for (i = 3; i < n && fabs(orient(Q[0], Q[1], Q[2], Q[i])) <= EPS_3D; i++);
        if (i == n) return;
        sw(3, i);
        g.assign(n, vector<int32_t>(n, 0));
        for (int k = 0; k < 4; k++) {
            F f{(k + 1) % 4, (k + 2) % 4, (k + 3) % 4, true};
            if (vis(Q[k], f) > 0) swap(f.b, f.c);
            g[f.a][f.b] = g[f.b][f.c] = g[f.c][f.a] = fs.size();
            fs.push_back(f);
        }
        for (int p = 4; p < n; p++)
            for (int j = 0; j < (int)fs.size(); j++)
                if (fs[j].ok && vis(Q[p], fs[j]) > EPS_3D) {
                    dfs(p, j);
                    break;
                }
        for (auto &f : fs)
            if (f.ok) faces.push_back({id[f.a], id[f.b], id[f.c]});
        fs.clear(), g.clear(), Q.clear();
    }
};
