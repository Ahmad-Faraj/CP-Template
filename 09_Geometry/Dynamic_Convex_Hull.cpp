// Dynamic Convex Hull: insert points online; ask "is q inside the hull", max dot product, area.
// Use when: points arrive one by one and queries interleave: "is this point inside the convex
// hull of the points so far" (CF 70D), "max a*x + b*y over the points so far", running hull area.
// Usage: Dynamic_Convex_Hull h;
//        h.add(PT(x, y));          // insert a point (no-op if it is inside or on the hull)
//        h.contains(PT(x, y));     // true if inside OR on the boundary
//        h.max_dot(PT(a, b));      // max over all inserted points of a*x + b*y (ll)
//        h.area2();                // twice the hull area (ll, exact)
//        h.points();               // hull vertices, counter-clockwise, no collinear points
// Handles: duplicates, collinear inserts, vertical / horizontal hulls, a single point, empty
//          hull (contains false, area 0, max_dot LLONG_MIN).
// Time: add O(log n) amortized | contains O(log n) | max_dot O(log n) | points O(h)
// Indexing: none
// Note: exact for |coordinates| <= 1e9 and |a|, |b| <= 1e9. Insert-only (no deletions).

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

struct Dynamic_Convex_Hull {
    struct Upper { // upper hull, one point per x, strictly right turns
        struct Node {
            PT p;
            mutable PT nxt;
            mutable bool has_next = false;
        };
        struct Dir {
            ll a, b;
        };
        struct Cmp {
            using is_transparent = void;
            bool operator()(const Node &u, const Node &v) const { return u.p.x < v.p.x; }
            bool operator()(const Node &u, const Dir &d) const { // still increasing towards next
                return u.has_next &&
                       (__int128)d.a * (u.nxt.x - u.p.x) + (__int128)d.b * (u.nxt.y - u.p.y) > 0;
            }
        };
        using It = set<Node, Cmp>::iterator;
        set<Node, Cmp> s;
        __int128 sum = 0; // sum of cross(p_i, p_{i+1}) along the chain

        void relink(It it) {
            auto nx = next(it);
            it->has_next = nx != s.end();
            if (it->has_next) it->nxt = nx->p;
        }
        void change(It it, int sg) { // sg = +1 after insert, -1 before erase
            bool hp = it != s.begin(), hn = next(it) != s.end();
            __int128 d = 0;
            if (hp) d += cross(prev(it)->p, it->p);
            if (hn) d += cross(it->p, next(it)->p);
            if (hp && hn) d -= cross(prev(it)->p, next(it)->p);
            sum += sg * d;
        }
        void erase(It it) {
            change(it, -1);
            bool hp = it != s.begin();
            It pv = hp ? prev(it) : it;
            s.erase(it);
            if (hp) relink(pv);
        }
        bool under(PT q) const { // on or below the chain, within its x-range
            auto it = s.lower_bound(Node{PT(q.x, LLONG_MIN), PT(), false});
            if (it == s.end()) return false;
            if (it->p.x == q.x) return q.y <= it->p.y;
            if (it == s.begin()) return false;
            return cross(prev(it)->p, it->p, q) <= 0;
        }
        void add(PT q) {
            if (under(q)) return;
            auto same = s.find(Node{q, PT(), false});
            if (same != s.end()) erase(same);
            It it = s.insert(Node{q, PT(), false}).first;
            change(it, +1);
            while (next(it) != s.end() && next(next(it)) != s.end() &&
                   cross(q, next(it)->p, next(next(it))->p) >= 0)
                erase(next(it));
            while (it != s.begin() && prev(it) != s.begin() &&
                   cross(prev(prev(it))->p, prev(it)->p, q) >= 0)
                erase(prev(it));
            relink(it);
            if (it != s.begin()) relink(prev(it));
        }
        ll max_dot(ll a, ll b) const { // needs b >= 0
            auto it = s.lower_bound(Dir{a, b});
            return a * it->p.x + b * it->p.y;
        }
    } up, lo; // lo stores the NEGATED points (its upper hull = our lower hull)

    void add(PT p) { up.add(p), lo.add(PT(-p.x, -p.y)); }
    bool contains(PT p) const { return up.under(p) && lo.under(PT(-p.x, -p.y)); }
    ll max_dot(PT v) const {
        if (up.s.empty()) return LLONG_MIN;
        return v.y >= 0 ? up.max_dot(v.x, v.y) : lo.max_dot(-v.x, -v.y);
    }
    ll area2() const {
        if (up.s.empty()) return 0;
        PT u1 = up.s.begin()->p, uk = prev(up.s.end())->p;
        PT w1 = lo.s.begin()->p, wm = prev(lo.s.end())->p;
        __int128 t = up.sum + lo.sum + cross(uk, PT(-w1.x, -w1.y)) + cross(PT(-wm.x, -wm.y), u1);
        return (ll)(-t);
    }
    vector<PT> points() const {
        vector<PT> res;
        for (auto it = lo.s.rbegin(); it != lo.s.rend(); ++it)
            res.push_back(PT(-it->p.x, -it->p.y));
        for (auto it = up.s.rbegin(); it != up.s.rend(); ++it)
            if (res.empty() || !(res.back() == it->p)) res.push_back(it->p);
        if (res.size() > 1 && res.back() == res.front()) res.pop_back();
        return res;
    }
};
