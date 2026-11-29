// Example: NTT_Large - Library Checker "Convolution (Large)" (https://judge.yosupo.jp/problem/convolution_mod_large)
// Task: c[k] = sum of a[i] * b[k - i] mod 998244353, for N, M <= 2^24 (past plain NTT's 2^23).
// Uses: NTT_Large::fast_ntt_poly_mul(a, b).
// Verified: Library Checker convolution_mod_large official data, all N tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/NTT_Large.cpp"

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
    vector<int> c = NTT_Large::fast_ntt_poly_mul(a, b);
    for (int i = 0; i < (int)c.size(); i++) cout << c[i] << " \n"[i + 1 == (int)c.size()];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
