// Convex Polygon Tools: point in convex polygon O(log n), diameter and minimum width (rotating
// calipers), Minkowski sum, and cutting a polygon by a line.
// Use when: many "is the point inside the convex fence" queries, "farthest pair of points",
//           "narrowest slit the polygon fits through", "sum/difference of two convex shapes" (A - B
//           touches the origin <=> the shapes touch), "the part of the polygon left of a line".
// Usage: int s = in_convex(h, q);          // 2 inside, 1 on the border, 0 outside
//        ll d2 = diameter2(h);              // squared farthest-pair distance, exact
//        long double w = min_width(h);
//        vector<PT> m = minkowski_sum(A, B);
//        vector<PTD> c = cut_polygon(poly, a, b); long double s = area(c);  // keeps LEFT of a -> b
// Handles: in_convex for n = 1, 2; diameter2 / min_width for n <= 2; Minkowski with points or
//          segments; cut that removes everything (empty) or nothing.
// Time: in_convex O(log n) | diameter2, min_width O(n) | minkowski_sum O(n + m) | cut O(n)
// Indexing: h, A, B = convex, counter-clockwise, NO three collinear vertices (Convex_Hull_2 output)
// Note: |coordinates| <= 1e9 keeps crosses inside long long (Minkowski sums: <= 5e8 each).
//       Convex hull of the points first: diameter of a point set = diameter2(convex hull).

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

struct PTD {
    long double x, y;
};

int sgn_ll(ll v) { return (v > 0) - (v < 0); }

bool on_segment_ll(PT a, PT b, PT q) {
    return cross(a, b, q) == 0 && min(a.x, b.x) <= q.x && q.x <= max(a.x, b.x) &&
           min(a.y, b.y) <= q.y && q.y <= max(a.y, b.y);
}

// 2 strictly inside, 1 on the border, 0 outside
int in_convex(const vector<PT> &h, PT q) {
    int n = h.size();
    if (n == 0) return 0;
    if (n == 1) return h[0] == q ? 1 : 0;
    if (n == 2) return on_segment_ll(h[0], h[1], q) ? 1 : 0;
    int a = sgn_ll(cross(h[0], h[1], q)), b = sgn_ll(cross(h[0], h[n - 1], q));
    if (a < 0 || b > 0) return 0;
    int l = 1, r = n - 1;
    while (l + 1 < r) {
        int m = (l + r) / 2;
        if (cross(h[0], h[m], q) >= 0) l = m;
        else r = m;
    }
    int k = sgn_ll(cross(h[l], h[r], q));
    if (k < 0) return 0;
    if (k == 0) return 1;
    if (l == 1 && a == 0) return 1;
    if (r == n - 1 && b == 0) return 1;
    return 2;
}

ll diameter2(const vector<PT> &h) {
    int n = h.size();
    if (n <= 1) return 0;
    if (n == 2) return norm2(h[0] - h[1]);
    ll best = 0;
    for (int i = 0, j = 1; i < n; i++) {
        while (cross(h[(i + 1) % n] - h[i], h[(j + 1) % n] - h[j]) >= 0) {
            best = max(best, norm2(h[i] - h[j]));
            j = (j + 1) % n;
        }
        best = max(best, norm2(h[i] - h[j]));
    }
    return best;
}

// smallest distance between two parallel lines that enclose the polygon
long double min_width(const vector<PT> &h) {
    int n = h.size();
    if (n <= 2) return 0;
    long double best = 1e30L;
    for (int i = 0, j = 1; i < n; i++) {
        PT e = h[(i + 1) % n] - h[i];
        while (cross(e, h[(j + 1) % n] - h[j]) >= 0) j = (j + 1) % n;
        best = min(best, (long double)cross(e, h[j] - h[i]) / sqrtl((long double)norm2(e)));
    }
    return best;
}

// convex, counter-clockwise; may keep collinear vertices
vector<PT> minkowski_sum(vector<PT> A, vector<PT> B) {
    auto lowest_first = [](vector<PT> &p) {
        int pos = 0;
        for (int i = 1; i < (int)p.size(); i++)
            if (p[i].y < p[pos].y || (p[i].y == p[pos].y && p[i].x < p[pos].x)) pos = i;
        rotate(p.begin(), p.begin() + pos, p.end());
    };
    if (A.empty() || B.empty()) return {};
    lowest_first(A), lowest_first(B);
    int n = A.size(), m = B.size();
    A.push_back(A[0]), A.push_back(A[1 % n]);
    B.push_back(B[0]), B.push_back(B[1 % m]);
    vector<PT> res;
    int i = 0, j = 0;
    while (i < n || j < m) {
        res.push_back(A[i] + B[j]);
        ll c = cross(A[i + 1] - A[i], B[j + 1] - B[j]);
        if (c >= 0 && i < n) i++;
        if (c <= 0 && j < m) j++;
    }
    return res;
}

// part of a convex polygon (any orientation) on the LEFT of the directed line a -> b, borders kept
vector<PTD> cut_polygon(const vector<PT> &p, PT a, PT b) {
    vector<PTD> res;
    int n = p.size();
    for (int i = 0; i < n; i++) {
        PT u = p[i], v = p[(i + 1) % n];
        ll cu = cross(a, b, u), cv = cross(a, b, v);
        if (cu >= 0) res.push_back({(long double)u.x, (long double)u.y});
        if ((cu > 0 && cv < 0) || (cu < 0 && cv > 0)) {
            long double t = (long double)cu / ((long double)cu - cv);
            res.push_back({u.x + (v.x - u.x) * t, u.y + (v.y - u.y) * t});
        }
    }
    return res;
}

long double area(const vector<PTD> &p) {
    long double s = 0;
    for (size_t i = 0; i < p.size(); i++) {
        const PTD &u = p[i], &v = p[(i + 1) % p.size()];
        s += u.x * v.y - u.y * v.x;
    }
    return fabsl(s) / 2;
}
