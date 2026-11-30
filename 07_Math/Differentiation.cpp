// Use when:
//   - Newton's method needs f'(x) and the formula is too messy to differentiate by hand
//   - find where a curve is flat (f'(x) = 0), or check if it bends up or down (sign of f'')
// Note: error ~1e-7 |f'| (1st), ~1e-5 |f''| (2nd): too rough for answers needing 1e-9.

#include <bits/stdc++.h>
using namespace std;

template <class F> double first_derivative(F f, double x, double h = 1e-6) {
    return (f(x + h) - f(x - h)) / (2.0 * h);
}

template <class F> double second_derivative(F f, double x, double h = 1e-4) {
    return (f(x + h) - 2.0 * f(x) + f(x - h)) / (h * h);
}
