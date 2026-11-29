// Example: Gaussian_Elimination_Mod - Library Checker "System of Linear Equations" (https://judge.yosupo.jp/problem/system_of_linear_equations)
// Task: solve A x = b mod 998244353 (N x M): print -1, or the dimension, one x, and a basis.
// Uses: Gauss_Mod g(998244353); g.solve(A, b, x, basis).
// Verified: Library Checker system_of_linear_equations official data, all 27 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Gaussian_Elimination_Mod.cpp"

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
    int n, m;
    cin >> n >> m;
    vector<vector<int>> A(n, vector<int>(m));
    for (auto &row : A)
        for (auto &it : row) cin >> it;
    vector<int> b(n);
    for (auto &it : b) cin >> it;
    Gauss_Mod g(998244353);
    vector<int> x;
    vector<vector<int>> basis;
    if (!g.solve(A, b, x, basis)) {
        cout << -1 << endl;
        return;
    }
    cout << basis.size() << endl;
    for (int j = 0; j < m; j++) cout << x[j] << " \n"[j + 1 == m];
    for (auto &v : basis)
        for (int j = 0; j < m; j++) cout << v[j] << " \n"[j + 1 == m];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
