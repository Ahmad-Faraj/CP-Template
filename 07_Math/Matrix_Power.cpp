// Use when:
//   - f(n) = c_1 f(n-1) + ... + c_M f(n-M) with n up to 1e18 (put the c's in a matrix)
//   - number of walks of length k between two vertices: (adjacency)^k
//   - many queries v * A^k with one A: Matrix_Jumper, O(M^2 log k) per query
// Note: set Matrix::mod first (shared, default 1e9+7, < 2^31). Keep mat[i][j] in [0, mod).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Matrix {
    static inline ll mod = 1000000007;
    vector<vector<ll>> mat;
    int n, m;
    // n x m zero matrix;  Matrix(a) copies a vector<vector<ll>> (reduced mod)
    Matrix(int n, int m) : mat(n, vector<ll>(m, 0)), n(n), m(m) {}
    Matrix(const vector<vector<ll>> &a) : Matrix(a.size(), a[0].size()) {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) mat[i][j] = ((a[i][j] % mod) + mod) % mod;
    }
    static Matrix identity(int n) { // n x n identity
        Matrix c(n, n);
        for (int i = 0; i < n; i++) c.mat[i][i] = 1;
        return c;
    }
    Matrix operator+(const Matrix &b) const {
        Matrix c(n, m);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) c.mat[i][j] = (mat[i][j] + b.mat[i][j]) % mod;
        return c;
    }
    Matrix operator-(const Matrix &b) const {
        Matrix c(n, m);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) c.mat[i][j] = (mat[i][j] - b.mat[i][j] + mod) % mod;
        return c;
    }
    Matrix operator*(const Matrix &b) const { // (n x m) * (m x b.m)
        Matrix c(n, b.m);
        for (int i = 0; i < n; i++)
            for (int k = 0; k < m; k++) {
                if (!mat[i][k]) continue;
                for (int j = 0; j < b.m; j++)
                    c.mat[i][j] = (c.mat[i][j] + mat[i][k] * b.mat[k][j]) % mod;
            }
        return c;
    }
    Matrix operator^(ll p) const { // square matrix, p >= 0
        Matrix c = identity(n), a = *this;
        for (; p > 0; p >>= 1, a = a * a)
            if (p & 1) c = c * a;
        return c;
    }
};

// row vector times matrix: O(n m)
vector<ll> vec_mul(const vector<ll> &v, const Matrix &A) {
    vector<ll> r(A.m, 0);
    for (int k = 0; k < A.n; k++) {
        if (!v[k]) continue;
        for (int j = 0; j < A.m; j++) r[j] = (r[j] + v[k] * A.mat[k][j]) % Matrix::mod;
    }
    return r;
}

struct Matrix_Jumper {
    vector<Matrix> pw;
    Matrix_Jumper(const Matrix &A, int LOG = 60) : pw(1, A) {
        for (int i = 1; i < LOG; i++) pw.push_back(pw.back() * pw.back());
    }
    vector<ll> jump(vector<ll> v, ll k) const { // v * A^k, needs k < 2^LOG
        for (auto &x : v) x = (x % Matrix::mod + Matrix::mod) % Matrix::mod;
        for (int i = 0; k > 0; i++, k >>= 1)
            if (k & 1) v = vec_mul(v, pw[i]);
        return v;
    }
};
