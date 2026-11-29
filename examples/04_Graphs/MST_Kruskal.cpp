// Example: MST_Kruskal - Library Checker "Minimum Spanning Tree" (https://judge.yosupo.jp/problem/minimum_spanning_tree)
// Task: connected weighted graph; print the MST weight and the ids of its edges.
// Uses: MST_Kruskal k(n), add_edge(u, v, w), build(), edge_ids()
// Verified: Library Checker minimum_spanning_tree official data, all 31 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/MST_Kruskal.cpp"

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
    MST_Kruskal k(n);
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        k.add_edge(a + 1, b + 1, c); // nodes are 1-based, edge ids stay 0-based (order added)
    }
    cout << k.build() << endl;
    for (auto &id : k.edge_ids()) cout << id << ' ';
    cout << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
