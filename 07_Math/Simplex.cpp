// Use when:
//   - "maximize profit / minimize cost" with linear limits on real amounts (diet, mixing, flow)
//   - n, m up to a few hundred
// Usage: Simplex lp(A, b, c); v = lp.solve(x);   // max c . x, A x <= b, x >= 0; A: m rows of n
// Note: min c . x = -max (-c) . x; a . x == v: add <= and >=; x >= l: x = y + l. EPS = 1e-8.

#include <bits/stdc++.h>
using namespace std;

struct Simplex {
    using T = double; // long double for more precision
    static constexpr T EPS = 1e-8, INF = numeric_limits<T>::infinity();
    int m, n;
    vector<int> N, B;
    vector<vector<T>> D;

    Simplex(const vector<vector<T>> &A, const vector<T> &b, const vector<T> &c)
        : m(b.size()), n(c.size()), N(n + 1), B(m), D(m + 2, vector<T>(n + 2)) {
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) D[i][j] = A[i][j];
        for (int i = 0; i < m; i++) B[i] = n + i, D[i][n] = -1, D[i][n + 1] = b[i];
        for (int j = 0; j < n; j++) N[j] = j, D[m][j] = -c[j];
        N[n] = -1, D[m + 1][n] = 1;
    }

    // internals: pivot / run are the simplex steps; solve is the entry point
    void pivot(int r, int s) {
        T *a = D[r].data(), inv = 1 / a[s];
        for (int i = 0; i < m + 2; i++)
            if (i != r && abs(D[i][s]) > EPS) {
                T *b = D[i].data(), inv2 = b[s] * inv;
                for (int j = 0; j < n + 2; j++) b[j] -= a[j] * inv2;
                b[s] = a[s] * inv2;
            }
        for (int j = 0; j < n + 2; j++)
            if (j != s) D[r][j] *= inv;
        for (int i = 0; i < m + 2; i++)
            if (i != r) D[i][s] *= -inv;
        D[r][s] = inv;
        swap(B[r], N[s]);
    }

    bool run(int phase) {
        int x = m + phase - 1;
        for (;;) {
            int s = -1;
            for (int j = 0; j < n + 1; j++)
                if (N[j] != -phase)
                    if (s == -1 || make_pair(D[x][j], N[j]) < make_pair(D[x][s], N[s])) s = j;
            if (D[x][s] >= -EPS) return true;
            int r = -1;
            for (int i = 0; i < m; i++) {
                if (D[i][s] <= EPS) continue;
                if (r == -1 || make_pair(D[i][n + 1] / D[i][s], B[i]) <
                                   make_pair(D[r][n + 1] / D[r][s], B[r]))
                    r = i;
            }
            if (r == -1) return false;
            pivot(r, s);
        }
    }

    T solve(vector<T> &x) { // max value, x = optimum; -INF infeasible, INF unbounded
        int r = 0;
        for (int i = 1; i < m; i++)
            if (D[i][n + 1] < D[r][n + 1]) r = i;
        if (m > 0 && D[r][n + 1] < -EPS) {
            pivot(r, n);
            if (!run(2) || D[m + 1][n + 1] < -EPS) return -INF;
            for (int i = 0; i < m; i++)
                if (B[i] == -1) {
                    int s = 0;
                    for (int j = 1; j < n + 1; j++)
                        if (s == -1 || make_pair(D[i][j], N[j]) < make_pair(D[i][s], N[s])) s = j;
                    pivot(i, s);
                }
        }
        bool ok = run(1);
        x.assign(n, 0);
        for (int i = 0; i < m; i++)
            if (B[i] < n) x[B[i]] = D[i][n + 1];
        return ok ? D[m][n + 1] : INF;
    }
};
