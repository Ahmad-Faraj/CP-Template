// Thomas Algorithm: solve a tridiagonal linear system a[i] x[i-1] + b[i] x[i] + c[i] x[i+1] = d[i].
// Use when: "each unknown depends only on its two neighbours", random walk on a line / path
//           expected values (E[i] = p E[i-1] + q E[i+1] + 1), 1D heat / spline equations.
// Usage: vector<long double> x = Thomas_Algorithm::solve(a, b, c, d);         // reals
//        vector<ll> x = Thomas_Algorithm::solve_mod(a, b, c, d, 998244353);  // mod a prime
//        // all four vectors have size n; a[0] and c[n-1] are ignored (treated as 0)
// Handles: n = 1, n = 0 (empty), entries outside [0, p) incl. negatives (mod version).
//          Returns {} when a pivot becomes 0 (singular, or needs pivoting: use Gaussian).
// Time: O(n) (mod version O(n log p) for the inverses)
// Indexing: 0-based, row i couples x[i-1], x[i], x[i+1]
// Note: reals are stable when |b[i]| >= |a[i]| + |c[i]| (diagonally dominant). Without that a
//       zero/tiny pivot can appear although the system is solvable. solve_mod needs p prime < 2^31.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Thomas_Algorithm {
    using ld = long double;

    static vector<ld> solve(vector<ld> a, vector<ld> b, vector<ld> c, vector<ld> d) {
        int n = b.size();
        if (n == 0) return {};
        a[0] = 0, c[n - 1] = 0;
        for (int i = 1; i < n; i++) { // eliminate a[i] using row i - 1
            if (fabsl(b[i - 1]) < 1e-18L) return {};
            ld m = a[i] / b[i - 1];
            b[i] -= m * c[i - 1];
            d[i] -= m * d[i - 1];
        }
        if (fabsl(b[n - 1]) < 1e-18L) return {};
        vector<ld> x(n);
        x[n - 1] = d[n - 1] / b[n - 1];
        for (int i = n - 2; i >= 0; i--) x[i] = (d[i] - c[i] * x[i + 1]) / b[i];
        return x;
    }

    static ll power_mod(ll b, ll e, ll p) {
        ll r = 1 % p;
        for (b %= p; e; e >>= 1, b = b * b % p)
            if (e & 1) r = r * b % p;
        return r;
    }

    static vector<ll> solve_mod(vector<ll> a, vector<ll> b, vector<ll> c, vector<ll> d, ll p) {
        int n = b.size();
        if (n == 0) return {};
        auto fix = [&](vector<ll> &v) {
            for (ll &x : v) x = (x % p + p) % p;
        };
        fix(a), fix(b), fix(c), fix(d);
        a[0] = 0, c[n - 1] = 0;
        for (int i = 1; i < n; i++) {
            if (b[i - 1] == 0) return {};
            ll m = a[i] * power_mod(b[i - 1], p - 2, p) % p;
            b[i] = ((b[i] - m * c[i - 1]) % p + p) % p;
            d[i] = ((d[i] - m * d[i - 1]) % p + p) % p;
        }
        if (b[n - 1] == 0) return {};
        vector<ll> x(n);
        x[n - 1] = d[n - 1] * power_mod(b[n - 1], p - 2, p) % p;
        for (int i = n - 2; i >= 0; i--)
            x[i] = ((d[i] - c[i] * x[i + 1]) % p + p) % p * power_mod(b[i], p - 2, p) % p;
        return x;
    }
};
