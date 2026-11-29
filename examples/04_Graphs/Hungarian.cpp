// Example: Hungarian - Library Checker "Assignment Problem" (https://judge.yosupo.jp/problem/assignment)
// Task: N x N cost matrix (negative allowed); pick one column per row, all distinct, min total.
// Uses: Hungarian M(n, n), add_edge(u, v, cost), maximum_matching(), l[u]
// Verified: Library Checker assignment official data, all 14 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Hungarian.cpp"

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
    Hungarian M(n, n);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) {
            int a;
            cin >> a;
            M.add_edge(i, j, a);
        }
    cout << M.maximum_matching() << endl;
    for (int i = 1; i <= n; i++) cout << M.l[i] - 1 << ' '; // l[row] = its column, 1-based
    cout << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
