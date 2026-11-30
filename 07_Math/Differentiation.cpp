// Use when: f'(x) or f''(x) of a function you can only evaluate (Newton steps, flat points).
// Usage: first_derivative(f, x);  second_derivative(f, x);   // f = [](double x) { ... }
// Note: h = 1e-6 (1st), 1e-4 (2nd): error ~1e-7 |f'| + 1e-9 |f| (1st), ~1e-5 |f''| (2nd).

#include <bits/stdc++.h>
using namespace std;

template <class F> double first_derivative(F f, double x, double h = 1e-6) {
    return (f(x + h) - f(x - h)) / (2.0 * h);
}

template <class F> double second_derivative(F f, double x, double h = 1e-4) {
    return (f(x + h) - 2.0 * f(x) + f(x - h)) / (h * h);
}
