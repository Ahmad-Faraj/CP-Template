// Example: Bridges - Library Checker "Two-Edge-Connected Components" (https://judge.yosupo.jp/problem/two_edge_connected_components)
// Task: split an undirected multigraph (self loops allowed) into 2-edge-connected components.
// Uses: Bridges b(n), add_edge(u, v), run(), component_count(), component_of(u)
// Verified: Library Checker two_edge_connected_components official data, all 21 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Bridges.cpp"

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
    Bridges b(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        b.add_edge(u + 1, v + 1); // the template is 1-based
    }
    b.run();
    int k = b.component_count();
    vector<vector<int>> comp(k + 1);
    for (int v = 1; v <= n; v++) comp[b.component_of(v)].push_back(v - 1);
    cout << k << endl;
    for (int c = 1; c <= k; c++) {
        cout << comp[c].size();
        for (auto &v : comp[c]) cout << ' ' << v;
        cout << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
