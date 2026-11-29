// Example: Block_Cut_Tree - Library Checker "Biconnected Components" (https://judge.yosupo.jp/problem/biconnected_components)
// Task: split an undirected multigraph into biconnected components and print their vertex sets.
// Uses: Block_Cut_Tree B(n), add_edge(u, v), build(), comps
// Verified: Library Checker biconnected_components official data, all 22 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Block_Cut_Tree.cpp"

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
    Block_Cut_Tree B(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        B.add_edge(a + 1, b + 1); // the template is 1-based
    }
    B.build(); // an isolated vertex gets its own block, as the problem wants
    cout << B.comps.size() << endl;
    for (auto &c : B.comps) {
        cout << c.size();
        for (auto &v : c) cout << ' ' << v - 1;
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
