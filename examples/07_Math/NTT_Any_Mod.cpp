// Example: NTT_Any_Mod - Library Checker "Convolution (Mod 1,000,000,007)" (https://judge.yosupo.jp/problem/convolution_mod_1000000007)
// Task: c[k] = sum of a[i] * b[k - i] mod 1e9+7, for N, M <= 524288.
// Uses: NTT_Any_Mod::multiply(a, b) (modulus 1e9+7 is the default).
// Verified: Library Checker convolution_mod_1000000007 official data, all 48 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/NTT_Any_Mod.cpp"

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
    vector<int> c = NTT_Any_Mod::multiply(a, b);
    for (int i = 0; i < (int)c.size(); i++) cout << c[i] << " \n"[i + 1 == (int)c.size()];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
