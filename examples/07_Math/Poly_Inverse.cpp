// Example: Poly_Inverse - Library Checker "Inv of Formal Power Series" (https://judge.yosupo.jp/problem/inv_of_formal_power_series)
// Task: first N terms of 1 / a(x) mod 998244353 (a[0] != 0), N <= 5e5.
// Uses: poly_inverse(a, n).
// Verified: Library Checker inv_of_formal_power_series official data, all 25 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Poly_Inverse.cpp"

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
    vector<int> a(n);
    for (auto &it : a) cin >> it;
    vector<int> b = poly_inverse(a, n);
    for (int i = 0; i < n; i++) cout << b[i] << " \n"[i + 1 == n];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
