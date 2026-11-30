// Use when:
//   - area of a region bounded by curves: integrate top(x) - bottom(x)
//   - volume of a solid of revolution: integrate pi * f(x)^2
//   - probability / expected value with a continuous density
// Note: f must be finite on all of [a, b] (both ends are used). n ~ 1e4 is enough for smooth f.

#include <bits/stdc++.h>
using namespace std;

template <class F> double simpson_integration(F f, double a, double b, int n = 1'000'000) {
    if (n % 2) n++;
    double h = (b - a) / n;
    double s = f(a) + f(b);
    for (int i = 1; i < n; ++i) s += f(a + h * i) * ((i & 1) ? 4.0 : 2.0);
    return s * (h / 3.0);
}
