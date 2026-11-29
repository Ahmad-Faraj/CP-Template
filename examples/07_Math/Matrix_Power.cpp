// Example: Matrix_Power - Library Checker "Pow of Matrix" (https://judge.yosupo.jp/problem/pow_of_matrix)
// Task: print A^K mod 998244353 for an N x N matrix A (N <= 200, K <= 1e18).
// Uses: Matrix::mod = 998244353; Matrix A(n, n); A.mat[i][j]; A ^ K.
// Verified: Library Checker pow_of_matrix official data, all 43 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Matrix_Power.cpp"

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
    Matrix::mod = 998244353;
    int n, k;
    cin >> n >> k;
    Matrix A(n, n);
    for (auto &row : A.mat)
        for (auto &it : row) cin >> it;
    Matrix B = A ^ k;
    for (auto &row : B.mat)
        for (int j = 0; j < n; j++) cout << row[j] << " \n"[j + 1 == n];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
