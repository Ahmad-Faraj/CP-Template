// Example: Differentiation - AtCoder ABC279 D "Freefall" (https://atcoder.jp/contests/abc279/tasks/abc279_d)
// Task: minimise f(g) = B*g + A / sqrt(g + 1) over integers g >= 0 (A, B <= 1e18).
// Uses: first_derivative(f, x, h): binary search the sign change of f' (f is convex).
// Verified: PENDING atcoder abc279_d
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Differentiation.cpp"

void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}

void solve() {
    int A, B;
    cin >> A >> B;
    auto f = [&](double x) { return B * x + A / sqrt(x + 1); };
    // h must grow with x: the default 1e-6 vanishes next to x ~ 1e12 in a double
    double lo = 0, hi = 2e12;
    for (int it = 0; it < 200; it++) {
        double mid = (lo + hi) / 2;
        if (first_derivative(f, mid, max(1.0, mid) * 1e-6) < 0) lo = mid;
        else hi = mid;
    }
    long double best = 4e36;
    for (int g = max(0LL, (int)lo - 2); g <= (int)lo + 3; g++) // the integer optimum is near lo
        best = min(best, (long double)B * g + (long double)A / sqrtl(g + 1));
    cout << fixed << setprecision(10) << best << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
