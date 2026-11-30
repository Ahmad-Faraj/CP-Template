// Use when: dp[i][x] = min_y dp[i-1][y] + |x - a_i| over all integer x, "make the array
// non-decreasing with min total |change|" (CSES 2132, CF 713C).
// Usage: add_const(c); add_abs(a); add_x_minus_a(a): += max(0, x - a); add_a_minus_x(a)
//        prefix_min(): f(x) = min_{y<=x} f(y); suffix_min(); shift(a): f(x) = f(x - a)
//        shift(a, b): f(x) = min_{x-b <= y <= x-a} f(y); get_min(); eval(x) O(n)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Slope_Trick {
    static constexpr ll INF = numeric_limits<ll>::max() / 4;
    ll min_f = 0, add_l = 0, add_r = 0;
    priority_queue<ll> L;                            // breakpoints left of the minimum
    priority_queue<ll, vector<ll>, greater<ll>> R;   // breakpoints right of the minimum

    void push_l(ll a) { L.push(a - add_l); }
    void push_r(ll a) { R.push(a - add_r); }
    ll top_l() const { return L.empty() ? -INF : L.top() + add_l; }
    ll top_r() const { return R.empty() ? INF : R.top() + add_r; }
    ll pop_l() { ll v = top_l(); if (!L.empty()) L.pop(); return v; }
    ll pop_r() { ll v = top_r(); if (!R.empty()) R.pop(); return v; }

    // ---- public API ----
    ll get_min() const { return min_f; }
    ll argmin_lo() const { return top_l(); }   // min is attained on [argmin_lo, argmin_hi]
    ll argmin_hi() const { return top_r(); }
    void add_const(ll c) { min_f += c; }
    void add_x_minus_a(ll a) {
        min_f += max(0LL, top_l() - a);
        push_l(a);
        push_r(pop_l());
    }
    void add_a_minus_x(ll a) {
        min_f += max(0LL, a - top_r());
        push_r(a);
        push_l(pop_r());
    }
    void add_abs(ll a) { add_x_minus_a(a), add_a_minus_x(a); }
    void prefix_min() { R = decltype(R)(); }
    void suffix_min() { L = decltype(L)(); }
    void shift(ll a, ll b) { assert(a <= b); add_l += a, add_r += b; }
    void shift(ll a) { shift(a, a); }
    ll eval(ll x) const {
        ll res = min_f;
        auto l = L;
        auto r = R;
        while (!l.empty()) res += max(0LL, l.top() + add_l - x), l.pop();
        while (!r.empty()) res += max(0LL, x - r.top() - add_r), r.pop();
        return res;
    }
};
