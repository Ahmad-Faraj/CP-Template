// Example: Max_Flow_Dinic - CSES 1695 "Police Chase" (https://cses.fi/problemset/task/1695)
// Task: close the fewest streets so crossing 1 can no longer reach crossing n; list them.
// Uses: Dinic F(n), add_edge(u, v, 1) both ways, max_flow(s, t), get_min_cut()
// Verified: PENDING cses 1695
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Max_Flow_Dinic.cpp"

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
    Dinic F(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        F.add_edge(a, b, 1), F.add_edge(b, a, 1); // undirected street
    }
    cout << F.max_flow(1, n) << endl;
    // min cut = max flow: the streets leaving the side of 1 that the residual graph reaches
    for (auto &[u, v] : F.get_min_cut()) cout << u << ' ' << v << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
