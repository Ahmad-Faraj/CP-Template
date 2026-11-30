// Use when: max (or min) of lines y = k x + m, inserted and queried in any order (CF 631E).
// Usage: Line_Container hull;   // max      Line_Container hull(false);   // min
// Note: query on empty asserts. |k x + m| must fit in ll. Doubles: inf = 1/.0, div(a, b) = a / b.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct LC_Line {
    mutable ll k, m, p;
    bool operator<(const LC_Line& o) const { return k < o.k; }
    bool operator<(ll x) const { return p < x; }
};

struct Line_Container : multiset<LC_Line, less<>> {
    static const ll inf = LLONG_MAX;
    bool is_max;
    Line_Container(bool want_max = true) : is_max(want_max) {}

    ll div(ll a, ll b) { return a / b - ((a ^ b) < 0 && a % b); }   // floored division
    bool isect(iterator x, iterator y) {
        if (y == end()) return x->p = inf, 0;
        if (x->k == y->k) x->p = x->m > y->m ? inf : -inf;
        else x->p = div(y->m - x->m, x->k - y->k);
        return x->p >= y->p;
    }
    void add(ll k, ll m) {
        if (!is_max) k = -k, m = -m;
        auto z = insert({k, m, 0}), y = z++, x = y;
        while (isect(y, z)) z = erase(z);
        if (x != begin() && isect(--x, y)) isect(x, y = erase(y));
        while ((y = x) != begin() && (--x)->p >= y->p) isect(x, erase(y));
    }
    ll query(ll x) {
        assert(!empty());
        auto l = *lower_bound(x);
        ll v = l.k * x + l.m;
        return is_max ? v : -v;
    }
};
