// Use when: f falls then rises (or the reverse) on [lo, hi]: best meeting point / time / speed.
// Usage: ternary_min(lo, hi, f) (also _max, _real, golden_* when f is slow) · inclusive [lo, hi]
// Note: a flat stretch away from the optimum or two dips give a wrong answer silently.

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
