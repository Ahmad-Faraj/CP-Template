// Example: Online_Bridges - Codeforces 1986F "Non-academic Problem" (https://codeforces.com/problemset/problem/1986/F)
// Task: remove exactly one edge to minimise the number of still-connected vertex pairs.
// Uses: OnlineBridges ob(n), add_edge(u, v), find_2ecc(v), is_bridge(u, v)
// Verified: Codeforces AC https://codeforces.com/problemset/submission/1986/399159259
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Online_Bridges.cpp"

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
    OnlineBridges ob(n);
    vector<pair<int, int>> e(m);
    for (auto &[u, v] : e) {
        cin >> u >> v;
        u--, v--;
        ob.add_edge(u, v);
    }
    // the bridges join the 2-edge-connected components into a tree (bridge tree)
    vector<int> sz(n);
    for (int i = 0; i < n; i++) sz[ob.find_2ecc(i)]++;
    vector<vector<int>> tr(n);
    for (auto [u, v] : e)
        if (ob.is_bridge(u, v)) {
            int a = ob.find_2ecc(u), b = ob.find_2ecc(v);
            tr[a].push_back(b), tr[b].push_back(a);
        }
    // cutting the bridge above subtree size s disconnects s * (n - s) pairs
    int root = ob.find_2ecc(0), best = 0;
    vector<int> order{root}, par(n, -1), vis(n);
    vis[root] = 1;
    for (int i = 0; i < (int)order.size(); i++)
        for (auto &v : tr[order[i]])
            if (!vis[v]) vis[v] = 1, par[v] = order[i], order.push_back(v);
    for (int i = (int)order.size() - 1; i > 0; i--) {
        int u = order[i];
        best = max(best, sz[u] * (n - sz[u]));
        sz[par[u]] += sz[u];
    }
    cout << n * (n - 1) / 2 - best << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
