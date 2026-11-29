// Example: DSU_Rollback - Library Checker "Persistent UnionFind" (https://judge.yosupo.jp/problem/persistent_unionfind)
// Task: graph G_i = G_k plus edge (u, v); answer "are u, v connected in G_k" for old versions.
// Uses: DSU dsu(n); dsu.join(u, v); dsu.same(u, v); dsu.rollback(1) - offline dfs on versions.
// Verified: Library Checker persistent_unionfind official data, all 14 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../01_Data_Structures/DSU_Rollback.cpp"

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
    // version i + 1 is made by query i; version 0 is the empty graph
    vector<int> type(q), u(q), v(q);
    vector<vector<int>> child(q + 1), ask(q + 1);
    for (int i = 0; i < q; i++) {
        int k;
        cin >> type[i] >> k >> u[i] >> v[i];
        u[i]++, v[i]++;
        if (type[i] == 0) child[k + 1].push_back(i);
        else ask[k + 1].push_back(i);
    }
    DSU dsu(n);
    vector<int> ans(q, -1);
    auto dfs = [&](auto &self, int ver) -> void {
        for (auto &it : ask[ver]) ans[it] = dsu.same(u[it], v[it]);
        for (auto &it : child[ver]) {
            dsu.join(u[it], v[it]);
            self(self, it + 1);
            dsu.rollback(1); // undo this edge before the next sibling version
        }
    };
    dfs(dfs, 0);
    for (int i = 0; i < q; i++)
        if (type[i] == 1) cout << ans[i] << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
