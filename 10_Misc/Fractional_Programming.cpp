// Use when:
//   - maximize (sum of a) / (sum of b) over a choice: "best average", "max profit per unit time"
//   - "pick exactly k items maximizing sum a / sum b": best_ratio_k(a, b, k)
//   - best mean cycle / path / subtree: answer >= x  <=>  best choice of sum(a - x b) >= 0
// Usage: ratio = max_ratio(lo, hi, [&](double x) { return best sum of (a_i - x b_i); });
//        best(x) runs your usual DP / greedy / shortest path with weights a - x b.
// Note: needs every b > 0 in a valid choice. Minimize: maximize -a / b and negate.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class F> double max_ratio(double lo, double hi, F best, int iters = 100) {
    for (int it = 0; it < iters; it++) { // answer >= mid  <=>  best(mid) >= 0
        double mid = (lo + hi) / 2;
        (best(mid) >= 0 ? lo : hi) = mid;
    }
    return lo;
}

double best_ratio_k(const vector<ll> &a, const vector<ll> &b, int k) { // exactly k items
    ll A = 0, mb = *min_element(b.begin(), b.end());
    for (ll x : a) A = max(A, llabs(x));
    double H = (double)A / mb + 1;
    return max_ratio(-H, H, [&](double x) {
        vector<double> c(a.size());
        for (size_t i = 0; i < a.size(); i++) c[i] = a[i] - x * b[i];
        nth_element(c.begin(), c.begin() + k - 1, c.end(), greater<double>());
        return accumulate(c.begin(), c.begin() + k, 0.0);
    });
}
