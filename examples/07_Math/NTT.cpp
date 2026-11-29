// Example: NTT - Library Checker "Convolution" (https://judge.yosupo.jp/problem/convolution_mod)
// Task: c[k] = sum of a[i] * b[k - i] mod 998244353, for N, M <= 524288.
// Uses: NTT::multiply(a, b).
// Verified: Library Checker convolution_mod official data, all 53 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/NTT.cpp"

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
    vector<int> a(n), b(m);
    for (auto &it : a) cin >> it;
    for (auto &it : b) cin >> it;
    vector<int> c = NTT::multiply(a, b);
    for (int i = 0; i < (int)c.size(); i++) cout << c[i] << " \n"[i + 1 == (int)c.size()];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
