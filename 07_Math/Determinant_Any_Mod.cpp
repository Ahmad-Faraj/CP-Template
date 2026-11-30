// Use when:
//   - number of spanning trees of a graph mod a composite m: det of (degree - adjacency)
//     with row and column 0 removed
//   - determinant of an integer matrix mod m, or a real matrix (volume, solvability)
// Note: det_mod: m up to ~4e18. det_real treats |pivot| < 1e-12 as zero.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Determinant_Any_Mod {
    static ll det_mod(vector<vector<ll>> a, ll m) {
        int n = a.size();
        for (auto &r : a)
            for (ll &x : r) x = (x % m + m) % m;
        ll det = 1 % m;
        bool neg = false;
        for (int col = 0; col < n; col++) {
            for (int i = col + 1; i < n; i++) { // gcd-style: make a[i][col] zero
                while (a[i][col] != 0) {
                    ll t = a[col][col] / a[i][col];
                    if (t)
                        for (int j = col; j < n; j++) {
                            __int128 v = ((__int128)a[col][j] - (__int128)t * a[i][j]) % m;
                            a[col][j] = (ll)(v < 0 ? v + m : v);
                        }
                    swap(a[col], a[i]);
                    neg = !neg;
                }
            }
            if (a[col][col] == 0) return 0;
            det = (ll)((__int128)det * a[col][col] % m);
        }
        if (neg && det) det = m - det;
        return det;
    }

    static long double det_real(vector<vector<long double>> a) {
        int n = a.size();
        long double det = 1;
        for (int col = 0; col < n; col++) {
            int piv = col;
            for (int i = col + 1; i < n; i++)
                if (fabsl(a[i][col]) > fabsl(a[piv][col])) piv = i;
            if (fabsl(a[piv][col]) < 1e-12L) return 0;
            if (piv != col) swap(a[piv], a[col]), det = -det;
            det *= a[col][col];
            for (int i = col + 1; i < n; i++) {
                long double f = a[i][col] / a[col][col];
                if (f != 0)
                    for (int j = col; j < n; j++) a[i][j] -= f * a[col][j];
            }
        }
        return det;
    }
};
