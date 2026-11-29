// Example: Z_Function - Library Checker "Z Algorithm" (https://judge.yosupo.jp/problem/zalgorithm)
// Task: for every i print the LCP of s and s.substr(i).
// Uses: Zfunctions z; z.build(s); z[i] (the template keeps z[0] = 0, the problem wants |s|).
// Verified: Library Checker zalgorithm official data, all 29 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/Z_Function.cpp"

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
    string s;
    cin >> s;
    int n = s.size();
    Zfunctions z;
    z.build(s);
    for (int i = 0; i < n; i++) cout << (i == 0 ? n : z[i]) << " \n"[i == n - 1];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
