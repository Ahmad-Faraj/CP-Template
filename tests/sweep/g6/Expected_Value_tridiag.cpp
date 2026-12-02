#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Expected_Value.cpp"
mt19937_64 rng(13);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    for (int it = 0; it < 20000; it++) { // mod p: the answer must satisfy every equation
        ll p = rnd(0, 1) ? 1000000007 : 998244353;
        Expected_Value E(p);
        int n = rnd(0, 12);
        vector<ll> a(n), b(n), c(n), d(n);
        for (int i = 0; i < n; i++) a[i] = rnd(-5, 5), b[i] = rnd(-5, 5), c[i] = rnd(-5, 5), d[i] = rnd(-1e18, 1e18);
        auto x = E.tridiag(a, b, c, d);
        if (x.empty()) continue; // a zero pivot is allowed to give up
        assert((int)x.size() == n);
        for (int i = 0; i < n; i++) {
            ll s = E.mul(b[i], x[i]);
            if (i) s += E.mul(a[i], x[i - 1]);
            if (i + 1 < n) s += E.mul(c[i], x[i + 1]);
            assert(s % p == E.norm(d[i]));
        }
    }
    for (int it = 0; it < 2000; it++) { // symmetric walk on 0..m, absorbing ends: E[i] = i (m - i)
        int m = rnd(2, 3000), n = m - 1;
        vector<long double> a(n, -0.5L), b(n, 1), c(n, -0.5L), d(n, 1);
        auto x = tridiag_real(a, b, c, d);
        for (int i = 1; i <= n; i++) assert(fabsl(x[i - 1] - (long double)i * (m - i)) < 1e-6L * m * m);
        Expected_Value E;
        ll h = E.inv(2);
        vector<ll> A(n, E.norm(-h)), B(n, 1), C(n, E.norm(-h)), D(n, 1);
        auto y = E.tridiag(A, B, C, D);
        for (int i = 1; i <= n; i++) assert(y[i - 1] == i * (m - i) % 1000000007);
    }
    assert(tridiag_real({}, {}, {}, {}).empty() && Expected_Value().tridiag({}, {}, {}, {}).empty());
    int n = 1000000; // big walk, no stack / time trouble
    vector<long double> a(n, -0.5L), b(n, 1), c(n, -0.5L), d(n, 1);
    auto x = tridiag_real(a, b, c, d);
    assert(fabsl(x[0] - (long double)n) < 1e-3L * n);
    puts("Expected_Value tridiag OK");
}
