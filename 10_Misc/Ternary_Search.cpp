// Ternary Search: the argmin / argmax of a unimodal function over integers or reals.
// Use when: the cost first falls then rises (or the reverse): "minimise the total distance",
//           "best meeting point / time / speed", convex function of one parameter.
// Usage: ll x = ternary_min(lo, hi, [&](ll t) { return cost(t); });     // also ternary_max
//        double x = ternary_min_real(lo, hi, f);  ternary_max_real(lo, hi, f, iters);
//        double x = golden_min(lo, hi, f);        golden_max(lo, hi, f, iters);
// Handles: integer flat stretch AT the optimum (returns its left end), lo == hi, negative ranges.
// Not: flat stretches away from the optimum, two separate dips (no error, just a wrong answer).
// Time: integer O(log(hi - lo)) evaluations | real 2 * iters (default 200) | golden iters + 2
// Indexing: inclusive [lo, hi]
// Note: f is called with the value, so f can return ll, double, pair... anything with <.
//       golden_* calls f once per step: use it when f is expensive (default 100 steps).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// first x in [lo, hi] with f(x) <= f(x + 1), i.e. the leftmost minimum of a unimodal f
template <class F> ll ternary_min(ll lo, ll hi, F f) {
    while (lo < hi) {
        ll m = lo + (hi - lo) / 2;
        if (f(m) <= f(m + 1)) hi = m;
        else lo = m + 1;
    }
    return lo;
}

template <class F> ll ternary_max(ll lo, ll hi, F f) {
    while (lo < hi) {
        ll m = lo + (hi - lo) / 2;
        if (f(m) >= f(m + 1)) hi = m;
        else lo = m + 1;
    }
    return lo;
}

template <class F> double ternary_min_real(double lo, double hi, F f, int iters = 200) {
    for (int i = 0; i < iters; i++) {
        double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) hi = m2;
        else lo = m1;
    }
    return (lo + hi) / 2;
}

template <class F> double ternary_max_real(double lo, double hi, F f, int iters = 200) {
    for (int i = 0; i < iters; i++) {
        double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (f(m1) > f(m2)) hi = m2;
        else lo = m1;
    }
    return (lo + hi) / 2;
}

// golden section search: one new evaluation per step
template <class F> double golden_min(double lo, double hi, F f, int iters = 100) {
    const double r = (sqrt(5.0) - 1) / 2;
    double x1 = hi - r * (hi - lo), x2 = lo + r * (hi - lo);
    auto f1 = f(x1), f2 = f(x2);
    for (int i = 0; i < iters; i++) {
        if (f1 < f2) {
            hi = x2, x2 = x1, f2 = f1;
            x1 = hi - r * (hi - lo), f1 = f(x1);
        } else {
            lo = x1, x1 = x2, f1 = f2;
            x2 = lo + r * (hi - lo), f2 = f(x2);
        }
    }
    return (lo + hi) / 2;
}

template <class F> double golden_max(double lo, double hi, F f, int iters = 100) {
    return golden_min(lo, hi, [&](double x) { return -f(x); }, iters);
}
