// Example: Dynamic_Connectivity - CSES 2133 "Dynamic Connectivity" (https://cses.fi/problemset/task/2133)
// Task: roads are built and removed one at a time; print the number of components after each.
// Uses: Dynamic_Connectivity D(n, T), add_edge(t, u, v), remove_edge(t, u, v), add_query(t),
//       run(), comps[t]
// Verified: PENDING cses 2133
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Dynamic_Connectivity.cpp"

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
    int n, m, k;
    cin >> n >> m >> k;
    // time 1 = the starting roads, time i + 1 = after the i-th event
    Dynamic_Connectivity D(n, k + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        D.add_edge(1, a, b);
    }
    D.add_query(1);
    for (int t = 2; t <= k + 1; t++) {
        int type, a, b;
        cin >> type >> a >> b;
        if (type == 1) D.add_edge(t, a, b);
        else D.remove_edge(t, a, b);
        D.add_query(t); // u = 0: only the component count
    }
    D.run();
    for (int t = 1; t <= k + 1; t++) cout << D.comps[t] << ' ';
    cout << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
