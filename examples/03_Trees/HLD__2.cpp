// Example: HLD - Library Checker "Vertex Add Subtree Sum" (https://judge.yosupo.jp/problem/vertex_add_subtree_sum)
// Task: rooted tree with values; add x to a[u], or print the sum of a over the subtree of u.
// Uses: HLD<int> h(n, adj, 1); h.update(u, val) (sets the value); h.query_subtree(u).
// Verified: Library Checker vertex_add_subtree_sum official data, all 16 tests AC (local, 2x TL)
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
    for (int i = 2; i <= n; i++) {
        int p;
        cin >> p;
        adj[p + 1].push_back({i, 0});
        adj[i].push_back({p + 1, 0});
    }
    HLD<int> h(n, adj, 1);
    for (int u = 1; u <= n; u++) h.update(u, a[u]);
    while (q--) {
        int type, u;
        cin >> type >> u;
        u++;
        if (type == 0) {
            int x;
            cin >> x;
            a[u] += x; // update() sets, so keep the current value here
            h.update(u, a[u]);
        } else {
            cout << h.query_subtree(u) << endl;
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
