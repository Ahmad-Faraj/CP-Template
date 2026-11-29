// Example: Gaussian_Elimination_Mod - Library Checker "Inverse Matrix" (https://judge.yosupo.jp/problem/inverse_matrix)
// Task: print the inverse of an N x N matrix mod 998244353, or -1 if it is singular.
// Uses: Gauss_Mod g(998244353); g.inverse(a, inv).
// Verified: Library Checker inverse_matrix official data, all 26 tests AC (local, 2x TL)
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
    int n;
    cin >> n;
    vector<vector<int>> a(n, vector<int>(n));
    for (auto &row : a)
        for (auto &it : row) cin >> it;
    Gauss_Mod g(998244353);
    vector<vector<int>> inv;
    if (!g.inverse(a, inv)) {
        cout << -1 << endl;
        return;
    }
    for (auto &row : inv)
        for (int j = 0; j < n; j++) cout << row[j] << " \n"[j + 1 == n];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
