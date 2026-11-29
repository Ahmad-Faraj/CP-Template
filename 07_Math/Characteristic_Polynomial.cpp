// Characteristic_Polynomial: det(x I - A) of an n x n matrix modulo a prime, as coefficients.
// Use when: "characteristic polynomial", eigenvalues mod p, det(A - t I) or det(t I + A) for many
//           t at once, Cayley-Hamilton (A^k via x^k mod char poly, with Poly_Ops::divmod).
// Usage: Characteristic_Polynomial cp(998244353);
//        vector<ll> c = cp.get(a);  // a = n rows of n entries; c has n + 1 entries
//        c[i] = coefficient of x^i, c[n] = 1, c[0] = (-1)^n det(A), c[n - 1] = -trace(A)
// Handles: entries outside [0, p) incl. negatives, zero / singular matrices, n = 0 (returns {1}).
// Time: O(n^3); n = 500 takes about 0.5 s.
// Indexing: 0-based; a[i][j] = row i, column j.
// Note: p must be prime and < 2^31 (products fit in long long). Matrix is taken by value.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Characteristic_Polynomial {
    ll p;
    Characteristic_Polynomial(ll mod) : p(mod) {}

    ll power(ll b, ll e) const {
        ll r = 1;
        for (b %= p; e > 0; e >>= 1, b = b * b % p)
            if (e & 1) r = r * b % p;
        return r;
    }

    vector<ll> get(vector<vector<ll>> a) const {
        int n = a.size();
        for (auto &row : a)
            for (ll &x : row) x = (x % p + p) % p;
        // 1) similarity transform to upper Hessenberg form (a[i][j] = 0 for i > j + 1)
        for (int col = 0; col + 2 < n; col++) {
            int piv = -1;
            for (int i = col + 1; i < n; i++)
                if (a[i][col]) {
                    piv = i;
                    break;
                }
            if (piv == -1) continue;
            if (piv != col + 1) {
                swap(a[piv], a[col + 1]);
                for (int i = 0; i < n; i++) swap(a[i][piv], a[i][col + 1]);
            }
            ll inv = power(a[col + 1][col], p - 2);
            for (int i = col + 2; i < n; i++) {
                if (!a[i][col]) continue;
                ll c = a[i][col] * inv % p;
                for (int j = 0; j < n; j++) a[i][j] = (a[i][j] - c * a[col + 1][j] % p + p) % p;
                for (int j = 0; j < n; j++) a[j][col + 1] = (a[j][col + 1] + c * a[j][i]) % p;
            }
        }
        // 2) P_{i+1} = (x - h_ii) P_i - sum_{j<i} h_ji * h_{j+1,j} ... h_{i,i-1} * P_j
        vector<vector<ll>> P(n + 1);
        P[0] = {1};
        for (int i = 0; i < n; i++) {
            vector<ll> &cur = P[i + 1];
            cur.assign(i + 2, 0);
            for (int k = 0; k <= i; k++) {
                cur[k + 1] = (cur[k + 1] + P[i][k]) % p;
                cur[k] = (cur[k] - a[i][i] * P[i][k] % p + p) % p;
            }
            ll t = 1;
            for (int j = i - 1; j >= 0; j--) {
                t = t * a[j + 1][j] % p;
                if (!t) break;
                ll c = a[j][i] * t % p;
                if (!c) continue;
                for (int k = 0; k <= j; k++) cur[k] = (cur[k] - c * P[j][k] % p + p) % p;
            }
        }
        return P[n];
    }
};
