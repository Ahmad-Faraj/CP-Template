// Use when: peel the convex hull again and again: layer of each point, number of layers
// Usage: auto layer = onion_layers(pts, with_edges = true); layer[i] (0 = outer) for pts[i]
//        with_edges = false: only hull VERTICES peel, points on hull edges stay
// Time: O(n^2), n up to ~5000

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

vector<int> onion_layers(const vector<PT> &pts, bool with_edges = true) {
    int n = pts.size();
    vector<int> layer(n, -1), alive(n);
    iota(alive.begin(), alive.end(), 0);
    sort(alive.begin(), alive.end(), [&](int a, int b) { return pts[a] < pts[b]; });
    for (int cur = 0; !alive.empty(); cur++) {
        // strict hull (monotone chain) of the alive points, as indices
        int s = alive.size(), k = 0;
        vector<int> h(2 * s + 1);
        for (int i = 0; i < s; i++) {
            while (k >= 2 && cross(pts[h[k - 2]], pts[h[k - 1]], pts[alive[i]]) <= 0) k--;
            h[k++] = alive[i];
        }
        for (int i = s - 2, lo = k + 1; i >= 0; i--) {
            while (k >= lo && cross(pts[h[k - 2]], pts[h[k - 1]], pts[alive[i]]) <= 0) k--;
            h[k++] = alive[i];
        }
        if (k > 1) k--; // the last vertex repeats the first
        h.resize(k);
        vector<int> rest;
        for (int id : alive) {
            PT p = pts[id];
            bool peel = false;
            for (int j = 0; j < k && !peel; j++) {
                PT a = pts[h[j]], b = pts[h[(j + 1) % k]];
                if (p == a) peel = true;
                else if (with_edges && cross(a, b, p) == 0 && dot(p - a, p - b) <= 0) peel = true;
            }
            if (peel) layer[id] = cur;
            else rest.push_back(id);
        }
        alive = rest;
    }
    return layer;
}
