// Example: Partitions - Library Checker "Partition Function" (https://judge.yosupo.jp/problem/partition_function)
// Task: print p(0), p(1), ..., p(N) mod 998244353 for N <= 5e5.
// Uses: partitions(n, 998244353).
// Verified: Library Checker partition_function official data, all 11 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Partitions.cpp"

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
    vector<int> p = partitions(n, 998244353);
    for (int i = 0; i <= n; i++) cout << p[i] << " \n"[i == n];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
