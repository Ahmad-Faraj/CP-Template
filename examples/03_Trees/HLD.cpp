// Example: HLD - Library Checker "Vertex Add Path Sum" (https://judge.yosupo.jp/problem/vertex_add_path_sum)
// Task: tree with vertex values; add x to a[p], or print the sum of a on the path u..v.
// Uses: HLD<int> h(n, adj, 1); h.update(u, val) (sets the value); h.query(u, v).
// Verified: Library Checker vertex_add_path_sum official data, all 19 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../03_Trees/HLD.cpp"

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
    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        u++, v++;
        adj[u].push_back({v, 0});
        adj[v].push_back({u, 0});
    }
    HLD<int> h(n, adj, 1);
    for (int u = 1; u <= n; u++) h.update(u, a[u]);
    while (q--) {
        int type, u, v;
        cin >> type >> u >> v;
        if (type == 0) {
            a[u + 1] += v; // update() sets, so keep the current value here
            h.update(u + 1, a[u + 1]);
        } else {
            cout << h.query(u + 1, v + 1) << endl;
        }
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
