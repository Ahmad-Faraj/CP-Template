// Example: Strong_Orientation - Codeforces 118E "Bertown roads" (https://codeforces.com/problemset/problem/118/E)
// Task: orient every road so any junction reaches any other, print the directions or 0.
// Uses: Strong_Orientation S(n), add_edge(u, v), run() (1 = one SCC), orient[i]
// Verified: Codeforces AC https://codeforces.com/problemset/submission/118/399164099
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Strong_Orientation.cpp"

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
    Strong_Orientation S(n);
    vector<pair<int, int>> e(m);
    for (auto &[a, b] : e) {
        cin >> a >> b;
        S.add_edge(a - 1, b - 1);
    }
    if (S.run() != 1) { // disconnected or has a bridge
        cout << 0 << endl;
        return;
    }
    for (int i = 0; i < m; i++) {
        auto [a, b] = e[i];
        if (S.orient[i] == '<') swap(a, b);
        cout << a << ' ' << b << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
