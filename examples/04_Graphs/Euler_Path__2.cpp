// Example: Euler_Path - Library Checker "Eulerian Trail (Directed)" (https://judge.yosupo.jp/problem/eulerian_trail_directed)
// Task: T directed multigraphs; print an Euler trail (vertices and edge ids) or No.
// Uses: Euler_Path E(n, true), add_edge(u, v), run(src), path, edge_path
// Verified: Library Checker eulerian_trail_directed official data, all 27 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Euler_Path.cpp"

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
    Euler_Path E(n, true); // directed: in-degree and out-degree must balance
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        E.add_edge(u, v);
    }
    // with no edges the trail is a single vertex, so force src = 0; otherwise let run() pick
    if (!E.run(m ? -1 : 0)) {
        cout << "No" << endl;
        return;
    }
    cout << "Yes" << endl;
    for (auto &v : E.path) cout << v << ' ';
    cout << endl;
    for (auto &e : E.edge_path) cout << e << ' ';
    cout << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
